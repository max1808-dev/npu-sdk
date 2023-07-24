#include <stdio.h>
#include <string.h>
#include "ns_sdk_hal.h"

#define BLKSIZE     128

uint32_t buf_write[BLKSIZE]={0};
uint32_t buf_read[BLKSIZE]={0};

#define SRC_OFFSET   0x1F800
#define DST_OFFSET   0x1FC00
uint32_t *dst_base_addr = (uint32_t *)(TEST_SRAM_MEM_BASE + DST_OFFSET);
uint32_t *src_base_addr = (uint32_t *)(TEST_SRAM_MEM_BASE + SRC_OFFSET);

uint32_t n = 0, j = 0, i = 0;
uint8_t clkdiv = 0;
uint8_t state = 0;

extern SDIO_CmdInitTypeDef SDIO_CmdInitStructure;
extern SDIO_DataSetupTypeDef SDIO_DataSetupStruct;
extern SDIO_DmaCfgTypeDef SDIO_DmaCfgStruct;

void sdr_dma_8bit_wr_cmd()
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
    SDIO_SendCommand(SDIO0,  &SDIO_CmdInitStructure);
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
    SDIO_DataSetupStruct.Block_size = SDIO_DATA_SETUP_BLOCK_SIZE(BLKSIZE*4-1);
    SDIO_DataSetup(SDIO0, &SDIO_DataSetupStruct);

    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_NO;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_136;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_CmdInitStructure.SDIO_Busy = SDIO_CMD_OP_BUSY_DISABLE;
    SDIO_CmdInitStructure.SDIO_Power_Up = SDIO_CMD_OP_POWER_UP_DISABLE;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_WRITE_SINGLE_BLOCK;
    SDIO_CmdInitStructure.SDIO_Argument = 0x0;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);
    
    /* Tx dma cfg */
    SDIO_DmaCfgStructInit(&SDIO_DmaCfgStruct);
    SDIO_DmaCfgStruct.Tx_addr = ADDR32(src_base_addr);
    SDIO_DmaCfgStruct.Tx_size = BLKSIZE*4;
    SDIO_DmaCfgStruct.Tx_datasize = SDIO_TX_CFG_DATASIZE_WORD;
    SDIO_DmaCfgStruct.Tx_en = SDIO_TX_CFG_EN_ENABLE;
    SDIO_DmaCfgStruct.Dma_en = SDIO_CR_DMA_ENABLE;
    SDIO_DMA_Config(SDIO0, &SDIO_DmaCfgStruct);

    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0);
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

    SDIO_DataSetupStructInit(SDIO0, &SDIO_DataSetupStruct);
    SDIO_DataSetupStruct.Data_en = SDIO_DATA_SETUP_CHANNEL_ENABLE;
    SDIO_DataSetupStruct.Data_rwn = SDIO_DATA_SETUP_RWN_READ;
    SDIO_DataSetupStruct.Data_mode = SDIO_DATA_SETUP_MODE_OCTOL;
    SDIO_DataSetupStruct.Block_num = SDIO_DATA_SETUP_BLOCK_NUM(0);
    SDIO_DataSetupStruct.Block_size = SDIO_DATA_SETUP_BLOCK_SIZE(BLKSIZE*4-1);
    SDIO_DataSetup(SDIO0, &SDIO_DataSetupStruct);

    /* send CMD17 */
    SDIO_CmdInitStructInit(SDIO0, &SDIO_CmdInitStructure);
    SDIO_CmdInitStructure.SDIO_No_Rsp = SDIO_CMD_OP_RSP_NO;
    SDIO_CmdInitStructure.SDIO_No_Rsp_Len = SDIO_CMD_OP_RSP_LEN_136;
    SDIO_CmdInitStructure.SDIO_CrcEn = SDIO_CMD_OP_CRC_ENABLE;
    SDIO_CmdInitStructure.SDIO_Busy = SDIO_CMD_OP_BUSY_DISABLE;
    SDIO_CmdInitStructure.SDIO_Power_Up = SDIO_CMD_OP_POWER_UP_DISABLE;
    SDIO_CmdInitStructure.SDIO_CmdIndex = SDMMC_CMD_READ_SINGLE_BLOCK;
    SDIO_CmdInitStructure.SDIO_Argument = 0x0;
    SDIO_SendCommand(SDIO0, &SDIO_CmdInitStructure);

    /* Rx dma cfg */
    SDIO_DmaCfgStructInit(&SDIO_DmaCfgStruct);
    SDIO_DmaCfgStruct.Rx_addr = ADDR32(dst_base_addr);
    SDIO_DmaCfgStruct.Rx_size = BLKSIZE*4;
    SDIO_DmaCfgStruct.Rx_datasize = SDIO_RX_CFG_DATASIZE_WORD;
    SDIO_DmaCfgStruct.Rx_en = SDIO_RX_CFG_EN_ENABLE;
    SDIO_DmaCfgStruct.Dma_en = SDIO_CR_DMA_ENABLE;
    SDIO_DMA_Config(SDIO0, &SDIO_DmaCfgStruct);

    while(!(SDIO0->RX_CFG && SDIO_RX_CFG_PENDING_ENABLE));
    do{
        status = SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT);
    }while(status == 0);
    SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);
}

ErrStatus MemoryCompare(uint32_t* src, uint32_t* dst, uint16_t length)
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
    if(SDIO_DmaGetIntStat(SDIO0_DMA_SDIO0_P2M_IRQ, TX_RSP_ERR_IRQ_STAT|RX_RSP_ERR_IRQ_STAT))
    {
        printf("dma rsp err\r\n");
        SDIO_DmaInterruptClr(SDIO0_DMA_SDIO0_P2M_IRQ, TX_RSP_ERR_IRQ_CLR);
        printf("wait for eot and restart\r\t");
        while(!SDIO_GetFlagStatus(SDIO0, SDIO_STATUS_EOT)) {}
        SDIO_ClearFlag(SDIO0, SDIO_STATUS_EOT);

        sdr_dma_8bit_wr_cmd();
    }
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

    for(i = 0; i < BLKSIZE; i++)
    {
        buf_write[i] = 0x56781213 + i;
    }
    memset(ADDR32P(dst_base_addr), 0, BLKSIZE * 4);
    memcpy(ADDR32P(src_base_addr), (uint32_t *)buf_write, BLKSIZE * 4);

    __enable_irq();
    ECLIC_Register_IRQ(SDIO0_DMA_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                        ECLIC_LEVEL_TRIGGER, 1, 1,
                        SDIO0_DMA_IRQHandler);

    SDIO_DmaInterruptEn(SDIO0_DMA_SDIO0_P2M_IRQ, TX_RSP_ERR_IRQ_EN, ENABLE);
    SDIO_DmaInterruptEn(SDIO0_DMA_SDIO0_P2M_IRQ, RX_RSP_ERR_IRQ_EN, ENABLE);

    sdr_dma_8bit_wr_cmd();
    memcpy((uint32_t *)buf_read, ADDR32P(dst_base_addr), BLKSIZE * 4);
    state = MemoryCompare(buf_write, buf_read, BLKSIZE);

    if (state == 1) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
