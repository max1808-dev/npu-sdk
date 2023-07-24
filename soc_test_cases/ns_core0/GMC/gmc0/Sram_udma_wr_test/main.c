#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define TEST_LENGTH_IN_BYTE    32
#define MID_MEM_BASE           (1 * 1024 - TEST_LENGTH_IN_BYTE)   /* model: 2KB 32bit width */      
#define LAST_MEM_BASE          (2 * 1024 - TEST_LENGTH_IN_BYTE)   /* Memory Data Width is 8bit, the max avaliable address range is 2KB */

uint8_t state = 1;

/**
  * \brief  sram initialization
  */
void gmc_sram_init()
{
    GMC_NORSRAM_InitTypeDef sram_init_t;
    sram_init_t.NSBank              = GMC_NORSRAM_BANK1;    /*select bank1 of SRAM*/
    sram_init_t.DataAddressMux      = GMC_BCR0_MUXEN_DISABLE;
    sram_init_t.MemoryBKEN          = GMC_BCR0_MBKEN_ENABLE;
    sram_init_t.MemoryType          = GMC_BCR0_MTYP_NOR_FLASH;
    sram_init_t.FlashAccess         = GMC_BCR0_FACCEN_ENABLE;
    sram_init_t.BMAP                = GMC_BCR0_BMAP_SWAPPED;     
    sram_init_t.MemoryDataWidth     = GMC_BCR0_MWID_8BITS;     /*set the data bit width to 8bit*/
    sram_init_t.BurstAccessMode     = 0;
    sram_init_t.WaitSignalPolarity  = 0; 
    sram_init_t.WaitSignalActive    = 0;
    sram_init_t.WriteOperation      = GMC_BCR0_WREN_ENABLE;
    sram_init_t.WaitSignal          = 0;
    sram_init_t.ExtendedMode        = GMC_BCR0_EXTMOD_ENABLE;
    sram_init_t.AsynchronousWait    = 0;
    sram_init_t.WriteBurst          = 0;
    sram_init_t.ContinuousClock     = GMC_BCR0_CCLKEN_ENABLE;
    sram_init_t.PageSize            = 0;   
    sram_init_t.WriteFifo           = 0;  
    sram_init_t.SignalExtend        = GMC_BCR0_EXTEND(8);  
    GMC_NORSRAMInit(GMC0, &sram_init_t);

    GMC_NORSRAM_TimingTypeDef sram_timing_t;
    sram_timing_t.AddressSetupTime          =  GMC_BTR0_ADDSET(4);
    sram_timing_t.AddressHoldTime           =  GMC_BTR0_ADDHLD(0);
    sram_timing_t.DataSetupTime             =  GMC_BTR0_DATAST(4);
    sram_timing_t.BusTurnAroundDuration     =  GMC_BTR0_BUSTURN(10);
    sram_timing_t.CLKDivision               =  GMC_BTR0_CLKDIV(1);
    sram_timing_t.DataLatency               =  GMC_BTR0_DATLAT(0);
    sram_timing_t.AccessMode                =  GMC_BTR0_ACCMOD_B;
    sram_timing_t.EarlyTime                 =  GMC_BTR0_EARLYTIME(1);
    GMC_NORSRAM_TimingInit(GMC0, &sram_init_t, &sram_timing_t);
    GMC_NORSRAM_ExtendedTimingInit(GMC0, &sram_init_t, &sram_timing_t, GMC_BCR0_EXTMOD_ENABLE);

    GMC_Config(GMC0, ENABLE);    /*enable gmc*/
}

/**
  * \brief  UDMA initialization
  */
