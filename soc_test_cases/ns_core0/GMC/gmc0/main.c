#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "ns_iomux.h"

#define TEST_ADDR_RANGE 64
#define MID_MEM_BASE    (64 * 1024 * 1024 - TEST_ADDR_RANGE)
#define LAST_MEM_BASE   (128 * 1024 * 1024 - TEST_ADDR_RANGE)    

#define SDRAM_REFRESH_PERIOD_ROW_MAX    (64000 / 4096 * 1000)
#define SYS_CLK                         10                      

uint8_t state0 = 1;
uint8_t state1 = 1;
uint8_t state2 = 1;

void gmc_sdram_one_word_addr_swtich(uint64_t test_addr)
{
        uint32_t i, a;
        for(i = 0; i < 32; i++)
        {
            a = 1 << i;
            REG32(test_addr) = a;
            if(a != REG32(test_addr)) {
                printf("1<<ERR A: %08x, w: %08x, r %08x\r\n", test_addr, a, REG32(test_addr));
               
                state1 = 0;
            }
        }
        for(i = 0; i < 32; i++)
        {
            a = ~(1 << i);
            REG32(test_addr) = a;
            if(a != REG32(test_addr)) {
                printf("0<<ERR A: %08x, w: %08x, r %08x\r\n", test_addr, a, REG32(test_addr));
     
                state1 = 0;
            }
        }
}

void gmc_sdram_one_hword_addr_swtich(uint64_t test_addr)
{
        uint32_t i;
        uint16_t a;
        for(i = 0; i < 16; i++)
        {
            a = 1 << i;
            REG16(test_addr) = a;
            if(a != REG16(test_addr)) {
                printf("1<<ERR A: %08x, w: %04x, r %04x\r\n", test_addr, a, REG16(test_addr));
               
                state1 = 0;
            }
        }
        for(i = 0; i < 16; i++)
        {
            a = ~(1 << i);
            REG16(test_addr) = a;
            if(a != REG16(test_addr)) {
                printf("0<<ERR A: %08x, w: %04x, r %04x\r\n", test_addr, a, REG16(test_addr));
     
                state1 = 0;
            }
        }
}

void gmc_sdram_one_byte_addr_swtich(uint64_t test_addr)
{
        uint32_t i;
        uint8_t a;
        for(i = 0; i < 8; i++)
        {
            a = 1 << i;
            REG8(test_addr) = a;
            if(a != REG8(test_addr)) {
                printf("1<<ERR A: %08x, w: %02x, r %02x\r\n", test_addr, a, REG8(test_addr));
               
                state1 = 0;
            }
        }
        for(i = 0; i < 16; i++)
        {
            a = ~(1 << i);
            REG8(test_addr) = a;
            if(a != REG8(test_addr)) {
                printf("0<<ERR A: %08x, w: %02x, r %02x\r\n", test_addr, a, REG8(test_addr));
     
                state1 = 0;
            }
        }
}

void WriteByteToSDRAM(uint8_t val, uint32_t addr, uint32_t length)
{
    uint32_t i;

    for (i = 0; i < length; i += 1) {
        REG8(addr + i) = val;
    }
}

void WriteHwordToSDRAM(uint16_t val, uint32_t addr, uint32_t length)
{
    uint32_t i;

    for (i = 0; i < length; i += 2) {
        REG16(addr + i) = val;
    }
}

void WriteWordToSDRAM(uint32_t val, uint32_t addr, uint32_t length)
{
    uint32_t i;

    for (i = 0; i < length; i += 4) {
        REG32(addr + i) = val;
    }
}

void ReadByteFromSDRAMToCompare(uint32_t startAddr, uint32_t length, uint8_t dat)
{
    uint32_t i;

    for (i = 0; i < length; i += 1) {
        if (dat != REG8(startAddr + i)) {
            state2 = 0;
            printf("WThenR <<ERR A: %08x, r %02x\r\n", startAddr + i, REG8(startAddr + i));
        }
    }
}

void ReadHwordFromSDRAMToCompare(uint32_t startAddr, uint32_t length, uint16_t dat)
{
    uint32_t i;

    for (i = 0; i < length; i += 2) {
        if (dat != REG16(startAddr + i)) {
            state2 = 0;
            printf("WThenR <<ERR A: %08x, r %04x\r\n", startAddr + i, REG16(startAddr + i));
        }
    }
}

