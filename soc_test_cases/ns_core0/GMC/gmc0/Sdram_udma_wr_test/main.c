#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define TEST_ADDR_RANGE 64
/* model: 16MB*2 16bits union to 32bit width, Memory Data Width is 32it, the max avaliable address range is 64MB */
#define LAST_MEM_BASE   (64 * 1024 * 1024 - TEST_ADDR_RANGE)    

#define SDRAM_REFRESH_PERIOD_ROW_MAX    (64000 / 4096 * 1000)   
#define SYS_CLK                         10                      

/**
  * \brief set sdcs clock of SDRAM by the value of the sdclockperiod
  *
  * \param Init: gmc sdram init struct
  * \retval tref: config according to different sysclk
  */
static uint32_t calc_tref(GMC_SDRAM_InitTypeDef *Init)
{
    uint32_t tref = 0;
    uint32_t sdc_clk = 0;

    if (Init->SDClockPeriod == GMC_SDCR0_SDCLK_GMC_CLK_DIV2) {
        sdc_clk = SYS_CLK * 2;
    } else if (Init->SDClockPeriod == GMC_SDCR0_SDCLK_GMC_CLK_DIV4) {
        sdc_clk = SYS_CLK * 4;
    } else if (Init->SDClockPeriod == GMC_SDCR0_SDCLK_GMC_CLK_DIV6) {
        sdc_clk = SYS_CLK * 6;
    } else if (Init->SDClockPeriod == GMC_SDCR0_SDCLK_GMC_CLK_DIV8) {
        sdc_clk = SYS_CLK * 8;
    }

    tref = (SDRAM_REFRESH_PERIOD_ROW_MAX / sdc_clk);    
    printf("tref = 0x%x\r\n", tref);
    return tref;
}

/**
  * \brief  sdram initialization
  */
void gmc_sdram_init()
{
    uint32_t tref;
    /* gmc SDRAM initial */
    GMC_SDRAM_InitTypeDef sdram_init_t;
    sdram_init_t.ColumnBitsNumber     = GMC_SDCR0_NC_9BITS;            /*the address bit width of col configured with SDRAM is 9bit*/
    sdram_init_t.RowBitsNumber        = GMC_SDCR0_NR_13BITS;              /*the address bit width of row configured with SDRAM is 13bit*/    
    sdram_init_t.MemoryDataWidth      = GMC_SDCR0_MWID_32BITS;              /*Configure the data bit width of SDRAM to be 32bit*/
    sdram_init_t.InternalBankNumber   = GMC_SDCR0_NB_4_INTERNAL_BANKS;            /*all four banks are enabled*/
    sdram_init_t.WriteAccess          = GMC_SDCR0_WE_ENABLED;
    sdram_init_t.SDClockPeriod        = GMC_SDCR0_SDCLK_GMC_CLK_DIV2;
    GMC_SDRAMInit(GMC0, &sdram_init_t);

    /* gmc SDRAM timeing initial */
    GMC_SDRAM_TimingTypeDef sdram_timing_t;
    sdram_timing_t.LoadToActiveDelay        = GMC_SDTR0_TMRD(2);
    sdram_timing_t.ExitSelfRefreshDelay     = GMC_SDTR0_TXSR(4);
    sdram_timing_t.SelfRefreshTime          = GMC_SDTR0_TRAS(4);
    sdram_timing_t.RowCycleDelay            = GMC_SDTR0_TRC(4);
    sdram_timing_t.WriteRecoveryTime        = GMC_SDTR0_TWR(2);
    sdram_timing_t.RowPrechargeDelay        = GMC_SDTR0_TRP(2);
    sdram_timing_t.RCDDelay                 = GMC_SDTR0_TRCD(2);
    sdram_timing_t.CKEAssertAfterTime       = GMC_SDTR0_TPWRUP(2);
    GMC_SDRAM_TimingInit(GMC0, &sdram_init_t, &sdram_timing_t);

    /* configure the command mode */
    GMC_SDRAM_CommandTypeDef sdram_command_t;
    sdram_command_t.CommandMode            = GMC_SDCMR_MODE_NORMAL;                        
    sdram_command_t.CommandTarget          = GMC_SDCMR_CTB_TARGET_BANK0_1;               
    sdram_command_t.AutoRefreshNumber      = GMC_SDCMR_NRFS(1);                      
    sdram_command_t.ModeRegisterDefinition = GMC_SDCMR_MRD(2 << 0 | 3 << 4);    
    GMC_SDRAM_SendCommand(GMC0, &sdram_command_t);

    /* set the propriate Refresh timer value */
    tref = calc_tref(&sdram_init_t);
    GMC_SDRAM_ProgramRefreshRate(GMC0, tref);

    /* set Misc reg */
    GMC_SDRAM_MISCTypeDef sdram_misc_t;
    sdram_misc_t.AutoRefreshBeforeTime         = GMC_MISC_AREF_REQ(32);
    sdram_misc_t.PowerDownTime                 = GMC_MISC_PWD_ENT(128);
    sdram_misc_t.MapMode                       = GMC_MISC_MAP_MODE_BANK_ROW_COLUMN;
    GMC_SDRAM_MISCInit(GMC0, &sdram_misc_t);

    GMC_SDRAM_StartInitConfig(GMC0, ENABLE);
    /* wait until init done */
    while(!GMC_SDRAM_GetFlag(GMC0, GMC_SDSR_INIT_STAT));
    /* Enable GMC */
    GMC_Config(GMC0, ENABLE);
}

