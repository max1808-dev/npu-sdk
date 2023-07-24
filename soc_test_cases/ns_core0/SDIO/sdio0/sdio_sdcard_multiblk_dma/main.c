/**
  * Copyright (c) 2019 Nuclei Limited. All rights reserved.
  *
  * SPDX-License-Identifier: Apache-2.0
  *
  * Licensed under the Apache License, Version 2.0 (the License); you may
  * not use this file except in compliance with the License.
  * You may obtain a copy of the License at
  *
  * www.apache.org/licenses/LICENSE-2.0
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an AS IS BASIS, WITHOUT
  * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  */

#include <stdio.h>
#include "ns_sdk_hal.h"
#include <string.h>

#define BUFSIZE 128
#define NUMBER_OF_BLOCKS 6 /* For Multi Blocks operation (Read/Write) */
#define MULTI_BUFFER_SIZE (BUFSIZE * NUMBER_OF_BLOCKS)
#define SRC_OFFSET 0x1E000
#define DST_OFFSET 0x1F000

extern SDMMC_CardInfo SDCardInfo;
extern uint8_t CardType;
extern uint32_t DeviceMode;
extern uint32_t BusWidth;
extern uint32_t BusMode;

uint32_t Buffer_MultiBlock_Tx[MULTI_BUFFER_SIZE] = {0};
uint32_t Buffer_MultiBlock_Rx[MULTI_BUFFER_SIZE] = {0};

void show_sdcard_info(void)
{
    switch (SDCardInfo.CardType) {
        case SDIO_STD_CAPACITY_SD_CARD_V1_1:
            printf("Card Type:SDSC V1.1\r\n");
            break;
        case SDIO_STD_CAPACITY_SD_CARD_V2_0:
            printf("Card Type:SDSC V2.0\r\n");
            break;
        case SDIO_HIGH_CAPACITY_SD_CARD:
            printf("Card Type:SDHC V2.0\r\n");
            break;
        case SDIO_MULTIMEDIA_CARD:
            printf("Card Type:MMC Card\r\n");
            break;
    }
    printf("Card ManufacturerID:%d\r\n", SDCardInfo.SDMMC_cid.ManufacturerID);
    printf("Card RCA:%d\r\n", SDCardInfo.RCA);
    printf("Card Capacity:%d MB\r\n", (uint32_t)(SDCardInfo.CardCapacity >> 20));
    printf("Card BlockSize:%d\r\n\r\n", SDCardInfo.CardBlockSize);
}

void sdio_config(void)
{
    SDIO_SetDateTimeout(SDIO0, 0xFFFFFFFF);
    SDIO_Clock_Set(SDIO0, 0x31);
    SDIO_StopClkEn(SDIO0, ENABLE);
    SDIO_DmaInterruptEn(SDIO0_DMA_SDIO0_P2M_IRQ, RX_FTRANS_IRQ_EN, ENABLE);
    SDIO_DmaInterruptEn(SDIO0_DMA_SDIO0_P2M_IRQ, TX_FTRANS_IRQ_EN, ENABLE);
}

