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
#include <string.h>
#include "ns_sdk_hal.h"

#define BLKSIZE     512
#define BLKNUM      10
#define DATASIZE    BLKSIZE*BLKNUM/4

SDIO_CmdInitTypeDef sdio_cmdinit;
SDIO_DmaCfgTypeDef sdio_dmacfg;

uint32_t *src_base_addr = NULL;
uint32_t *dst_base_addr = NULL;

void sdr_dma_8bit_wr_cmd()
{
    int32_t status = 0;

    /* CDM0 cfg for entering into idle state */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Argument         = 0U;
    sdio_cmdinit.SDIO_CmdIndex         = SDMMC_CMD_GO_IDLE_STATE;
    sdio_cmdinit.SDIO_Response         = SDIO_CMD_OP_RSP_NO;
    sdio_cmdinit.SDIO_CrcEn            = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_CrcCheck         = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck        = SDIO_CMD_OP_BUSY_ENABLE;
    sdio_cmdinit.SDIO_PowerUp          = SDIO_CMD_OP_POWER_UP_ENABLE;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);
    do {
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    } while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* CMD1 for checking device */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Argument         = 0xc0ff8080;
    sdio_cmdinit.SDIO_CmdIndex         = SDMMC_CMD_SEND_OP_COND;
    sdio_cmdinit.SDIO_Response         = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen           = SDIO_CMD_OP_RSP_LEN_48;
    sdio_cmdinit.SDIO_CrcEn            = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_CrcCheck         = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck        = SDIO_CMD_OP_BUSY_ENABLE;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);
    do {
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    } while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* CDM7 cfg for adjusting trans mode */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Argument         = 0x10000;
    sdio_cmdinit.SDIO_CmdIndex         = SDMMC_CMD_SEL_DESEL_CARD;
    sdio_cmdinit.SDIO_Response         = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen           = SDIO_CMD_OP_RSP_LEN_48;
    sdio_cmdinit.SDIO_CrcEn            = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_CrcCheck         = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck        = SDIO_CMD_OP_BUSY_ENABLE;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);
    do {
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    } while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Response          = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen            = SDIO_CMD_OP_RSP_LEN_48;
    sdio_cmdinit.SDIO_CrcEn             = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck         = SDIO_CMD_OP_BUSY_DISABLE;
    sdio_cmdinit.SDIO_CrcCheck          = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_CmdIndex          = SDMMC_CMD_HS_SWITCH;
    sdio_cmdinit.SDIO_Argument          = SDIO_ARG_QUAD_LINE;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* config sdio */
    /* --------------------------wirte date----1line mode----blk-----blksize---normal mode ------*/
    SDIO_TxRxConfig(SDIO0, SDIO_DIR_WRITE, SDIO_4LINE, BLKNUM, BLKSIZE, SDIO_NORMAL_MODE);
    /* cfg div */
    SDIO_ClockDivConfig(SDIO0, 0x00);

    /* CMD24 for writting data */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Response          = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen            = SDIO_CMD_OP_RSP_LEN_48;
    sdio_cmdinit.SDIO_CrcEn             = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck         = SDIO_CMD_OP_BUSY_DISABLE;
    sdio_cmdinit.SDIO_CrcCheck          = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_CmdIndex          = SDMMC_CMD_WRITE_MULT_BLOCK;
    sdio_cmdinit.SDIO_Argument          = 0x0;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);

    /* Tx dma cfg */
    SDIO_UdmaEnqueueChannel(SDIO0, src_base_addr, BLKSIZE*BLKNUM,
                                            SDIO_TX_CFG_EN_ENABLE|SDIO_TX_CFG_DATASIZE_WORD, TX_CHANNEL);
    SDIO_DmaStart(SDIO0, ENABLE);

    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0);
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* ---------------------------wirte date----1line mode----blk----blksize---normal mode ------*/
    SDIO_TxRxConfig(SDIO0, SDIO_DIR_READ, SDIO_4LINE, BLKNUM, BLKSIZE, SDIO_NORMAL_MODE);

    /* CMD17 for reading data */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Response          = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen            = SDIO_CMD_OP_RSP_LEN_48;
    sdio_cmdinit.SDIO_CrcEn             = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck         = SDIO_CMD_OP_BUSY_DISABLE;
    sdio_cmdinit.SDIO_CrcCheck          = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_CmdIndex          = SDMMC_CMD_READ_MULT_BLOCK;
    sdio_cmdinit.SDIO_Argument          = 0x0;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);

    /* Rx dma cfg */
    SDIO_UdmaEnqueueChannel(SDIO0, dst_base_addr, BLKSIZE*BLKNUM,
                                            SDIO_RX_CFG_EN_ENABLE|SDIO_RX_CFG_DATASIZE_WORD, RX_CHANNEL);
    SDIO_DmaStart(SDIO0, ENABLE);

    while(!(SDIO0->RX_CFG && SDIO_RX_CFG_PENDING_ENABLE));
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0);
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
}

ErrStatus MemoryCompare(uint32_t* src, uint32_t* dst, uint32_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

void SDIO0_DMA_IRQHandler(void)
{
    if(SDIO_DmaGetIntStat(SDIO0, SDIO_TX_RSP_ERR_IRQ_STAT|SDIO_RX_RSP_ERR_IRQ_STAT))
    {
        printf("dma rsp err\r\n");
        SDIO_DmaInterruptClr(SDIO0, SDIO_TX_RSP_ERR_IRQ_CLR);
        printf("wait for eot and restart\r\t");
        while(!SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT)) {}
        SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

        sdr_dma_8bit_wr_cmd();
    }
}

void sdio_config(void)
{
    SDIO_InitTypeDef sdio_init;
    SDIO_StructInit(&sdio_init);

    sdio_init.ClkDiv = 0x3;
    sdio_init.AutoStop = ENABLE;
    sdio_init.DataLineBsyChk = ENABLE;
    sdio_init.ClkStop = ENABLE;
    sdio_init.HighWidthMode = ENABLE;
    sdio_init.DataCrcChk = ENABLE;

    SDIO_Init(SDIO0, &sdio_init);
    SDIO0->STOP_CMD_OP = (12 << 8) | 1;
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

    dst_base_addr = (uint32_t *)(0x8000000 + 1048576 - DATASIZE*8);
    src_base_addr = (uint32_t *)(0x8000000 + 1048576 - DATASIZE*4);

    uint32_t *ptmp_data = src_base_addr;
    uint8_t tmp_i;
    for(int i = 0; i < DATASIZE; i++) {
        tmp_i = (i & 0xff);
        *ptmp_data++ = ((uint32_t)(tmp_i * 4 + 0) << 24 | (uint32_t)(tmp_i * 4 + 1) << 16 | (uint32_t)(tmp_i * 4 + 2) << 8 | (uint32_t)(tmp_i * 4 + 3));
    }

    /* cfg sdio */
    sdio_config();
    /* power on */
    SDIO_PowerState_ON(SDIO0);

    __enable_irq();
    ECLIC_Register_IRQ(SDIO0_UDMA_IRQ_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                        ECLIC_LEVEL_TRIGGER, 1, 1,
                        SDIO0_DMA_IRQHandler);

    SDIO_DmaInterruptEn(SDIO0, SDIO_TX_RSP_ERR_IRQ_EN, ENABLE);
    SDIO_DmaInterruptEn(SDIO0, SDIO_RX_RSP_ERR_IRQ_EN, ENABLE);

    sdr_dma_8bit_wr_cmd();

    if (SUCCESS == MemoryCompare(src_base_addr, dst_base_addr, DATASIZE)) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
