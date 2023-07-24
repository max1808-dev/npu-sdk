#include <stdio.h>
#include "nuclei_sdk_hal.h"

uint8_t state0 = 1;
uint8_t state1 = 1;
uint8_t state2 = 1;
uint8_t state3 = 1;

#define TEST_LENGTH_IN_BYTE    32
#define MID_MEM_BASE           (4 * 1024 - TEST_LENGTH_IN_BYTE)   /* model: 2KB 32bit width */      
#define LAST_MEM_BASE          (8 * 1024 - TEST_LENGTH_IN_BYTE)   /* Memory Data Width is 32bit, the max avaliable address range is 8KB */ 

uint32_t start_mem_data = 0x5a5a5a5a;
uint32_t mid_mem_data = 0xa5a5a5a5;
uint32_t last_mem_data = 0xf0f0f0f0;
uint32_t dataBuffer1[TEST_LENGTH_IN_BYTE/4];
uint32_t dataBuffer2[TEST_LENGTH_IN_BYTE/4];
uint32_t dataBuffer3[TEST_LENGTH_IN_BYTE/4];

/**
  * \brief    set/clear bit one by one in word, and then read out to verify
  * \param    test_addr: the read/write address
  */
void gmc_sram_one_addr_swtich(uint32_t test_addr)
{
    uint32_t i, wdat, rdat;

    for (i = 0; i < 32; i++) {
        wdat = 1 << i;
        REG32(test_addr) = wdat;
        rdat = REG32(test_addr);    
        if (wdat != rdat) {    
            printf("1<< ERR A: %08x, w: %08x, r %08x\r\n", test_addr, wdat, rdat);
            state1 = 0;
            break;
        }
    }

    for (i = 0; i < 32; i++) {
        wdat = ~(1 << i);
        REG32(test_addr) = wdat;
        rdat = REG32(test_addr);
        if (wdat != rdat) {         
            printf("0<< ERR A: %08x, w: %08x, r %08x\r\n", test_addr, wdat, rdat);
            state1 = 0;
            break;
        }
    }
}

/**
  * \brief    write in word and then read out continully to verify
  *
  * \param    addr: the read/write start address
  * \param    length: the length of the continue address
  */
void ContinueWriteWordFastToReadCompareSRAM(uint32_t addr, uint32_t length)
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
void ContinueWriteHwordFastToReadCompareSRAM(uint32_t addr, uint32_t length)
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
void ContinueWriteByteFastToReadCompareSRAM(uint32_t addr, uint32_t length)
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
  * \brief    write value in word to the certain address
  * \param    val: the value to be writed
  * \param    addr: the write address 
  * \param    length: the length in byte
  */
void WriteWordToSRAM(uint32_t val, uint32_t addr, uint32_t length)
{
    uint32_t i;

    for (i = 0; i < length; i += 4) {
        REG32(addr + i) = val;
    }
}

/**
  * \brief    read out in word
  * \param    buffer: point to the buffer that stores the data
  * \param    addr: the start of the address 
  * \param    length: the length in byte
  */
void ReadWordFromSRAM(uint32_t *buffer, uint32_t startAddr, uint32_t length)
{
    uint32_t i;

    for (i = 0; i < length; i += 4) {
        *(buffer++) = REG32(startAddr + i);
    }
}

/**
  * \brief    verify for boundary test
  * \param    buffer: point to the buffer that stores the data
  * \param    data: referenced data 
  * \param    length: the length in byte
  */
void MemoryComapre(uint32_t *buffer, uint32_t data, uint32_t length)
{
    uint32_t i, wr_data, rd_data;

    wr_data = data;
    for (i = 0; i < length; i += 4) {      
        rd_data = *(buffer++);
        if (wr_data != rd_data) {  
            printf("WThenR<< ERR index: %08x, w: %08x, r %08x\r\n", i, wr_data, rd_data);
            state3 = 0;
            break;
        }
    }
}

int main(void)
{
    uint32_t gmc_sram_addr_base = 0;
    uint32_t reg_value = 0;
    uint32_t val = 0;
   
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

    /* init the SRAM */
    GMC_NORSRAM_InitTypeDef sram_init_t;
    sram_init_t.NSBank              = GMC_NORSRAM_BANK1;
    sram_init_t.DataAddressMux      = GMC_BCR0_MUXEN_DISABLE;
    sram_init_t.MemoryBKEN          = GMC_BCR0_MBKEN_ENABLE;
    sram_init_t.MemoryType          = GMC_BCR0_MTYP_NOR_FLASH;
    sram_init_t.FlashAccess         = GMC_BCR0_FACCEN_ENABLE;
    sram_init_t.BMAP                = GMC_BCR0_BMAP_SWAPPED;     
    sram_init_t.MemoryDataWidth     = GMC_BCR0_MWID_32BITS;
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

    /* Enable GMC */
    GMC_Config(GMC0, ENABLE);
    gmc_sram_addr_base = GMC_NOR_SRAM_BANK1_BASE;

    /* write & fast read to compare continuelly in word, half word and byte */
    ContinueWriteWordFastToReadCompareSRAM(gmc_sram_addr_base, TEST_LENGTH_IN_BYTE); 
    ContinueWriteHwordFastToReadCompareSRAM(gmc_sram_addr_base, TEST_LENGTH_IN_BYTE); 
    ContinueWriteByteFastToReadCompareSRAM(gmc_sram_addr_base, TEST_LENGTH_IN_BYTE);

    /* set/clear bit one by one step by word, half word and byte, and then read out to verify */
    for (uint32_t i = 0;i < TEST_LENGTH_IN_BYTE; i += 4) {
        gmc_sram_one_addr_swtich(gmc_sram_addr_base + i);
    }

    /* align test */
    gmc_sram_one_addr_swtich(gmc_sram_addr_base + MID_MEM_BASE + 1); 
    gmc_sram_one_addr_swtich(gmc_sram_addr_base + MID_MEM_BASE + 2); 
    gmc_sram_one_addr_swtich(gmc_sram_addr_base + MID_MEM_BASE + 3);
    
    /* first write fixed data to continue address range */
    WriteWordToSRAM(start_mem_data, gmc_sram_addr_base, TEST_LENGTH_IN_BYTE);
    WriteWordToSRAM(mid_mem_data, gmc_sram_addr_base + MID_MEM_BASE, TEST_LENGTH_IN_BYTE);
    WriteWordToSRAM(last_mem_data, gmc_sram_addr_base + LAST_MEM_BASE, TEST_LENGTH_IN_BYTE);
    /* then read out to store in buffer */
    ReadWordFromSRAM(dataBuffer1, gmc_sram_addr_base, TEST_LENGTH_IN_BYTE);
    ReadWordFromSRAM(dataBuffer2, gmc_sram_addr_base + MID_MEM_BASE, TEST_LENGTH_IN_BYTE);
    ReadWordFromSRAM(dataBuffer3, gmc_sram_addr_base + LAST_MEM_BASE, TEST_LENGTH_IN_BYTE);
    /* finial to compare used for the boundary test */
    MemoryComapre(dataBuffer1, start_mem_data, TEST_LENGTH_IN_BYTE);
    MemoryComapre(dataBuffer2, mid_mem_data, TEST_LENGTH_IN_BYTE);
    MemoryComapre(dataBuffer3, last_mem_data, TEST_LENGTH_IN_BYTE);

    if (state0 && state1 && state2 && state3) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    return 0;
}
