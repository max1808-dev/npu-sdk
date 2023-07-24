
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
    
    REG32(addr) = 0XFFFFFFFF;

    state1=(0==REG32(addr));
    
    for(int i =0;i<20;i++)
    {
        __NOP();
    }
    if(index_for_clk_diable==2)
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
    #ifdef MISC_HAS_GMC0_HAS_CLK

        gmc0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR POR DEVAL *********************/

    /*testing for  BCR0: addr=0x10040000*/
    /*
    field_name: en                       field_range: 31:31            field_access: rw  
    field_name: reserved                 field_range: 30:30            field_access: ro  
    field_name: extend                   field_range: 29:24            field_access: rw  
    field_name: bmap                     field_range: 23:22            field_access: rw  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040000,0x80803069);

    /*testing for  BCR1: addr=0x10040008*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040008,0x3052);

    /*testing for  BCR2: addr=0x10040010*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040010,0x3052);

    /*testing for  BCR3: addr=0x10040018*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040018,0x3052);

    /*testing for EWR BTR0: addr=0x10040004*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040004,0x4fff04f4);

    /*testing for  BTRPRE0: addr=0x10040020*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040020,0xf);

    /*testing for EWR BTR1: addr=0x1004000c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004000c,0x4fff04f4);

    /*testing for  BTRPRE1: addr=0x10040028*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040028,0xf);

    /*testing for EWR BTR2: addr=0x10040014*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040014,0x4fff04f4);

    /*testing for  BTRPRE2: addr=0x10040030*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040030,0xf);

    /*testing for EWR BTR3: addr=0x1004001c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004001c,0x4fff04f4);

    /*testing for  BTRPRE3: addr=0x10040038*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040038,0xf);

    /*testing for  BWTR0: addr=0x10040024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040024,0xf04f4);

    /*testing for  BWTR1: addr=0x1004002c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004002c,0xf04f4);

    /*testing for  BWTR2: addr=0x10040034*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040034,0xf04f4);

    /*testing for  BWTR3: addr=0x1004003c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004003c,0xf04f4);

    /*testing for EWR BTO: addr=0x10040050*/
    /*
    field_name: time                     field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10040050,0x78);

    /*testing for  SDCR0: addr=0x10040060*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: sdclk                    field_range: 10:8             field_access: rw  
    field_name: we                       field_range: 7:7              field_access: rw  
    field_name: nb                       field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: nr                       field_range: 3:2              field_access: rw  
    field_name: nc                       field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040060,0x15a);

    /*testing for EWR SDTR0: addr=0x10040068*/
    /*
    field_name: tpwrup                   field_range: 31:28            field_access: rw  
    field_name: trcd                     field_range: 27:24            field_access: rw  
    field_name: trp                      field_range: 23:20            field_access: rw  
    field_name: twr                      field_range: 19:16            field_access: rw  
    field_name: trc                      field_range: 15:12            field_access: rw  
    field_name: tras                     field_range: 11:8             field_access: rw  
    field_name: txsr                     field_range: 7:4              field_access: rw  
    field_name: tmrd                     field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040068,0x1118000);

    /*testing for  SDCMR: addr=0x10040070*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: mrd                      field_range: 22:10            field_access: rw  
    field_name: nrfs                     field_range: 9:6              field_access: rw  
    field_name: ctb                      field_range: 5:4              field_access: rw  
    field_name: mode                     field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040070,0x40);

    /*testing for  SDEN: addr=0x10040074*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: init_en                  field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040074,0x0);

    /*testing for  SDRTR: addr=0x10040078*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: tref                     field_range: 13:1             field_access: rw  
    field_name: cre                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040078,0x186a);

    /*testing for RO SDSR: addr=0x1004007c*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: init_stat                field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: modes0                   field_range: 1:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1004007c,0x0);

    /*testing for  MISC: addr=0x10040080*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: aref_error               field_range: 22:22            field_access: ro  
    field_name: xop_state                field_range: 21:17            field_access: ro  
    field_name: map_mode                 field_range: 16:16            field_access: rw  
    field_name: pwd_ent                  field_range: 15:8             field_access: rw  
    field_name: aref_req                 field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040080,0x8080);

    /*testing for RO VER: addr=0x10040084*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: idval                    field_range: 23:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10040084,0x10200);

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
    start_mcycle1=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for  BCR0: addr=0x10040000*/
    /*
    field_name: en                       field_range: 31:31            field_access: rw  
    field_name: reserved                 field_range: 30:30            field_access: ro  
    field_name: extend                   field_range: 29:24            field_access: rw  
    field_name: bmap                     field_range: 23:22            field_access: rw  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040000, 0x80803069, (0x00000000 & 0xbfffffff | 0), 0x0, 0xbfffffff);

    REG_PWR_Double_Check(0x10040000, 0x80803069, (0xFFFFFFFF & 0xbfffffff | 0), 0xbfffffff, 0xbfffffff);

    REG_PWR_Double_Check(0x10040000, 0x80803069, (0x55555555 & 0xbfffffff | 0), 0x15555555, 0xbfffffff);

    REG_PWR_Double_Check(0x10040000, 0x80803069, (0xAAAAAAAA & 0xbfffffff | 0), 0xaaaaaaaa, 0xbfffffff);

    /*testing for  BCR1: addr=0x10040008*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040008, 0x3052, (0x00000000 & 0x3fffff | 0), 0x0, 0x3fffff);

    REG_PWR_Double_Check(0x10040008, 0x3052, (0xFFFFFFFF & 0x3fffff | 0), 0x3fffff, 0x3fffff);

    REG_PWR_Double_Check(0x10040008, 0x3052, (0x55555555 & 0x3fffff | 0), 0x155555, 0x3fffff);

    REG_PWR_Double_Check(0x10040008, 0x3052, (0xAAAAAAAA & 0x3fffff | 0), 0x2aaaaa, 0x3fffff);

    /*testing for  BCR2: addr=0x10040010*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040010, 0x3052, (0x00000000 & 0x3fffff | 0), 0x0, 0x3fffff);

    REG_PWR_Double_Check(0x10040010, 0x3052, (0xFFFFFFFF & 0x3fffff | 0), 0x3fffff, 0x3fffff);

    REG_PWR_Double_Check(0x10040010, 0x3052, (0x55555555 & 0x3fffff | 0), 0x155555, 0x3fffff);

    REG_PWR_Double_Check(0x10040010, 0x3052, (0xAAAAAAAA & 0x3fffff | 0), 0x2aaaaa, 0x3fffff);

    /*testing for  BCR3: addr=0x10040018*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040018, 0x3052, (0x00000000 & 0x3fffff | 0), 0x0, 0x3fffff);

    REG_PWR_Double_Check(0x10040018, 0x3052, (0xFFFFFFFF & 0x3fffff | 0), 0x3fffff, 0x3fffff);

    REG_PWR_Double_Check(0x10040018, 0x3052, (0x55555555 & 0x3fffff | 0), 0x155555, 0x3fffff);

    REG_PWR_Double_Check(0x10040018, 0x3052, (0xAAAAAAAA & 0x3fffff | 0), 0x2aaaaa, 0x3fffff);

    /*testing for EWR BTR0: addr=0x10040004*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10040004, 0x4fff04f4);

    /*testing for  BTRPRE0: addr=0x10040020*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040020, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040020, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040020, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040020, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR BTR1: addr=0x1004000c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1004000c, 0x4fff04f4);

    /*testing for  BTRPRE1: addr=0x10040028*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040028, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040028, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040028, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040028, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR BTR2: addr=0x10040014*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10040014, 0x4fff04f4);

    /*testing for  BTRPRE2: addr=0x10040030*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040030, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040030, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040030, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040030, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR BTR3: addr=0x1004001c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1004001c, 0x4fff04f4);

    /*testing for  BTRPRE3: addr=0x10040038*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040038, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040038, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040038, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040038, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  BWTR0: addr=0x10040024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for  BWTR1: addr=0x1004002c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for  BWTR2: addr=0x10040034*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for  BWTR3: addr=0x1004003c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for EWR BTO: addr=0x10040050*/
    /*
    field_name: time                     field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10040050, 0x78);

    /*testing for  SDCR0: addr=0x10040060*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: sdclk                    field_range: 10:8             field_access: rw  
    field_name: we                       field_range: 7:7              field_access: rw  
    field_name: nb                       field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: nr                       field_range: 3:2              field_access: rw  
    field_name: nc                       field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040060, 0x15a, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x10040060, 0x15a, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x10040060, 0x15a, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x10040060, 0x15a, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for EWR SDTR0: addr=0x10040068*/
    /*
    field_name: tpwrup                   field_range: 31:28            field_access: rw  
    field_name: trcd                     field_range: 27:24            field_access: rw  
    field_name: trp                      field_range: 23:20            field_access: rw  
    field_name: twr                      field_range: 19:16            field_access: rw  
    field_name: trc                      field_range: 15:12            field_access: rw  
    field_name: tras                     field_range: 11:8             field_access: rw  
    field_name: txsr                     field_range: 7:4              field_access: rw  
    field_name: tmrd                     field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10040068, 0x1118000);

    /*testing for  SDCMR: addr=0x10040070*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: mrd                      field_range: 22:10            field_access: rw  
    field_name: nrfs                     field_range: 9:6              field_access: rw  
    field_name: ctb                      field_range: 5:4              field_access: rw  
    field_name: mode                     field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040070, 0x40, (0x00000000 & 0x7fffff | 0), 0x0, 0x7fffff);

    REG_PWR_Double_Check(0x10040070, 0x40, (0xFFFFFFFF & 0x7fffff | 0), 0x7fffff, 0x7fffff);

    REG_PWR_Double_Check(0x10040070, 0x40, (0x55555555 & 0x7fffff | 0), 0x555555, 0x7fffff);

    REG_PWR_Double_Check(0x10040070, 0x40, (0xAAAAAAAA & 0x7fffff | 0), 0x2aaaaa, 0x7fffff);

    /*testing for  SDEN: addr=0x10040074*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: init_en                  field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040074, 0x0, (0x00000000 & 0x1 | 0), 0x0, 0x1);

    REG_PWR_Double_Check(0x10040074, 0x0, (0xFFFFFFFF & 0x1 | 0), 0x1, 0x1);

    REG_PWR_Double_Check(0x10040074, 0x0, (0x55555555 & 0x1 | 0), 0x1, 0x1);

    REG_PWR_Double_Check(0x10040074, 0x0, (0xAAAAAAAA & 0x1 | 0), 0x0, 0x1);

    /*testing for  SDRTR: addr=0x10040078*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: tref                     field_range: 13:1             field_access: rw  
    field_name: cre                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040078, 0x186a, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10040078, 0x186a, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10040078, 0x186a, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10040078, 0x186a, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for RO SDSR: addr=0x1004007c*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: init_stat                field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: modes0                   field_range: 1:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1004007c, 0x0, 0xFFFFFFFF);

    /*testing for  MISC: addr=0x10040080*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: aref_error               field_range: 22:22            field_access: ro  
    field_name: xop_state                field_range: 21:17            field_access: ro  
    field_name: map_mode                 field_range: 16:16            field_access: rw  
    field_name: pwd_ent                  field_range: 15:8             field_access: rw  
    field_name: aref_req                 field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040080, 0x8080, (0x00000000 & 0x1ffff | 0), 0x0, 0x1ffff);

    REG_PWR_Double_Check(0x10040080, 0x8080, (0xFFFFFFFF & 0x1ffff | 0), 0x1ffff, 0x1ffff);

    REG_PWR_Double_Check(0x10040080, 0x8080, (0x55555555 & 0x1ffff | 0), 0x15555, 0x1ffff);

    REG_PWR_Double_Check(0x10040080, 0x8080, (0xAAAAAAAA & 0x1ffff | 0), 0xaaaa, 0x1ffff);

    /*testing for RO VER: addr=0x10040084*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: idval                    field_range: 23:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10040084, 0x10200, 0xFFFFFFFF);

    delta_mcycle1=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle1;

    /*********************TEST FOR CLOCK DIVISION 36*********************/

    #ifdef MISC_HAS_GMC0_CLK_DIV

    gmc0_clk_div(35);

    start_mcycle2=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for  BCR0: addr=0x10040000*/
    /*
    field_name: en                       field_range: 31:31            field_access: rw  
    field_name: reserved                 field_range: 30:30            field_access: ro  
    field_name: extend                   field_range: 29:24            field_access: rw  
    field_name: bmap                     field_range: 23:22            field_access: rw  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040000, 0x80803069, (0x00000000 & 0xbfffffff | 0), 0x0, 0xbfffffff);

    REG_PWR_Double_Check(0x10040000, 0x80803069, (0xFFFFFFFF & 0xbfffffff | 0), 0xbfffffff, 0xbfffffff);

    REG_PWR_Double_Check(0x10040000, 0x80803069, (0x55555555 & 0xbfffffff | 0), 0x15555555, 0xbfffffff);

    REG_PWR_Double_Check(0x10040000, 0x80803069, (0xAAAAAAAA & 0xbfffffff | 0), 0xaaaaaaaa, 0xbfffffff);

    /*testing for  BCR1: addr=0x10040008*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040008, 0x3052, (0x00000000 & 0x3fffff | 0), 0x0, 0x3fffff);

    REG_PWR_Double_Check(0x10040008, 0x3052, (0xFFFFFFFF & 0x3fffff | 0), 0x3fffff, 0x3fffff);

    REG_PWR_Double_Check(0x10040008, 0x3052, (0x55555555 & 0x3fffff | 0), 0x155555, 0x3fffff);

    REG_PWR_Double_Check(0x10040008, 0x3052, (0xAAAAAAAA & 0x3fffff | 0), 0x2aaaaa, 0x3fffff);

    /*testing for  BCR2: addr=0x10040010*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040010, 0x3052, (0x00000000 & 0x3fffff | 0), 0x0, 0x3fffff);

    REG_PWR_Double_Check(0x10040010, 0x3052, (0xFFFFFFFF & 0x3fffff | 0), 0x3fffff, 0x3fffff);

    REG_PWR_Double_Check(0x10040010, 0x3052, (0x55555555 & 0x3fffff | 0), 0x155555, 0x3fffff);

    REG_PWR_Double_Check(0x10040010, 0x3052, (0xAAAAAAAA & 0x3fffff | 0), 0x2aaaaa, 0x3fffff);

    /*testing for  BCR3: addr=0x10040018*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040018, 0x3052, (0x00000000 & 0x3fffff | 0), 0x0, 0x3fffff);

    REG_PWR_Double_Check(0x10040018, 0x3052, (0xFFFFFFFF & 0x3fffff | 0), 0x3fffff, 0x3fffff);

    REG_PWR_Double_Check(0x10040018, 0x3052, (0x55555555 & 0x3fffff | 0), 0x155555, 0x3fffff);

    REG_PWR_Double_Check(0x10040018, 0x3052, (0xAAAAAAAA & 0x3fffff | 0), 0x2aaaaa, 0x3fffff);

    /*testing for EWR BTR0: addr=0x10040004*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10040004, 0x4fff04f4);

    /*testing for  BTRPRE0: addr=0x10040020*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040020, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040020, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040020, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040020, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR BTR1: addr=0x1004000c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1004000c, 0x4fff04f4);

    /*testing for  BTRPRE1: addr=0x10040028*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040028, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040028, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040028, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040028, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR BTR2: addr=0x10040014*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10040014, 0x4fff04f4);

    /*testing for  BTRPRE2: addr=0x10040030*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040030, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040030, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040030, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040030, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for EWR BTR3: addr=0x1004001c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1004001c, 0x4fff04f4);

    /*testing for  BTRPRE3: addr=0x10040038*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040038, 0xf, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x10040038, 0xf, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x10040038, 0xf, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x10040038, 0xf, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  BWTR0: addr=0x10040024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x10040024, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for  BWTR1: addr=0x1004002c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x1004002c, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for  BWTR2: addr=0x10040034*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x10040034, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for  BWTR3: addr=0x1004003c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0x00000000 & 0x300fffff | 0), 0x0, 0x300fffff);

    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0xFFFFFFFF & 0x300fffff | 0), 0x300fffff, 0x300fffff);

    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0x55555555 & 0x300fffff | 0), 0x10055555, 0x300fffff);

    REG_PWR_Double_Check(0x1004003c, 0xf04f4, (0xAAAAAAAA & 0x300fffff | 0), 0x200aaaaa, 0x300fffff);

    /*testing for EWR BTO: addr=0x10040050*/
    /*
    field_name: time                     field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10040050, 0x78);

    /*testing for  SDCR0: addr=0x10040060*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: sdclk                    field_range: 10:8             field_access: rw  
    field_name: we                       field_range: 7:7              field_access: rw  
    field_name: nb                       field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: nr                       field_range: 3:2              field_access: rw  
    field_name: nc                       field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040060, 0x15a, (0x00000000 & 0x7ff | 0), 0x0, 0x7ff);

    REG_PWR_Double_Check(0x10040060, 0x15a, (0xFFFFFFFF & 0x7ff | 0), 0x7ff, 0x7ff);

    REG_PWR_Double_Check(0x10040060, 0x15a, (0x55555555 & 0x7ff | 0), 0x555, 0x7ff);

    REG_PWR_Double_Check(0x10040060, 0x15a, (0xAAAAAAAA & 0x7ff | 0), 0x2aa, 0x7ff);

    /*testing for EWR SDTR0: addr=0x10040068*/
    /*
    field_name: tpwrup                   field_range: 31:28            field_access: rw  
    field_name: trcd                     field_range: 27:24            field_access: rw  
    field_name: trp                      field_range: 23:20            field_access: rw  
    field_name: twr                      field_range: 19:16            field_access: rw  
    field_name: trc                      field_range: 15:12            field_access: rw  
    field_name: tras                     field_range: 11:8             field_access: rw  
    field_name: txsr                     field_range: 7:4              field_access: rw  
    field_name: tmrd                     field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10040068, 0x1118000);

    /*testing for  SDCMR: addr=0x10040070*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: mrd                      field_range: 22:10            field_access: rw  
    field_name: nrfs                     field_range: 9:6              field_access: rw  
    field_name: ctb                      field_range: 5:4              field_access: rw  
    field_name: mode                     field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040070, 0x40, (0x00000000 & 0x7fffff | 0), 0x0, 0x7fffff);

    REG_PWR_Double_Check(0x10040070, 0x40, (0xFFFFFFFF & 0x7fffff | 0), 0x7fffff, 0x7fffff);

    REG_PWR_Double_Check(0x10040070, 0x40, (0x55555555 & 0x7fffff | 0), 0x555555, 0x7fffff);

    REG_PWR_Double_Check(0x10040070, 0x40, (0xAAAAAAAA & 0x7fffff | 0), 0x2aaaaa, 0x7fffff);

    /*testing for  SDEN: addr=0x10040074*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: init_en                  field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040074, 0x0, (0x00000000 & 0x1 | 0), 0x0, 0x1);

    REG_PWR_Double_Check(0x10040074, 0x0, (0xFFFFFFFF & 0x1 | 0), 0x1, 0x1);

    REG_PWR_Double_Check(0x10040074, 0x0, (0x55555555 & 0x1 | 0), 0x1, 0x1);

    REG_PWR_Double_Check(0x10040074, 0x0, (0xAAAAAAAA & 0x1 | 0), 0x0, 0x1);

    /*testing for  SDRTR: addr=0x10040078*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: tref                     field_range: 13:1             field_access: rw  
    field_name: cre                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040078, 0x186a, (0x00000000 & 0x3fff | 0), 0x0, 0x3fff);

    REG_PWR_Double_Check(0x10040078, 0x186a, (0xFFFFFFFF & 0x3fff | 0), 0x3fff, 0x3fff);

    REG_PWR_Double_Check(0x10040078, 0x186a, (0x55555555 & 0x3fff | 0), 0x1555, 0x3fff);

    REG_PWR_Double_Check(0x10040078, 0x186a, (0xAAAAAAAA & 0x3fff | 0), 0x2aaa, 0x3fff);

    /*testing for RO SDSR: addr=0x1004007c*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: init_stat                field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: modes0                   field_range: 1:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1004007c, 0x0, 0xFFFFFFFF);

    /*testing for  MISC: addr=0x10040080*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: aref_error               field_range: 22:22            field_access: ro  
    field_name: xop_state                field_range: 21:17            field_access: ro  
    field_name: map_mode                 field_range: 16:16            field_access: rw  
    field_name: pwd_ent                  field_range: 15:8             field_access: rw  
    field_name: aref_req                 field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10040080, 0x8080, (0x00000000 & 0x1ffff | 0), 0x0, 0x1ffff);

    REG_PWR_Double_Check(0x10040080, 0x8080, (0xFFFFFFFF & 0x1ffff | 0), 0x1ffff, 0x1ffff);

    REG_PWR_Double_Check(0x10040080, 0x8080, (0x55555555 & 0x1ffff | 0), 0x15555, 0x1ffff);

    REG_PWR_Double_Check(0x10040080, 0x8080, (0xAAAAAAAA & 0x1ffff | 0), 0xaaaa, 0x1ffff);

    /*testing for RO VER: addr=0x10040084*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: idval                    field_range: 23:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10040084, 0x10200, 0xFFFFFFFF);

    delta_mcycle2=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle2;

    gmc0_clk_div(0);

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
    #ifdef MISC_HAS_GMC0_HAS_CLK

    gmc0_clk_en(DISABLE);

    /*testing for  BCR0: addr=0x10040000*/
    /*
    field_name: en                       field_range: 31:31            field_access: rw  
    field_name: reserved                 field_range: 30:30            field_access: ro  
    field_name: extend                   field_range: 29:24            field_access: rw  
    field_name: bmap                     field_range: 23:22            field_access: rw  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040000);

    /*testing for  BCR1: addr=0x10040008*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040008);

    /*testing for  BCR2: addr=0x10040010*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040010);

    /*testing for  BCR3: addr=0x10040018*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040018);

    /*testing for EWR BTR0: addr=0x10040004*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040004);

    /*testing for  BTRPRE0: addr=0x10040020*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040020);

    /*testing for EWR BTR1: addr=0x1004000c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004000c);

    /*testing for  BTRPRE1: addr=0x10040028*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040028);

    /*testing for EWR BTR2: addr=0x10040014*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040014);

    /*testing for  BTRPRE2: addr=0x10040030*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040030);

    /*testing for EWR BTR3: addr=0x1004001c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004001c);

    /*testing for  BTRPRE3: addr=0x10040038*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040038);

    /*testing for  BWTR0: addr=0x10040024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040024);

    /*testing for  BWTR1: addr=0x1004002c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004002c);

    /*testing for  BWTR2: addr=0x10040034*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040034);

    /*testing for  BWTR3: addr=0x1004003c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004003c);

    /*testing for EWR BTO: addr=0x10040050*/
    /*
    field_name: time                     field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040050);

    /*testing for  SDCR0: addr=0x10040060*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: sdclk                    field_range: 10:8             field_access: rw  
    field_name: we                       field_range: 7:7              field_access: rw  
    field_name: nb                       field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: nr                       field_range: 3:2              field_access: rw  
    field_name: nc                       field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040060);

    /*testing for EWR SDTR0: addr=0x10040068*/
    /*
    field_name: tpwrup                   field_range: 31:28            field_access: rw  
    field_name: trcd                     field_range: 27:24            field_access: rw  
    field_name: trp                      field_range: 23:20            field_access: rw  
    field_name: twr                      field_range: 19:16            field_access: rw  
    field_name: trc                      field_range: 15:12            field_access: rw  
    field_name: tras                     field_range: 11:8             field_access: rw  
    field_name: txsr                     field_range: 7:4              field_access: rw  
    field_name: tmrd                     field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040068);

    /*testing for  SDCMR: addr=0x10040070*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: mrd                      field_range: 22:10            field_access: rw  
    field_name: nrfs                     field_range: 9:6              field_access: rw  
    field_name: ctb                      field_range: 5:4              field_access: rw  
    field_name: mode                     field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040070);

    /*testing for  SDEN: addr=0x10040074*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: init_en                  field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040074);

    /*testing for  SDRTR: addr=0x10040078*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: tref                     field_range: 13:1             field_access: rw  
    field_name: cre                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040078);

    /*testing for RO SDSR: addr=0x1004007c*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: init_stat                field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: modes0                   field_range: 1:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1004007c);

    /*testing for  MISC: addr=0x10040080*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: aref_error               field_range: 22:22            field_access: ro  
    field_name: xop_state                field_range: 21:17            field_access: ro  
    field_name: map_mode                 field_range: 16:16            field_access: rw  
    field_name: pwd_ent                  field_range: 15:8             field_access: rw  
    field_name: aref_req                 field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040080);

    /*testing for RO VER: addr=0x10040084*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: idval                    field_range: 23:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10040084);

    gmc0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR CLOCK RESET*********************/

    #ifdef MISC_HAS_GMC0_RST

    gmc0_set_rst(DISABLE);

    /*testing for  BCR0: addr=0x10040000*/
    /*
    field_name: en                       field_range: 31:31            field_access: rw  
    field_name: reserved                 field_range: 30:30            field_access: ro  
    field_name: extend                   field_range: 29:24            field_access: rw  
    field_name: bmap                     field_range: 23:22            field_access: rw  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040000);

    /*testing for  BCR1: addr=0x10040008*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040008);

    /*testing for  BCR2: addr=0x10040010*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040010);

    /*testing for  BCR3: addr=0x10040018*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040018);

    /*testing for EWR BTR0: addr=0x10040004*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040004);

    /*testing for  BTRPRE0: addr=0x10040020*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040020);

    /*testing for EWR BTR1: addr=0x1004000c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004000c);

    /*testing for  BTRPRE1: addr=0x10040028*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040028);

    /*testing for EWR BTR2: addr=0x10040014*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040014);

    /*testing for  BTRPRE2: addr=0x10040030*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040030);

    /*testing for EWR BTR3: addr=0x1004001c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004001c);

    /*testing for  BTRPRE3: addr=0x10040038*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040038);

    /*testing for  BWTR0: addr=0x10040024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040024);

    /*testing for  BWTR1: addr=0x1004002c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004002c);

    /*testing for  BWTR2: addr=0x10040034*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040034);

    /*testing for  BWTR3: addr=0x1004003c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1004003c);

    /*testing for EWR BTO: addr=0x10040050*/
    /*
    field_name: time                     field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040050);

    /*testing for  SDCR0: addr=0x10040060*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: sdclk                    field_range: 10:8             field_access: rw  
    field_name: we                       field_range: 7:7              field_access: rw  
    field_name: nb                       field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: nr                       field_range: 3:2              field_access: rw  
    field_name: nc                       field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040060);

    /*testing for EWR SDTR0: addr=0x10040068*/
    /*
    field_name: tpwrup                   field_range: 31:28            field_access: rw  
    field_name: trcd                     field_range: 27:24            field_access: rw  
    field_name: trp                      field_range: 23:20            field_access: rw  
    field_name: twr                      field_range: 19:16            field_access: rw  
    field_name: trc                      field_range: 15:12            field_access: rw  
    field_name: tras                     field_range: 11:8             field_access: rw  
    field_name: txsr                     field_range: 7:4              field_access: rw  
    field_name: tmrd                     field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040068);

    /*testing for  SDCMR: addr=0x10040070*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: mrd                      field_range: 22:10            field_access: rw  
    field_name: nrfs                     field_range: 9:6              field_access: rw  
    field_name: ctb                      field_range: 5:4              field_access: rw  
    field_name: mode                     field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040070);

    /*testing for  SDEN: addr=0x10040074*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: init_en                  field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040074);

    /*testing for  SDRTR: addr=0x10040078*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: tref                     field_range: 13:1             field_access: rw  
    field_name: cre                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040078);

    /*testing for RO SDSR: addr=0x1004007c*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: init_stat                field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: modes0                   field_range: 1:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1004007c);

    /*testing for  MISC: addr=0x10040080*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: aref_error               field_range: 22:22            field_access: ro  
    field_name: xop_state                field_range: 21:17            field_access: ro  
    field_name: map_mode                 field_range: 16:16            field_access: rw  
    field_name: pwd_ent                  field_range: 15:8             field_access: rw  
    field_name: aref_req                 field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10040080);

    /*testing for RO VER: addr=0x10040084*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: idval                    field_range: 23:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10040084);

    gmc0_set_rst(ENABLE);

    /*testing for  BCR0: addr=0x10040000*/
    /*
    field_name: en                       field_range: 31:31            field_access: rw  
    field_name: reserved                 field_range: 30:30            field_access: ro  
    field_name: extend                   field_range: 29:24            field_access: rw  
    field_name: bmap                     field_range: 23:22            field_access: rw  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040000,0x80803069);

    /*testing for  BCR1: addr=0x10040008*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040008,0x3052);

    /*testing for  BCR2: addr=0x10040010*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040010,0x3052);

    /*testing for  BCR3: addr=0x10040018*/
    /*
    field_name: reserved                 field_range: 31:22            field_access: ro  
    field_name: wfdis                    field_range: 21:21            field_access: rw  
    field_name: cclken                   field_range: 20:20            field_access: rw  
    field_name: cburstrw                 field_range: 19:19            field_access: rw  
    field_name: cpsize                   field_range: 18:16            field_access: rw  
    field_name: asyncwait                field_range: 15:15            field_access: rw  
    field_name: extmod                   field_range: 14:14            field_access: rw  
    field_name: waiten                   field_range: 13:13            field_access: rw  
    field_name: wren                     field_range: 12:12            field_access: rw  
    field_name: waitcfg                  field_range: 11:11            field_access: rw  
    field_name: free                     field_range: 10:10            field_access: rw  
    field_name: waitpol                  field_range: 9:9              field_access: rw  
    field_name: bursten                  field_range: 8:8              field_access: rw  
    field_name: modexmc                  field_range: 7:7              field_access: rw  
    field_name: faccen                   field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: mtyp                     field_range: 3:2              field_access: rw  
    field_name: muxen                    field_range: 1:1              field_access: rw  
    field_name: mbken                    field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040018,0x3052);

    /*testing for EWR BTR0: addr=0x10040004*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040004,0x4fff04f4);

    /*testing for  BTRPRE0: addr=0x10040020*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040020,0xf);

    /*testing for EWR BTR1: addr=0x1004000c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004000c,0x4fff04f4);

    /*testing for  BTRPRE1: addr=0x10040028*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040028,0xf);

    /*testing for EWR BTR2: addr=0x10040014*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040014,0x4fff04f4);

    /*testing for  BTRPRE2: addr=0x10040030*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040030,0xf);

    /*testing for EWR BTR3: addr=0x1004001c*/
    /*
    field_name: earlytime                field_range: 31:30            field_access: rw  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: datlat                   field_range: 27:24            field_access: rw  
    field_name: clkdiv                   field_range: 23:20            field_access: rw  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004001c,0x4fff04f4);

    /*testing for  BTRPRE3: addr=0x10040038*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: datastpre                field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040038,0xf);

    /*testing for  BWTR0: addr=0x10040024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040024,0xf04f4);

    /*testing for  BWTR1: addr=0x1004002c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004002c,0xf04f4);

    /*testing for  BWTR2: addr=0x10040034*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040034,0xf04f4);

    /*testing for  BWTR3: addr=0x1004003c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: accmod                   field_range: 29:28            field_access: rw  
    field_name: reserved                 field_range: 27:20            field_access: ro  
    field_name: busturn                  field_range: 19:16            field_access: rw  
    field_name: datast                   field_range: 15:8             field_access: rw  
    field_name: addhld                   field_range: 7:4              field_access: rw  
    field_name: addset                   field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1004003c,0xf04f4);

    /*testing for EWR BTO: addr=0x10040050*/
    /*
    field_name: time                     field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10040050,0x78);

    /*testing for  SDCR0: addr=0x10040060*/
    /*
    field_name: reserved                 field_range: 31:11            field_access: ro  
    field_name: sdclk                    field_range: 10:8             field_access: rw  
    field_name: we                       field_range: 7:7              field_access: rw  
    field_name: nb                       field_range: 6:6              field_access: rw  
    field_name: mwid                     field_range: 5:4              field_access: rw  
    field_name: nr                       field_range: 3:2              field_access: rw  
    field_name: nc                       field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040060,0x15a);

    /*testing for EWR SDTR0: addr=0x10040068*/
    /*
    field_name: tpwrup                   field_range: 31:28            field_access: rw  
    field_name: trcd                     field_range: 27:24            field_access: rw  
    field_name: trp                      field_range: 23:20            field_access: rw  
    field_name: twr                      field_range: 19:16            field_access: rw  
    field_name: trc                      field_range: 15:12            field_access: rw  
    field_name: tras                     field_range: 11:8             field_access: rw  
    field_name: txsr                     field_range: 7:4              field_access: rw  
    field_name: tmrd                     field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040068,0x1118000);

    /*testing for  SDCMR: addr=0x10040070*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: mrd                      field_range: 22:10            field_access: rw  
    field_name: nrfs                     field_range: 9:6              field_access: rw  
    field_name: ctb                      field_range: 5:4              field_access: rw  
    field_name: mode                     field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040070,0x40);

    /*testing for  SDEN: addr=0x10040074*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: init_en                  field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040074,0x0);

    /*testing for  SDRTR: addr=0x10040078*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: tref                     field_range: 13:1             field_access: rw  
    field_name: cre                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040078,0x186a);

    /*testing for RO SDSR: addr=0x1004007c*/
    /*
    field_name: reserved                 field_range: 31:5             field_access: ro  
    field_name: init_stat                field_range: 4:4              field_access: ro  
    field_name: reserved                 field_range: 3:2              field_access: ro  
    field_name: modes0                   field_range: 1:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1004007c,0x0);

    /*testing for  MISC: addr=0x10040080*/
    /*
    field_name: reserved                 field_range: 31:23            field_access: ro  
    field_name: aref_error               field_range: 22:22            field_access: ro  
    field_name: xop_state                field_range: 21:17            field_access: ro  
    field_name: map_mode                 field_range: 16:16            field_access: rw  
    field_name: pwd_ent                  field_range: 15:8             field_access: rw  
    field_name: aref_req                 field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10040080,0x8080);

    /*testing for RO VER: addr=0x10040084*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: idval                    field_range: 23:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10040084,0x10200);

    #endif

    #ifdef MISC_HAS_GMC0_CLK_DIV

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
