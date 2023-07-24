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

#include "ns_sdk_hal.h"
#include <stdio.h>

#define BLKSIZE 128
uint32_t tempbuff[BLKSIZE] = {0};
uint32_t readrxfifo[BLKSIZE] = {0};
uint32_t n = 0, j = 0;
uint8_t clkdiv = 0;
uint8_t state = 0;
int32_t status = 0;
SDMMC_Error errorstatus = SDMMC_OK;
extern uint32_t CID_Tab[4];

extern SDIO_CmdInitTypeDef SDIO_CmdInitStructure;
extern SDIO_DataSetupTypeDef SDIO_DataSetupStruct;
extern SDMMC_CardInfo SDCardInfo;
extern EmmcCardInfo MyEmmcCardInfo;

extern uint8_t CardType;
extern uint32_t DeviceMode;
extern uint32_t BusWidth;
extern uint32_t BusMode;

void show_sdcard_info(void)
{
    printf("MyEmmcCardInfo.CardType %d\n", MyEmmcCardInfo.CardType);
    switch (MyEmmcCardInfo.CardType) {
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
    printf("Card ManufacturerID:%d\r\n", MyEmmcCardInfo.EmmcCid.ManufacturerID);
    printf("Card RCA:%d\r\n", MyEmmcCardInfo.RCA);
    printf("Card Capacity:%d MB\r\n", (uint32_t)(MyEmmcCardInfo.CardCapacity >> 20));
    printf("Card BlockSize:%d\r\n\r\n", MyEmmcCardInfo.CardBlockSize);
}

ErrStatus MemoryCompare(uint8_t *src, uint8_t *dst, uint16_t length);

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

    uint32_t ret = 0;
    /*init data and sdio */
    printf("eMMCard read-write test\r\n");

    /* 1 line mode */
    CardType = SDIO_MULTIMEDIA_CARD;
    DeviceMode = SD_DMA_MODE;
    BusWidth = SDIO_DATA_SETUP_MODE_SINGLE;
    BusMode = SDIO_SDR_MODE;

    for (int i = 0; i < BLKSIZE; i++) {
        tempbuff[i] = 0x12345678 + i;
    }

    errorstatus = SDMMC_Init(SDIO0);
    if (errorstatus != SDMMC_OK) {
        printf("init eMMCard error errorstatus = %d\n", errorstatus);
    }
    printf("card info:\r\n");
    show_sdcard_info();

    ret = SDMMC_WriteDisk(SDIO0, (uint8_t *)tempbuff, 0, 1);
    if (ret == 0) {
        printf("Write sector pass\r\n");
    }

    delay_1ms(1);

    ret = SDMMC_ReadDisk(SDIO0, (uint8_t *)readrxfifo, 0, 1);
    if (ret == 0) {
        printf("Read sector pass\r\n");
    }

    for (int m = 0; m < BLKSIZE; m++) {
        if (readrxfifo[m] != tempbuff[m]) {
            printf("sdio read write fail\r\n");
            printf("buf_read [%d] :0x%08x\r\n", m, readrxfifo[m]);
            printf("buf_write[%d] :0x%08x\r\n", m, tempbuff[m]);
            simulation_fail();
            return -1;
        }
    }
    printf("sdio read write successfully with 1 line dma mode.\r\n");

    /* 4 line mode */
    BusWidth = SDIO_DATA_SETUP_MODE_QUAD;

    for (int i = 0; i < BLKSIZE; i++) {
        tempbuff[i] = 0x87654321 + i;
    }

    errorstatus = SDMMC_Init(SDIO0);
    if (errorstatus != SDMMC_OK) {
        printf("init eMMCard error errorstatus = %d\n", errorstatus);
    }

    ret = SDMMC_WriteDisk(SDIO0, (uint8_t *)tempbuff, 0, 1);
    if (ret == 0) {
        printf("Write sector pass\r\n");
    }

    delay_1ms(1);

    ret = SDMMC_ReadDisk(SDIO0, (uint8_t *)readrxfifo, 0, 1);
    if (ret == 0) {
        printf("Read sector pass\r\n");
    }

    for (int m = 0; m < BLKSIZE; m++) {
        if (readrxfifo[m] != tempbuff[m]) {
            printf("sdio read write fail\r\n");
            printf("buf_read [%d] :0x%08x\r\n", m, readrxfifo[m]);
            printf("buf_write[%d] :0x%08x\r\n", m, tempbuff[m]);
            simulation_fail();
            return -1;
        }
    }
    printf("sdio read write successfully with 4 line dma mode.\r\n");

    /* 8 line mode */
    BusWidth = SDIO_DATA_SETUP_MODE_OCTOL;

    for (int i = 0; i < BLKSIZE; i++) {
        tempbuff[i] = 0x12345678 + i;
    }

    errorstatus = SDMMC_Init(SDIO0);
    if (errorstatus != SDMMC_OK) {
        printf("init eMMCard error errorstatus = %d\n", errorstatus);
    }

    ret = SDMMC_WriteDisk(SDIO0, (uint8_t *)tempbuff, 0, 1);
    if (ret == 0) {
        printf("Write sector pass\r\n");
    }

    delay_1ms(1);

    ret = SDMMC_ReadDisk(SDIO0, (uint8_t *)readrxfifo, 0, 1);
    if (ret == 0) {
        printf("Read sector pass\r\n");
    }

    for (int m = 0; m < BLKSIZE; m++) {
        if (readrxfifo[m] != tempbuff[m]) {
            printf("sdio read write fail\r\n");
            printf("buf_read [%d] :0x%08x\r\n", m, readrxfifo[m]);
            printf("buf_write[%d] :0x%08x\r\n", m, tempbuff[m]);
            simulation_fail();
            return -1;
        }
    }
    printf("sdio read write successfully with 8 line dma mode.\r\n");
    simulation_pass();
    while (1) {}
}