/**
  * \brief  sdram dma transfer initialization
  */
void udma_init(uint32_t src_width, uint32_t dst_width)
{
    UDMA_InitTypeDef  UDMA_InitStruct;

    UDMA_StructInit(&UDMA_InitStruct);
    UDMA_InitStruct.UDMA_DstBaseAddr = (uint32_t)(GMC0_MEM_BASE + LAST_MEM_BASE);    /*destination address of handling data*/
    UDMA_InitStruct.UDMA_SrcBaseAddr = (uint32_t)GMC0_MEM_BASE;                      /*starting address of handling data*/
    UDMA_InitStruct.UDMA_DstBaseAddr_h = 0;
    UDMA_InitStruct.UDMA_SrcBaseAddr_h = 0;
    UDMA_InitStruct.UDMA_BufferSize = TEST_ADDR_RANGE;                          /*size of data handled*/
    UDMA_InitStruct.UDMA_DstInc = UDMA_MDNA_ENABLE;
    UDMA_InitStruct.UDMA_SrcInc = UDMA_MSNA_ENABLE;
    UDMA_InitStruct.UDMA_SrcWidth = src_width;             
    UDMA_InitStruct.UDMA_DstWidth = dst_width;         
    UDMA_InitStruct.UDMA_Mode = UDMA_MODE_NORMAL;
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

    for (uint32_t i = 0 ; i < length ; i += 4) {
        a = REG32(src_addr + i);
        b = REG32(dst_addr + i);
        if (a != b)
            return ERROR;
    }
    return SUCCESS;
}

int main(void)
{
    uint32_t val;
    uint32_t time = 0xffff;
    uint32_t gmc_sdram_addr_base = 0;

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

    gmc_sdram_init();
    gmc_sdram_addr_base = GMC_SDRAM1_BASE;
    udma_init(UDMA_MSWIDTH_8BIT, UDMA_MDWIDTH_8BIT);
    /* write data to SDRAM */
    for (uint32_t i = 0 ; i < TEST_ADDR_RANGE ;i += 1)
        REG8(gmc_sdram_addr_base + i) = (uint8_t)i;

    /* enable dma,start data handling ,and wait for 1ms for data handling to complete */
    M2M_DMA_Cmd(UDMA0_M2M_CH0, ENABLE);
    delay_1ms(1);
    if (MemoryCompare(gmc_sdram_addr_base, gmc_sdram_addr_base + LAST_MEM_BASE, TEST_ADDR_RANGE) == ERROR) {
        simulation_fail();
    }

    udma_init(UDMA_MSWIDTH_16BIT, UDMA_MDWIDTH_16BIT);
    for (uint32_t i = 0 ; i < TEST_ADDR_RANGE; i += 2) {  
        REG16(gmc_sdram_addr_base + i)= (uint16_t)(i + 0x110);
    }
    /*enable dma, start data handling ,and wait for 1ms for data handling to complete*/
    M2M_DMA_Cmd(UDMA0_M2M_CH0, ENABLE);
    delay_1ms(1);
    if (MemoryCompare(gmc_sdram_addr_base, gmc_sdram_addr_base + LAST_MEM_BASE, TEST_ADDR_RANGE) == ERROR) {
        simulation_fail();
    }

    udma_init(UDMA_MSWIDTH_32BIT, UDMA_MDWIDTH_32BIT);
    for (uint32_t i = 0 ; i < TEST_ADDR_RANGE; i += 4) {  
        REG32(gmc_sdram_addr_base + i)= (uint32_t)(i + 0x10000010);
    }
    /*enable dma, start data handling ,and wait for 1ms for data handling to complete*/
    M2M_DMA_Cmd(UDMA0_M2M_CH0, ENABLE);
    delay_1ms(1);
    if (MemoryCompare(gmc_sdram_addr_base, gmc_sdram_addr_base + LAST_MEM_BASE, TEST_ADDR_RANGE) == ERROR) {
        simulation_fail();
    }
    simulation_pass();

    return 0;
}