int main(void)
{
#ifdef MISC_HAS_SDIO0_HAS_CLK
    sdio0_clk_en(ENABLE);
    sdio0_dma_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_SDIO0_RST
    sdio0_set_rst(DISABLE);
    sdio0_set_rst(ENABLE);
    sdio0_dma_set_rst(DISABLE);
    sdio0_dma_set_rst(ENABLE);
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif
    sdio_config();

    CardType = SDIO_STD_CAPACITY_SD_CARD_V1_1;
    DeviceMode = SD_DMA_MODE;
    BusWidth = SDIO_DATA_SETUP_MODE_SINGLE;
    BusMode = SDIO_SDR_MODE;

    uint32_t j = 0, ret = 0;

    uint32_t src_base_addr = (uint32_t)(TEST_SRAM_MEM_BASE + DST_OFFSET);
    uint32_t dst_base_addr = (uint32_t)(TEST_SRAM_MEM_BASE + SRC_OFFSET);

    for (j = 0; j < MULTI_BUFFER_SIZE; j++) {
        Buffer_MultiBlock_Tx[j] = 0x11111111 + j;
    }

    memset(ADDR32P(dst_base_addr), 0, MULTI_BUFFER_SIZE * 4);
    memcpy(ADDR32P(src_base_addr), (uint32_t *)Buffer_MultiBlock_Tx,
           MULTI_BUFFER_SIZE * 4);

    printf("sdio test\r\n");
    while (SDMMC_Init(SDIO0)) {
        printf("Please check your SD card!\r\n");
    }

    ret = SDMMC_WriteDisk(SDIO0, ADDR8P(src_base_addr), 0, NUMBER_OF_BLOCKS);
    if (ret == 0) {
        printf("Write sector pass\r\n");
    }

    ret = SDMMC_ReadDisk(SDIO0, ADDR8P(dst_base_addr), 0, NUMBER_OF_BLOCKS);
    if (ret == 0) {
        printf("Read sector pass\r\n");
    }

    memcpy((uint32_t *)Buffer_MultiBlock_Rx, ADDR32P(dst_base_addr),
           MULTI_BUFFER_SIZE * 4);

    for (int m = 0; m < MULTI_BUFFER_SIZE; m++) {
        if (Buffer_MultiBlock_Tx[m] != Buffer_MultiBlock_Rx[m]) {
            simulation_fail();
            printf("sdio read write fail\r\n");
            printf("Buffer_MultiBlock_Rx %d :%08x\r\n", m,
                   Buffer_MultiBlock_Rx[m]);
            printf("Buffer_MultiBlock_Tx %d :%08x\r\n", m,
                   Buffer_MultiBlock_Tx[m]);
            return -1;
        }
    }
    printf("sdio read write multiblk successfully with 1 line dma mode.\r\n");

    /* 4-line mode */
    BusWidth = SDIO_DATA_SETUP_MODE_QUAD;

    for (j = 0; j < MULTI_BUFFER_SIZE; j++) {
        Buffer_MultiBlock_Tx[j] = 0x22222222 + j;
    }

    memset(ADDR32P(dst_base_addr), 0, MULTI_BUFFER_SIZE * 4);
    memcpy(ADDR32P(src_base_addr), (uint32_t *)Buffer_MultiBlock_Tx,
           MULTI_BUFFER_SIZE * 4);

    printf("sdio test\r\n");
    while (SDMMC_Init(SDIO0)) {
        printf("Please check your SD card!\r\n");
    }

    ret = SDMMC_WriteDisk(SDIO0, ADDR8P(src_base_addr), 0, NUMBER_OF_BLOCKS);
    if (ret == 0) {
        printf("Write sector pass\r\n");
    }

    ret = SDMMC_ReadDisk(SDIO0, ADDR8P(dst_base_addr), 0, NUMBER_OF_BLOCKS);
    if (ret == 0) {
        printf("Read sector pass\r\n");
    }

    memcpy((uint32_t *)Buffer_MultiBlock_Rx, ADDR8P(dst_base_addr),
           MULTI_BUFFER_SIZE * 4);

    for (int m = 0; m < MULTI_BUFFER_SIZE; m++) {
        if (Buffer_MultiBlock_Tx[m] != Buffer_MultiBlock_Rx[m]) {
            simulation_fail();
            printf("sdio read write fail\r\n");
            printf("Buffer_MultiBlock_Rx %d :%08x\r\n", m, Buffer_MultiBlock_Rx[m]);
            printf("Buffer_MultiBlock_Tx %d :%08x\r\n", m, Buffer_MultiBlock_Tx[m]);
            return -1;
        }
    }
    printf("sdio read write multiblk successfully with 4 line dma mode.\r\n");

    simulation_pass();

    while (1) {}
}
