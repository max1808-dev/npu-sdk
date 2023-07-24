#include <stdio.h>
#include "ns_sdk_hal.h"

#define BLKSIZE 128
uint8_t tempbuff[BLKSIZE] = {0};
uint8_t readrxfifo[BLKSIZE] = {0};
uint32_t n = 0, j = 0;
uint8_t clkdiv = 0;
uint8_t state = 1;  
uint32_t cid_tab[4];
uint32_t cid_val[4] = {0x01234567, 0x12345678, 0x23456789, 0x345678};   
uint32_t ocr = 0xff8080;    
uint8_t cmdindex = 0;

extern SDIO_CmdInitTypeDef SDIO_CmdInitStructure;
extern SDIO_DataSetupTypeDef SDIO_DataSetupStruct;

uint8_t feature_test()
{
    int32_t status = 0;
    SDIO_SetDateTimeout(SDIO0, 0xffffffff);

    /* CDM0 cfg for entering into idle state */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_Argument = 0x0;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_GO_IDLE_STATE;
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_NO;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_48;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* CMD1 for checking device */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_Argument = 0x0;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_SEND_OP_COND;
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_YES;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_48;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_Argument = 0xc0ff8080;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_SEND_OP_COND;
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_YES;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_48;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
    /* get emmc 48bit response ocr and compare */
    if(ocr != SDIO0->RSP0 || SDMMC_CMD_SEND_OP_COND >>8 != (SDIO0->RSP1 & 0x3F)) {
        state = 0;
    }

    /* CMD2 for get 136 bit CID */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_Argument = 0x0;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_ALL_SEND_CID;
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_YES;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_136;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);

    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    /* Get Card identification number data */
    cid_tab[3] = SDIO0->RSP0 >> 8;    
    cid_tab[2] = SDIO0->RSP1;
    cid_tab[1] = SDIO0->RSP2;
    cid_tab[0] = SDIO0->RSP3;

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

    state = feature_test();

    if (1 == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