void udma_init(uint32_t src_width, uint32_t dst_width)
{
    UDMA_InitTypeDef  UDMA_InitStruct;
    UDMA_StructInit(&UDMA_InitStruct);
    UDMA_InitStruct.UDMA_DstBaseAddr = (uint32_t)(GMC_NOR_SRAM_BANK1_BASE + MID_MEM_BASE);    /* intermediate address of SRAM */
    UDMA_InitStruct.UDMA_SrcBaseAddr = (uint32_t)(GMC_NOR_SRAM_BANK1_BASE);                   /* starting address of SRAM */
    UDMA_InitStruct.UDMA_DstBaseAddr_h = 0;
    UDMA_InitStruct.UDMA_SrcBaseAddr_h = 0;

    UDMA_InitStruct.UDMA_BufferSize = TEST_LENGTH_IN_BYTE;
    UDMA_InitStruct.UDMA_DstInc     = UDMA_MDNA_ENABLE;
    UDMA_InitStruct.UDMA_SrcInc     = UDMA_MSNA_ENABLE;
    UDMA_InitStruct.UDMA_SrcWidth   = src_width;  
    UDMA_InitStruct.UDMA_DstWidth   = dst_width;
    UDMA_InitStruct.UDMA_Mode = UDMA_MODE_NORMAL;        /*noraml mode*/

    UDMA_Init(UDMA0_M2M_CH0, &UDMA_InitStruct);
}
/**
  * \brief memory compare function

  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint32_t src_addr, uint32_t dst_addr, uint32_t length)
{
    uint32_t a = 0;
    uint32_t b = 0;

    for (uint32_t i = 0; i < length ;i += 4) {
        a = REG32(src_addr + i);
        b = REG32(dst_addr + i);
        if (a != b)
            return ERROR;
    }
    return SUCCESS;
}

int main(void)
{
    uint32_t val = 0;
    uint32_t gmc_sram_addr_base = 0;

    #ifdef MISC_HAS_GMC0_HAS_CLK
    gmc0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_GMC0_RST
    gmc0_set_rst(DISABLE);
    gmc0_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA0_HAS_CLK
    udma0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA0_RST
    udma0_set_rst(DISABLE);
    udma0_set_rst(ENABLE);
    #endif
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    gmc_sram_init();
    gmc_sram_addr_base = GMC_NOR_SRAM_BANK1_BASE;

    udma_init(UDMA_MSWIDTH_8BIT, UDMA_MDWIDTH_8BIT);
    for (uint32_t i = 0 ; i < TEST_LENGTH_IN_BYTE; i += 1) {  
        REG8(gmc_sram_addr_base + i)= (uint8_t)i;
    }
    /*enable dma, start data handling ,and wait for 1ms for data handling to complete*/
    UDMA_ITConfig(UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, ENABLE);
    M2M_DMA_Cmd(UDMA0_M2M_CH0, ENABLE);
    while (UDMA_GetITStatus(UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == RESET);
    if (MemoryCompare(gmc_sram_addr_base, gmc_sram_addr_base + MID_MEM_BASE, TEST_LENGTH_IN_BYTE) == ERROR) {
        simulation_fail();
    }

    udma_init(UDMA_MSWIDTH_16BIT, UDMA_MDWIDTH_16BIT);
    for (uint32_t i = 0 ; i < TEST_LENGTH_IN_BYTE; i += 2) {  
        REG16(gmc_sram_addr_base + i)= (uint16_t)(i + 0x110);
    }
    /*enable dma, start data handling ,and wait for 1ms for data handling to complete*/
    M2M_DMA_Cmd(UDMA0_M2M_CH0, ENABLE);
    while (UDMA_GetITStatus(UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == RESET);
    if (MemoryCompare(gmc_sram_addr_base, gmc_sram_addr_base + MID_MEM_BASE, TEST_LENGTH_IN_BYTE) == ERROR) {
        simulation_fail();
    }

    udma_init(UDMA_MSWIDTH_32BIT, UDMA_MDWIDTH_32BIT);
    for (uint32_t i = 0 ; i < TEST_LENGTH_IN_BYTE; i += 4) {  
        REG32(gmc_sram_addr_base + i)= (uint32_t)(i + 0x10000010);
    }
    /*enable dma, start data handling ,and wait for 1ms for data handling to complete*/
    M2M_DMA_Cmd(UDMA0_M2M_CH0, ENABLE);
    while (UDMA_GetITStatus(UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == RESET);
    if (MemoryCompare(gmc_sram_addr_base, gmc_sram_addr_base + MID_MEM_BASE, TEST_LENGTH_IN_BYTE) == ERROR) {
        simulation_fail();
    }

    simulation_pass();

    return 0;
}
