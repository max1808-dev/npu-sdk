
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
    #ifdef MISC_HAS_G2D0_HAS_CLK

        g2d0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR POR DEVAL *********************/

    /*testing for  CTL: addr=0x10070000*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: pfcm                     field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: wcfie                    field_range: 13:13            field_access: rw  
    field_name: llfie                    field_range: 12:12            field_access: rw  
    field_name: lacie                    field_range: 11:11            field_access: rw  
    field_name: tlmie                    field_range: 10:10            field_access: rw  
    field_name: ftfie                    field_range: 9:9              field_access: rw  
    field_name: taeie                    field_range: 8:8              field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: tst                      field_range: 2:2              field_access: rw  
    field_name: thu                      field_range: 1:1              field_access: rw  
    field_name: ten                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070000,0x0);

    /*testing for EWR FMADDR: addr=0x1007000c*/
    /*
    field_name: fmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007000c,0x0);

    /*testing for  FLOFF: addr=0x10070014*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: floff                    field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070014,0x0);

    /*testing for EWR BMADDR: addr=0x10070018*/
    /*
    field_name: bmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070018,0x0);

    /*testing for  BLOFF: addr=0x10070020*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: bloff                    field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070020,0x0);

    /*testing for  FPCTL: addr=0x10070024*/
    /*
    field_name: fpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: favca                    field_range: 17:16            field_access: rw  
    field_name: fcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: fllen                    field_range: 5:5              field_access: rw  
    field_name: flpf                     field_range: 4:4              field_access: rw  
    field_name: fpf                      field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070024,0x0);

    /*testing for  FPV: addr=0x10070028*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: fpdrv                    field_range: 23:16            field_access: rw  
    field_name: fpdgv                    field_range: 15:8             field_access: rw  
    field_name: fpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070028,0x0);

    /*testing for  BPCTL: addr=0x1007002c*/
    /*
    field_name: bpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: bavca                    field_range: 17:16            field_access: rw  
    field_name: bcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: bllen                    field_range: 5:5              field_access: rw  
    field_name: blpf                     field_range: 4:4              field_access: rw  
    field_name: bpf                      field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1007002c,0x0);

    /*testing for  BPV: addr=0x10070030*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bpdrv                    field_range: 23:16            field_access: rw  
    field_name: bpdgv                    field_range: 15:8             field_access: rw  
    field_name: bpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070030,0x0);

    /*testing for EWR FLMADDR: addr=0x10070034*/
    /*
    field_name: flmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070034,0x0);

    /*testing for EWR BLMADDR: addr=0x1007003c*/
    /*
    field_name: blmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007003c,0x0);

    /*testing for  DPCTL: addr=0x10070044*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: dpf                      field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070044,0x0);

    /*testing for EWR DPV: addr=0x10070048*/
    /*
    field_name: dpdav                    field_range: 31:24            field_access: rw  
    field_name: dpdrv                    field_range: 23:16            field_access: rw  
    field_name: dpdgv                    field_range: 15:8             field_access: rw  
    field_name: dpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070048,0x0);

    /*testing for EWR DMADDR: addr=0x1007004c*/
    /*
    field_name: dmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007004c,0x0);

    /*testing for  DLOFF: addr=0x10070054*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: dloff                    field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070054,0x0);

    /*testing for  IMS: addr=0x10070058*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: width                    field_range: 29:16            field_access: rw  
    field_name: height                   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070058,0x0);

    /*testing for  LM: addr=0x1007005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: lm                       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007005c,0x0);

    /*testing for  MIRMOD: addr=0x10070064*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: mirmod                   field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070064,0x0);

    /*testing for  CWCTL0: addr=0x10070068*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x0                    field_range: 30:17            field_access: rw  
    field_name: cw_y0                    field_range: 16:1             field_access: rw  
    field_name: reserved                 field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10070068,0x0);

    /*testing for  CWCTL1: addr=0x1007006c*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x1                    field_range: 30:17            field_access: rw  
    field_name: cw_y1                    field_range: 16:1             field_access: rw  
    field_name: cwen                     field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1007006c,0x0);

    /*testing for  SAMCTL: addr=0x10070070*/
    /*
    field_name: reserved                 field_range: 31:9             field_access: ro  
    field_name: samx                     field_range: 8:5              field_access: rw  
    field_name: samy                     field_range: 4:1              field_access: rw  
    field_name: samen                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070070,0x0);

    /*testing for  RGB: addr=0x10070074*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: out_rgb                  field_range: 1:1              field_access: rw  
    field_name: in_rgb                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070074,0x0);

    /*testing for RO VER: addr=0x10070080*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10070080,0x10101);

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

    /*testing for  CTL: addr=0x10070000*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: pfcm                     field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: wcfie                    field_range: 13:13            field_access: rw  
    field_name: llfie                    field_range: 12:12            field_access: rw  
    field_name: lacie                    field_range: 11:11            field_access: rw  
    field_name: tlmie                    field_range: 10:10            field_access: rw  
    field_name: ftfie                    field_range: 9:9              field_access: rw  
    field_name: taeie                    field_range: 8:8              field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: tst                      field_range: 2:2              field_access: rw  
    field_name: thu                      field_range: 1:1              field_access: rw  
    field_name: ten                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070000, 0x0, (0x00000000 & 0x33f00 | 0), 0x0, 0x33f00);

    REG_PWR_Double_Check(0x10070000, 0x0, (0xFFFFFFFF & 0x33f00 | 0), 0x33f00, 0x33f00);

    REG_PWR_Double_Check(0x10070000, 0x0, (0x55555555 & 0x33f00 | 0), 0x11500, 0x33f00);

    REG_PWR_Double_Check(0x10070000, 0x0, (0xAAAAAAAA & 0x33f00 | 0), 0x22a00, 0x33f00);

    /*testing for EWR FMADDR: addr=0x1007000c*/
    /*
    field_name: fmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1007000c, 0x0);

    /*testing for  FLOFF: addr=0x10070014*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: floff                    field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070014, 0x0, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10070014, 0x0, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10070014, 0x0, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10070014, 0x0, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for EWR BMADDR: addr=0x10070018*/
    /*
    field_name: bmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10070018, 0x0);

    /*testing for  BLOFF: addr=0x10070020*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: bloff                    field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070020, 0x0, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10070020, 0x0, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10070020, 0x0, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10070020, 0x0, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for  FPCTL: addr=0x10070024*/
    /*
    field_name: fpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: favca                    field_range: 17:16            field_access: rw  
    field_name: fcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: fllen                    field_range: 5:5              field_access: rw  
    field_name: flpf                     field_range: 4:4              field_access: rw  
    field_name: fpf                      field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070024, 0x0, (0x00000000 & 0xff03ff1f | 0), 0x0, 0xff03ff1f);

    REG_PWR_Double_Check(0x10070024, 0x0, (0xFFFFFFFF & 0xff03ff1f | 0), 0xff03ff1f, 0xff03ff1f);

    REG_PWR_Double_Check(0x10070024, 0x0, (0x55555555 & 0xff03ff1f | 0), 0x55015515, 0xff03ff1f);

    REG_PWR_Double_Check(0x10070024, 0x0, (0xAAAAAAAA & 0xff03ff1f | 0), 0xaa02aa0a, 0xff03ff1f);

    /*testing for  FPV: addr=0x10070028*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: fpdrv                    field_range: 23:16            field_access: rw  
    field_name: fpdgv                    field_range: 15:8             field_access: rw  
    field_name: fpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070028, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10070028, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10070028, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10070028, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  BPCTL: addr=0x1007002c*/
    /*
    field_name: bpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: bavca                    field_range: 17:16            field_access: rw  
    field_name: bcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: bllen                    field_range: 5:5              field_access: rw  
    field_name: blpf                     field_range: 4:4              field_access: rw  
    field_name: bpf                      field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1007002c, 0x0, (0x00000000 & 0xff03ff1f | 0), 0x0, 0xff03ff1f);

    REG_PWR_Double_Check(0x1007002c, 0x0, (0xFFFFFFFF & 0xff03ff1f | 0), 0xff03ff1f, 0xff03ff1f);

    REG_PWR_Double_Check(0x1007002c, 0x0, (0x55555555 & 0xff03ff1f | 0), 0x55015515, 0xff03ff1f);

    REG_PWR_Double_Check(0x1007002c, 0x0, (0xAAAAAAAA & 0xff03ff1f | 0), 0xaa02aa0a, 0xff03ff1f);

    /*testing for  BPV: addr=0x10070030*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bpdrv                    field_range: 23:16            field_access: rw  
    field_name: bpdgv                    field_range: 15:8             field_access: rw  
    field_name: bpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070030, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10070030, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10070030, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10070030, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for EWR FLMADDR: addr=0x10070034*/
    /*
    field_name: flmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10070034, 0x0);

    /*testing for EWR BLMADDR: addr=0x1007003c*/
    /*
    field_name: blmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1007003c, 0x0);

    /*testing for  DPCTL: addr=0x10070044*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: dpf                      field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070044, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x10070044, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x10070044, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x10070044, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for EWR DPV: addr=0x10070048*/
    /*
    field_name: dpdav                    field_range: 31:24            field_access: rw  
    field_name: dpdrv                    field_range: 23:16            field_access: rw  
    field_name: dpdgv                    field_range: 15:8             field_access: rw  
    field_name: dpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10070048, 0x0);

    /*testing for EWR DMADDR: addr=0x1007004c*/
    /*
    field_name: dmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1007004c, 0x0);

    /*testing for  DLOFF: addr=0x10070054*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: dloff                    field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070054, 0x0, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10070054, 0x0, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10070054, 0x0, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10070054, 0x0, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for  IMS: addr=0x10070058*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: width                    field_range: 29:16            field_access: rw  
    field_name: height                   field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070058, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x10070058, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x10070058, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x10070058, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    /*testing for  LM: addr=0x1007005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: lm                       field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1007005c, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x1007005c, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x1007005c, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x1007005c, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  MIRMOD: addr=0x10070064*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: mirmod                   field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070064, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x10070064, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x10070064, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x10070064, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for  CWCTL0: addr=0x10070068*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x0                    field_range: 30:17            field_access: rw  
    field_name: cw_y0                    field_range: 16:1             field_access: rw  
    field_name: reserved                 field_range: 0:0              field_access: ro  
    */
    REG_PWR_Double_Check(0x10070068, 0x0, (0x00000000 & 0x7ffffffe | 0), 0x0, 0x7ffffffe);

    REG_PWR_Double_Check(0x10070068, 0x0, (0xFFFFFFFF & 0x7ffffffe | 0), 0x7ffffffe, 0x7ffffffe);

    REG_PWR_Double_Check(0x10070068, 0x0, (0x55555555 & 0x7ffffffe | 0), 0x55555554, 0x7ffffffe);

    REG_PWR_Double_Check(0x10070068, 0x0, (0xAAAAAAAA & 0x7ffffffe | 0), 0x2aaaaaaa, 0x7ffffffe);

    /*testing for  CWCTL1: addr=0x1007006c*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x1                    field_range: 30:17            field_access: rw  
    field_name: cw_y1                    field_range: 16:1             field_access: rw  
    field_name: cwen                     field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1007006c, 0x0, (0x00000000 & 0x7fffffff | 0), 0x0, 0x7fffffff);

    REG_PWR_Double_Check(0x1007006c, 0x0, (0xFFFFFFFF & 0x7fffffff | 0), 0x7fffffff, 0x7fffffff);

    REG_PWR_Double_Check(0x1007006c, 0x0, (0x55555555 & 0x7fffffff | 0), 0x55555555, 0x7fffffff);

    REG_PWR_Double_Check(0x1007006c, 0x0, (0xAAAAAAAA & 0x7fffffff | 0), 0x2aaaaaaa, 0x7fffffff);

    /*testing for  SAMCTL: addr=0x10070070*/
    /*
    field_name: reserved                 field_range: 31:9             field_access: ro  
    field_name: samx                     field_range: 8:5              field_access: rw  
    field_name: samy                     field_range: 4:1              field_access: rw  
    field_name: samen                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070070, 0x0, (0x00000000 & 0x1ff | 0), 0x0, 0x1ff);

    REG_PWR_Double_Check(0x10070070, 0x0, (0xFFFFFFFF & 0x1ff | 0), 0x1ff, 0x1ff);

    REG_PWR_Double_Check(0x10070070, 0x0, (0x55555555 & 0x1ff | 0), 0x155, 0x1ff);

    REG_PWR_Double_Check(0x10070070, 0x0, (0xAAAAAAAA & 0x1ff | 0), 0xaa, 0x1ff);

    /*testing for  RGB: addr=0x10070074*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: out_rgb                  field_range: 1:1              field_access: rw  
    field_name: in_rgb                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070074, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x10070074, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x10070074, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x10070074, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for RO VER: addr=0x10070080*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10070080, 0x10101, 0xFFFFFFFF);

    delta_mcycle1=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle1;

    /*********************TEST FOR CLOCK DIVISION 36*********************/

    #ifdef MISC_HAS_G2D0_CLK_DIV

    g2d0_clk_div(35);

    start_mcycle2=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for  CTL: addr=0x10070000*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: pfcm                     field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: wcfie                    field_range: 13:13            field_access: rw  
    field_name: llfie                    field_range: 12:12            field_access: rw  
    field_name: lacie                    field_range: 11:11            field_access: rw  
    field_name: tlmie                    field_range: 10:10            field_access: rw  
    field_name: ftfie                    field_range: 9:9              field_access: rw  
    field_name: taeie                    field_range: 8:8              field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: tst                      field_range: 2:2              field_access: rw  
    field_name: thu                      field_range: 1:1              field_access: rw  
    field_name: ten                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070000, 0x0, (0x00000000 & 0x33f00 | 0), 0x0, 0x33f00);

    REG_PWR_Double_Check(0x10070000, 0x0, (0xFFFFFFFF & 0x33f00 | 0), 0x33f00, 0x33f00);

    REG_PWR_Double_Check(0x10070000, 0x0, (0x55555555 & 0x33f00 | 0), 0x11500, 0x33f00);

    REG_PWR_Double_Check(0x10070000, 0x0, (0xAAAAAAAA & 0x33f00 | 0), 0x22a00, 0x33f00);

    /*testing for EWR FMADDR: addr=0x1007000c*/
    /*
    field_name: fmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1007000c, 0x0);

    /*testing for  FLOFF: addr=0x10070014*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: floff                    field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070014, 0x0, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10070014, 0x0, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10070014, 0x0, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10070014, 0x0, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for EWR BMADDR: addr=0x10070018*/
    /*
    field_name: bmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10070018, 0x0);

    /*testing for  BLOFF: addr=0x10070020*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: bloff                    field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070020, 0x0, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10070020, 0x0, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10070020, 0x0, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10070020, 0x0, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for  FPCTL: addr=0x10070024*/
    /*
    field_name: fpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: favca                    field_range: 17:16            field_access: rw  
    field_name: fcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: fllen                    field_range: 5:5              field_access: rw  
    field_name: flpf                     field_range: 4:4              field_access: rw  
    field_name: fpf                      field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070024, 0x0, (0x00000000 & 0xff03ff1f | 0), 0x0, 0xff03ff1f);

    REG_PWR_Double_Check(0x10070024, 0x0, (0xFFFFFFFF & 0xff03ff1f | 0), 0xff03ff1f, 0xff03ff1f);

    REG_PWR_Double_Check(0x10070024, 0x0, (0x55555555 & 0xff03ff1f | 0), 0x55015515, 0xff03ff1f);

    REG_PWR_Double_Check(0x10070024, 0x0, (0xAAAAAAAA & 0xff03ff1f | 0), 0xaa02aa0a, 0xff03ff1f);

    /*testing for  FPV: addr=0x10070028*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: fpdrv                    field_range: 23:16            field_access: rw  
    field_name: fpdgv                    field_range: 15:8             field_access: rw  
    field_name: fpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070028, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10070028, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10070028, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10070028, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  BPCTL: addr=0x1007002c*/
    /*
    field_name: bpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: bavca                    field_range: 17:16            field_access: rw  
    field_name: bcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: bllen                    field_range: 5:5              field_access: rw  
    field_name: blpf                     field_range: 4:4              field_access: rw  
    field_name: bpf                      field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1007002c, 0x0, (0x00000000 & 0xff03ff1f | 0), 0x0, 0xff03ff1f);

    REG_PWR_Double_Check(0x1007002c, 0x0, (0xFFFFFFFF & 0xff03ff1f | 0), 0xff03ff1f, 0xff03ff1f);

    REG_PWR_Double_Check(0x1007002c, 0x0, (0x55555555 & 0xff03ff1f | 0), 0x55015515, 0xff03ff1f);

    REG_PWR_Double_Check(0x1007002c, 0x0, (0xAAAAAAAA & 0xff03ff1f | 0), 0xaa02aa0a, 0xff03ff1f);

    /*testing for  BPV: addr=0x10070030*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bpdrv                    field_range: 23:16            field_access: rw  
    field_name: bpdgv                    field_range: 15:8             field_access: rw  
    field_name: bpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070030, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10070030, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10070030, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10070030, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for EWR FLMADDR: addr=0x10070034*/
    /*
    field_name: flmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10070034, 0x0);

    /*testing for EWR BLMADDR: addr=0x1007003c*/
    /*
    field_name: blmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1007003c, 0x0);

    /*testing for  DPCTL: addr=0x10070044*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: dpf                      field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070044, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x10070044, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x10070044, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x10070044, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for EWR DPV: addr=0x10070048*/
    /*
    field_name: dpdav                    field_range: 31:24            field_access: rw  
    field_name: dpdrv                    field_range: 23:16            field_access: rw  
    field_name: dpdgv                    field_range: 15:8             field_access: rw  
    field_name: dpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10070048, 0x0);

    /*testing for EWR DMADDR: addr=0x1007004c*/
    /*
    field_name: dmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1007004c, 0x0);

    /*testing for  DLOFF: addr=0x10070054*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: dloff                    field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070054, 0x0, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10070054, 0x0, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10070054, 0x0, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10070054, 0x0, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for  IMS: addr=0x10070058*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: width                    field_range: 29:16            field_access: rw  
    field_name: height                   field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10070058, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x10070058, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x10070058, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x10070058, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    /*testing for  LM: addr=0x1007005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: lm                       field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1007005c, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x1007005c, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x1007005c, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x1007005c, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  MIRMOD: addr=0x10070064*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: mirmod                   field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070064, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x10070064, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x10070064, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x10070064, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for  CWCTL0: addr=0x10070068*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x0                    field_range: 30:17            field_access: rw  
    field_name: cw_y0                    field_range: 16:1             field_access: rw  
    field_name: reserved                 field_range: 0:0              field_access: ro  
    */
    REG_PWR_Double_Check(0x10070068, 0x0, (0x00000000 & 0x7ffffffe | 0), 0x0, 0x7ffffffe);

    REG_PWR_Double_Check(0x10070068, 0x0, (0xFFFFFFFF & 0x7ffffffe | 0), 0x7ffffffe, 0x7ffffffe);

    REG_PWR_Double_Check(0x10070068, 0x0, (0x55555555 & 0x7ffffffe | 0), 0x55555554, 0x7ffffffe);

    REG_PWR_Double_Check(0x10070068, 0x0, (0xAAAAAAAA & 0x7ffffffe | 0), 0x2aaaaaaa, 0x7ffffffe);

    /*testing for  CWCTL1: addr=0x1007006c*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x1                    field_range: 30:17            field_access: rw  
    field_name: cw_y1                    field_range: 16:1             field_access: rw  
    field_name: cwen                     field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1007006c, 0x0, (0x00000000 & 0x7fffffff | 0), 0x0, 0x7fffffff);

    REG_PWR_Double_Check(0x1007006c, 0x0, (0xFFFFFFFF & 0x7fffffff | 0), 0x7fffffff, 0x7fffffff);

    REG_PWR_Double_Check(0x1007006c, 0x0, (0x55555555 & 0x7fffffff | 0), 0x55555555, 0x7fffffff);

    REG_PWR_Double_Check(0x1007006c, 0x0, (0xAAAAAAAA & 0x7fffffff | 0), 0x2aaaaaaa, 0x7fffffff);

    /*testing for  SAMCTL: addr=0x10070070*/
    /*
    field_name: reserved                 field_range: 31:9             field_access: ro  
    field_name: samx                     field_range: 8:5              field_access: rw  
    field_name: samy                     field_range: 4:1              field_access: rw  
    field_name: samen                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070070, 0x0, (0x00000000 & 0x1ff | 0), 0x0, 0x1ff);

    REG_PWR_Double_Check(0x10070070, 0x0, (0xFFFFFFFF & 0x1ff | 0), 0x1ff, 0x1ff);

    REG_PWR_Double_Check(0x10070070, 0x0, (0x55555555 & 0x1ff | 0), 0x155, 0x1ff);

    REG_PWR_Double_Check(0x10070070, 0x0, (0xAAAAAAAA & 0x1ff | 0), 0xaa, 0x1ff);

    /*testing for  RGB: addr=0x10070074*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: out_rgb                  field_range: 1:1              field_access: rw  
    field_name: in_rgb                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10070074, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x10070074, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x10070074, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x10070074, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for RO VER: addr=0x10070080*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10070080, 0x10101, 0xFFFFFFFF);

    delta_mcycle2=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle2;

    g2d0_clk_div(0);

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
    #ifdef MISC_HAS_G2D0_HAS_CLK

    g2d0_clk_en(DISABLE);

    /*testing for  CTL: addr=0x10070000*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: pfcm                     field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: wcfie                    field_range: 13:13            field_access: rw  
    field_name: llfie                    field_range: 12:12            field_access: rw  
    field_name: lacie                    field_range: 11:11            field_access: rw  
    field_name: tlmie                    field_range: 10:10            field_access: rw  
    field_name: ftfie                    field_range: 9:9              field_access: rw  
    field_name: taeie                    field_range: 8:8              field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: tst                      field_range: 2:2              field_access: rw  
    field_name: thu                      field_range: 1:1              field_access: rw  
    field_name: ten                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070000);

    /*testing for EWR FMADDR: addr=0x1007000c*/
    /*
    field_name: fmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007000c);

    /*testing for  FLOFF: addr=0x10070014*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: floff                    field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070014);

    /*testing for EWR BMADDR: addr=0x10070018*/
    /*
    field_name: bmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070018);

    /*testing for  BLOFF: addr=0x10070020*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: bloff                    field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070020);

    /*testing for  FPCTL: addr=0x10070024*/
    /*
    field_name: fpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: favca                    field_range: 17:16            field_access: rw  
    field_name: fcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: fllen                    field_range: 5:5              field_access: rw  
    field_name: flpf                     field_range: 4:4              field_access: rw  
    field_name: fpf                      field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070024);

    /*testing for  FPV: addr=0x10070028*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: fpdrv                    field_range: 23:16            field_access: rw  
    field_name: fpdgv                    field_range: 15:8             field_access: rw  
    field_name: fpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070028);

    /*testing for  BPCTL: addr=0x1007002c*/
    /*
    field_name: bpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: bavca                    field_range: 17:16            field_access: rw  
    field_name: bcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: bllen                    field_range: 5:5              field_access: rw  
    field_name: blpf                     field_range: 4:4              field_access: rw  
    field_name: bpf                      field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007002c);

    /*testing for  BPV: addr=0x10070030*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bpdrv                    field_range: 23:16            field_access: rw  
    field_name: bpdgv                    field_range: 15:8             field_access: rw  
    field_name: bpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070030);

    /*testing for EWR FLMADDR: addr=0x10070034*/
    /*
    field_name: flmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070034);

    /*testing for EWR BLMADDR: addr=0x1007003c*/
    /*
    field_name: blmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007003c);

    /*testing for  DPCTL: addr=0x10070044*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: dpf                      field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070044);

    /*testing for EWR DPV: addr=0x10070048*/
    /*
    field_name: dpdav                    field_range: 31:24            field_access: rw  
    field_name: dpdrv                    field_range: 23:16            field_access: rw  
    field_name: dpdgv                    field_range: 15:8             field_access: rw  
    field_name: dpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070048);

    /*testing for EWR DMADDR: addr=0x1007004c*/
    /*
    field_name: dmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007004c);

    /*testing for  DLOFF: addr=0x10070054*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: dloff                    field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070054);

    /*testing for  IMS: addr=0x10070058*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: width                    field_range: 29:16            field_access: rw  
    field_name: height                   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070058);

    /*testing for  LM: addr=0x1007005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: lm                       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007005c);

    /*testing for  MIRMOD: addr=0x10070064*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: mirmod                   field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070064);

    /*testing for  CWCTL0: addr=0x10070068*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x0                    field_range: 30:17            field_access: rw  
    field_name: cw_y0                    field_range: 16:1             field_access: rw  
    field_name: reserved                 field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10070068);

    /*testing for  CWCTL1: addr=0x1007006c*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x1                    field_range: 30:17            field_access: rw  
    field_name: cw_y1                    field_range: 16:1             field_access: rw  
    field_name: cwen                     field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007006c);

    /*testing for  SAMCTL: addr=0x10070070*/
    /*
    field_name: reserved                 field_range: 31:9             field_access: ro  
    field_name: samx                     field_range: 8:5              field_access: rw  
    field_name: samy                     field_range: 4:1              field_access: rw  
    field_name: samen                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070070);

    /*testing for  RGB: addr=0x10070074*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: out_rgb                  field_range: 1:1              field_access: rw  
    field_name: in_rgb                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070074);

    /*testing for RO VER: addr=0x10070080*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10070080);

    g2d0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR CLOCK RESET*********************/

    #ifdef MISC_HAS_G2D0_RST

    g2d0_set_rst(DISABLE);

    /*testing for  CTL: addr=0x10070000*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: pfcm                     field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: wcfie                    field_range: 13:13            field_access: rw  
    field_name: llfie                    field_range: 12:12            field_access: rw  
    field_name: lacie                    field_range: 11:11            field_access: rw  
    field_name: tlmie                    field_range: 10:10            field_access: rw  
    field_name: ftfie                    field_range: 9:9              field_access: rw  
    field_name: taeie                    field_range: 8:8              field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: tst                      field_range: 2:2              field_access: rw  
    field_name: thu                      field_range: 1:1              field_access: rw  
    field_name: ten                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070000);

    /*testing for EWR FMADDR: addr=0x1007000c*/
    /*
    field_name: fmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007000c);

    /*testing for  FLOFF: addr=0x10070014*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: floff                    field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070014);

    /*testing for EWR BMADDR: addr=0x10070018*/
    /*
    field_name: bmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070018);

    /*testing for  BLOFF: addr=0x10070020*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: bloff                    field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070020);

    /*testing for  FPCTL: addr=0x10070024*/
    /*
    field_name: fpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: favca                    field_range: 17:16            field_access: rw  
    field_name: fcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: fllen                    field_range: 5:5              field_access: rw  
    field_name: flpf                     field_range: 4:4              field_access: rw  
    field_name: fpf                      field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070024);

    /*testing for  FPV: addr=0x10070028*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: fpdrv                    field_range: 23:16            field_access: rw  
    field_name: fpdgv                    field_range: 15:8             field_access: rw  
    field_name: fpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070028);

    /*testing for  BPCTL: addr=0x1007002c*/
    /*
    field_name: bpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: bavca                    field_range: 17:16            field_access: rw  
    field_name: bcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: bllen                    field_range: 5:5              field_access: rw  
    field_name: blpf                     field_range: 4:4              field_access: rw  
    field_name: bpf                      field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007002c);

    /*testing for  BPV: addr=0x10070030*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bpdrv                    field_range: 23:16            field_access: rw  
    field_name: bpdgv                    field_range: 15:8             field_access: rw  
    field_name: bpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070030);

    /*testing for EWR FLMADDR: addr=0x10070034*/
    /*
    field_name: flmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070034);

    /*testing for EWR BLMADDR: addr=0x1007003c*/
    /*
    field_name: blmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007003c);

    /*testing for  DPCTL: addr=0x10070044*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: dpf                      field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070044);

    /*testing for EWR DPV: addr=0x10070048*/
    /*
    field_name: dpdav                    field_range: 31:24            field_access: rw  
    field_name: dpdrv                    field_range: 23:16            field_access: rw  
    field_name: dpdgv                    field_range: 15:8             field_access: rw  
    field_name: dpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070048);

    /*testing for EWR DMADDR: addr=0x1007004c*/
    /*
    field_name: dmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007004c);

    /*testing for  DLOFF: addr=0x10070054*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: dloff                    field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070054);

    /*testing for  IMS: addr=0x10070058*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: width                    field_range: 29:16            field_access: rw  
    field_name: height                   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070058);

    /*testing for  LM: addr=0x1007005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: lm                       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007005c);

    /*testing for  MIRMOD: addr=0x10070064*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: mirmod                   field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070064);

    /*testing for  CWCTL0: addr=0x10070068*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x0                    field_range: 30:17            field_access: rw  
    field_name: cw_y0                    field_range: 16:1             field_access: rw  
    field_name: reserved                 field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10070068);

    /*testing for  CWCTL1: addr=0x1007006c*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x1                    field_range: 30:17            field_access: rw  
    field_name: cw_y1                    field_range: 16:1             field_access: rw  
    field_name: cwen                     field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1007006c);

    /*testing for  SAMCTL: addr=0x10070070*/
    /*
    field_name: reserved                 field_range: 31:9             field_access: ro  
    field_name: samx                     field_range: 8:5              field_access: rw  
    field_name: samy                     field_range: 4:1              field_access: rw  
    field_name: samen                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070070);

    /*testing for  RGB: addr=0x10070074*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: out_rgb                  field_range: 1:1              field_access: rw  
    field_name: in_rgb                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10070074);

    /*testing for RO VER: addr=0x10070080*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10070080);

    g2d0_set_rst(ENABLE);

    /*testing for  CTL: addr=0x10070000*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: pfcm                     field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: wcfie                    field_range: 13:13            field_access: rw  
    field_name: llfie                    field_range: 12:12            field_access: rw  
    field_name: lacie                    field_range: 11:11            field_access: rw  
    field_name: tlmie                    field_range: 10:10            field_access: rw  
    field_name: ftfie                    field_range: 9:9              field_access: rw  
    field_name: taeie                    field_range: 8:8              field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: tst                      field_range: 2:2              field_access: rw  
    field_name: thu                      field_range: 1:1              field_access: rw  
    field_name: ten                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070000,0x0);

    /*testing for EWR FMADDR: addr=0x1007000c*/
    /*
    field_name: fmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007000c,0x0);

    /*testing for  FLOFF: addr=0x10070014*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: floff                    field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070014,0x0);

    /*testing for EWR BMADDR: addr=0x10070018*/
    /*
    field_name: bmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070018,0x0);

    /*testing for  BLOFF: addr=0x10070020*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: bloff                    field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070020,0x0);

    /*testing for  FPCTL: addr=0x10070024*/
    /*
    field_name: fpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: favca                    field_range: 17:16            field_access: rw  
    field_name: fcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: fllen                    field_range: 5:5              field_access: rw  
    field_name: flpf                     field_range: 4:4              field_access: rw  
    field_name: fpf                      field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070024,0x0);

    /*testing for  FPV: addr=0x10070028*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: fpdrv                    field_range: 23:16            field_access: rw  
    field_name: fpdgv                    field_range: 15:8             field_access: rw  
    field_name: fpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070028,0x0);

    /*testing for  BPCTL: addr=0x1007002c*/
    /*
    field_name: bpdav                    field_range: 31:24            field_access: rw  
    field_name: reserved                 field_range: 23:18            field_access: ro  
    field_name: bavca                    field_range: 17:16            field_access: rw  
    field_name: bcnp                     field_range: 15:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: bllen                    field_range: 5:5              field_access: rw  
    field_name: blpf                     field_range: 4:4              field_access: rw  
    field_name: bpf                      field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1007002c,0x0);

    /*testing for  BPV: addr=0x10070030*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bpdrv                    field_range: 23:16            field_access: rw  
    field_name: bpdgv                    field_range: 15:8             field_access: rw  
    field_name: bpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070030,0x0);

    /*testing for EWR FLMADDR: addr=0x10070034*/
    /*
    field_name: flmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070034,0x0);

    /*testing for EWR BLMADDR: addr=0x1007003c*/
    /*
    field_name: blmaddr                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007003c,0x0);

    /*testing for  DPCTL: addr=0x10070044*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: dpf                      field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070044,0x0);

    /*testing for EWR DPV: addr=0x10070048*/
    /*
    field_name: dpdav                    field_range: 31:24            field_access: rw  
    field_name: dpdrv                    field_range: 23:16            field_access: rw  
    field_name: dpdgv                    field_range: 15:8             field_access: rw  
    field_name: dpdbv                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070048,0x0);

    /*testing for EWR DMADDR: addr=0x1007004c*/
    /*
    field_name: dmaddr                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007004c,0x0);

    /*testing for  DLOFF: addr=0x10070054*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: dloff                    field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070054,0x0);

    /*testing for  IMS: addr=0x10070058*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: width                    field_range: 29:16            field_access: rw  
    field_name: height                   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10070058,0x0);

    /*testing for  LM: addr=0x1007005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: lm                       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1007005c,0x0);

    /*testing for  MIRMOD: addr=0x10070064*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: mirmod                   field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070064,0x0);

    /*testing for  CWCTL0: addr=0x10070068*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x0                    field_range: 30:17            field_access: rw  
    field_name: cw_y0                    field_range: 16:1             field_access: rw  
    field_name: reserved                 field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10070068,0x0);

    /*testing for  CWCTL1: addr=0x1007006c*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: cw_x1                    field_range: 30:17            field_access: rw  
    field_name: cw_y1                    field_range: 16:1             field_access: rw  
    field_name: cwen                     field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1007006c,0x0);

    /*testing for  SAMCTL: addr=0x10070070*/
    /*
    field_name: reserved                 field_range: 31:9             field_access: ro  
    field_name: samx                     field_range: 8:5              field_access: rw  
    field_name: samy                     field_range: 4:1              field_access: rw  
    field_name: samen                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070070,0x0);

    /*testing for  RGB: addr=0x10070074*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: out_rgb                  field_range: 1:1              field_access: rw  
    field_name: in_rgb                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10070074,0x0);

    /*testing for RO VER: addr=0x10070080*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10070080,0x10101);

    #endif

    #ifdef MISC_HAS_G2D0_CLK_DIV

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