void ReadWordFromSDRAMToCompare(uint32_t startAddr, uint32_t length, uint32_t dat)
{
    uint32_t i;

    for (i = 0; i < length; i += 4) {
        if (dat != REG32(startAddr + i)) {
            state2 = 0;
            printf("WThenR <<ERR A: %08x, r %08x\r\n", startAddr + i, REG32(startAddr + i));
        }
    }
}
static uint32_t calc_tref(GMC_SDRAM_InitTypeDef *Init)
{
    uint32_t tref = 0;
    uint32_t sdc_clk = 0;

    if(Init->SDClockPeriod == GMC_SDRAM_HALF_GMC_CLK) {
        sdc_clk = SYS_CLK * 2;
    } else if (Init->SDClockPeriod == GMC_SDRAM_QUARTER_GMC_CLK) {
        sdc_clk = SYS_CLK * 4;
    } else if (Init->SDClockPeriod == GMC_SDRAM_1_IN_6_GMC_CLK) {
        sdc_clk = SYS_CLK * 6;
    } else if (Init->SDClockPeriod == GMC_SDRAM_1_IN_8_GMC_CLK) {
        sdc_clk = SYS_CLK * 8;
    }

    tref = (SDRAM_REFRESH_PERIOD_ROW_MAX / sdc_clk);          
    printf("tref = 0x%x\r\n",tref);
    return tref;
}

