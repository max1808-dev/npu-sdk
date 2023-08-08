#include <stdio.h>
 #include "nuclei_sdk_hal.h"

#define WIDTH_IN_BYTE   4
#define TEST_LENGTH     64
#define TEST_ADDR_RANGE TEST_LENGTH*WIDTH_IN_BYTE
/* model: 16MB 16bits * 2 union to 32bit width, Memory Data Width is 32it, the max avaliable address range is 32MB */
/* SDRAM childcard v2.1: 32MB*4 8bits union to 32bit width, Memory Data Width is 32bit, the max avaliable address range is 128MB*/
#define MID_MEM_BASE    (64 * 1024 * 1024 - TEST_ADDR_RANGE)
#define LAST_MEM_BASE   (128 * 1024 * 1024 - TEST_ADDR_RANGE)    

#define SDRAM_REFRESH_PERIOD_ROW_MAX    (64000 / 4096 * 1000)   
#define SYS_CLK                         10                      

uint8_t state0 = 1;
uint8_t state1 = 1;
uint8_t state2 = 1;

/**
  * \brief    write in word and then read out continully to verify
  *
  * \param    addr: the read/write start address
  * \param    length: the length of the continue address
  */
void ContinueWriteWordFastToReadCompare(uint32_t addr, uint32_t length)
{
    uint32_t i;
    uint32_t val;
    uint32_t w_dat = 0;

    for (i = 0; i < length; i += 4) {
        
        w_dat = i;
        REG32(addr + i) = w_dat;
        val = REG32(addr + i);
        if(w_dat != val) {
            printf("Fast RW addr %08x match err, write: %08x, read : %08x\r\n", addr + i, w_dat, val);
            state0 = 0;
            break;
        }
    }
}

/**
  * \brief    write in half-word and then read out continully to verify
  *
  * \param    addr: the read/write start address
  * \param    length: the length of the continue address
  */
void ContinueWriteHwordFastToReadCompare(uint32_t addr, uint32_t length)
{
    uint32_t i = 0;
    uint16_t val = 0;
    uint16_t w_dat = 0;
    uint16_t default_val = 0;

    for (i = 0; i < length; i += 2) {
        w_dat = i + 0x3 + (uint16_t)((i + 0x3) << 8);
        default_val = REG16(addr + i);
        
        REG16(addr + i) = w_dat;
        val = REG16(addr + i);
        if(w_dat != val) {
            printf("Fast RW addr %08x match err, default_val: %04x, write: %04x, read : %04x\r\n", addr + i, default_val, w_dat, val);
            state0 = 0;
            break;
        }
    }
}

/**
  * \brief    write in byte and then read out continully to verify
  *
  * \param    addr: the read/write start address
  * \param    length: the length of the continue address
  */
void ContinueWriteByteFastToReadCompare(uint32_t addr, uint32_t length)
{
    uint32_t i;
    uint8_t val;
    uint8_t w_dat = 0;
    uint8_t default_val = 0;

    for (i = 0; i < length; i += 1) {
        w_dat = i + 0x5;
        default_val = REG8(addr + i);
        REG8(addr + i) = w_dat;
        val = REG8(addr + i);
        if(w_dat != val) {
            printf("Fast RW addr %08x match err, default_val: %02x, write: %02x, read : %02x\r\n", addr + i, default_val, w_dat, val);
            state0 = 0;
            break;
        }
    }
}

/**
  * \brief      Write data to SDRAM
  * \param[in]  addr: write the starting address of SDRAM
  * \param[in]  length: the length of the addrrss range
  */
void SDRAM_Write_1_Read_Test(uint32_t addr, uint16_t length)
{
    uint16_t i, j = 0;
    uint32_t var = 0;
    for (i = 0; i < length; i += WIDTH_IN_BYTE) {
        for (j = 0; j < WIDTH_IN_BYTE*8; j++) {
            var = (uint32_t)1 << j;
            REG32(addr + i) = var;
            if (var != REG32(addr + i)) {
                printf("W1 err A: %08x, w: %08x, r: %08x \r\n", addr + i, var, REG32(addr + i));
                state1 = 0;
                break;
            }
        }
    }
}

