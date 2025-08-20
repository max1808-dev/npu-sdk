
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
    #ifdef MISC_HAS_DISP0_HAS_CLK

        disp0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR POR DEVAL *********************/

    /*testing for RO VERSION: addr=0x10050004*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050004,0x10101);

    /*testing for  SSCR: addr=0x10050008*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: hsw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: vsh                      field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050008,0x0);

    /*testing for  BPCR: addr=0x1005000c*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: ahbp                     field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: avbp                     field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005000c,0x0);

    /*testing for  AWCR: addr=0x10050010*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: aaw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: aah                      field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050010,0x0);

    /*testing for  TWCR: addr=0x10050014*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: totalw                   field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: totalh                   field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050014,0x0);

    /*testing for  GCR: addr=0x10050018*/
    /*
    field_name: hspol                    field_range: 31:31            field_access: rw  
    field_name: vspol                    field_range: 30:30            field_access: rw  
    field_name: depol                    field_range: 29:29            field_access: rw  
    field_name: pcpol                    field_range: 28:28            field_access: rw  
    field_name: reserved                 field_range: 27:18            field_access: ro  
    field_name: den                      field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:15            field_access: ro  
    field_name: drw                      field_range: 14:12            field_access: ro  
    field_name: reserved                 field_range: 11:11            field_access: ro  
    field_name: dgw                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: dbw                      field_range: 6:4              field_access: ro  
    field_name: bgren                    field_range: 3:3              field_access: rw  
    field_name: bt1120en                 field_range: 2:2              field_access: rw  
    field_name: busy                     field_range: 1:1              field_access: ro  
    field_name: ltdcen                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050018,0x0);

    /*testing for  SRCR: addr=0x10050024*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: vbr                      field_range: 1:1              field_access: w1s 
    field_name: imr                      field_range: 0:0              field_access: w1s 
    */
    REG_DefVal_CHECK(0x10050024,0x0);

    /*testing for  BCCR: addr=0x1005002c*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bcred                    field_range: 23:16            field_access: rw  
    field_name: bcgreen                  field_range: 15:8             field_access: rw  
    field_name: bcblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1005002c,0x0);

    /*testing for  IER: addr=0x10050034*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrie                     field_range: 3:3              field_access: rw  
    field_name: terrie                   field_range: 2:2              field_access: rw  
    field_name: fuie                     field_range: 1:1              field_access: rw  
    field_name: lie                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050034,0x0);

    /*testing for RO ISR: addr=0x10050038*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrif                     field_range: 3:3              field_access: ro  
    field_name: terrif                   field_range: 2:2              field_access: ro  
    field_name: fuif                     field_range: 1:1              field_access: ro  
    field_name: lif                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050038,0x0);

    /*testing for  ICR: addr=0x1005003c*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: crrif                    field_range: 3:3              field_access: wo  
    field_name: cterrif                  field_range: 2:2              field_access: wo  
    field_name: cfuif                    field_range: 1:1              field_access: wo  
    field_name: clif                     field_range: 0:0              field_access: wo  
    */
    REG_DefVal_CHECK(0x1005003c,0x0);

    /*testing for  LIPCR: addr=0x10050040*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: lipos                    field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050040,0x0);

    /*testing for RO CPSR: addr=0x10050044*/
    /*
    field_name: cxpos                    field_range: 31:16            field_access: ro  
    field_name: cypos                    field_range: 15:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050044,0x0);

    /*testing for RO CDSR: addr=0x10050048*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: hsyncs                   field_range: 3:3              field_access: ro  
    field_name: vsyncs                   field_range: 2:2              field_access: ro  
    field_name: hdes                     field_range: 1:1              field_access: ro  
    field_name: vdes                     field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050048,0xf);

    /*testing for EWR EAV: addr=0x1005004c*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005004c,0x0);

    /*testing for EWR SAV: addr=0x10050050*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050050,0x0);

    /*testing for  L0CR: addr=0x10050084*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050084,0x0);

    /*testing for  L1CR: addr=0x10050104*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050104,0x0);

    /*testing for  L0WHPCR: addr=0x10050088*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050088,0x0);

    /*testing for  L1WHPCR: addr=0x10050108*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050108,0x0);

    /*testing for  L0WVPCR: addr=0x1005008c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005008c,0x0);

    /*testing for  L1WVPCR: addr=0x1005010c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005010c,0x0);

    /*testing for  L0CKCR: addr=0x10050090*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050090,0x0);

    /*testing for  L1CKCR: addr=0x10050110*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050110,0x0);

    /*testing for  L0PFCR: addr=0x10050094*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050094,0x0);

    /*testing for  L1PFCR: addr=0x10050114*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050114,0x0);

    /*testing for  L0CACR: addr=0x10050098*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050098,0xff);

    /*testing for  L1CACR: addr=0x10050118*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050118,0xff);

    /*testing for EWR L0DCCR: addr=0x1005009c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1005009c,0x0);

    /*testing for EWR L1DCCR: addr=0x1005011c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1005011c,0x0);

    /*testing for  L0BFCR: addr=0x100500a0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x100500a0,0x607);

    /*testing for  L1BFCR: addr=0x10050120*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050120,0x607);

    /*testing for  L0MIR: addr=0x100500a4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x100500a4,0x0);

    /*testing for  L1MIR: addr=0x10050124*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050124,0x0);

    /*testing for  L0PIX_ALPHA: addr=0x100500a8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x100500a8,0x0);

    /*testing for  L1PIX_ALPHA: addr=0x10050128*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050128,0x0);

    /*testing for EWR L0CFBAR: addr=0x100500ac*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x100500ac,0x0);

    /*testing for EWR L1CFBAR: addr=0x1005012c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005012c,0x0);

    /*testing for  L0CFBLR: addr=0x100500b0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x100500b0,0x0);

    /*testing for  L1CFBLR: addr=0x10050130*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050130,0x0);

    /*testing for  L0CFBLNR: addr=0x100500b4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x100500b4,0x0);

    /*testing for  L1CFBLNR: addr=0x10050134*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050134,0x0);

    /*testing for RO L0CR_ACTIVE: addr=0x10050254*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050254,0x0);

    /*testing for RO L1CR_ACTIVE: addr=0x100502d4*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502d4,0x0);

    /*testing for RO L0WHPCR_ACTIVE: addr=0x10050258*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050258,0x0);

    /*testing for RO L1WHPCR_ACTIVE: addr=0x100502d8*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100502d8,0x0);

    /*testing for RO L0WVPCR_ACTIVE: addr=0x1005025c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x1005025c,0x0);

    /*testing for RO L1WVPCR_ACTIVE: addr=0x100502dc*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100502dc,0x0);

    /*testing for RO L0CKCR_ACTIVE: addr=0x10050260*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050260,0x0);

    /*testing for RO L1CKCR_ACTIVE: addr=0x100502e0*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502e0,0x0);

    /*testing for RO L0PFCR_ACTIVE: addr=0x10050264*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050264,0x0);

    /*testing for RO L1PFCR_ACTIVE: addr=0x100502e4*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502e4,0x0);

    /*testing for RO L0CACR_ACTIVE: addr=0x10050268*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050268,0xff);

    /*testing for RO L1CACR_ACTIVE: addr=0x100502e8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502e8,0xff);

    /*testing for RO L0DCCR_ACTIVE: addr=0x1005026c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1005026c,0x0);

    /*testing for RO L1DCCR_ACTIVE: addr=0x100502ec*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502ec,0x0);

    /*testing for RO L0BFCR_ACTIVE: addr=0x10050270*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050270,0x607);

    /*testing for RO L1BFCR_ACTIVE: addr=0x100502f0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502f0,0x607);

    /*testing for RO L0MIR_ACTIVE: addr=0x10050274*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050274,0x0);

    /*testing for RO L1MIR_ACTIVE: addr=0x100502f4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502f4,0x0);

    /*testing for RO L0PIX_ALPHA_ACTIVE: addr=0x10050278*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050278,0x0);

    /*testing for RO L1PIX_ALPHA_ACTIVE: addr=0x100502f8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502f8,0x0);

    /*testing for RO L0CFBAR_ACTIVE: addr=0x1005027c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x1005027c,0x0);

    /*testing for RO L1CFBAR_ACTIVE: addr=0x100502fc*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100502fc,0x0);

    /*testing for RO L0CFBLR_ACTIVE: addr=0x100503d0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100503d0,0x0);

    /*testing for RO L1CFBLR_ACTIVE: addr=0x10050450*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050450,0x0);

    /*testing for RO L0CFBLNR_ACTIVE: addr=0x100503d4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100503d4,0x0);

    /*testing for RO L1CFBLNR_ACTIVE: addr=0x10050454*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050454,0x0);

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

    /*testing for RO VERSION: addr=0x10050004*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050004, 0x10101, 0xFFFFFFFF);

    /*testing for  SSCR: addr=0x10050008*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: hsw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: vsh                      field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050008, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x10050008, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x10050008, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x10050008, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  BPCR: addr=0x1005000c*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: ahbp                     field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: avbp                     field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1005000c, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x1005000c, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x1005000c, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x1005000c, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  AWCR: addr=0x10050010*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: aaw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: aah                      field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050010, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x10050010, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x10050010, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x10050010, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  TWCR: addr=0x10050014*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: totalw                   field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: totalh                   field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050014, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x10050014, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x10050014, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x10050014, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  GCR: addr=0x10050018*/
    /*
    field_name: hspol                    field_range: 31:31            field_access: rw  
    field_name: vspol                    field_range: 30:30            field_access: rw  
    field_name: depol                    field_range: 29:29            field_access: rw  
    field_name: pcpol                    field_range: 28:28            field_access: rw  
    field_name: reserved                 field_range: 27:18            field_access: ro  
    field_name: den                      field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:15            field_access: ro  
    field_name: drw                      field_range: 14:12            field_access: ro  
    field_name: reserved                 field_range: 11:11            field_access: ro  
    field_name: dgw                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: dbw                      field_range: 6:4              field_access: ro  
    field_name: bgren                    field_range: 3:3              field_access: rw  
    field_name: bt1120en                 field_range: 2:2              field_access: rw  
    field_name: busy                     field_range: 1:1              field_access: ro  
    field_name: ltdcen                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050018, 0x0, (0x00000000 & 0xf003000d | 0), 0x0, 0xf003000d);

    REG_PWR_Double_Check(0x10050018, 0x0, (0xFFFFFFFF & 0xf003000d | 0), 0xf003000d, 0xf003000d);

    REG_PWR_Double_Check(0x10050018, 0x0, (0x55555555 & 0xf003000d | 0), 0x50010005, 0xf003000d);

    REG_PWR_Double_Check(0x10050018, 0x0, (0xAAAAAAAA & 0xf003000d | 0), 0xa0020008, 0xf003000d);

    /*testing for  SRCR: addr=0x10050024*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: vbr                      field_range: 1:1              field_access: w1s 
    field_name: imr                      field_range: 0:0              field_access: w1s 
    */
    REG_PWR_Double_Check(0x10050024, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10050024, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10050024, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10050024, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  BCCR: addr=0x1005002c*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bcred                    field_range: 23:16            field_access: rw  
    field_name: bcgreen                  field_range: 15:8             field_access: rw  
    field_name: bcblue                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1005002c, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x1005002c, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x1005002c, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x1005002c, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  IER: addr=0x10050034*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrie                     field_range: 3:3              field_access: rw  
    field_name: terrie                   field_range: 2:2              field_access: rw  
    field_name: fuie                     field_range: 1:1              field_access: rw  
    field_name: lie                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050034, 0x0, (0x00000000 & 0xf | 0), 0x0, 0xf);

    REG_PWR_Double_Check(0x10050034, 0x0, (0xFFFFFFFF & 0xf | 0), 0xf, 0xf);

    REG_PWR_Double_Check(0x10050034, 0x0, (0x55555555 & 0xf | 0), 0x5, 0xf);

    REG_PWR_Double_Check(0x10050034, 0x0, (0xAAAAAAAA & 0xf | 0), 0xa, 0xf);

    /*testing for RO ISR: addr=0x10050038*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrif                     field_range: 3:3              field_access: ro  
    field_name: terrif                   field_range: 2:2              field_access: ro  
    field_name: fuif                     field_range: 1:1              field_access: ro  
    field_name: lif                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050038, 0x0, 0xFFFFFFFF);

    /*testing for  ICR: addr=0x1005003c*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: crrif                    field_range: 3:3              field_access: wo  
    field_name: cterrif                  field_range: 2:2              field_access: wo  
    field_name: cfuif                    field_range: 1:1              field_access: wo  
    field_name: clif                     field_range: 0:0              field_access: wo  
    */
    REG_PWR_Double_Check(0x1005003c, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1005003c, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1005003c, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1005003c, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  LIPCR: addr=0x10050040*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: lipos                    field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050040, 0x0, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x10050040, 0x0, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x10050040, 0x0, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x10050040, 0x0, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for RO CPSR: addr=0x10050044*/
    /*
    field_name: cxpos                    field_range: 31:16            field_access: ro  
    field_name: cypos                    field_range: 15:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050044, 0x0, 0xFFFFFFFF);

    /*testing for RO CDSR: addr=0x10050048*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: hsyncs                   field_range: 3:3              field_access: ro  
    field_name: vsyncs                   field_range: 2:2              field_access: ro  
    field_name: hdes                     field_range: 1:1              field_access: ro  
    field_name: vdes                     field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050048, 0xf, 0xFFFFFFFF);

    /*testing for EWR EAV: addr=0x1005004c*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1005004c, 0x0);

    /*testing for EWR SAV: addr=0x10050050*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10050050, 0x0);

    /*testing for  L0CR: addr=0x10050084*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050084, 0x0, (0x00000000 & 0x13 | 0), 0x0, 0x13);

    REG_PWR_Double_Check(0x10050084, 0x0, (0xFFFFFFFF & 0x13 | 0), 0x13, 0x13);

    REG_PWR_Double_Check(0x10050084, 0x0, (0x55555555 & 0x13 | 0), 0x11, 0x13);

    REG_PWR_Double_Check(0x10050084, 0x0, (0xAAAAAAAA & 0x13 | 0), 0x2, 0x13);

    /*testing for  L1CR: addr=0x10050104*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050104, 0x0, (0x00000000 & 0x13 | 0), 0x0, 0x13);

    REG_PWR_Double_Check(0x10050104, 0x0, (0xFFFFFFFF & 0x13 | 0), 0x13, 0x13);

    REG_PWR_Double_Check(0x10050104, 0x0, (0x55555555 & 0x13 | 0), 0x11, 0x13);

    REG_PWR_Double_Check(0x10050104, 0x0, (0xAAAAAAAA & 0x13 | 0), 0x2, 0x13);

    /*testing for  L0WHPCR: addr=0x10050088*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050088, 0x0, (0x00000000 & 0xfff0fff | 0), 0x0, 0xfff0fff);

    REG_PWR_Double_Check(0x10050088, 0x0, (0xFFFFFFFF & 0xfff0fff | 0), 0xfff0fff, 0xfff0fff);

    REG_PWR_Double_Check(0x10050088, 0x0, (0x55555555 & 0xfff0fff | 0), 0x5550555, 0xfff0fff);

    REG_PWR_Double_Check(0x10050088, 0x0, (0xAAAAAAAA & 0xfff0fff | 0), 0xaaa0aaa, 0xfff0fff);

    /*testing for  L1WHPCR: addr=0x10050108*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050108, 0x0, (0x00000000 & 0xfff0fff | 0), 0x0, 0xfff0fff);

    REG_PWR_Double_Check(0x10050108, 0x0, (0xFFFFFFFF & 0xfff0fff | 0), 0xfff0fff, 0xfff0fff);

    REG_PWR_Double_Check(0x10050108, 0x0, (0x55555555 & 0xfff0fff | 0), 0x5550555, 0xfff0fff);

    REG_PWR_Double_Check(0x10050108, 0x0, (0xAAAAAAAA & 0xfff0fff | 0), 0xaaa0aaa, 0xfff0fff);

    /*testing for  L0WVPCR: addr=0x1005008c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1005008c, 0x0, (0x00000000 & 0x7ff07ff | 0), 0x0, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005008c, 0x0, (0xFFFFFFFF & 0x7ff07ff | 0), 0x7ff07ff, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005008c, 0x0, (0x55555555 & 0x7ff07ff | 0), 0x5550555, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005008c, 0x0, (0xAAAAAAAA & 0x7ff07ff | 0), 0x2aa02aa, 0x7ff07ff);

    /*testing for  L1WVPCR: addr=0x1005010c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1005010c, 0x0, (0x00000000 & 0x7ff07ff | 0), 0x0, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005010c, 0x0, (0xFFFFFFFF & 0x7ff07ff | 0), 0x7ff07ff, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005010c, 0x0, (0x55555555 & 0x7ff07ff | 0), 0x5550555, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005010c, 0x0, (0xAAAAAAAA & 0x7ff07ff | 0), 0x2aa02aa, 0x7ff07ff);

    /*testing for  L0CKCR: addr=0x10050090*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050090, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10050090, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10050090, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10050090, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  L1CKCR: addr=0x10050110*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050110, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10050110, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10050110, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10050110, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  L0PFCR: addr=0x10050094*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050094, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x10050094, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x10050094, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x10050094, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for  L1PFCR: addr=0x10050114*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050114, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x10050114, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x10050114, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x10050114, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for  L0CACR: addr=0x10050098*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050098, 0xff, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10050098, 0xff, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10050098, 0xff, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10050098, 0xff, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  L1CACR: addr=0x10050118*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050118, 0xff, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10050118, 0xff, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10050118, 0xff, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10050118, 0xff, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR L0DCCR: addr=0x1005009c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1005009c, 0x0);

    /*testing for EWR L1DCCR: addr=0x1005011c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1005011c, 0x0);

    /*testing for  L0BFCR: addr=0x100500a0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x100500a0, 0x607, (0x00000000 & 0x707 | 0), 0x0, 0x707);

    REG_PWR_Double_Check(0x100500a0, 0x607, (0xFFFFFFFF & 0x707 | 0), 0x707, 0x707);

    REG_PWR_Double_Check(0x100500a0, 0x607, (0x55555555 & 0x707 | 0), 0x505, 0x707);

    REG_PWR_Double_Check(0x100500a0, 0x607, (0xAAAAAAAA & 0x707 | 0), 0x202, 0x707);

    /*testing for  L1BFCR: addr=0x10050120*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050120, 0x607, (0x00000000 & 0x707 | 0), 0x0, 0x707);

    REG_PWR_Double_Check(0x10050120, 0x607, (0xFFFFFFFF & 0x707 | 0), 0x707, 0x707);

    REG_PWR_Double_Check(0x10050120, 0x607, (0x55555555 & 0x707 | 0), 0x505, 0x707);

    REG_PWR_Double_Check(0x10050120, 0x607, (0xAAAAAAAA & 0x707 | 0), 0x202, 0x707);

    /*testing for  L0MIR: addr=0x100500a4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x100500a4, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x100500a4, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x100500a4, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x100500a4, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for  L1MIR: addr=0x10050124*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050124, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x10050124, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x10050124, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x10050124, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for  L0PIX_ALPHA: addr=0x100500a8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x100500a8, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x100500a8, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x100500a8, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x100500a8, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  L1PIX_ALPHA: addr=0x10050128*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050128, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10050128, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10050128, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10050128, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR L0CFBAR: addr=0x100500ac*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x100500ac, 0x0);

    /*testing for EWR L1CFBAR: addr=0x1005012c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1005012c, 0x0);

    /*testing for  L0CFBLR: addr=0x100500b0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x100500b0, 0x0, (0x00000000 & 0xffff1fff | 0), 0x0, 0xffff1fff);

    REG_PWR_Double_Check(0x100500b0, 0x0, (0xFFFFFFFF & 0xffff1fff | 0), 0xffff1fff, 0xffff1fff);

    REG_PWR_Double_Check(0x100500b0, 0x0, (0x55555555 & 0xffff1fff | 0), 0x55551555, 0xffff1fff);

    REG_PWR_Double_Check(0x100500b0, 0x0, (0xAAAAAAAA & 0xffff1fff | 0), 0xaaaa0aaa, 0xffff1fff);

    /*testing for  L1CFBLR: addr=0x10050130*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050130, 0x0, (0x00000000 & 0xffff1fff | 0), 0x0, 0xffff1fff);

    REG_PWR_Double_Check(0x10050130, 0x0, (0xFFFFFFFF & 0xffff1fff | 0), 0xffff1fff, 0xffff1fff);

    REG_PWR_Double_Check(0x10050130, 0x0, (0x55555555 & 0xffff1fff | 0), 0x55551555, 0xffff1fff);

    REG_PWR_Double_Check(0x10050130, 0x0, (0xAAAAAAAA & 0xffff1fff | 0), 0xaaaa0aaa, 0xffff1fff);

    /*testing for  L0CFBLNR: addr=0x100500b4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x100500b4, 0x0, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x100500b4, 0x0, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x100500b4, 0x0, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x100500b4, 0x0, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for  L1CFBLNR: addr=0x10050134*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050134, 0x0, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x10050134, 0x0, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x10050134, 0x0, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x10050134, 0x0, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for RO L0CR_ACTIVE: addr=0x10050254*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050254, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CR_ACTIVE: addr=0x100502d4*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502d4, 0x0, 0xFFFFFFFF);

    /*testing for RO L0WHPCR_ACTIVE: addr=0x10050258*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050258, 0x0, 0xFFFFFFFF);

    /*testing for RO L1WHPCR_ACTIVE: addr=0x100502d8*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100502d8, 0x0, 0xFFFFFFFF);

    /*testing for RO L0WVPCR_ACTIVE: addr=0x1005025c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x1005025c, 0x0, 0xFFFFFFFF);

    /*testing for RO L1WVPCR_ACTIVE: addr=0x100502dc*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100502dc, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CKCR_ACTIVE: addr=0x10050260*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050260, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CKCR_ACTIVE: addr=0x100502e0*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502e0, 0x0, 0xFFFFFFFF);

    /*testing for RO L0PFCR_ACTIVE: addr=0x10050264*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050264, 0x0, 0xFFFFFFFF);

    /*testing for RO L1PFCR_ACTIVE: addr=0x100502e4*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502e4, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CACR_ACTIVE: addr=0x10050268*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050268, 0xff, 0xFFFFFFFF);

    /*testing for RO L1CACR_ACTIVE: addr=0x100502e8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502e8, 0xff, 0xFFFFFFFF);

    /*testing for RO L0DCCR_ACTIVE: addr=0x1005026c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1005026c, 0x0, 0xFFFFFFFF);

    /*testing for RO L1DCCR_ACTIVE: addr=0x100502ec*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502ec, 0x0, 0xFFFFFFFF);

    /*testing for RO L0BFCR_ACTIVE: addr=0x10050270*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050270, 0x607, 0xFFFFFFFF);

    /*testing for RO L1BFCR_ACTIVE: addr=0x100502f0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502f0, 0x607, 0xFFFFFFFF);

    /*testing for RO L0MIR_ACTIVE: addr=0x10050274*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050274, 0x0, 0xFFFFFFFF);

    /*testing for RO L1MIR_ACTIVE: addr=0x100502f4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502f4, 0x0, 0xFFFFFFFF);

    /*testing for RO L0PIX_ALPHA_ACTIVE: addr=0x10050278*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050278, 0x0, 0xFFFFFFFF);

    /*testing for RO L1PIX_ALPHA_ACTIVE: addr=0x100502f8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502f8, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CFBAR_ACTIVE: addr=0x1005027c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x1005027c, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CFBAR_ACTIVE: addr=0x100502fc*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100502fc, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CFBLR_ACTIVE: addr=0x100503d0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100503d0, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CFBLR_ACTIVE: addr=0x10050450*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050450, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CFBLNR_ACTIVE: addr=0x100503d4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100503d4, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CFBLNR_ACTIVE: addr=0x10050454*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050454, 0x0, 0xFFFFFFFF);

    delta_mcycle1=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle1;

    /*********************TEST FOR CLOCK DIVISION 36*********************/

    #ifdef MISC_HAS_DISP0_CLK_DIV

    disp0_clk_div(35);

    start_mcycle2=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for RO VERSION: addr=0x10050004*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050004, 0x10101, 0xFFFFFFFF);

    /*testing for  SSCR: addr=0x10050008*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: hsw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: vsh                      field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050008, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x10050008, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x10050008, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x10050008, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  BPCR: addr=0x1005000c*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: ahbp                     field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: avbp                     field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1005000c, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x1005000c, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x1005000c, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x1005000c, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  AWCR: addr=0x10050010*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: aaw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: aah                      field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050010, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x10050010, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x10050010, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x10050010, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  TWCR: addr=0x10050014*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: totalw                   field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: totalh                   field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050014, 0x0, (0x00000000 & 0xfff07ff | 0), 0x0, 0xfff07ff);

    REG_PWR_Double_Check(0x10050014, 0x0, (0xFFFFFFFF & 0xfff07ff | 0), 0xfff07ff, 0xfff07ff);

    REG_PWR_Double_Check(0x10050014, 0x0, (0x55555555 & 0xfff07ff | 0), 0x5550555, 0xfff07ff);

    REG_PWR_Double_Check(0x10050014, 0x0, (0xAAAAAAAA & 0xfff07ff | 0), 0xaaa02aa, 0xfff07ff);

    /*testing for  GCR: addr=0x10050018*/
    /*
    field_name: hspol                    field_range: 31:31            field_access: rw  
    field_name: vspol                    field_range: 30:30            field_access: rw  
    field_name: depol                    field_range: 29:29            field_access: rw  
    field_name: pcpol                    field_range: 28:28            field_access: rw  
    field_name: reserved                 field_range: 27:18            field_access: ro  
    field_name: den                      field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:15            field_access: ro  
    field_name: drw                      field_range: 14:12            field_access: ro  
    field_name: reserved                 field_range: 11:11            field_access: ro  
    field_name: dgw                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: dbw                      field_range: 6:4              field_access: ro  
    field_name: bgren                    field_range: 3:3              field_access: rw  
    field_name: bt1120en                 field_range: 2:2              field_access: rw  
    field_name: busy                     field_range: 1:1              field_access: ro  
    field_name: ltdcen                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050018, 0x0, (0x00000000 & 0xf003000d | 0), 0x0, 0xf003000d);

    REG_PWR_Double_Check(0x10050018, 0x0, (0xFFFFFFFF & 0xf003000d | 0), 0xf003000d, 0xf003000d);

    REG_PWR_Double_Check(0x10050018, 0x0, (0x55555555 & 0xf003000d | 0), 0x50010005, 0xf003000d);

    REG_PWR_Double_Check(0x10050018, 0x0, (0xAAAAAAAA & 0xf003000d | 0), 0xa0020008, 0xf003000d);

    /*testing for  SRCR: addr=0x10050024*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: vbr                      field_range: 1:1              field_access: w1s 
    field_name: imr                      field_range: 0:0              field_access: w1s 
    */
    REG_PWR_Double_Check(0x10050024, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10050024, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10050024, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10050024, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  BCCR: addr=0x1005002c*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bcred                    field_range: 23:16            field_access: rw  
    field_name: bcgreen                  field_range: 15:8             field_access: rw  
    field_name: bcblue                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1005002c, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x1005002c, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x1005002c, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x1005002c, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  IER: addr=0x10050034*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrie                     field_range: 3:3              field_access: rw  
    field_name: terrie                   field_range: 2:2              field_access: rw  
    field_name: fuie                     field_range: 1:1              field_access: rw  
    field_name: lie                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050034, 0x0, (0x00000000 & 0xf | 0), 0x0, 0xf);

    REG_PWR_Double_Check(0x10050034, 0x0, (0xFFFFFFFF & 0xf | 0), 0xf, 0xf);

    REG_PWR_Double_Check(0x10050034, 0x0, (0x55555555 & 0xf | 0), 0x5, 0xf);

    REG_PWR_Double_Check(0x10050034, 0x0, (0xAAAAAAAA & 0xf | 0), 0xa, 0xf);

    /*testing for RO ISR: addr=0x10050038*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrif                     field_range: 3:3              field_access: ro  
    field_name: terrif                   field_range: 2:2              field_access: ro  
    field_name: fuif                     field_range: 1:1              field_access: ro  
    field_name: lif                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050038, 0x0, 0xFFFFFFFF);

    /*testing for  ICR: addr=0x1005003c*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: crrif                    field_range: 3:3              field_access: wo  
    field_name: cterrif                  field_range: 2:2              field_access: wo  
    field_name: cfuif                    field_range: 1:1              field_access: wo  
    field_name: clif                     field_range: 0:0              field_access: wo  
    */
    REG_PWR_Double_Check(0x1005003c, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1005003c, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1005003c, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1005003c, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  LIPCR: addr=0x10050040*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: lipos                    field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050040, 0x0, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x10050040, 0x0, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x10050040, 0x0, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x10050040, 0x0, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for RO CPSR: addr=0x10050044*/
    /*
    field_name: cxpos                    field_range: 31:16            field_access: ro  
    field_name: cypos                    field_range: 15:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050044, 0x0, 0xFFFFFFFF);

    /*testing for RO CDSR: addr=0x10050048*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: hsyncs                   field_range: 3:3              field_access: ro  
    field_name: vsyncs                   field_range: 2:2              field_access: ro  
    field_name: hdes                     field_range: 1:1              field_access: ro  
    field_name: vdes                     field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050048, 0xf, 0xFFFFFFFF);

    /*testing for EWR EAV: addr=0x1005004c*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1005004c, 0x0);

    /*testing for EWR SAV: addr=0x10050050*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10050050, 0x0);

    /*testing for  L0CR: addr=0x10050084*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050084, 0x0, (0x00000000 & 0x13 | 0), 0x0, 0x13);

    REG_PWR_Double_Check(0x10050084, 0x0, (0xFFFFFFFF & 0x13 | 0), 0x13, 0x13);

    REG_PWR_Double_Check(0x10050084, 0x0, (0x55555555 & 0x13 | 0), 0x11, 0x13);

    REG_PWR_Double_Check(0x10050084, 0x0, (0xAAAAAAAA & 0x13 | 0), 0x2, 0x13);

    /*testing for  L1CR: addr=0x10050104*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050104, 0x0, (0x00000000 & 0x13 | 0), 0x0, 0x13);

    REG_PWR_Double_Check(0x10050104, 0x0, (0xFFFFFFFF & 0x13 | 0), 0x13, 0x13);

    REG_PWR_Double_Check(0x10050104, 0x0, (0x55555555 & 0x13 | 0), 0x11, 0x13);

    REG_PWR_Double_Check(0x10050104, 0x0, (0xAAAAAAAA & 0x13 | 0), 0x2, 0x13);

    /*testing for  L0WHPCR: addr=0x10050088*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050088, 0x0, (0x00000000 & 0xfff0fff | 0), 0x0, 0xfff0fff);

    REG_PWR_Double_Check(0x10050088, 0x0, (0xFFFFFFFF & 0xfff0fff | 0), 0xfff0fff, 0xfff0fff);

    REG_PWR_Double_Check(0x10050088, 0x0, (0x55555555 & 0xfff0fff | 0), 0x5550555, 0xfff0fff);

    REG_PWR_Double_Check(0x10050088, 0x0, (0xAAAAAAAA & 0xfff0fff | 0), 0xaaa0aaa, 0xfff0fff);

    /*testing for  L1WHPCR: addr=0x10050108*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050108, 0x0, (0x00000000 & 0xfff0fff | 0), 0x0, 0xfff0fff);

    REG_PWR_Double_Check(0x10050108, 0x0, (0xFFFFFFFF & 0xfff0fff | 0), 0xfff0fff, 0xfff0fff);

    REG_PWR_Double_Check(0x10050108, 0x0, (0x55555555 & 0xfff0fff | 0), 0x5550555, 0xfff0fff);

    REG_PWR_Double_Check(0x10050108, 0x0, (0xAAAAAAAA & 0xfff0fff | 0), 0xaaa0aaa, 0xfff0fff);

    /*testing for  L0WVPCR: addr=0x1005008c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1005008c, 0x0, (0x00000000 & 0x7ff07ff | 0), 0x0, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005008c, 0x0, (0xFFFFFFFF & 0x7ff07ff | 0), 0x7ff07ff, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005008c, 0x0, (0x55555555 & 0x7ff07ff | 0), 0x5550555, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005008c, 0x0, (0xAAAAAAAA & 0x7ff07ff | 0), 0x2aa02aa, 0x7ff07ff);

    /*testing for  L1WVPCR: addr=0x1005010c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1005010c, 0x0, (0x00000000 & 0x7ff07ff | 0), 0x0, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005010c, 0x0, (0xFFFFFFFF & 0x7ff07ff | 0), 0x7ff07ff, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005010c, 0x0, (0x55555555 & 0x7ff07ff | 0), 0x5550555, 0x7ff07ff);

    REG_PWR_Double_Check(0x1005010c, 0x0, (0xAAAAAAAA & 0x7ff07ff | 0), 0x2aa02aa, 0x7ff07ff);

    /*testing for  L0CKCR: addr=0x10050090*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050090, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10050090, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10050090, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10050090, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  L1CKCR: addr=0x10050110*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050110, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x10050110, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x10050110, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x10050110, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for  L0PFCR: addr=0x10050094*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050094, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x10050094, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x10050094, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x10050094, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for  L1PFCR: addr=0x10050114*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050114, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x10050114, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x10050114, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x10050114, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for  L0CACR: addr=0x10050098*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050098, 0xff, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10050098, 0xff, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10050098, 0xff, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10050098, 0xff, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  L1CACR: addr=0x10050118*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050118, 0xff, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10050118, 0xff, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10050118, 0xff, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10050118, 0xff, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR L0DCCR: addr=0x1005009c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1005009c, 0x0);

    /*testing for EWR L1DCCR: addr=0x1005011c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1005011c, 0x0);

    /*testing for  L0BFCR: addr=0x100500a0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x100500a0, 0x607, (0x00000000 & 0x707 | 0), 0x0, 0x707);

    REG_PWR_Double_Check(0x100500a0, 0x607, (0xFFFFFFFF & 0x707 | 0), 0x707, 0x707);

    REG_PWR_Double_Check(0x100500a0, 0x607, (0x55555555 & 0x707 | 0), 0x505, 0x707);

    REG_PWR_Double_Check(0x100500a0, 0x607, (0xAAAAAAAA & 0x707 | 0), 0x202, 0x707);

    /*testing for  L1BFCR: addr=0x10050120*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050120, 0x607, (0x00000000 & 0x707 | 0), 0x0, 0x707);

    REG_PWR_Double_Check(0x10050120, 0x607, (0xFFFFFFFF & 0x707 | 0), 0x707, 0x707);

    REG_PWR_Double_Check(0x10050120, 0x607, (0x55555555 & 0x707 | 0), 0x505, 0x707);

    REG_PWR_Double_Check(0x10050120, 0x607, (0xAAAAAAAA & 0x707 | 0), 0x202, 0x707);

    /*testing for  L0MIR: addr=0x100500a4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x100500a4, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x100500a4, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x100500a4, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x100500a4, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for  L1MIR: addr=0x10050124*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050124, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x10050124, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x10050124, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x10050124, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for  L0PIX_ALPHA: addr=0x100500a8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x100500a8, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x100500a8, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x100500a8, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x100500a8, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  L1PIX_ALPHA: addr=0x10050128*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10050128, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10050128, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10050128, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10050128, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR L0CFBAR: addr=0x100500ac*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x100500ac, 0x0);

    /*testing for EWR L1CFBAR: addr=0x1005012c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1005012c, 0x0);

    /*testing for  L0CFBLR: addr=0x100500b0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x100500b0, 0x0, (0x00000000 & 0xffff1fff | 0), 0x0, 0xffff1fff);

    REG_PWR_Double_Check(0x100500b0, 0x0, (0xFFFFFFFF & 0xffff1fff | 0), 0xffff1fff, 0xffff1fff);

    REG_PWR_Double_Check(0x100500b0, 0x0, (0x55555555 & 0xffff1fff | 0), 0x55551555, 0xffff1fff);

    REG_PWR_Double_Check(0x100500b0, 0x0, (0xAAAAAAAA & 0xffff1fff | 0), 0xaaaa0aaa, 0xffff1fff);

    /*testing for  L1CFBLR: addr=0x10050130*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050130, 0x0, (0x00000000 & 0xffff1fff | 0), 0x0, 0xffff1fff);

    REG_PWR_Double_Check(0x10050130, 0x0, (0xFFFFFFFF & 0xffff1fff | 0), 0xffff1fff, 0xffff1fff);

    REG_PWR_Double_Check(0x10050130, 0x0, (0x55555555 & 0xffff1fff | 0), 0x55551555, 0xffff1fff);

    REG_PWR_Double_Check(0x10050130, 0x0, (0xAAAAAAAA & 0xffff1fff | 0), 0xaaaa0aaa, 0xffff1fff);

    /*testing for  L0CFBLNR: addr=0x100500b4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x100500b4, 0x0, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x100500b4, 0x0, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x100500b4, 0x0, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x100500b4, 0x0, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for  L1CFBLNR: addr=0x10050134*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10050134, 0x0, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x10050134, 0x0, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x10050134, 0x0, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x10050134, 0x0, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for RO L0CR_ACTIVE: addr=0x10050254*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050254, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CR_ACTIVE: addr=0x100502d4*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502d4, 0x0, 0xFFFFFFFF);

    /*testing for RO L0WHPCR_ACTIVE: addr=0x10050258*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050258, 0x0, 0xFFFFFFFF);

    /*testing for RO L1WHPCR_ACTIVE: addr=0x100502d8*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100502d8, 0x0, 0xFFFFFFFF);

    /*testing for RO L0WVPCR_ACTIVE: addr=0x1005025c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x1005025c, 0x0, 0xFFFFFFFF);

    /*testing for RO L1WVPCR_ACTIVE: addr=0x100502dc*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100502dc, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CKCR_ACTIVE: addr=0x10050260*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050260, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CKCR_ACTIVE: addr=0x100502e0*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502e0, 0x0, 0xFFFFFFFF);

    /*testing for RO L0PFCR_ACTIVE: addr=0x10050264*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050264, 0x0, 0xFFFFFFFF);

    /*testing for RO L1PFCR_ACTIVE: addr=0x100502e4*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502e4, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CACR_ACTIVE: addr=0x10050268*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050268, 0xff, 0xFFFFFFFF);

    /*testing for RO L1CACR_ACTIVE: addr=0x100502e8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502e8, 0xff, 0xFFFFFFFF);

    /*testing for RO L0DCCR_ACTIVE: addr=0x1005026c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1005026c, 0x0, 0xFFFFFFFF);

    /*testing for RO L1DCCR_ACTIVE: addr=0x100502ec*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502ec, 0x0, 0xFFFFFFFF);

    /*testing for RO L0BFCR_ACTIVE: addr=0x10050270*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050270, 0x607, 0xFFFFFFFF);

    /*testing for RO L1BFCR_ACTIVE: addr=0x100502f0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502f0, 0x607, 0xFFFFFFFF);

    /*testing for RO L0MIR_ACTIVE: addr=0x10050274*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050274, 0x0, 0xFFFFFFFF);

    /*testing for RO L1MIR_ACTIVE: addr=0x100502f4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502f4, 0x0, 0xFFFFFFFF);

    /*testing for RO L0PIX_ALPHA_ACTIVE: addr=0x10050278*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10050278, 0x0, 0xFFFFFFFF);

    /*testing for RO L1PIX_ALPHA_ACTIVE: addr=0x100502f8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_RO_Double_Check(0x100502f8, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CFBAR_ACTIVE: addr=0x1005027c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x1005027c, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CFBAR_ACTIVE: addr=0x100502fc*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100502fc, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CFBLR_ACTIVE: addr=0x100503d0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100503d0, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CFBLR_ACTIVE: addr=0x10050450*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050450, 0x0, 0xFFFFFFFF);

    /*testing for RO L0CFBLNR_ACTIVE: addr=0x100503d4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x100503d4, 0x0, 0xFFFFFFFF);

    /*testing for RO L1CFBLNR_ACTIVE: addr=0x10050454*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10050454, 0x0, 0xFFFFFFFF);

    delta_mcycle2=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle2;

    disp0_clk_div(0);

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
    #ifdef MISC_HAS_DISP0_HAS_CLK

    disp0_clk_en(DISABLE);

    /*testing for RO VERSION: addr=0x10050004*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050004);

    /*testing for  SSCR: addr=0x10050008*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: hsw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: vsh                      field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050008);

    /*testing for  BPCR: addr=0x1005000c*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: ahbp                     field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: avbp                     field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005000c);

    /*testing for  AWCR: addr=0x10050010*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: aaw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: aah                      field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050010);

    /*testing for  TWCR: addr=0x10050014*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: totalw                   field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: totalh                   field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050014);

    /*testing for  GCR: addr=0x10050018*/
    /*
    field_name: hspol                    field_range: 31:31            field_access: rw  
    field_name: vspol                    field_range: 30:30            field_access: rw  
    field_name: depol                    field_range: 29:29            field_access: rw  
    field_name: pcpol                    field_range: 28:28            field_access: rw  
    field_name: reserved                 field_range: 27:18            field_access: ro  
    field_name: den                      field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:15            field_access: ro  
    field_name: drw                      field_range: 14:12            field_access: ro  
    field_name: reserved                 field_range: 11:11            field_access: ro  
    field_name: dgw                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: dbw                      field_range: 6:4              field_access: ro  
    field_name: bgren                    field_range: 3:3              field_access: rw  
    field_name: bt1120en                 field_range: 2:2              field_access: rw  
    field_name: busy                     field_range: 1:1              field_access: ro  
    field_name: ltdcen                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050018);

    /*testing for  SRCR: addr=0x10050024*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: vbr                      field_range: 1:1              field_access: w1s 
    field_name: imr                      field_range: 0:0              field_access: w1s 
    */
    REG_CLK_DIS_CHECK(0x10050024);

    /*testing for  BCCR: addr=0x1005002c*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bcred                    field_range: 23:16            field_access: rw  
    field_name: bcgreen                  field_range: 15:8             field_access: rw  
    field_name: bcblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005002c);

    /*testing for  IER: addr=0x10050034*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrie                     field_range: 3:3              field_access: rw  
    field_name: terrie                   field_range: 2:2              field_access: rw  
    field_name: fuie                     field_range: 1:1              field_access: rw  
    field_name: lie                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050034);

    /*testing for RO ISR: addr=0x10050038*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrif                     field_range: 3:3              field_access: ro  
    field_name: terrif                   field_range: 2:2              field_access: ro  
    field_name: fuif                     field_range: 1:1              field_access: ro  
    field_name: lif                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050038);

    /*testing for  ICR: addr=0x1005003c*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: crrif                    field_range: 3:3              field_access: wo  
    field_name: cterrif                  field_range: 2:2              field_access: wo  
    field_name: cfuif                    field_range: 1:1              field_access: wo  
    field_name: clif                     field_range: 0:0              field_access: wo  
    */
    REG_CLK_DIS_CHECK(0x1005003c);

    /*testing for  LIPCR: addr=0x10050040*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: lipos                    field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050040);

    /*testing for RO CPSR: addr=0x10050044*/
    /*
    field_name: cxpos                    field_range: 31:16            field_access: ro  
    field_name: cypos                    field_range: 15:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050044);

    /*testing for RO CDSR: addr=0x10050048*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: hsyncs                   field_range: 3:3              field_access: ro  
    field_name: vsyncs                   field_range: 2:2              field_access: ro  
    field_name: hdes                     field_range: 1:1              field_access: ro  
    field_name: vdes                     field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050048);

    /*testing for EWR EAV: addr=0x1005004c*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005004c);

    /*testing for EWR SAV: addr=0x10050050*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050050);

    /*testing for  L0CR: addr=0x10050084*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050084);

    /*testing for  L1CR: addr=0x10050104*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050104);

    /*testing for  L0WHPCR: addr=0x10050088*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050088);

    /*testing for  L1WHPCR: addr=0x10050108*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050108);

    /*testing for  L0WVPCR: addr=0x1005008c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005008c);

    /*testing for  L1WVPCR: addr=0x1005010c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005010c);

    /*testing for  L0CKCR: addr=0x10050090*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050090);

    /*testing for  L1CKCR: addr=0x10050110*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050110);

    /*testing for  L0PFCR: addr=0x10050094*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050094);

    /*testing for  L1PFCR: addr=0x10050114*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050114);

    /*testing for  L0CACR: addr=0x10050098*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050098);

    /*testing for  L1CACR: addr=0x10050118*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050118);

    /*testing for EWR L0DCCR: addr=0x1005009c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005009c);

    /*testing for EWR L1DCCR: addr=0x1005011c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005011c);

    /*testing for  L0BFCR: addr=0x100500a0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500a0);

    /*testing for  L1BFCR: addr=0x10050120*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050120);

    /*testing for  L0MIR: addr=0x100500a4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500a4);

    /*testing for  L1MIR: addr=0x10050124*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050124);

    /*testing for  L0PIX_ALPHA: addr=0x100500a8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500a8);

    /*testing for  L1PIX_ALPHA: addr=0x10050128*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050128);

    /*testing for EWR L0CFBAR: addr=0x100500ac*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500ac);

    /*testing for EWR L1CFBAR: addr=0x1005012c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005012c);

    /*testing for  L0CFBLR: addr=0x100500b0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500b0);

    /*testing for  L1CFBLR: addr=0x10050130*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050130);

    /*testing for  L0CFBLNR: addr=0x100500b4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500b4);

    /*testing for  L1CFBLNR: addr=0x10050134*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050134);

    /*testing for RO L0CR_ACTIVE: addr=0x10050254*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050254);

    /*testing for RO L1CR_ACTIVE: addr=0x100502d4*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502d4);

    /*testing for RO L0WHPCR_ACTIVE: addr=0x10050258*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050258);

    /*testing for RO L1WHPCR_ACTIVE: addr=0x100502d8*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502d8);

    /*testing for RO L0WVPCR_ACTIVE: addr=0x1005025c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1005025c);

    /*testing for RO L1WVPCR_ACTIVE: addr=0x100502dc*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502dc);

    /*testing for RO L0CKCR_ACTIVE: addr=0x10050260*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050260);

    /*testing for RO L1CKCR_ACTIVE: addr=0x100502e0*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502e0);

    /*testing for RO L0PFCR_ACTIVE: addr=0x10050264*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050264);

    /*testing for RO L1PFCR_ACTIVE: addr=0x100502e4*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502e4);

    /*testing for RO L0CACR_ACTIVE: addr=0x10050268*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050268);

    /*testing for RO L1CACR_ACTIVE: addr=0x100502e8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502e8);

    /*testing for RO L0DCCR_ACTIVE: addr=0x1005026c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1005026c);

    /*testing for RO L1DCCR_ACTIVE: addr=0x100502ec*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502ec);

    /*testing for RO L0BFCR_ACTIVE: addr=0x10050270*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050270);

    /*testing for RO L1BFCR_ACTIVE: addr=0x100502f0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502f0);

    /*testing for RO L0MIR_ACTIVE: addr=0x10050274*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050274);

    /*testing for RO L1MIR_ACTIVE: addr=0x100502f4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502f4);

    /*testing for RO L0PIX_ALPHA_ACTIVE: addr=0x10050278*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050278);

    /*testing for RO L1PIX_ALPHA_ACTIVE: addr=0x100502f8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502f8);

    /*testing for RO L0CFBAR_ACTIVE: addr=0x1005027c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1005027c);

    /*testing for RO L1CFBAR_ACTIVE: addr=0x100502fc*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502fc);

    /*testing for RO L0CFBLR_ACTIVE: addr=0x100503d0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100503d0);

    /*testing for RO L1CFBLR_ACTIVE: addr=0x10050450*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050450);

    /*testing for RO L0CFBLNR_ACTIVE: addr=0x100503d4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100503d4);

    /*testing for RO L1CFBLNR_ACTIVE: addr=0x10050454*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050454);

    disp0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR CLOCK RESET*********************/

    #ifdef MISC_HAS_DISP0_RST

    disp0_set_rst(DISABLE);

    /*testing for RO VERSION: addr=0x10050004*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050004);

    /*testing for  SSCR: addr=0x10050008*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: hsw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: vsh                      field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050008);

    /*testing for  BPCR: addr=0x1005000c*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: ahbp                     field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: avbp                     field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005000c);

    /*testing for  AWCR: addr=0x10050010*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: aaw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: aah                      field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050010);

    /*testing for  TWCR: addr=0x10050014*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: totalw                   field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: totalh                   field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050014);

    /*testing for  GCR: addr=0x10050018*/
    /*
    field_name: hspol                    field_range: 31:31            field_access: rw  
    field_name: vspol                    field_range: 30:30            field_access: rw  
    field_name: depol                    field_range: 29:29            field_access: rw  
    field_name: pcpol                    field_range: 28:28            field_access: rw  
    field_name: reserved                 field_range: 27:18            field_access: ro  
    field_name: den                      field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:15            field_access: ro  
    field_name: drw                      field_range: 14:12            field_access: ro  
    field_name: reserved                 field_range: 11:11            field_access: ro  
    field_name: dgw                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: dbw                      field_range: 6:4              field_access: ro  
    field_name: bgren                    field_range: 3:3              field_access: rw  
    field_name: bt1120en                 field_range: 2:2              field_access: rw  
    field_name: busy                     field_range: 1:1              field_access: ro  
    field_name: ltdcen                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050018);

    /*testing for  SRCR: addr=0x10050024*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: vbr                      field_range: 1:1              field_access: w1s 
    field_name: imr                      field_range: 0:0              field_access: w1s 
    */
    REG_CLK_DIS_CHECK(0x10050024);

    /*testing for  BCCR: addr=0x1005002c*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bcred                    field_range: 23:16            field_access: rw  
    field_name: bcgreen                  field_range: 15:8             field_access: rw  
    field_name: bcblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005002c);

    /*testing for  IER: addr=0x10050034*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrie                     field_range: 3:3              field_access: rw  
    field_name: terrie                   field_range: 2:2              field_access: rw  
    field_name: fuie                     field_range: 1:1              field_access: rw  
    field_name: lie                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050034);

    /*testing for RO ISR: addr=0x10050038*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrif                     field_range: 3:3              field_access: ro  
    field_name: terrif                   field_range: 2:2              field_access: ro  
    field_name: fuif                     field_range: 1:1              field_access: ro  
    field_name: lif                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050038);

    /*testing for  ICR: addr=0x1005003c*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: crrif                    field_range: 3:3              field_access: wo  
    field_name: cterrif                  field_range: 2:2              field_access: wo  
    field_name: cfuif                    field_range: 1:1              field_access: wo  
    field_name: clif                     field_range: 0:0              field_access: wo  
    */
    REG_CLK_DIS_CHECK(0x1005003c);

    /*testing for  LIPCR: addr=0x10050040*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: lipos                    field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050040);

    /*testing for RO CPSR: addr=0x10050044*/
    /*
    field_name: cxpos                    field_range: 31:16            field_access: ro  
    field_name: cypos                    field_range: 15:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050044);

    /*testing for RO CDSR: addr=0x10050048*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: hsyncs                   field_range: 3:3              field_access: ro  
    field_name: vsyncs                   field_range: 2:2              field_access: ro  
    field_name: hdes                     field_range: 1:1              field_access: ro  
    field_name: vdes                     field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050048);

    /*testing for EWR EAV: addr=0x1005004c*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005004c);

    /*testing for EWR SAV: addr=0x10050050*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050050);

    /*testing for  L0CR: addr=0x10050084*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050084);

    /*testing for  L1CR: addr=0x10050104*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050104);

    /*testing for  L0WHPCR: addr=0x10050088*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050088);

    /*testing for  L1WHPCR: addr=0x10050108*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050108);

    /*testing for  L0WVPCR: addr=0x1005008c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005008c);

    /*testing for  L1WVPCR: addr=0x1005010c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005010c);

    /*testing for  L0CKCR: addr=0x10050090*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050090);

    /*testing for  L1CKCR: addr=0x10050110*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050110);

    /*testing for  L0PFCR: addr=0x10050094*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050094);

    /*testing for  L1PFCR: addr=0x10050114*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050114);

    /*testing for  L0CACR: addr=0x10050098*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050098);

    /*testing for  L1CACR: addr=0x10050118*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050118);

    /*testing for EWR L0DCCR: addr=0x1005009c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005009c);

    /*testing for EWR L1DCCR: addr=0x1005011c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005011c);

    /*testing for  L0BFCR: addr=0x100500a0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500a0);

    /*testing for  L1BFCR: addr=0x10050120*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050120);

    /*testing for  L0MIR: addr=0x100500a4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500a4);

    /*testing for  L1MIR: addr=0x10050124*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050124);

    /*testing for  L0PIX_ALPHA: addr=0x100500a8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500a8);

    /*testing for  L1PIX_ALPHA: addr=0x10050128*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050128);

    /*testing for EWR L0CFBAR: addr=0x100500ac*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500ac);

    /*testing for EWR L1CFBAR: addr=0x1005012c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1005012c);

    /*testing for  L0CFBLR: addr=0x100500b0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500b0);

    /*testing for  L1CFBLR: addr=0x10050130*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050130);

    /*testing for  L0CFBLNR: addr=0x100500b4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x100500b4);

    /*testing for  L1CFBLNR: addr=0x10050134*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10050134);

    /*testing for RO L0CR_ACTIVE: addr=0x10050254*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050254);

    /*testing for RO L1CR_ACTIVE: addr=0x100502d4*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502d4);

    /*testing for RO L0WHPCR_ACTIVE: addr=0x10050258*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050258);

    /*testing for RO L1WHPCR_ACTIVE: addr=0x100502d8*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502d8);

    /*testing for RO L0WVPCR_ACTIVE: addr=0x1005025c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1005025c);

    /*testing for RO L1WVPCR_ACTIVE: addr=0x100502dc*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502dc);

    /*testing for RO L0CKCR_ACTIVE: addr=0x10050260*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050260);

    /*testing for RO L1CKCR_ACTIVE: addr=0x100502e0*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502e0);

    /*testing for RO L0PFCR_ACTIVE: addr=0x10050264*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050264);

    /*testing for RO L1PFCR_ACTIVE: addr=0x100502e4*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502e4);

    /*testing for RO L0CACR_ACTIVE: addr=0x10050268*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050268);

    /*testing for RO L1CACR_ACTIVE: addr=0x100502e8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502e8);

    /*testing for RO L0DCCR_ACTIVE: addr=0x1005026c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1005026c);

    /*testing for RO L1DCCR_ACTIVE: addr=0x100502ec*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502ec);

    /*testing for RO L0BFCR_ACTIVE: addr=0x10050270*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050270);

    /*testing for RO L1BFCR_ACTIVE: addr=0x100502f0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502f0);

    /*testing for RO L0MIR_ACTIVE: addr=0x10050274*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050274);

    /*testing for RO L1MIR_ACTIVE: addr=0x100502f4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502f4);

    /*testing for RO L0PIX_ALPHA_ACTIVE: addr=0x10050278*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050278);

    /*testing for RO L1PIX_ALPHA_ACTIVE: addr=0x100502f8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502f8);

    /*testing for RO L0CFBAR_ACTIVE: addr=0x1005027c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1005027c);

    /*testing for RO L1CFBAR_ACTIVE: addr=0x100502fc*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100502fc);

    /*testing for RO L0CFBLR_ACTIVE: addr=0x100503d0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100503d0);

    /*testing for RO L1CFBLR_ACTIVE: addr=0x10050450*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050450);

    /*testing for RO L0CFBLNR_ACTIVE: addr=0x100503d4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x100503d4);

    /*testing for RO L1CFBLNR_ACTIVE: addr=0x10050454*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10050454);

    disp0_set_rst(ENABLE);

    /*testing for RO VERSION: addr=0x10050004*/
    /*
    field_name: ver                      field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050004,0x10101);

    /*testing for  SSCR: addr=0x10050008*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: hsw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: vsh                      field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050008,0x0);

    /*testing for  BPCR: addr=0x1005000c*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: ahbp                     field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: avbp                     field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005000c,0x0);

    /*testing for  AWCR: addr=0x10050010*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: aaw                      field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: aah                      field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050010,0x0);

    /*testing for  TWCR: addr=0x10050014*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: totalw                   field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: totalh                   field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050014,0x0);

    /*testing for  GCR: addr=0x10050018*/
    /*
    field_name: hspol                    field_range: 31:31            field_access: rw  
    field_name: vspol                    field_range: 30:30            field_access: rw  
    field_name: depol                    field_range: 29:29            field_access: rw  
    field_name: pcpol                    field_range: 28:28            field_access: rw  
    field_name: reserved                 field_range: 27:18            field_access: ro  
    field_name: den                      field_range: 17:16            field_access: rw  
    field_name: reserved                 field_range: 15:15            field_access: ro  
    field_name: drw                      field_range: 14:12            field_access: ro  
    field_name: reserved                 field_range: 11:11            field_access: ro  
    field_name: dgw                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: dbw                      field_range: 6:4              field_access: ro  
    field_name: bgren                    field_range: 3:3              field_access: rw  
    field_name: bt1120en                 field_range: 2:2              field_access: rw  
    field_name: busy                     field_range: 1:1              field_access: ro  
    field_name: ltdcen                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050018,0x0);

    /*testing for  SRCR: addr=0x10050024*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: vbr                      field_range: 1:1              field_access: w1s 
    field_name: imr                      field_range: 0:0              field_access: w1s 
    */
    REG_DefVal_CHECK(0x10050024,0x0);

    /*testing for  BCCR: addr=0x1005002c*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: bcred                    field_range: 23:16            field_access: rw  
    field_name: bcgreen                  field_range: 15:8             field_access: rw  
    field_name: bcblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1005002c,0x0);

    /*testing for  IER: addr=0x10050034*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrie                     field_range: 3:3              field_access: rw  
    field_name: terrie                   field_range: 2:2              field_access: rw  
    field_name: fuie                     field_range: 1:1              field_access: rw  
    field_name: lie                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050034,0x0);

    /*testing for RO ISR: addr=0x10050038*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: rrif                     field_range: 3:3              field_access: ro  
    field_name: terrif                   field_range: 2:2              field_access: ro  
    field_name: fuif                     field_range: 1:1              field_access: ro  
    field_name: lif                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050038,0x0);

    /*testing for  ICR: addr=0x1005003c*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: crrif                    field_range: 3:3              field_access: wo  
    field_name: cterrif                  field_range: 2:2              field_access: wo  
    field_name: cfuif                    field_range: 1:1              field_access: wo  
    field_name: clif                     field_range: 0:0              field_access: wo  
    */
    REG_DefVal_CHECK(0x1005003c,0x0);

    /*testing for  LIPCR: addr=0x10050040*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: lipos                    field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050040,0x0);

    /*testing for RO CPSR: addr=0x10050044*/
    /*
    field_name: cxpos                    field_range: 31:16            field_access: ro  
    field_name: cypos                    field_range: 15:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050044,0x0);

    /*testing for RO CDSR: addr=0x10050048*/
    /*
    field_name: reserved                 field_range: 31:4             field_access: ro  
    field_name: hsyncs                   field_range: 3:3              field_access: ro  
    field_name: vsyncs                   field_range: 2:2              field_access: ro  
    field_name: hdes                     field_range: 1:1              field_access: ro  
    field_name: vdes                     field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050048,0xf);

    /*testing for EWR EAV: addr=0x1005004c*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005004c,0x0);

    /*testing for EWR SAV: addr=0x10050050*/
    /*
    field_name: blank                    field_range: 31:16            field_access: rw  
    field_name: valid                    field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050050,0x0);

    /*testing for  L0CR: addr=0x10050084*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050084,0x0);

    /*testing for  L1CR: addr=0x10050104*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: rw  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: rw  
    field_name: len                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050104,0x0);

    /*testing for  L0WHPCR: addr=0x10050088*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050088,0x0);

    /*testing for  L1WHPCR: addr=0x10050108*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: rw  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050108,0x0);

    /*testing for  L0WVPCR: addr=0x1005008c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005008c,0x0);

    /*testing for  L1WVPCR: addr=0x1005010c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: rw  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005010c,0x0);

    /*testing for  L0CKCR: addr=0x10050090*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050090,0x0);

    /*testing for  L1CKCR: addr=0x10050110*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: rw  
    field_name: ckgreen                  field_range: 15:8             field_access: rw  
    field_name: ckblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050110,0x0);

    /*testing for  L0PFCR: addr=0x10050094*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050094,0x0);

    /*testing for  L1PFCR: addr=0x10050114*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050114,0x0);

    /*testing for  L0CACR: addr=0x10050098*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050098,0xff);

    /*testing for  L1CACR: addr=0x10050118*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050118,0xff);

    /*testing for EWR L0DCCR: addr=0x1005009c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1005009c,0x0);

    /*testing for EWR L1DCCR: addr=0x1005011c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: rw  
    field_name: dcred                    field_range: 23:16            field_access: rw  
    field_name: dcgreen                  field_range: 15:8             field_access: rw  
    field_name: dcblue                   field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1005011c,0x0);

    /*testing for  L0BFCR: addr=0x100500a0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x100500a0,0x607);

    /*testing for  L1BFCR: addr=0x10050120*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: rw  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050120,0x607);

    /*testing for  L0MIR: addr=0x100500a4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x100500a4,0x0);

    /*testing for  L1MIR: addr=0x10050124*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: rw  
    field_name: lrmr                     field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050124,0x0);

    /*testing for  L0PIX_ALPHA: addr=0x100500a8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x100500a8,0x0);

    /*testing for  L1PIX_ALPHA: addr=0x10050128*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10050128,0x0);

    /*testing for EWR L0CFBAR: addr=0x100500ac*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x100500ac,0x0);

    /*testing for EWR L1CFBAR: addr=0x1005012c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1005012c,0x0);

    /*testing for  L0CFBLR: addr=0x100500b0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x100500b0,0x0);

    /*testing for  L1CFBLR: addr=0x10050130*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: rw  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050130,0x0);

    /*testing for  L0CFBLNR: addr=0x100500b4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x100500b4,0x0);

    /*testing for  L1CFBLNR: addr=0x10050134*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10050134,0x0);

    /*testing for RO L0CR_ACTIVE: addr=0x10050254*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050254,0x0);

    /*testing for RO L1CR_ACTIVE: addr=0x100502d4*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: cluten                   field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: colken                   field_range: 1:1              field_access: ro  
    field_name: len                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502d4,0x0);

    /*testing for RO L0WHPCR_ACTIVE: addr=0x10050258*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050258,0x0);

    /*testing for RO L1WHPCR_ACTIVE: addr=0x100502d8*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: whsppos                  field_range: 27:16            field_access: ro  
    field_name: reserved                 field_range: 15:12            field_access: ro  
    field_name: whstpos                  field_range: 11:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100502d8,0x0);

    /*testing for RO L0WVPCR_ACTIVE: addr=0x1005025c*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x1005025c,0x0);

    /*testing for RO L1WVPCR_ACTIVE: addr=0x100502dc*/
    /*
    field_name: reserved                 field_range: 31:27            field_access: ro  
    field_name: wvsppos                  field_range: 26:16            field_access: ro  
    field_name: reserved                 field_range: 15:11            field_access: ro  
    field_name: wvstpos                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100502dc,0x0);

    /*testing for RO L0CKCR_ACTIVE: addr=0x10050260*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050260,0x0);

    /*testing for RO L1CKCR_ACTIVE: addr=0x100502e0*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: ckred                    field_range: 23:16            field_access: ro  
    field_name: ckgreen                  field_range: 15:8             field_access: ro  
    field_name: ckblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502e0,0x0);

    /*testing for RO L0PFCR_ACTIVE: addr=0x10050264*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050264,0x0);

    /*testing for RO L1PFCR_ACTIVE: addr=0x100502e4*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: pf                       field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502e4,0x0);

    /*testing for RO L0CACR_ACTIVE: addr=0x10050268*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050268,0xff);

    /*testing for RO L1CACR_ACTIVE: addr=0x100502e8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: consta                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502e8,0xff);

    /*testing for RO L0DCCR_ACTIVE: addr=0x1005026c*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1005026c,0x0);

    /*testing for RO L1DCCR_ACTIVE: addr=0x100502ec*/
    /*
    field_name: dcalpha                  field_range: 31:24            field_access: ro  
    field_name: dcred                    field_range: 23:16            field_access: ro  
    field_name: dcgreen                  field_range: 15:8             field_access: ro  
    field_name: dcblue                   field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502ec,0x0);

    /*testing for RO L0BFCR_ACTIVE: addr=0x10050270*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050270,0x607);

    /*testing for RO L1BFCR_ACTIVE: addr=0x100502f0*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: bf1                      field_range: 10:8             field_access: ro  
    field_name: reserved                 field_range: 7:3              field_access: ro  
    field_name: bf2                      field_range: 2:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502f0,0x607);

    /*testing for RO L0MIR_ACTIVE: addr=0x10050274*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050274,0x0);

    /*testing for RO L1MIR_ACTIVE: addr=0x100502f4*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: udmr                     field_range: 1:1              field_access: ro  
    field_name: lrmr                     field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502f4,0x0);

    /*testing for RO L0PIX_ALPHA_ACTIVE: addr=0x10050278*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10050278,0x0);

    /*testing for RO L1PIX_ALPHA_ACTIVE: addr=0x100502f8*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: alpha                    field_range: 7:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x100502f8,0x0);

    /*testing for RO L0CFBAR_ACTIVE: addr=0x1005027c*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x1005027c,0x0);

    /*testing for RO L1CFBAR_ACTIVE: addr=0x100502fc*/
    /*
    field_name: cfbadd                   field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100502fc,0x0);

    /*testing for RO L0CFBLR_ACTIVE: addr=0x100503d0*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100503d0,0x0);

    /*testing for RO L1CFBLR_ACTIVE: addr=0x10050450*/
    /*
    field_name: cfbp                     field_range: 31:16            field_access: ro  
    field_name: reserved                 field_range: 15:13            field_access: ro  
    field_name: cfbll                    field_range: 12:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050450,0x0);

    /*testing for RO L0CFBLNR_ACTIVE: addr=0x100503d4*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x100503d4,0x0);

    /*testing for RO L1CFBLNR_ACTIVE: addr=0x10050454*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: cfblnbr                  field_range: 10:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10050454,0x0);

    #endif

    #ifdef MISC_HAS_DISP0_CLK_DIV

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
