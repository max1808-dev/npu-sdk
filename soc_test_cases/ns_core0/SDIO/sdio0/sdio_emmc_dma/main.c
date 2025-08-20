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
#include "sdmmc.h"
#include <string.h>

#define BUFSIZE     128
#define BLKSIZE     (BUFSIZE * 4)

uint32_t buf_write[BUFSIZE] = {0};
uint32_t buf_read[BUFSIZE] = {0};

SDMMC_HandleTypeDef g_sd_handle;                    /* SDMMC handle */
SDMMC_CardInfoTypeDef CardInfo;                     /* Card information */
void show_sdcard_info(void)
{
    SDMMC_GetCardInfo(g_sd_handle, &CardInfo);
    uint64_t card_capacity;
    printf("########## card info ##########\r\n");
    switch (CardInfo.CardType) {
        case CARD_SDHC_SDXC:
            printf("Card Type: CARD_SDHC_SDXC\r\n");
            break;
        case CARD_SDSC:
            printf("Card Type: CARD_SDSC\r\n");
            break;
        case MMC_LOW_CAPACITY_CARD:
            printf("Card Type: MMC_LOW_CAPACITY_CARD\r\n");
            break;
        case MMC_HIGH_CAPACITY_CARD:
            printf("Card Type: MMC_HIGH_CAPACITY_CARD\r\n");
            break;
    }

    printf("Card ManufacturerID: %d\r\n", CardInfo.CardCID.ManufacturerID);
    printf("Card RCA: %d\r\n", CardInfo.RCA);
    printf("Card Capacity: %d MB\r\n", (uint64_t)(CardInfo.CardCapacity >> 20));
    printf("Card BlockSize: %d\r\n\r\n", CardInfo.CardBlockSize);
}

void sdio_config(void)
{
    SDIO_StructInit(&g_sd_handle.Sdio_init);
    g_sd_handle.Instance = SDIO0;
    g_sd_handle.Sdio_init.ClkDiv = 0x64;
    g_sd_handle.Sdio_init.AutoStop = DISABLE;
    g_sd_handle.Sdio_init.DataLineBsyChk = DISABLE;
    g_sd_handle.Sdio_init.ClkStop = DISABLE;
    g_sd_handle.Sdio_init.HighWidthMode = ENABLE;
    g_sd_handle.Sdio_init.DataCrcChk = ENABLE;

    SDIO_Init(g_sd_handle.Instance, &g_sd_handle.Sdio_init);
    SDIO_DmaInterruptEn(g_sd_handle.Instance, SDIO_RX_FTRANS_IRQ_EN, ENABLE);
    SDIO_DmaInterruptEn(g_sd_handle.Instance, SDIO_TX_FTRANS_IRQ_EN, ENABLE);

    g_sd_handle.Sdio_cfg.BusMode = SDIO_SDR_MODE;
    g_sd_handle.Sdio_cfg.BusWidth = SDIO_1LINE;
    g_sd_handle.Sdio_cfg.DeviceMode = SDIO_DMA_MODE;
    g_sd_handle.Sdio_cfg.CardType = SDIO_MULTIMEDIA_CARD;
}

ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint32_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

int main(void)
{
    #ifdef MISC_HAS_SDIO0_HAS_CLK
    sdio0_clk_en(ENABLE);
    
    #endif
    #ifdef MISC_HAS_SDIO0_RST
    sdio0_set_rst(DISABLE);
    sdio0_set_rst(ENABLE);
    
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    sdio_config();

    uint32_t j = 0, ret = 0;

    uint8_t dst_base_addr[BLKSIZE] = {0};
    uint8_t src_base_addr[BLKSIZE] = {0};

    /* 1 lines mode */
    for (j = 0; j < BUFSIZE; j++) {
        buf_write[j] = 0x12345678 + j;
    }

    memcpy(src_base_addr, buf_write, BLKSIZE);

    while (SDMMC_Init(&g_sd_handle)) {
        printf("Please check your SD card!\r\n");
    }
    show_sdcard_info();

    if (HAL_SDMMC_OK != SDMMC_WriteDisk(&g_sd_handle, ADDR8P(src_base_addr), 0, 1)) {
        printf("Write sector fail\r\n");
    }

    if (HAL_SDMMC_OK != SDMMC_ReadDisk(&g_sd_handle, ADDR8P(dst_base_addr), 0, 1)) {
        printf("Read sector fail\r\n");
        }

    if(SUCCESS != MemoryCompare(src_base_addr, dst_base_addr, BLKSIZE)){
        printf("sdio read write fail with 1 line dma mode.\r\n");
        goto fail;
    } else {
        printf("sdio read write successfully with 1 line dma mode.\r\n");
    }

    /* 4 lines mode */
    g_sd_handle.Sdio_cfg.BusWidth = SDIO_4LINE;
    for (j = 0; j < BUFSIZE; j++) {
        buf_write[j] = 0x87654321 + j;
    }
    memcpy(src_base_addr, buf_write, BLKSIZE);
    memset(ADDR32P(dst_base_addr), 0, BLKSIZE);

    while (SDMMC_Init(&g_sd_handle)) {
        printf("Please check your SD card!\r\n");
    }

    if (HAL_SDMMC_OK != SDMMC_WriteDisk(&g_sd_handle, ADDR8P(src_base_addr), 0, 1)) {
        printf("Write sector fail\r\n");
    }

    if (HAL_SDMMC_OK != SDMMC_ReadDisk(&g_sd_handle, ADDR8P(dst_base_addr), 0, 1)) {
        printf("Read sector fail\r\n");
        }

    if(SUCCESS != MemoryCompare(src_base_addr, dst_base_addr, BLKSIZE)){
        printf("sdio read write fail with 4 line dma mode.\r\n");
        goto fail;
    } else {
        printf("sdio read write successfully with 4 line dma mode.\r\n");
    }

    /* 8 lines mode */
    g_sd_handle.Sdio_cfg.BusWidth = SDIO_8LINE;
    for (j = 0; j < BUFSIZE; j++) {
        buf_write[j] = 0x87654321 + j;
    }
    memcpy(src_base_addr, buf_write, BLKSIZE);
    memset(ADDR32P(dst_base_addr), 0, BLKSIZE);

    while (SDMMC_Init(&g_sd_handle)) {
        printf("Please check your SD card!\r\n");
    }

    if (HAL_SDMMC_OK != SDMMC_WriteDisk(&g_sd_handle, ADDR8P(src_base_addr), 0, 1)) {
        printf("Write sector fail\r\n");
    }

    if (HAL_SDMMC_OK != SDMMC_ReadDisk(&g_sd_handle, ADDR8P(dst_base_addr), 0, 1)) {
        printf("Read sector fail\r\n");
        }

    if(SUCCESS != MemoryCompare(src_base_addr, dst_base_addr, BLKSIZE)){
        printf("sdio read write fail with 8 line dma mode.\r\n");
        goto fail;
    } else {
        printf("sdio read write successfully with 8 line dma mode.\r\n");
    }

success:
    simulation_pass();
    while (1) {}

fail:
            simulation_fail();
    while (1) {}
}