int main(void)
{
    uint32_t val;
    uint32_t time = 0xffff;

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    
    GMC_SDRAM_InitTypeDef sdram_init_t;
    sdram_init_t.SDBank = GMC_SDRAM_BANK1;
    sdram_init_t.ColumnBitsNumber = GMC_SDRAM_COLUMN_BITS_NUM_10;
    sdram_init_t.RowBitsNumber = GMC_SDRAM_ROW_BITS_NUM_13;
    sdram_init_t.MemoryDataWidth = GMC_SDRAM_MEM_BUS_WIDTH_32;
    sdram_init_t.InternalBankNumber = GMC_SDRAM_INTERN_BANKS_NUM_4;
    sdram_init_t.WriteAccess = GMC_WRITE_ACCESS_ENABLE;
    sdram_init_t.SDClockPeriod = GMC_SDRAM_HALF_GMC_CLK;
    GMC_SDRAMInit(GMC0,&sdram_init_t);

    GMC_SDRAM_TimingTypeDef sdram_timing_t;
    sdram_timing_t.LoadToActiveDelay = GMC_SDTR0_TMRD(2);
    sdram_timing_t.ExitSelfRefreshDelay = GMC_SDTR0_TXSR(4);
    sdram_timing_t.SelfRefreshTime = GMC_SDTR0_TRAS(4);
    sdram_timing_t.RowCycleDelay = GMC_SDTR0_TRC(4);
    sdram_timing_t.WriteRecoveryTime = GMC_SDTR0_TWR(2);
    sdram_timing_t.RowPrechargeDelay = GMC_SDTR0_TRP(2);
    sdram_timing_t.RCDDelay = GMC_SDTR0_TRCD(2);
    sdram_timing_t.CKEAssertAfterTime = GMC_SDTR0_TPWRUP(2);
    GMC_SDRAM_TimingInit(GMC0,&sdram_init_t,&sdram_timing_t);

    GMC_SDRAM_CommandTypeDef sdram_command_t;
    sdram_command_t.CommandMode = GMC_SDRAM_NORMAL_MODE;                        
    sdram_command_t.CommandTarget = GMC_SDRAM_CMD_TARGET_RANK1_2;               
    sdram_command_t.AutoRefreshNumber = GMC_SDCMR_NRFS(1);                      
    sdram_command_t.ModeRegisterDefinition = GMC_SDCMR_MRD(2 << 0 | 3 << 4);    
    GMC_SDRAM_SendCommand(GMC0,&sdram_command_t);

    uint32_t tref;
    tref = calc_tref(&sdram_init_t);
    GMC_SDRAM_ProgramRefreshRate(GMC0,tref);

    GMC_SDRAM_MISCTypeDef sdram_misc_t;
    sdram_misc_t.AutoRefreshBeforeTime = GMC_MISC_AREF_REQ(32);
    sdram_misc_t.PowerDownTime = GMC_MISC_PWD_ENT(128);
    sdram_misc_t.MapMode = SDRAM_BANK_ROW_COLUMN;
    GMC_SDRAM_MISCInit(GMC0,&sdram_misc_t);

    GMC_SDRAM_StartInitConfig(GMC0,ENABLE);
    while(!GMC_SDRAM_GetFlag(GMC0,GMC_SDSR_INIT_DONE_STATE));
    GMC_Config(GMC0,ENABLE);

    for(uint32_t i = 0;i< TEST_ADDR_RANGE;i += 1) {
        REG32(GMC0_MEM_BASE + i)= i;
        val = REG32(GMC0_MEM_BASE + i);
        if(i != val) {
            printf("addr 0x%x match err, write: 0x%x, read : 0x%x\r\n",GMC0_MEM_BASE + i, 0x5a5a5a5a, val);
            state0 = 0;
        }    
    } 

    for(uint32_t i = 0;i< TEST_ADDR_RANGE;i += 1) {
        REG16(GMC0_MEM_BASE + i)= i;
        val = REG16(GMC0_MEM_BASE + i);
        if(i != val) {
            printf("addr 0x%x match err, write: 0x%x, read : 0x%x\r\n",GMC0_MEM_BASE + i, 0xa55a, val);
            state0 = 0;
        }    
    }

    for(uint32_t i = 0;i< TEST_ADDR_RANGE;i += 1) {
        REG8(GMC0_MEM_BASE + i)= i;
        val = REG8(GMC0_MEM_BASE + i);
        if(i != val) {
            printf("addr 0x%x match err, write: 0x%x, read : 0x%x\r\n",GMC0_MEM_BASE + i, 0xa5, val);
            state0 = 0;
        }    
    }                          

    for(uint32_t i = 0;i < TEST_ADDR_RANGE;i += 4) {
        gmc_sdram_one_word_addr_swtich(GMC0_MEM_BASE + LAST_MEM_BASE + i);
    }
    for(uint32_t i = 0;i < TEST_ADDR_RANGE;i += 2) {
        gmc_sdram_one_hword_addr_swtich(GMC0_MEM_BASE + LAST_MEM_BASE + i);
    }

    for(uint32_t i = 0;i < TEST_ADDR_RANGE;i += 1) {
        gmc_sdram_one_byte_addr_swtich(GMC0_MEM_BASE + LAST_MEM_BASE + i);
    }
    
    WriteWordToSDRAM(0xf0f0f0f0, GMC0_MEM_BASE, TEST_ADDR_RANGE);
    WriteWordToSDRAM(0xc0c0c0c0, GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE);
    WriteWordToSDRAM(0x81818181, GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE);

    ReadWordFromSDRAMToCompare(GMC0_MEM_BASE, TEST_ADDR_RANGE, 0xf0f0f0f0);
    ReadWordFromSDRAMToCompare(GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE, 0xc0c0c0c0);
    ReadWordFromSDRAMToCompare(GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE, 0x81818181);

    
    WriteHwordToSDRAM(0x33cc, GMC0_MEM_BASE, TEST_ADDR_RANGE);
    WriteHwordToSDRAM(0x18c3, GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE);
    WriteHwordToSDRAM(0x5a1c, GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE);

    ReadHwordFromSDRAMToCompare(GMC0_MEM_BASE, TEST_ADDR_RANGE, 0x33cc);
    ReadHwordFromSDRAMToCompare(GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE, 0x18c3);
    ReadHwordFromSDRAMToCompare(GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE, 0x5a1c);

    WriteByteToSDRAM(0x12, GMC0_MEM_BASE, TEST_ADDR_RANGE);
    WriteByteToSDRAM(0x26, GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE);
    WriteByteToSDRAM(0x48, GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE);

    ReadByteFromSDRAMToCompare(GMC0_MEM_BASE, TEST_ADDR_RANGE, 0x12);
    ReadByteFromSDRAMToCompare(GMC0_MEM_BASE + MID_MEM_BASE, TEST_ADDR_RANGE, 0x26);
    ReadByteFromSDRAMToCompare(GMC0_MEM_BASE + LAST_MEM_BASE, TEST_ADDR_RANGE, 0x48);
    
   
    #ifndef CFG_SIMULATION
    if (state0 && state1 && state2) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    #endif
    return 0;
}
