#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define TEST_ADDR_RANGE 32
/* model: 16MB*2 16bits union to 32bit width, Memory Data Width is 32bit, the max avaliable address range is 64MB */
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
  * \brief Exception handling function,
  *         this function will be called after the exception is sent
  */
void Exception_Register_handle(void)
{
    simulation_pass();
}

int main(void)
{
    uint32_t val;
    uint32_t time = 0xffff;
    uint32_t tref;

    #ifdef MISC_HAS_GMC0_HAS_CLK
    gmc0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_GMC0_RST
    gmc0_set_rst(DISABLE);
    gmc0_set_rst(ENABLE);
    #endif
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    /* register exception callback function */
    Exception_Register_EXC(7, (unsigned long)Exception_Register_handle);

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
    sdram_command_t.CommandMode              = GMC_SDCMR_MODE_NORMAL;                        
    sdram_command_t.CommandTarget            = GMC_SDCMR_CTB_TARGET_BANK0_1;               
    sdram_command_t.AutoRefreshNumber        = GMC_SDCMR_NRFS(1);                      
    sdram_command_t.ModeRegisterDefinition   = GMC_SDCMR_MRD(2 << 0 | 3 << 4);    
    GMC_SDRAM_SendCommand(GMC0, &sdram_command_t);

    /* set the propriate Refresh timer value */
    tref = calc_tref(&sdram_init_t);
    GMC_SDRAM_ProgramRefreshRate(GMC0, tref);

    /* set Misc reg */
    GMC_SDRAM_MISCTypeDef sdram_misc_t;
    sdram_misc_t.AutoRefreshBeforeTime      = GMC_MISC_AREF_REQ(32);
    sdram_misc_t.PowerDownTime              = GMC_MISC_PWD_ENT(128);
    sdram_misc_t.MapMode                    = GMC_MISC_MAP_MODE_BANK_ROW_COLUMN;
    GMC_SDRAM_MISCInit(GMC0, &sdram_misc_t);

    GMC_SDRAM_StartInitConfig(GMC0, ENABLE);
    /* wait until init done */
    while(!GMC_SDRAM_GetFlag(GMC0, GMC_SDSR_INIT_STAT));
    /* Disable GMC */
    GMC_Config(GMC0, DISABLE);

    /* write sdram to trigger bus access error */
    REG32(GMC0_MEM_BASE )= 0x5a5a5a5a;
         
    while(1){}

    return 0;
}
