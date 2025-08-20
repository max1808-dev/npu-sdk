
/*
NOTE: this file is automacally generated from reg_test_gen.py.
source file may include vpp cfg define and define vpp file.
main register info are extracted from ip reg csv file.
*/
            
#include <stdio.h>
#include "nuclei_sdk_soc.h"

//#define DEBUG
#ifdef DEBUG
#define debug(argc,argv...) ({printf(argc,##argv);} )
#else
#define debug(argc,argv...)
#endif // DEBUG

#define ERR_LOG    30
uint32_t err_number[ERR_LOG] ;
uint32_t err_value[ERR_LOG] ;
uint32_t Index;
uint32_t volatile index_for_clk_diable=0  ;

void err_log(addr_xlen addr)
{
    if(Index>ERR_LOG)
    {
       // debug("Err : Out of Array Boundary\r\n");
        return ;
    }
    err_number[Index++] = addr;
    err_value[Index++] = REG32(addr);

}


static inline void REG_EWR_CHECK(addr_xlen addr,uint32_t ref_value)
{
    REG32(addr)=ref_value;
    if(ref_value == REG32(addr))
    {
        #ifndef CFG_SIMULATION
       // debug("reg  addr:%x # PASS #\r\n",addr);
        #endif
    }
    else
    {
        debug("reg addr:%x , actual_value :%x <-> expected_value :%x, FAIL #\r\n",addr,REG32(addr),ref_value);
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif

            err_log(addr);
    }
}

static inline void REG_EWR_DOUBLE_CHECK(addr_xlen addr,uint32_t ref_value)
{
    REG32(addr)=ref_value;
    if(ref_value == REG32(addr))
    {
        if(ref_value == REG32(addr))
        {            
            #ifndef CFG_SIMULATION
            // debug("reg  addr:%x # PASS #\r\n",addr);
            #endif
        } else
        {
            debug("reg addr:%x , actual_value :%x <-> test value :%x, FAIL #\r\n",addr,REG32(addr),ref_value);
            #ifdef CFG_SIMULATION
            simulation_fail();
            #endif
            err_log(addr);
        }
    }
    else
    {
        debug("reg addr:%x , actual_value :%x <-> expected_value :%x, FAIL #\r\n",addr,REG32(addr),ref_value);
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif

            err_log(addr);

    }
    
}

static inline void REG_PWR_CHECK(addr_xlen addr,uint32_t test_val,uint32_t ref_val ,uint32_t field_mask)
{
    uint32_t reg_tmp;
    REG32(addr) = test_val;
    reg_tmp = REG32(addr);
    if(ref_val == ( reg_tmp & field_mask ) )
    {
        #ifndef CFG_SIMULATION
        //debug("reg  addr:%x REG_PWR # PASS #\r\n",addr);
        #endif
    }
    else
    {
        debug("reg addr:%x , actual_value :%x <-> expected_value :%x, FAIL #\r\n",addr,( reg_tmp & field_mask ),ref_val);  
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif
        err_log(addr)  ;
    }
}

static inline void REG_PWR_DOUBLE_CHECK(addr_xlen addr,uint32_t test_val,uint32_t ref_val ,uint32_t field_mask)
{
    uint32_t reg_tmp;
    REG32(addr) = test_val;
    reg_tmp = REG32(addr);
    if(ref_val == ( reg_tmp & field_mask ) )
    {
        if(ref_val == ( reg_tmp & field_mask ) )
        {
            #ifndef CFG_SIMULATION
            //debug("reg  addr:%x REG_PWR # PASS #\r\n",addr);
            #endif
        } else
        {
            debug("reg addr:%x , actual_value :%x <-> test value :%x, FAIL #\r\n",addr,REG32(addr),test_val);
            #ifdef CFG_SIMULATION
            simulation_fail();
            #endif
            err_log(addr);
        }
    }
    else
    {
        debug("reg addr:%x , actual_value :%x <-> expected_value :%x, FAIL #\r\n",addr,( reg_tmp & field_mask ),ref_val);  
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif
        err_log(addr)  ;
    }
}
static inline void REG_RO_CHECK(addr_xlen addr,uint32_t test_val)
{
    uint32_t tmp ;
    tmp = REG32(addr);
    REG32(addr) = test_val;
    if(tmp == REG32(addr))
    {
        #ifndef CFG_SIMULATION
        //debug("reg  addr:%x # PASS #\r\n",addr);
        #endif
    }
    else
    {
         debug("reg addr:%x , actual_value :%x <-> test value :%x, FAIL #\r\n",addr,REG32(addr),test_val);
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif
        err_log(addr);
    }
}

static inline void REG_RO_DOUBLE_CHECK(addr_xlen addr,uint32_t test_val)
{
    uint32_t tmp ;
    tmp = REG32(addr);
    REG32(addr) = test_val;
    if(tmp == REG32(addr))
    {
        if(tmp == REG32(addr))
        {
            #ifndef CFG_SIMULATION
            //debug("reg  addr:%x # PASS #\r\n",addr);
            #endif
        } else
        {
            debug("reg addr:%x , actual_value :%x <-> test value :%x, FAIL #\r\n",addr,REG32(addr),test_val);
            #ifdef CFG_SIMULATION
            simulation_fail();
            #endif
            err_log(addr);
        }
    }
    else
    {
         debug("reg addr:%x , actual_value :%x <-> test value :%x, FAIL #\r\n",addr,REG32(addr),test_val);
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif
        err_log(addr);
    }
}