/**
  * \brief      Write data to SDRAM
  * \param[in]  addr: write the starting address of SDRAM
  * \param[in]  length: the length of the addrrss range
  */
void SDRAM_Write_0_Read_Test(uint32_t addr, uint16_t length)
{
    uint16_t i, j = 0;
    uint32_t var = 0;
    for (i = 0; i < length; i += WIDTH_IN_BYTE) {
        for (j = 0; j < WIDTH_IN_BYTE*8; j++) {
            var = ~((uint32_t)1 << j);
            REG32(addr + i) = var;
            if (var != REG32(addr + i)) {
                printf("W0 err A: %08x, w: %08x, r: %08x \r\n", addr + i, var, REG32(addr + i));
                state1 = 0;
                break;
            }
        }
    }
}

/**
  * \brief      Write data continuously to SDRAM
  * \param[in]  val: the data writed to SDRAM
  * \param[in]  addr: write the starting address of SDRAM
  * \param[in]  length: the length of the addrrss range
  */
void WriteWordToSDRAM(uint32_t val, uint32_t addr, uint16_t length)
{
    uint16_t i;
    for (i = 0;i < length; i += WIDTH_IN_BYTE){
        REG32(addr + i) = val;
    }
}

/**
  * \brief      read out data continuously from SDRAM to compare
  * \param[in]  startAddr: read the starting address of SDRAM
  * \param[in]  length: the length of the addrrss range
  * \param[in]  dat: the data to be compared
  */
void ReadWordFromSRAMToCompare(uint32_t startAddr, uint32_t length, uint32_t dat)
{
    uint32_t i;

    for (i = 0; i < length; i += WIDTH_IN_BYTE) {
        if (dat != REG32(startAddr + i)) {
            printf("WThenR err A: %08x, r: %08x \r\n", startAddr + i, REG32(startAddr + i));
            state2 = 0;
            break;
        }
    }
}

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

    GMC_Config(GMC0, DISABLE);
    /* gmc SDRAM initial */
    GMC_SDRAM_InitTypeDef sdram_init_t;
    /* model configure 9bits */
    sdram_init_t.ColumnBitsNumber     = GMC_SDCR0_NC_10BITS;            /*the address bit width of col configured with SDRAM is 10bit*/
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
    /*Enable GMC */
    GMC_Config(GMC0, ENABLE);

    /* write & fast read to compare continuelly in word, half word and byte */
    ContinueWriteWordFastToReadCompare(GMC0_MEM_BASE, 4); 
    ContinueWriteHwordFastToReadCompare(GMC0_MEM_BASE, 4); 
    ContinueWriteByteFastToReadCompare(GMC0_MEM_BASE, 4); 

    /* set bit one by one, and then read out to verify */
    SDRAM_Write_1_Read_Test(GMC0_MEM_BASE, 4);
    /* clear bit one by one, and then read out to verify */
    SDRAM_Write_0_Read_Test(GMC0_MEM_BASE, 4);

    /* align test */
    SDRAM_Write_1_Read_Test(GMC0_MEM_BASE + MID_MEM_BASE + 1, 4); 
    SDRAM_Write_0_Read_Test(GMC0_MEM_BASE + MID_MEM_BASE + 2, 4); 
    SDRAM_Write_1_Read_Test(GMC0_MEM_BASE + MID_MEM_BASE + 3, 4);

    /* boundary test: write continuously */
    WriteWordToSDRAM(0xf0f0f0f0, GMC0_MEM_BASE, TEST_ADDR_RANGE);
    WriteWordToSDRAM(0xc0c3c0c3, GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE);
    WriteWordToSDRAM(0x3c3c3c3c, GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE);

    /* read out continuously to compare */
    ReadWordFromSRAMToCompare(GMC0_MEM_BASE, TEST_ADDR_RANGE, 0xf0f0f0f0);
    ReadWordFromSRAMToCompare(GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE, 0xc0c3c0c3);
    ReadWordFromSRAMToCompare(GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE, 0x3c3c3c3c);

    if (state0 && state1 && state2) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    return 0;
}
