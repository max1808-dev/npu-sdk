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

volatile uint8_t state = 1;  
uint32_t cid_tab[4];
uint32_t cid_val[4] = {0x01234567, 0x12345678, 0x23456789, 0x345678};   
uint32_t ocr_std = 0xff8080;
uint32_t ocr;
uint32_t op_condition;

SDIO_CmdInitTypeDef sdio_cmdinit;

uint8_t feature_test()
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
    
    ocr = SDIO0->RSP0;
    op_condition = SDIO0->RSP1 & 0x3F;
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
    /* get emmc 48bit response ocr and compare */
    if(ocr != ocr_std || SDMMC_CMD_SEND_OP_COND >>8 != op_condition) {
        state = 0;
    }

    /* CMD2 for get 136 bit CID */
    SDIO_CmdInitStructInit(&sdio_cmdinit);
    sdio_cmdinit.SDIO_Argument          = 0x0;
    sdio_cmdinit.SDIO_CmdIndex          = SDMMC_CMD_ALL_SEND_CID;
    sdio_cmdinit.SDIO_Response          = SDIO_CMD_OP_RSP_YES;
    sdio_cmdinit.SDIO_RspLen            = SDIO_CMD_OP_RSP_LEN_136;
    sdio_cmdinit.SDIO_CrcEn             = SDIO_CMD_OP_CRC_ENABLE;
    sdio_cmdinit.SDIO_CrcCheck          = SDIO_CMD_OP_CRC_CHECK_ENABLE;
    sdio_cmdinit.SDIO_BusyCheck         = SDIO_CMD_OP_BUSY_ENABLE;
    SDIO_SendCommand(SDIO0, &sdio_cmdinit);

    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 

    /* Get Card identification number data */
    cid_tab[3] = SDIO0->RSP0 >> 8;    
    cid_tab[2] = SDIO0->RSP1;
    cid_tab[1] = SDIO0->RSP2;
    cid_tab[0] = SDIO0->RSP3;

    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
    for(int i = 0;i < 4;i++){
        
        if(cid_val[i] != cid_tab[i]){
            state &= 0;
        }
    }
    return state;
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

    /* cfg sdio */
    sdio_config();
    /* power on */
    SDIO_PowerState_ON(SDIO0);

    state = feature_test();

    if (1 == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
