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

#define BLKSIZE 113             
#define BLKNUM      1
uint32_t txdata[BLKSIZE/4+1] = {0};
uint32_t rxdata[BLKSIZE/4+1] = {0};

volatile uint32_t rx_index, tx_index = 0;

SDIO_CmdInitTypeDef sdio_cmdinit;

void sdr_unaligned_wr_cmd()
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
    sdio_cmdinit.SDIO_Argument          = SDIO_ARG_OCTOL_LINE;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* config sdio */
    /* --------------------------wirte date----1line mode----blk-----blksize---normal mode ------*/
    SDIO_TxRxConfig(SDIO0, SDIO_DIR_WRITE, SDIO_8LINE, BLKNUM, BLKSIZE, SDIO_NORMAL_MODE);
    /* cfg div */
    SDIO_ClockDivConfig(SDIO0, 0x00);

    /* CMD24 for writting data */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Response          = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen            = SDIO_CMD_OP_RSP_LEN_48;
    sdio_cmdinit.SDIO_CrcEn             = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck         = SDIO_CMD_OP_BUSY_DISABLE;
    sdio_cmdinit.SDIO_CrcCheck          = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_CmdIndex          = SDMMC_CMD_WRITE_SINGLE_BLOCK;
    sdio_cmdinit.SDIO_Argument          = 0x0;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);

    while(tx_index < BLKSIZE/4+1)
    {
        while(SDIO_GET_IP_FLAG(SDIO0, SDIO_IP_TXFULL));
        SDIO_SendData(SDIO0, txdata[tx_index]);
        tx_index++;
    }
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0);
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* ---------------------------wirte date----1line mode----blk----blksize---normal mode ------*/
    SDIO_TxRxConfig(SDIO0, SDIO_DIR_READ, SDIO_8LINE, BLKNUM, BLKSIZE, SDIO_NORMAL_MODE);

    /* CMD17 for reading data */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Response          = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen            = SDIO_CMD_OP_RSP_LEN_48;
    sdio_cmdinit.SDIO_CrcEn             = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck         = SDIO_CMD_OP_BUSY_DISABLE;
    sdio_cmdinit.SDIO_CrcCheck          = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_CmdIndex          = SDMMC_CMD_READ_SINGLE_BLOCK;
    sdio_cmdinit.SDIO_Argument          = 0x0;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);

    while(rx_index < BLKSIZE/4+1){
        while(SDIO_GET_IP_FLAG(SDIO0, SDIO_IP_RXEMPTY)); 
        rxdata[rx_index] = SDIO_ReadData(SDIO0);
        rx_index++;
    }
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT); 
}

ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint16_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

void sdio_config(void)
{
    SDIO_InitTypeDef sdio_init;
    SDIO_StructInit(&sdio_init);

    sdio_init.ClkDiv = 0x25;
    sdio_init.AutoStop = DISABLE;
    sdio_init.DataLineBsyChk = ENABLE;
    sdio_init.ClkStop = ENABLE;
    sdio_init.HighWidthMode = ENABLE;
    sdio_init.DataCrcChk = ENABLE;

    SDIO_Init(SDIO0, &sdio_init);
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

    for(int i = 0; i < BLKSIZE/4+1; i++)
    {
        txdata[i]= 0x10031842 + i;
    }

    /* cfg sdio */
    sdio_config();

    /* power on */
    SDIO_PowerState_ON(SDIO0);
    /* sdio transmit */
    sdr_unaligned_wr_cmd();

    if (SUCCESS != MemoryCompare((uint8_t*)txdata, (uint8_t*)rxdata, BLKSIZE)) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1) {}
}
