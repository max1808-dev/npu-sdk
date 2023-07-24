#include <stdio.h>
#include "ns_sdk_hal.h"

#define BLKSIZE 113             
uint32_t tempbuff[BLKSIZE/4+1] = {0};
uint32_t readrxfifo[BLKSIZE/4+1] = {0};
uint32_t n = 0, j = 0;
uint8_t clkdiv = 0;
uint8_t state = 0;

uint32_t senddata;

extern SDIO_CmdInitTypeDef SDIO_CmdInitStructure;
extern SDIO_DataSetupTypeDef SDIO_DataSetupStruct;

SDMMC_Error writeblock(uint8_t *buf, long long addr, uint16_t blksize)
{
    SDMMC_Error errorstatus = SDMMC_OK;
    uint8_t power = 0, cardstate = 0;
    uint32_t timeout = 0, bytestransferred = 0;
    uint32_t cardstatus = 0, count = 0, restwords = 0;
    uint32_t tlen = blksize;
    uint32_t *tempbuff = (uint32_t *)(buf);

    if (buf == NULL)
        return SDMMC_INVALID_PARAMETER;
    SDIO_ClearDataSetup(SDIO0);
}

void sdr_unaligned_wr_cmd()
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

    /* CDM7 cfg for adjusting trans mode */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_Argument = 0x10000;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_SEL_DESEL_CARD;
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_YES;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_48;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_YES;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_136;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_CmdInitStructure.SDIO_Busy = SDIO_CMD_OP_BUSY_DISABLE;
    SDIO_CmdInitStructure.SDIO_Power_Up = SDIO_CMD_OP_POWER_UP_DISABLE;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_HS_SWITCH;
    SDIO_CmdInitStructure.SDIO_Argument = 0x3;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);  
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
    
    printf("init finish\n");

    /* for cfg CMD24 to write data */
    SDIO_Clock_Set(SDIO0, 0x31);
    SDIO_DataSetupStructInit(SDIO0, &SDIO_DataSetupStruct);
    SDIO_DataSetupStruct.Data_en = SDIO_DATA_SETUP_CHANNEL_ENABLE;
    SDIO_DataSetupStruct.Data_rwn = SDIO_DATA_SETUP_RWN_WRITE;
    SDIO_DataSetupStruct.Data_mode = SDIO_DATA_SETUP_MODE_OCTOL;
    SDIO_DataSetupStruct.Block_num = SDIO_DATA_SETUP_BLOCK_NUM(0);
    SDIO_DataSetupStruct.Block_size = SDIO_DATA_SETUP_BLOCK_SIZE(BLKSIZE - 1);
    SDIO_DataSetup(SDIO0, &SDIO_DataSetupStruct);

    #ifndef CFG_SIMULATION
    /* CMD16 for modify emmc blacksize */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_Argument = BLKSIZE;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_SET_BLOCKLEN;
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_YES;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_48;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
    #endif

    /* CMD24 for writting data */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_NO;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_136;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_CmdInitStructure.SDIO_Busy = SDIO_CMD_OP_BUSY_DISABLE;
    SDIO_CmdInitStructure.SDIO_Power_Up = SDIO_CMD_OP_POWER_UP_DISABLE;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_WRITE_SINGLE_BLOCK;
    SDIO_CmdInitStructure.SDIO_Argument = 0x0;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);

    while(n < BLKSIZE/4+1)
    {
        while(SDIO_GET_IP_FLAG(SDIO0, SDIO_IP_TXFULL));  
        SDIO_SendData(SDIO0, tempbuff[n]);
        n++;
    }
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0);
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);  

    /* for cfg CMD24 to read data */
    SDIO_DataSetupStructInit(SDIO0, &SDIO_DataSetupStruct);
    SDIO_DataSetupStruct.Data_en = SDIO_DATA_SETUP_CHANNEL_ENABLE;
    SDIO_DataSetupStruct.Data_rwn = SDIO_DATA_SETUP_RWN_READ;
    SDIO_DataSetupStruct.Data_mode = SDIO_DATA_SETUP_MODE_OCTOL;
    SDIO_DataSetupStruct.Block_num = SDIO_DATA_SETUP_BLOCK_NUM(0);
    SDIO_DataSetupStruct.Block_size = SDIO_DATA_SETUP_BLOCK_SIZE(BLKSIZE - 1);
    SDIO_DataSetup(SDIO0, &SDIO_DataSetupStruct);

    #ifndef CFG_SIMULATION
    /* CMD16 for modify emmc blacksize */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_Argument = BLKSIZE;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_SET_BLOCKLEN;
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_YES;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_48;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0); 
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
    #endif

    /* CMD17 for reading data */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_NO;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_136;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_CmdInitStructure.SDIO_Busy = SDIO_CMD_OP_BUSY_DISABLE;
    SDIO_CmdInitStructure.SDIO_Power_Up = SDIO_CMD_OP_POWER_UP_DISABLE;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_READ_SINGLE_BLOCK;
    SDIO_CmdInitStructure.SDIO_Argument = 0x0;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);

    while(j < BLKSIZE/4+1){
        while(SDIO_GET_IP_FLAG(SDIO0, SDIO_IP_RXEMPTY)); 
        readrxfifo[j] = SDIO_ReadData(SDIO0);
        j++;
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

    for(int i = 0; i < BLKSIZE/4+1; i++)
    {
        tempbuff[i]= 0x1003 + i;
    }

    sdr_unaligned_wr_cmd();
    state = MemoryCompare((uint8_t*)tempbuff, (uint8_t*)readrxfifo, BLKSIZE);

    if (state == 1) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