static inline void REG_RC_CHECK(addr_xlen addr, uint32_t default_val, uint32_t test_val)
{
    REG32(addr) = test_val;
    if(default_val == REG32(addr))
    {
        #ifndef CFG_SIMULATION
        //debug("reg  addr:%x # PASS #\r\n",addr);
         #endif
    }
    else
    {
         debug("reg addr:%x , actual_value :%x <-> test_value :%x, FAIL #\r\n",addr,REG32(addr),test_val);
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif
        err_log(addr);
    }
}

static inline void REG_RC_DOUBLE_CHECK(addr_xlen addr, uint32_t default_val, uint32_t test_val)
{
    REG32(addr) = test_val;
    if(default_val == REG32(addr))
    {
        if(default_val == REG32(addr))
        {
            #ifndef CFG_SIMULATION
            //debug("reg  addr:%x # PASS #\r\n",addr);
            #endif
        } else
        {
            debug("reg addr:%x , actual_value :%x <-> test value :%x, FAIL #\r\n",addr,REG32(addr),test_val);
            #ifdef CFG_SIMULATION
            simulation_fail();
            #endif
            err_log(addr);
        }
    }
    else
    {
         debug("reg addr:%x , actual_value :%x <-> test_value :%x, FAIL #\r\n",addr,REG32(addr),test_val);
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif
        err_log(addr);
    }
}

static inline void __attribute__((optimize("O0"))) REG_CLK_DIS_CHECK(addr_xlen addr)
{
    uint8_t volatile state1, state2, state3=0;
    
    state1=(0==REG32(addr));
    
    for(int i =0;i<20;i++)
    {
        __NOP();
    }
    if(index_for_clk_diable==1)
    {
        index_for_clk_diable=0;
        #ifndef CFG_SIMULATION
        //debug("reg  addr:%x CLOCK DIS CHECK #### PASS ####\r\n",addr);
        #endif
    }
    else
    {
        printf("reg  addr:%x CLOCK DIS CHECK #### FAIL ####\r\n",addr);
        err_log(addr);
    }

}


static inline void REG_Default_CHECK(addr_xlen addr,uint32_t default_val)
{
    if(default_val == REG32(addr))
    {
        #ifndef CFG_SIMULATION
        //debug("reg  addr:%x DefVal_CKECK # PASS #\r\n",addr);
        #endif
    }
    else
    {
         debug("reg addr:%x , actual_value :%x <-> default_val :%x, FAIL #\r\n",addr,REG32(addr),default_val);
        #ifdef CFG_SIMULATION
        simulation_fail();
        #endif
        err_log(addr);
    }
}


static inline void REG_Write_Defval_back(addr_xlen addr,uint32_t default_val)
{
    REG32(addr)=default_val;
}


uint8_t REG_DefVal_CHECK(addr_xlen addr,uint32_t default_val)
{
    REG_Default_CHECK( addr,  default_val);
}


//EWR : The entire field of the register is readable and writable
//PWR : Parts of the register are readable and writable
//RO : register is  read only
//WO :  register is  write only


/*
    default_val : register defult value
    test_val : register write value
    ref_val  : register ref value , contrast  with the actual read value
*/

//EWR
uint8_t REG_EWR_Check(addr_xlen addr,uint32_t default_val)
{
    REG_EWR_CHECK(addr,0xFFFFFFFF);
    REG_EWR_CHECK(addr,0x0);
    REG_EWR_CHECK(addr,0xFFFFFFFF);
    REG_EWR_CHECK(addr,0x0);
    REG_EWR_CHECK(addr,0x5a5a5a5a);
    REG_EWR_CHECK(addr,0xa5a5a5a5);
    REG_EWR_CHECK(addr,0x5a5a5a5a);
    REG_EWR_CHECK(addr,0xa5a5a5a5);
    REG_EWR_CHECK(addr,0xa5a55a5a);
    REG_EWR_CHECK(addr,0x5a5aa5a5);
    REG_Write_Defval_back(addr,default_val);
}

uint8_t REG_EWR_Double_Check(addr_xlen addr,uint32_t default_val)
{
    REG_EWR_DOUBLE_CHECK(addr,0xFFFFFFFF);
    REG_EWR_DOUBLE_CHECK(addr,0x0);
    REG_EWR_DOUBLE_CHECK(addr,0xFFFFFFFF);
    REG_EWR_DOUBLE_CHECK(addr,0x0);
    REG_EWR_DOUBLE_CHECK(addr,0x5a5a5a5a);
    REG_EWR_DOUBLE_CHECK(addr,0xa5a5a5a5);
    REG_EWR_DOUBLE_CHECK(addr,0x5a5a5a5a);
    REG_EWR_DOUBLE_CHECK(addr,0xa5a5a5a5);
    REG_EWR_DOUBLE_CHECK(addr,0xa5a55a5a);
    REG_EWR_DOUBLE_CHECK(addr,0x5a5aa5a5);
    REG_Write_Defval_back(addr,default_val);
}
//PWR
uint8_t REG_PWR_Check(addr_xlen addr, uint32_t default_val,uint32_t test_val, uint32_t ref_val, uint32_t field_mask)
{
    REG_PWR_CHECK(addr,test_val,ref_val ,field_mask);
    REG_Write_Defval_back(addr,default_val);
}

uint8_t REG_PWR_Double_Check(addr_xlen addr, uint32_t default_val,uint32_t test_val, uint32_t ref_val, uint32_t field_mask)
{
    REG_PWR_DOUBLE_CHECK(addr,test_val,ref_val ,field_mask);
    REG_Write_Defval_back(addr,default_val);
}
//RO
uint8_t REG_RO_Check(addr_xlen addr,uint32_t default_val,uint32_t test_val)
{
    REG_RO_CHECK(addr,test_val);
}

