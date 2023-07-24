#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define MID_MEM_BASE           (1 * 1024 - 64)   /* model: 2KB 32bit width */      
#define LAST_MEM_BASE          (2 * 1024 - 64)   /* Memory Data Width is 8bit, the max avaliable address range is 2KB */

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
    uint32_t val = 0;
    uint32_t gmc_sram_addr_base = 0;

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

    /* init the SRAM */
    GMC_NORSRAM_InitTypeDef sram_init_t;
    sram_init_t.NSBank              = GMC_NORSRAM_BANK1;
    sram_init_t.DataAddressMux      = GMC_BCR0_MUXEN_DISABLE;
    sram_init_t.MemoryBKEN          = GMC_BCR0_MBKEN_ENABLE;
    sram_init_t.MemoryType          = GMC_BCR0_MTYP_NOR_FLASH;
    sram_init_t.FlashAccess         = GMC_BCR0_FACCEN_DISABLE;
    sram_init_t.BMAP                = GMC_BCR0_BMAP_SWAPPED;     
    sram_init_t.MemoryDataWidth     = GMC_BCR0_MWID_8BITS;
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

    /* Init the timing */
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

    GMC_Config(GMC0, ENABLE);
    gmc_sram_addr_base = GMC_NOR_SRAM_BANK1_BASE;

    /* write sram */
    REG32(gmc_sram_addr_base)= 0x12345678;

    while(1);
    return 0;
}