uint8_t REG_RO_Double_Check(addr_xlen addr,uint32_t default_val,uint32_t test_val)
{
    REG_RO_DOUBLE_CHECK(addr,test_val);
}

//RC
uint8_t REG_RC_Check(addr_xlen addr,uint32_t default_val,uint32_t test_val)
{
    REG_RC_CHECK(addr,default_val, test_val);
}

uint8_t REG_RC_Double_Check(addr_xlen addr,uint32_t default_val,uint32_t test_val)
{
    REG_RC_DOUBLE_CHECK(addr,default_val, test_val);
}


void __attribute__((optimize("O0"))) buserror_handler(unsigned long cause, unsigned long sp)
{
    index_for_clk_diable++;
}

void env_init(void)
{
    Exception_Register_EXC(5, (unsigned long)buserror_handler);
    Exception_Register_EXC(7, (unsigned long)buserror_handler);
}
void main(void)
{
    uint8_t state0=0;

    env_init();

uint32_t volatile start_mcycle2;
uint32_t volatile start_mcycle1;
uint32_t volatile delta_mcycle1;
uint32_t volatile delta_mcycle2;
    #ifdef MISC_HAS_SAI0_HAS_CLK

        sai0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR POR DEVAL *********************/

    /*testing for  GEN_CFG0: addr=0x102a0000*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: frl                      field_range: 29:22            field_access: rw  
    field_name: fsall                    field_range: 21:14            field_access: rw  
    field_name: fsdef                    field_range: 13:13            field_access: rw  
    field_name: fspol                    field_range: 12:12            field_access: rw  
    field_name: fsoff                    field_range: 11:11            field_access: rw  
    field_name: tris                     field_range: 10:10            field_access: rw  
    field_name: mute                     field_range: 9:9              field_access: rw  
    field_name: muteval                  field_range: 8:8              field_access: rw  
    field_name: mutecnt                  field_range: 7:2              field_access: rw  
    field_name: ckstr                    field_range: 1:1              field_access: rw  
    field_name: lsbfirst                 field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0000,0x0);

    /*testing for  GEN_CFG1: addr=0x102a0004*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: frl_gt                   field_range: 30:30            field_access: rw  
    field_name: ds                       field_range: 29:27            field_access: rw  
    field_name: fboff                    field_range: 26:22            field_access: rw  
    field_name: nbslot                   field_range: 21:18            field_access: rw  
    field_name: slotsz                   field_range: 17:16            field_access: rw  
    field_name: sloten                   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0004,0x0);

    /*testing for  PDMCFG: addr=0x102a0008*/
    /*
    field_name: reserved                 field_range: 31:12            field_access: ro  
    field_name: dlym1                    field_range: 11:9             field_access: rw  
    field_name: dlym2                    field_range: 8:6              field_access: rw  
    field_name: dlym3                    field_range: 5:3              field_access: rw  
    field_name: dlym4                    field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0008,0x0);

    /*testing for  AUDIOCTRL: addr=0x102a000c*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: copy_mono                field_range: 22:22            field_access: rw  
    field_name: ckpol                    field_range: 21:21            field_access: rw  
    field_name: portn                    field_range: 20:17            field_access: rw  
    field_name: rest_of_frl              field_range: 16:11            field_access: rw  
    field_name: prtcfg                   field_range: 10:9             field_access: rw  
    field_name: mode                     field_range: 8:7              field_access: rw  
    field_name: syncout                  field_range: 6:6              field_access: rw  
    field_name: syncin                   field_range: 5:4              field_access: rw  
    field_name: syncen                   field_range: 3:2              field_access: rw  
    field_name: mono                     field_range: 1:1              field_access: rw  
    field_name: saien                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a000c,0x0);

    /*testing for  FIFOCTRL: addr=0x102a0010*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: fth                      field_range: 4:2              field_access: rw  
    field_name: dmaen                    field_range: 1:1              field_access: rw  
    field_name: fflush                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0010,0x0);

    /*testing for  INTR_ENB: addr=0x102a001c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: freqie                   field_range: 6:6              field_access: rw  
    field_name: lfsdetie                 field_range: 5:5              field_access: rw  
    field_name: afsdetie                 field_range: 4:4              field_access: rw  
    field_name: cnrdyie                  field_range: 3:3              field_access: rw  
    field_name: wckcfgie                 field_range: 2:2              field_access: rw  
    field_name: mutedetie                field_range: 1:1              field_access: rw  
    field_name: ovrudrie                 field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a001c,0x0);

    /*testing for  INT_CLR: addr=0x102a0020*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: clfsdet                  field_range: 5:5              field_access: w1c 
    field_name: cafsdet                  field_range: 4:4              field_access: w1c 
    field_name: ccnrdy                   field_range: 3:3              field_access: w1c 
    field_name: cwckcfg                  field_range: 2:2              field_access: w1c 
    field_name: cmutedet                 field_range: 1:1              field_access: w1c 
    field_name: covrudr                  field_range: 0:0              field_access: w1c 
    */
    REG_DefVal_CHECK(0x102a0020,0x0);

    /*testing for  CKCFG: addr=0x102a0024*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: mckdiv                   field_range: 7:2              field_access: rw  
    field_name: nomck                    field_range: 1:1              field_access: rw  
    field_name: osr                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0024,0x0);

    /*********************TEST FOR CLOCK DIVISION 1*********************/

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1 && __DCACHE_PRESENT == 1
        MFlushInvalDCache();
    #endif
    #if defined(__ICACHE_PRESENT) && __ICACHE_PRESENT == 1
        DisableICache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
        DisableDCache();
    #endif
    __RV_CSR_CLEAR(CSR_MMISC_CTL,MMISC_CTL_BPU);
    start_mcycle1=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for  GEN_CFG0: addr=0x102a0000*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: frl                      field_range: 29:22            field_access: rw  
    field_name: fsall                    field_range: 21:14            field_access: rw  
    field_name: fsdef                    field_range: 13:13            field_access: rw  
    field_name: fspol                    field_range: 12:12            field_access: rw  
    field_name: fsoff                    field_range: 11:11            field_access: rw  
    field_name: tris                     field_range: 10:10            field_access: rw  
    field_name: mute                     field_range: 9:9              field_access: rw  
    field_name: muteval                  field_range: 8:8              field_access: rw  
    field_name: mutecnt                  field_range: 7:2              field_access: rw  
    field_name: ckstr                    field_range: 1:1              field_access: rw  
    field_name: lsbfirst                 field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0000, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x102a0000, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x102a0000, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x102a0000, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    /*testing for  GEN_CFG1: addr=0x102a0004*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: frl_gt                   field_range: 30:30            field_access: rw  
    field_name: ds                       field_range: 29:27            field_access: rw  
    field_name: fboff                    field_range: 26:22            field_access: rw  
    field_name: nbslot                   field_range: 21:18            field_access: rw  
    field_name: slotsz                   field_range: 17:16            field_access: rw  
    field_name: sloten                   field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0004, 0x0, (0x00000000 & 0x7fffffff | 0), 0x0, 0x7fffffff);

    REG_PWR_Double_Check(0x102a0004, 0x0, (0xFFFFFFFF & 0x7fffffff | 0), 0x7fffffff, 0x7fffffff);

    REG_PWR_Double_Check(0x102a0004, 0x0, (0x55555555 & 0x7fffffff | 0), 0x55555555, 0x7fffffff);

    REG_PWR_Double_Check(0x102a0004, 0x0, (0xAAAAAAAA & 0x7fffffff | 0), 0x2aaaaaaa, 0x7fffffff);

    /*testing for  PDMCFG: addr=0x102a0008*/
    /*
    field_name: reserved                 field_range: 31:12            field_access: ro  
    field_name: dlym1                    field_range: 11:9             field_access: rw  
    field_name: dlym2                    field_range: 8:6              field_access: rw  
    field_name: dlym3                    field_range: 5:3              field_access: rw  
    field_name: dlym4                    field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0008, 0x0, (0x00000000 & 0xfff | 0), 0x0, 0xfff);

    REG_PWR_Double_Check(0x102a0008, 0x0, (0xFFFFFFFF & 0xfff | 0), 0xfff, 0xfff);

    REG_PWR_Double_Check(0x102a0008, 0x0, (0x55555555 & 0xfff | 0), 0x555, 0xfff);

    REG_PWR_Double_Check(0x102a0008, 0x0, (0xAAAAAAAA & 0xfff | 0), 0xaaa, 0xfff);

    /*testing for  AUDIOCTRL: addr=0x102a000c*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: copy_mono                field_range: 22:22            field_access: rw  
    field_name: ckpol                    field_range: 21:21            field_access: rw  
    field_name: portn                    field_range: 20:17            field_access: rw  
    field_name: rest_of_frl              field_range: 16:11            field_access: rw  
    field_name: prtcfg                   field_range: 10:9             field_access: rw  
    field_name: mode                     field_range: 8:7              field_access: rw  
    field_name: syncout                  field_range: 6:6              field_access: rw  
    field_name: syncin                   field_range: 5:4              field_access: rw  
    field_name: syncen                   field_range: 3:2              field_access: rw  
    field_name: mono                     field_range: 1:1              field_access: rw  
    field_name: saien                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a000c, 0x0, (0x00000000 & 0x7ffffe | 0), 0x0, 0x7ffffe);

    REG_PWR_Double_Check(0x102a000c, 0x0, (0xFFFFFFFF & 0x7ffffe | 0), 0x7ffffe, 0x7ffffe);

    REG_PWR_Double_Check(0x102a000c, 0x0, (0x55555555 & 0x7ffffe | 0), 0x555554, 0x7ffffe);

    REG_PWR_Double_Check(0x102a000c, 0x0, (0xAAAAAAAA & 0x7ffffe | 0), 0x2aaaaa, 0x7ffffe);

    /*testing for  FIFOCTRL: addr=0x102a0010*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: fth                      field_range: 4:2              field_access: rw  
    field_name: dmaen                    field_range: 1:1              field_access: rw  
    field_name: fflush                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0010, 0x0, (0x00000000 & 0x1e | 0), 0x0, 0x1e);

    REG_PWR_Double_Check(0x102a0010, 0x0, (0xFFFFFFFF & 0x1e | 0), 0x1e, 0x1e);

    REG_PWR_Double_Check(0x102a0010, 0x0, (0x55555555 & 0x1e | 0), 0x14, 0x1e);

    REG_PWR_Double_Check(0x102a0010, 0x0, (0xAAAAAAAA & 0x1e | 0), 0xa, 0x1e);

    /*testing for  INTR_ENB: addr=0x102a001c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: freqie                   field_range: 6:6              field_access: rw  
    field_name: lfsdetie                 field_range: 5:5              field_access: rw  
    field_name: afsdetie                 field_range: 4:4              field_access: rw  
    field_name: cnrdyie                  field_range: 3:3              field_access: rw  
    field_name: wckcfgie                 field_range: 2:2              field_access: rw  
    field_name: mutedetie                field_range: 1:1              field_access: rw  
    field_name: ovrudrie                 field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a001c, 0x0, (0x00000000 & 0x7f | 0), 0x0, 0x7f);

    REG_PWR_Double_Check(0x102a001c, 0x0, (0xFFFFFFFF & 0x7f | 0), 0x7f, 0x7f);

    REG_PWR_Double_Check(0x102a001c, 0x0, (0x55555555 & 0x7f | 0), 0x55, 0x7f);

    REG_PWR_Double_Check(0x102a001c, 0x0, (0xAAAAAAAA & 0x7f | 0), 0x2a, 0x7f);

    /*testing for  INT_CLR: addr=0x102a0020*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: clfsdet                  field_range: 5:5              field_access: w1c 
    field_name: cafsdet                  field_range: 4:4              field_access: w1c 
    field_name: ccnrdy                   field_range: 3:3              field_access: w1c 
    field_name: cwckcfg                  field_range: 2:2              field_access: w1c 
    field_name: cmutedet                 field_range: 1:1              field_access: w1c 
    field_name: covrudr                  field_range: 0:0              field_access: w1c 
    */
    REG_PWR_Double_Check(0x102a0020, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x102a0020, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x102a0020, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x102a0020, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  CKCFG: addr=0x102a0024*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: mckdiv                   field_range: 7:2              field_access: rw  
    field_name: nomck                    field_range: 1:1              field_access: rw  
    field_name: osr                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0024, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x102a0024, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x102a0024, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x102a0024, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    delta_mcycle1=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle1;

    /*********************TEST FOR CLOCK DIVISION 36*********************/

    #ifdef MISC_HAS_SAI0_CLK_DIV

    sai0_clk_div(35);

    start_mcycle2=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for  GEN_CFG0: addr=0x102a0000*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: frl                      field_range: 29:22            field_access: rw  
    field_name: fsall                    field_range: 21:14            field_access: rw  
    field_name: fsdef                    field_range: 13:13            field_access: rw  
    field_name: fspol                    field_range: 12:12            field_access: rw  
    field_name: fsoff                    field_range: 11:11            field_access: rw  
    field_name: tris                     field_range: 10:10            field_access: rw  
    field_name: mute                     field_range: 9:9              field_access: rw  
    field_name: muteval                  field_range: 8:8              field_access: rw  
    field_name: mutecnt                  field_range: 7:2              field_access: rw  
    field_name: ckstr                    field_range: 1:1              field_access: rw  
    field_name: lsbfirst                 field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0000, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x102a0000, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x102a0000, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x102a0000, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    /*testing for  GEN_CFG1: addr=0x102a0004*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: frl_gt                   field_range: 30:30            field_access: rw  
    field_name: ds                       field_range: 29:27            field_access: rw  
    field_name: fboff                    field_range: 26:22            field_access: rw  
    field_name: nbslot                   field_range: 21:18            field_access: rw  
    field_name: slotsz                   field_range: 17:16            field_access: rw  
    field_name: sloten                   field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0004, 0x0, (0x00000000 & 0x7fffffff | 0), 0x0, 0x7fffffff);

    REG_PWR_Double_Check(0x102a0004, 0x0, (0xFFFFFFFF & 0x7fffffff | 0), 0x7fffffff, 0x7fffffff);

    REG_PWR_Double_Check(0x102a0004, 0x0, (0x55555555 & 0x7fffffff | 0), 0x55555555, 0x7fffffff);

    REG_PWR_Double_Check(0x102a0004, 0x0, (0xAAAAAAAA & 0x7fffffff | 0), 0x2aaaaaaa, 0x7fffffff);

    /*testing for  PDMCFG: addr=0x102a0008*/
    /*
    field_name: reserved                 field_range: 31:12            field_access: ro  
    field_name: dlym1                    field_range: 11:9             field_access: rw  
    field_name: dlym2                    field_range: 8:6              field_access: rw  
    field_name: dlym3                    field_range: 5:3              field_access: rw  
    field_name: dlym4                    field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0008, 0x0, (0x00000000 & 0xfff | 0), 0x0, 0xfff);

    REG_PWR_Double_Check(0x102a0008, 0x0, (0xFFFFFFFF & 0xfff | 0), 0xfff, 0xfff);

    REG_PWR_Double_Check(0x102a0008, 0x0, (0x55555555 & 0xfff | 0), 0x555, 0xfff);

    REG_PWR_Double_Check(0x102a0008, 0x0, (0xAAAAAAAA & 0xfff | 0), 0xaaa, 0xfff);

    /*testing for  AUDIOCTRL: addr=0x102a000c*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: copy_mono                field_range: 22:22            field_access: rw  
    field_name: ckpol                    field_range: 21:21            field_access: rw  
    field_name: portn                    field_range: 20:17            field_access: rw  
    field_name: rest_of_frl              field_range: 16:11            field_access: rw  
    field_name: prtcfg                   field_range: 10:9             field_access: rw  
    field_name: mode                     field_range: 8:7              field_access: rw  
    field_name: syncout                  field_range: 6:6              field_access: rw  
    field_name: syncin                   field_range: 5:4              field_access: rw  
    field_name: syncen                   field_range: 3:2              field_access: rw  
    field_name: mono                     field_range: 1:1              field_access: rw  
    field_name: saien                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a000c, 0x0, (0x00000000 & 0x7ffffe | 0), 0x0, 0x7ffffe);

    REG_PWR_Double_Check(0x102a000c, 0x0, (0xFFFFFFFF & 0x7ffffe | 0), 0x7ffffe, 0x7ffffe);

    REG_PWR_Double_Check(0x102a000c, 0x0, (0x55555555 & 0x7ffffe | 0), 0x555554, 0x7ffffe);

    REG_PWR_Double_Check(0x102a000c, 0x0, (0xAAAAAAAA & 0x7ffffe | 0), 0x2aaaaa, 0x7ffffe);

    /*testing for  FIFOCTRL: addr=0x102a0010*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: fth                      field_range: 4:2              field_access: rw  
    field_name: dmaen                    field_range: 1:1              field_access: rw  
    field_name: fflush                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0010, 0x0, (0x00000000 & 0x1e | 0), 0x0, 0x1e);

    REG_PWR_Double_Check(0x102a0010, 0x0, (0xFFFFFFFF & 0x1e | 0), 0x1e, 0x1e);

    REG_PWR_Double_Check(0x102a0010, 0x0, (0x55555555 & 0x1e | 0), 0x14, 0x1e);

    REG_PWR_Double_Check(0x102a0010, 0x0, (0xAAAAAAAA & 0x1e | 0), 0xa, 0x1e);

    /*testing for  INTR_ENB: addr=0x102a001c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: freqie                   field_range: 6:6              field_access: rw  
    field_name: lfsdetie                 field_range: 5:5              field_access: rw  
    field_name: afsdetie                 field_range: 4:4              field_access: rw  
    field_name: cnrdyie                  field_range: 3:3              field_access: rw  
    field_name: wckcfgie                 field_range: 2:2              field_access: rw  
    field_name: mutedetie                field_range: 1:1              field_access: rw  
    field_name: ovrudrie                 field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a001c, 0x0, (0x00000000 & 0x7f | 0), 0x0, 0x7f);

    REG_PWR_Double_Check(0x102a001c, 0x0, (0xFFFFFFFF & 0x7f | 0), 0x7f, 0x7f);

    REG_PWR_Double_Check(0x102a001c, 0x0, (0x55555555 & 0x7f | 0), 0x55, 0x7f);

    REG_PWR_Double_Check(0x102a001c, 0x0, (0xAAAAAAAA & 0x7f | 0), 0x2a, 0x7f);

    /*testing for  INT_CLR: addr=0x102a0020*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: clfsdet                  field_range: 5:5              field_access: w1c 
    field_name: cafsdet                  field_range: 4:4              field_access: w1c 
    field_name: ccnrdy                   field_range: 3:3              field_access: w1c 
    field_name: cwckcfg                  field_range: 2:2              field_access: w1c 
    field_name: cmutedet                 field_range: 1:1              field_access: w1c 
    field_name: covrudr                  field_range: 0:0              field_access: w1c 
    */
    REG_PWR_Double_Check(0x102a0020, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x102a0020, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x102a0020, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x102a0020, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  CKCFG: addr=0x102a0024*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: mckdiv                   field_range: 7:2              field_access: rw  
    field_name: nomck                    field_range: 1:1              field_access: rw  
    field_name: osr                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x102a0024, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x102a0024, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x102a0024, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x102a0024, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    delta_mcycle2=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle2;

    sai0_clk_div(0);

    #endif

    /*********************TEST FOR CLOCK DISABLE*********************/

    #ifndef __HAS_SCRATCHPAD_MODE 
        #if defined(__ICACHE_PRESENT) && __ICACHE_PRESENT == 1
            EnableICache();
        #endif
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
        EnableDCache();
    #endif
    __RV_CSR_SET(CSR_MMISC_CTL,MMISC_CTL_BPU);
    #ifdef MISC_HAS_SAI0_HAS_CLK

    sai0_clk_en(DISABLE);

    /*testing for  GEN_CFG0: addr=0x102a0000*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: frl                      field_range: 29:22            field_access: rw  
    field_name: fsall                    field_range: 21:14            field_access: rw  
    field_name: fsdef                    field_range: 13:13            field_access: rw  
    field_name: fspol                    field_range: 12:12            field_access: rw  
    field_name: fsoff                    field_range: 11:11            field_access: rw  
    field_name: tris                     field_range: 10:10            field_access: rw  
    field_name: mute                     field_range: 9:9              field_access: rw  
    field_name: muteval                  field_range: 8:8              field_access: rw  
    field_name: mutecnt                  field_range: 7:2              field_access: rw  
    field_name: ckstr                    field_range: 1:1              field_access: rw  
    field_name: lsbfirst                 field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0000);

    /*testing for  GEN_CFG1: addr=0x102a0004*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: frl_gt                   field_range: 30:30            field_access: rw  
    field_name: ds                       field_range: 29:27            field_access: rw  
    field_name: fboff                    field_range: 26:22            field_access: rw  
    field_name: nbslot                   field_range: 21:18            field_access: rw  
    field_name: slotsz                   field_range: 17:16            field_access: rw  
    field_name: sloten                   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0004);

    /*testing for  PDMCFG: addr=0x102a0008*/
    /*
    field_name: reserved                 field_range: 31:12            field_access: ro  
    field_name: dlym1                    field_range: 11:9             field_access: rw  
    field_name: dlym2                    field_range: 8:6              field_access: rw  
    field_name: dlym3                    field_range: 5:3              field_access: rw  
    field_name: dlym4                    field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0008);

    /*testing for  AUDIOCTRL: addr=0x102a000c*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: copy_mono                field_range: 22:22            field_access: rw  
    field_name: ckpol                    field_range: 21:21            field_access: rw  
    field_name: portn                    field_range: 20:17            field_access: rw  
    field_name: rest_of_frl              field_range: 16:11            field_access: rw  
    field_name: prtcfg                   field_range: 10:9             field_access: rw  
    field_name: mode                     field_range: 8:7              field_access: rw  
    field_name: syncout                  field_range: 6:6              field_access: rw  
    field_name: syncin                   field_range: 5:4              field_access: rw  
    field_name: syncen                   field_range: 3:2              field_access: rw  
    field_name: mono                     field_range: 1:1              field_access: rw  
    field_name: saien                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a000c);

    /*testing for  FIFOCTRL: addr=0x102a0010*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: fth                      field_range: 4:2              field_access: rw  
    field_name: dmaen                    field_range: 1:1              field_access: rw  
    field_name: fflush                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0010);

    /*testing for  INTR_ENB: addr=0x102a001c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: freqie                   field_range: 6:6              field_access: rw  
    field_name: lfsdetie                 field_range: 5:5              field_access: rw  
    field_name: afsdetie                 field_range: 4:4              field_access: rw  
    field_name: cnrdyie                  field_range: 3:3              field_access: rw  
    field_name: wckcfgie                 field_range: 2:2              field_access: rw  
    field_name: mutedetie                field_range: 1:1              field_access: rw  
    field_name: ovrudrie                 field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a001c);

    /*testing for  INT_CLR: addr=0x102a0020*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: clfsdet                  field_range: 5:5              field_access: w1c 
    field_name: cafsdet                  field_range: 4:4              field_access: w1c 
    field_name: ccnrdy                   field_range: 3:3              field_access: w1c 
    field_name: cwckcfg                  field_range: 2:2              field_access: w1c 
    field_name: cmutedet                 field_range: 1:1              field_access: w1c 
    field_name: covrudr                  field_range: 0:0              field_access: w1c 
    */
    REG_CLK_DIS_CHECK(0x102a0020);

    /*testing for  CKCFG: addr=0x102a0024*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: mckdiv                   field_range: 7:2              field_access: rw  
    field_name: nomck                    field_range: 1:1              field_access: rw  
    field_name: osr                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0024);

    sai0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR CLOCK RESET*********************/

    #ifdef MISC_HAS_SAI0_RST

    sai0_set_rst(DISABLE);

    /*testing for  GEN_CFG0: addr=0x102a0000*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: frl                      field_range: 29:22            field_access: rw  
    field_name: fsall                    field_range: 21:14            field_access: rw  
    field_name: fsdef                    field_range: 13:13            field_access: rw  
    field_name: fspol                    field_range: 12:12            field_access: rw  
    field_name: fsoff                    field_range: 11:11            field_access: rw  
    field_name: tris                     field_range: 10:10            field_access: rw  
    field_name: mute                     field_range: 9:9              field_access: rw  
    field_name: muteval                  field_range: 8:8              field_access: rw  
    field_name: mutecnt                  field_range: 7:2              field_access: rw  
    field_name: ckstr                    field_range: 1:1              field_access: rw  
    field_name: lsbfirst                 field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0000);

    /*testing for  GEN_CFG1: addr=0x102a0004*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: frl_gt                   field_range: 30:30            field_access: rw  
    field_name: ds                       field_range: 29:27            field_access: rw  
    field_name: fboff                    field_range: 26:22            field_access: rw  
    field_name: nbslot                   field_range: 21:18            field_access: rw  
    field_name: slotsz                   field_range: 17:16            field_access: rw  
    field_name: sloten                   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0004);

    /*testing for  PDMCFG: addr=0x102a0008*/
    /*
    field_name: reserved                 field_range: 31:12            field_access: ro  
    field_name: dlym1                    field_range: 11:9             field_access: rw  
    field_name: dlym2                    field_range: 8:6              field_access: rw  
    field_name: dlym3                    field_range: 5:3              field_access: rw  
    field_name: dlym4                    field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0008);

    /*testing for  AUDIOCTRL: addr=0x102a000c*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: copy_mono                field_range: 22:22            field_access: rw  
    field_name: ckpol                    field_range: 21:21            field_access: rw  
    field_name: portn                    field_range: 20:17            field_access: rw  
    field_name: rest_of_frl              field_range: 16:11            field_access: rw  
    field_name: prtcfg                   field_range: 10:9             field_access: rw  
    field_name: mode                     field_range: 8:7              field_access: rw  
    field_name: syncout                  field_range: 6:6              field_access: rw  
    field_name: syncin                   field_range: 5:4              field_access: rw  
    field_name: syncen                   field_range: 3:2              field_access: rw  
    field_name: mono                     field_range: 1:1              field_access: rw  
    field_name: saien                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a000c);

    /*testing for  FIFOCTRL: addr=0x102a0010*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: fth                      field_range: 4:2              field_access: rw  
    field_name: dmaen                    field_range: 1:1              field_access: rw  
    field_name: fflush                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0010);

    /*testing for  INTR_ENB: addr=0x102a001c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: freqie                   field_range: 6:6              field_access: rw  
    field_name: lfsdetie                 field_range: 5:5              field_access: rw  
    field_name: afsdetie                 field_range: 4:4              field_access: rw  
    field_name: cnrdyie                  field_range: 3:3              field_access: rw  
    field_name: wckcfgie                 field_range: 2:2              field_access: rw  
    field_name: mutedetie                field_range: 1:1              field_access: rw  
    field_name: ovrudrie                 field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a001c);

    /*testing for  INT_CLR: addr=0x102a0020*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: clfsdet                  field_range: 5:5              field_access: w1c 
    field_name: cafsdet                  field_range: 4:4              field_access: w1c 
    field_name: ccnrdy                   field_range: 3:3              field_access: w1c 
    field_name: cwckcfg                  field_range: 2:2              field_access: w1c 
    field_name: cmutedet                 field_range: 1:1              field_access: w1c 
    field_name: covrudr                  field_range: 0:0              field_access: w1c 
    */
    REG_CLK_DIS_CHECK(0x102a0020);

    /*testing for  CKCFG: addr=0x102a0024*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: mckdiv                   field_range: 7:2              field_access: rw  
    field_name: nomck                    field_range: 1:1              field_access: rw  
    field_name: osr                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x102a0024);

    sai0_set_rst(ENABLE);

    /*testing for  GEN_CFG0: addr=0x102a0000*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: frl                      field_range: 29:22            field_access: rw  
    field_name: fsall                    field_range: 21:14            field_access: rw  
    field_name: fsdef                    field_range: 13:13            field_access: rw  
    field_name: fspol                    field_range: 12:12            field_access: rw  
    field_name: fsoff                    field_range: 11:11            field_access: rw  
    field_name: tris                     field_range: 10:10            field_access: rw  
    field_name: mute                     field_range: 9:9              field_access: rw  
    field_name: muteval                  field_range: 8:8              field_access: rw  
    field_name: mutecnt                  field_range: 7:2              field_access: rw  
    field_name: ckstr                    field_range: 1:1              field_access: rw  
    field_name: lsbfirst                 field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0000,0x0);

    /*testing for  GEN_CFG1: addr=0x102a0004*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: frl_gt                   field_range: 30:30            field_access: rw  
    field_name: ds                       field_range: 29:27            field_access: rw  
    field_name: fboff                    field_range: 26:22            field_access: rw  
    field_name: nbslot                   field_range: 21:18            field_access: rw  
    field_name: slotsz                   field_range: 17:16            field_access: rw  
    field_name: sloten                   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0004,0x0);

    /*testing for  PDMCFG: addr=0x102a0008*/
    /*
    field_name: reserved                 field_range: 31:12            field_access: ro  
    field_name: dlym1                    field_range: 11:9             field_access: rw  
    field_name: dlym2                    field_range: 8:6              field_access: rw  
    field_name: dlym3                    field_range: 5:3              field_access: rw  
    field_name: dlym4                    field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0008,0x0);

    /*testing for  AUDIOCTRL: addr=0x102a000c*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: copy_mono                field_range: 22:22            field_access: rw  
    field_name: ckpol                    field_range: 21:21            field_access: rw  
    field_name: portn                    field_range: 20:17            field_access: rw  
    field_name: rest_of_frl              field_range: 16:11            field_access: rw  
    field_name: prtcfg                   field_range: 10:9             field_access: rw  
    field_name: mode                     field_range: 8:7              field_access: rw  
    field_name: syncout                  field_range: 6:6              field_access: rw  
    field_name: syncin                   field_range: 5:4              field_access: rw  
    field_name: syncen                   field_range: 3:2              field_access: rw  
    field_name: mono                     field_range: 1:1              field_access: rw  
    field_name: saien                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a000c,0x0);

    /*testing for  FIFOCTRL: addr=0x102a0010*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: fth                      field_range: 4:2              field_access: rw  
    field_name: dmaen                    field_range: 1:1              field_access: rw  
    field_name: fflush                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0010,0x0);

    /*testing for  INTR_ENB: addr=0x102a001c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: freqie                   field_range: 6:6              field_access: rw  
    field_name: lfsdetie                 field_range: 5:5              field_access: rw  
    field_name: afsdetie                 field_range: 4:4              field_access: rw  
    field_name: cnrdyie                  field_range: 3:3              field_access: rw  
    field_name: wckcfgie                 field_range: 2:2              field_access: rw  
    field_name: mutedetie                field_range: 1:1              field_access: rw  
    field_name: ovrudrie                 field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a001c,0x0);

    /*testing for  INT_CLR: addr=0x102a0020*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: clfsdet                  field_range: 5:5              field_access: w1c 
    field_name: cafsdet                  field_range: 4:4              field_access: w1c 
    field_name: ccnrdy                   field_range: 3:3              field_access: w1c 
    field_name: cwckcfg                  field_range: 2:2              field_access: w1c 
    field_name: cmutedet                 field_range: 1:1              field_access: w1c 
    field_name: covrudr                  field_range: 0:0              field_access: w1c 
    */
    REG_DefVal_CHECK(0x102a0020,0x0);

    /*testing for  CKCFG: addr=0x102a0024*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: mckdiv                   field_range: 7:2              field_access: rw  
    field_name: nomck                    field_range: 1:1              field_access: rw  
    field_name: osr                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x102a0024,0x0);

    #endif

    #ifdef MISC_HAS_SAI0_CLK_DIV

    #if defined(__ICACHE_PRESENT) && __ICACHE_PRESENT == 1
        DisableICache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
        DisableDCache();
    #endif
    if(delta_mcycle1<delta_mcycle2)

        {state0=1;}

    if(Index > 0||state0==0){debug("reg test fail\r\n"); simulation_fail();} else{ debug("reg test pass\r\n");  simulation_pass();}

    #else

    if(Index > 0){debug("reg test fail\r\n"); simulation_fail();} else{ debug("reg test pass\r\n");  simulation_pass();}

    #endif

}
