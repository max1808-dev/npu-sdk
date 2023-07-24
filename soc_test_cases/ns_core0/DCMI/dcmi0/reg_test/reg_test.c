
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
    #ifdef MISC_HAS_DCMI0_HAS_CLK

        dcmi0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR POR DEVAL *********************/

    /*testing for  CTL: addr=0x10060008*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: ofmt                     field_range: 30:30            field_access: rw  
    field_name: fmt565                   field_range: 29:27            field_access: rw  
    field_name: fmt422                   field_range: 26:24            field_access: rw  
    field_name: dcmien                   field_range: 23:23            field_access: rw  
    field_name: camclken                 field_range: 22:22            field_access: rw  
    field_name: histen                   field_range: 21:21            field_access: rw  
    field_name: wden                     field_range: 20:20            field_access: rw  
    field_name: snap                     field_range: 19:19            field_access: rw  
    field_name: dsr_x                    field_range: 18:17            field_access: rw  
    field_name: dsr_y                    field_range: 16:15            field_access: rw  
    field_name: dsen                     field_range: 14:14            field_access: rw  
    field_name: dcmif                    field_range: 13:11            field_access: rw  
    field_name: fr                       field_range: 10:9             field_access: rw  
    field_name: vps                      field_range: 8:8              field_access: rw  
    field_name: hps                      field_range: 7:7              field_access: rw  
    field_name: cks                      field_range: 6:6              field_access: rw  
    field_name: esm                      field_range: 5:5              field_access: rw  
    field_name: jm                       field_range: 4:4              field_access: rw  
    field_name: rawm                     field_range: 3:3              field_access: rw  
    field_name: to565888                 field_range: 2:2              field_access: rw  
    field_name: to422888                 field_range: 1:1              field_access: rw  
    field_name: cap                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060008,0x0);

    /*testing for RO STAT: addr=0x1006000c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: rawabef                  field_range: 15:15            field_access: ro  
    field_name: jegabef                  field_range: 14:14            field_access: ro  
    field_name: rchabef                  field_range: 13:13            field_access: ro  
    field_name: gchabef                  field_range: 12:12            field_access: ro  
    field_name: bchabef                  field_range: 11:11            field_access: ro  
    field_name: rgb888abef               field_range: 10:10            field_access: ro  
    field_name: rgb565abef               field_range: 9:9              field_access: ro  
    field_name: grayscaabef              field_range: 8:8              field_access: ro  
    field_name: histabef                 field_range: 7:7              field_access: ro  
    field_name: oddevnflg                field_range: 6:6              field_access: ro  
    field_name: vs                       field_range: 5:5              field_access: ro  
    field_name: hs                       field_range: 4:4              field_access: ro  
    field_name: histerr                  field_range: 3:3              field_access: ro  
    field_name: vsf                      field_range: 2:2              field_access: ro  
    field_name: esef                     field_range: 1:1              field_access: ro  
    field_name: eff                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1006000c,0x0);

    /*testing for  INTEN: addr=0x10060010*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elie                     field_range: 5:5              field_access: rw  
    field_name: vsie                     field_range: 4:4              field_access: rw  
    field_name: eseie                    field_range: 3:3              field_access: rw  
    field_name: efie                     field_range: 2:2              field_access: rw  
    field_name: ovrie                    field_range: 1:1              field_access: rw  
    field_name: busrie                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060010,0x0);

    /*testing for RO INTF: addr=0x10060014*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elmf                     field_range: 5:5              field_access: ro  
    field_name: vsmf                     field_range: 4:4              field_access: ro  
    field_name: esemf                    field_range: 3:3              field_access: ro  
    field_name: efmf                     field_range: 2:2              field_access: ro  
    field_name: ovrmf                    field_range: 1:1              field_access: ro  
    field_name: busrmf                   field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10060014,0x0);

    /*testing for  INTC: addr=0x10060018*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elfc                     field_range: 5:5              field_access: rw  
    field_name: vsfc                     field_range: 4:4              field_access: rw  
    field_name: esefc                    field_range: 3:3              field_access: rw  
    field_name: effc                     field_range: 2:2              field_access: rw  
    field_name: ovrfc                    field_range: 1:1              field_access: rw  
    field_name: busrfc                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060018,0x0);

    /*testing for EWR SC: addr=0x1006001c*/
    /*
    field_name: fe                       field_range: 31:24            field_access: rw  
    field_name: le                       field_range: 23:16            field_access: rw  
    field_name: ls                       field_range: 15:8             field_access: rw  
    field_name: fs                       field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1006001c,0x0);

    /*testing for EWR SCUMSK: addr=0x10060020*/
    /*
    field_name: fem                      field_range: 31:24            field_access: rw  
    field_name: lem                      field_range: 23:16            field_access: rw  
    field_name: lsm                      field_range: 15:8             field_access: rw  
    field_name: fsm                      field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060020,0x0);

    /*testing for  CWSPOS: addr=0x10060024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsp                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsp                     field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060024,0x0);

    /*testing for  CWSZ: addr=0x10060028*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsz                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsz                     field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060028,0x0);

    /*testing for EWR DATA: addr=0x1006002c*/
    /*
    field_name: alphch                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006002c,0x0);

    /*testing for  OUT_CTL: addr=0x10060030*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: rawaben                  field_range: 17:17            field_access: rw  
    field_name: jegaben                  field_range: 16:16            field_access: rw  
    field_name: rchaben                  field_range: 15:15            field_access: rw  
    field_name: gchaben                  field_range: 14:14            field_access: rw  
    field_name: bchaben                  field_range: 13:13            field_access: rw  
    field_name: rgb888aben               field_range: 12:12            field_access: rw  
    field_name: rgb565aben               field_range: 11:11            field_access: rw  
    field_name: grayscaaben              field_range: 10:10            field_access: rw  
    field_name: histaben                 field_range: 9:9              field_access: rw  
    field_name: rawen                    field_range: 8:8              field_access: rw  
    field_name: jegen                    field_range: 7:7              field_access: rw  
    field_name: rchen                    field_range: 6:6              field_access: rw  
    field_name: gchen                    field_range: 5:5              field_access: rw  
    field_name: bchen                    field_range: 4:4              field_access: rw  
    field_name: rgb888en                 field_range: 3:3              field_access: rw  
    field_name: rgb565en                 field_range: 2:2              field_access: rw  
    field_name: grayscaen                field_range: 1:1              field_access: rw  
    field_name: histen                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060030,0x0);

    /*testing for EWR ADDR_HISTRLA: addr=0x10060034*/
    /*
    field_name: histrla                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060034,0x0);

    /*testing for EWR ADDR_HISTRLB: addr=0x10060038*/
    /*
    field_name: histrlb                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060038,0x0);

    /*testing for EWR ADDR_HISTGLA: addr=0x1006003c*/
    /*
    field_name: histgla                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006003c,0x0);

    /*testing for EWR ADDR_HISTGLB: addr=0x10060040*/
    /*
    field_name: histglb                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060040,0x0);

    /*testing for EWR ADDR_HISTBLA: addr=0x10060044*/
    /*
    field_name: histbla                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060044,0x0);

    /*testing for EWR ADDR_HISTBLB: addr=0x10060048*/
    /*
    field_name: histblb                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060048,0x0);

    /*testing for EWR ADDR_RAWLA: addr=0x1006004c*/
    /*
    field_name: rawla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006004c,0x0);

    /*testing for EWR ADDR_RAWLB: addr=0x10060050*/
    /*
    field_name: rawlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060050,0x0);

    /*testing for EWR ADDR_JPGLA: addr=0x10060054*/
    /*
    field_name: jpgla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060054,0x0);

    /*testing for EWR ADDR_JPGLB: addr=0x10060058*/
    /*
    field_name: jpglb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060058,0x0);

    /*testing for EWR ADDR_RCHLA: addr=0x1006005c*/
    /*
    field_name: rchla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006005c,0x0);

    /*testing for EWR ADDR_RCHLB: addr=0x10060060*/
    /*
    field_name: rchlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060060,0x0);

    /*testing for EWR ADDR_GCHLA: addr=0x10060064*/
    /*
    field_name: gchla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060064,0x0);

    /*testing for EWR ADDR_GCHLB: addr=0x10060068*/
    /*
    field_name: gchlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060068,0x0);

    /*testing for EWR ADDR_BCHLA: addr=0x1006006c*/
    /*
    field_name: bchla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006006c,0x0);

    /*testing for EWR ADDR_BCHLB: addr=0x10060070*/
    /*
    field_name: bchlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060070,0x0);

    /*testing for EWR ADDR_ARGBLA: addr=0x10060074*/
    /*
    field_name: argbla                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060074,0x0);

    /*testing for EWR ADDR_ARGBLB: addr=0x10060078*/
    /*
    field_name: argblb                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060078,0x0);

    /*testing for EWR ADDR_RGB565LA: addr=0x1006007c*/
    /*
    field_name: rgb565la                 field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006007c,0x0);

    /*testing for EWR ADDR_RGB565LB: addr=0x10060080*/
    /*
    field_name: rgb565lb                 field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060080,0x0);

    /*testing for EWR ADDR_GRAYLA: addr=0x10060084*/
    /*
    field_name: grayla                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060084,0x0);

    /*testing for EWR ADDR_GRAYLB: addr=0x10060088*/
    /*
    field_name: graylb                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060088,0x0);

    /*testing for  LENTH: addr=0x1006008c*/
    /*
    field_name: reserved                 field_range: 31:25            field_access: ro  
    field_name: lenth                    field_range: 24:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006008c,0x0);

    /*testing for RO PIXNUM: addr=0x10060090*/
    /*
    field_name: pixnum                   field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10060090,0x0);

    /*testing for RO LINENUM: addr=0x10060094*/
    /*
    field_name: linenum                  field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10060094,0x0);

    /*testing for  CAMDIV: addr=0x10060098*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: camdiv                   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060098,0x0);

    /*testing for RO VERSION: addr=0x1006009c*/
    /*
    field_name: version                  field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x1006009c,0x10006);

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

    /*testing for  CTL: addr=0x10060008*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: ofmt                     field_range: 30:30            field_access: rw  
    field_name: fmt565                   field_range: 29:27            field_access: rw  
    field_name: fmt422                   field_range: 26:24            field_access: rw  
    field_name: dcmien                   field_range: 23:23            field_access: rw  
    field_name: camclken                 field_range: 22:22            field_access: rw  
    field_name: histen                   field_range: 21:21            field_access: rw  
    field_name: wden                     field_range: 20:20            field_access: rw  
    field_name: snap                     field_range: 19:19            field_access: rw  
    field_name: dsr_x                    field_range: 18:17            field_access: rw  
    field_name: dsr_y                    field_range: 16:15            field_access: rw  
    field_name: dsen                     field_range: 14:14            field_access: rw  
    field_name: dcmif                    field_range: 13:11            field_access: rw  
    field_name: fr                       field_range: 10:9             field_access: rw  
    field_name: vps                      field_range: 8:8              field_access: rw  
    field_name: hps                      field_range: 7:7              field_access: rw  
    field_name: cks                      field_range: 6:6              field_access: rw  
    field_name: esm                      field_range: 5:5              field_access: rw  
    field_name: jm                       field_range: 4:4              field_access: rw  
    field_name: rawm                     field_range: 3:3              field_access: rw  
    field_name: to565888                 field_range: 2:2              field_access: rw  
    field_name: to422888                 field_range: 1:1              field_access: rw  
    field_name: cap                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060008, 0x0, (0x00000000 & 0x7ffffffe | 0), 0x0, 0x7ffffffe);

    REG_PWR_Double_Check(0x10060008, 0x0, (0xFFFFFFFF & 0x7ffffffe | 0), 0x7ffffffe, 0x7ffffffe);

    REG_PWR_Double_Check(0x10060008, 0x0, (0x55555555 & 0x7ffffffe | 0), 0x55555554, 0x7ffffffe);

    REG_PWR_Double_Check(0x10060008, 0x0, (0xAAAAAAAA & 0x7ffffffe | 0), 0x2aaaaaaa, 0x7ffffffe);

    /*testing for RO STAT: addr=0x1006000c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: rawabef                  field_range: 15:15            field_access: ro  
    field_name: jegabef                  field_range: 14:14            field_access: ro  
    field_name: rchabef                  field_range: 13:13            field_access: ro  
    field_name: gchabef                  field_range: 12:12            field_access: ro  
    field_name: bchabef                  field_range: 11:11            field_access: ro  
    field_name: rgb888abef               field_range: 10:10            field_access: ro  
    field_name: rgb565abef               field_range: 9:9              field_access: ro  
    field_name: grayscaabef              field_range: 8:8              field_access: ro  
    field_name: histabef                 field_range: 7:7              field_access: ro  
    field_name: oddevnflg                field_range: 6:6              field_access: ro  
    field_name: vs                       field_range: 5:5              field_access: ro  
    field_name: hs                       field_range: 4:4              field_access: ro  
    field_name: histerr                  field_range: 3:3              field_access: ro  
    field_name: vsf                      field_range: 2:2              field_access: ro  
    field_name: esef                     field_range: 1:1              field_access: ro  
    field_name: eff                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1006000c, 0x0, 0xFFFFFFFF);

    /*testing for  INTEN: addr=0x10060010*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elie                     field_range: 5:5              field_access: rw  
    field_name: vsie                     field_range: 4:4              field_access: rw  
    field_name: eseie                    field_range: 3:3              field_access: rw  
    field_name: efie                     field_range: 2:2              field_access: rw  
    field_name: ovrie                    field_range: 1:1              field_access: rw  
    field_name: busrie                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060010, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10060010, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10060010, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10060010, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for RO INTF: addr=0x10060014*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elmf                     field_range: 5:5              field_access: ro  
    field_name: vsmf                     field_range: 4:4              field_access: ro  
    field_name: esemf                    field_range: 3:3              field_access: ro  
    field_name: efmf                     field_range: 2:2              field_access: ro  
    field_name: ovrmf                    field_range: 1:1              field_access: ro  
    field_name: busrmf                   field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10060014, 0x0, 0xFFFFFFFF);

    /*testing for  INTC: addr=0x10060018*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elfc                     field_range: 5:5              field_access: rw  
    field_name: vsfc                     field_range: 4:4              field_access: rw  
    field_name: esefc                    field_range: 3:3              field_access: rw  
    field_name: effc                     field_range: 2:2              field_access: rw  
    field_name: ovrfc                    field_range: 1:1              field_access: rw  
    field_name: busrfc                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060018, 0x0, (0x00000000 & 0x3f | 0), 0x0, 0x3f);

    REG_PWR_Double_Check(0x10060018, 0x0, (0xFFFFFFFF & 0x3f | 0), 0x3f, 0x3f);

    REG_PWR_Double_Check(0x10060018, 0x0, (0x55555555 & 0x3f | 0), 0x15, 0x3f);

    REG_PWR_Double_Check(0x10060018, 0x0, (0xAAAAAAAA & 0x3f | 0), 0x2a, 0x3f);

    /*testing for EWR SC: addr=0x1006001c*/
    /*
    field_name: fe                       field_range: 31:24            field_access: rw  
    field_name: le                       field_range: 23:16            field_access: rw  
    field_name: ls                       field_range: 15:8             field_access: rw  
    field_name: fs                       field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1006001c, 0x0);

    /*testing for EWR SCUMSK: addr=0x10060020*/
    /*
    field_name: fem                      field_range: 31:24            field_access: rw  
    field_name: lem                      field_range: 23:16            field_access: rw  
    field_name: lsm                      field_range: 15:8             field_access: rw  
    field_name: fsm                      field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10060020, 0x0);

    /*testing for  CWSPOS: addr=0x10060024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsp                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsp                     field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10060024, 0x0, (0x00000000 & 0x3fff3fff | 0), 0x0, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060024, 0x0, (0xFFFFFFFF & 0x3fff3fff | 0), 0x3fff3fff, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060024, 0x0, (0x55555555 & 0x3fff3fff | 0), 0x15551555, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060024, 0x0, (0xAAAAAAAA & 0x3fff3fff | 0), 0x2aaa2aaa, 0x3fff3fff);

    /*testing for  CWSZ: addr=0x10060028*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsz                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsz                     field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10060028, 0x0, (0x00000000 & 0x3fff3fff | 0), 0x0, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060028, 0x0, (0xFFFFFFFF & 0x3fff3fff | 0), 0x3fff3fff, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060028, 0x0, (0x55555555 & 0x3fff3fff | 0), 0x15551555, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060028, 0x0, (0xAAAAAAAA & 0x3fff3fff | 0), 0x2aaa2aaa, 0x3fff3fff);

    /*testing for EWR DATA: addr=0x1006002c*/
    /*
    field_name: alphch                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006002c, 0x0);

    /*testing for  OUT_CTL: addr=0x10060030*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: rawaben                  field_range: 17:17            field_access: rw  
    field_name: jegaben                  field_range: 16:16            field_access: rw  
    field_name: rchaben                  field_range: 15:15            field_access: rw  
    field_name: gchaben                  field_range: 14:14            field_access: rw  
    field_name: bchaben                  field_range: 13:13            field_access: rw  
    field_name: rgb888aben               field_range: 12:12            field_access: rw  
    field_name: rgb565aben               field_range: 11:11            field_access: rw  
    field_name: grayscaaben              field_range: 10:10            field_access: rw  
    field_name: histaben                 field_range: 9:9              field_access: rw  
    field_name: rawen                    field_range: 8:8              field_access: rw  
    field_name: jegen                    field_range: 7:7              field_access: rw  
    field_name: rchen                    field_range: 6:6              field_access: rw  
    field_name: gchen                    field_range: 5:5              field_access: rw  
    field_name: bchen                    field_range: 4:4              field_access: rw  
    field_name: rgb888en                 field_range: 3:3              field_access: rw  
    field_name: rgb565en                 field_range: 2:2              field_access: rw  
    field_name: grayscaen                field_range: 1:1              field_access: rw  
    field_name: histen                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060030, 0x0, (0x00000000 & 0x3ffff | 0), 0x0, 0x3ffff);

    REG_PWR_Double_Check(0x10060030, 0x0, (0xFFFFFFFF & 0x3ffff | 0), 0x3ffff, 0x3ffff);

    REG_PWR_Double_Check(0x10060030, 0x0, (0x55555555 & 0x3ffff | 0), 0x15555, 0x3ffff);

    REG_PWR_Double_Check(0x10060030, 0x0, (0xAAAAAAAA & 0x3ffff | 0), 0x2aaaa, 0x3ffff);

    /*testing for EWR ADDR_HISTRLA: addr=0x10060034*/
    /*
    field_name: histrla                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060034, 0x0);

    /*testing for EWR ADDR_HISTRLB: addr=0x10060038*/
    /*
    field_name: histrlb                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060038, 0x0);

    /*testing for EWR ADDR_HISTGLA: addr=0x1006003c*/
    /*
    field_name: histgla                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006003c, 0x0);

    /*testing for EWR ADDR_HISTGLB: addr=0x10060040*/
    /*
    field_name: histglb                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060040, 0x0);

    /*testing for EWR ADDR_HISTBLA: addr=0x10060044*/
    /*
    field_name: histbla                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060044, 0x0);

    /*testing for EWR ADDR_HISTBLB: addr=0x10060048*/
    /*
    field_name: histblb                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060048, 0x0);

    /*testing for EWR ADDR_RAWLA: addr=0x1006004c*/
    /*
    field_name: rawla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006004c, 0x0);

    /*testing for EWR ADDR_RAWLB: addr=0x10060050*/
    /*
    field_name: rawlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060050, 0x0);

    /*testing for EWR ADDR_JPGLA: addr=0x10060054*/
    /*
    field_name: jpgla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060054, 0x0);

    /*testing for EWR ADDR_JPGLB: addr=0x10060058*/
    /*
    field_name: jpglb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060058, 0x0);

    /*testing for EWR ADDR_RCHLA: addr=0x1006005c*/
    /*
    field_name: rchla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006005c, 0x0);

    /*testing for EWR ADDR_RCHLB: addr=0x10060060*/
    /*
    field_name: rchlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060060, 0x0);

    /*testing for EWR ADDR_GCHLA: addr=0x10060064*/
    /*
    field_name: gchla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060064, 0x0);

    /*testing for EWR ADDR_GCHLB: addr=0x10060068*/
    /*
    field_name: gchlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060068, 0x0);

    /*testing for EWR ADDR_BCHLA: addr=0x1006006c*/
    /*
    field_name: bchla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006006c, 0x0);

    /*testing for EWR ADDR_BCHLB: addr=0x10060070*/
    /*
    field_name: bchlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060070, 0x0);

    /*testing for EWR ADDR_ARGBLA: addr=0x10060074*/
    /*
    field_name: argbla                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060074, 0x0);

    /*testing for EWR ADDR_ARGBLB: addr=0x10060078*/
    /*
    field_name: argblb                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060078, 0x0);

    /*testing for EWR ADDR_RGB565LA: addr=0x1006007c*/
    /*
    field_name: rgb565la                 field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006007c, 0x0);

    /*testing for EWR ADDR_RGB565LB: addr=0x10060080*/
    /*
    field_name: rgb565lb                 field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060080, 0x0);

    /*testing for EWR ADDR_GRAYLA: addr=0x10060084*/
    /*
    field_name: grayla                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060084, 0x0);

    /*testing for EWR ADDR_GRAYLB: addr=0x10060088*/
    /*
    field_name: graylb                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060088, 0x0);

    /*testing for  LENTH: addr=0x1006008c*/
    /*
    field_name: reserved                 field_range: 31:25            field_access: ro  
    field_name: lenth                    field_range: 24:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1006008c, 0x0, (0x00000000 & 0x1ffffff | 0), 0x0, 0x1ffffff);

    REG_PWR_Double_Check(0x1006008c, 0x0, (0xFFFFFFFF & 0x1ffffff | 0), 0x1ffffff, 0x1ffffff);

    REG_PWR_Double_Check(0x1006008c, 0x0, (0x55555555 & 0x1ffffff | 0), 0x1555555, 0x1ffffff);

    REG_PWR_Double_Check(0x1006008c, 0x0, (0xAAAAAAAA & 0x1ffffff | 0), 0xaaaaaa, 0x1ffffff);

    /*testing for RO PIXNUM: addr=0x10060090*/
    /*
    field_name: pixnum                   field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10060090, 0x0, 0xFFFFFFFF);

    /*testing for RO LINENUM: addr=0x10060094*/
    /*
    field_name: linenum                  field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10060094, 0x0, 0xFFFFFFFF);

    /*testing for  CAMDIV: addr=0x10060098*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: camdiv                   field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10060098, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10060098, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10060098, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10060098, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for RO VERSION: addr=0x1006009c*/
    /*
    field_name: version                  field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x1006009c, 0x10006, 0xFFFFFFFF);

    delta_mcycle1=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle1;

    /*********************TEST FOR CLOCK DIVISION 36*********************/

    #ifdef MISC_HAS_DCMI0_CLK_DIV

    dcmi0_clk_div(35);

    start_mcycle2=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for  CTL: addr=0x10060008*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: ofmt                     field_range: 30:30            field_access: rw  
    field_name: fmt565                   field_range: 29:27            field_access: rw  
    field_name: fmt422                   field_range: 26:24            field_access: rw  
    field_name: dcmien                   field_range: 23:23            field_access: rw  
    field_name: camclken                 field_range: 22:22            field_access: rw  
    field_name: histen                   field_range: 21:21            field_access: rw  
    field_name: wden                     field_range: 20:20            field_access: rw  
    field_name: snap                     field_range: 19:19            field_access: rw  
    field_name: dsr_x                    field_range: 18:17            field_access: rw  
    field_name: dsr_y                    field_range: 16:15            field_access: rw  
    field_name: dsen                     field_range: 14:14            field_access: rw  
    field_name: dcmif                    field_range: 13:11            field_access: rw  
    field_name: fr                       field_range: 10:9             field_access: rw  
    field_name: vps                      field_range: 8:8              field_access: rw  
    field_name: hps                      field_range: 7:7              field_access: rw  
    field_name: cks                      field_range: 6:6              field_access: rw  
    field_name: esm                      field_range: 5:5              field_access: rw  
    field_name: jm                       field_range: 4:4              field_access: rw  
    field_name: rawm                     field_range: 3:3              field_access: rw  
    field_name: to565888                 field_range: 2:2              field_access: rw  
    field_name: to422888                 field_range: 1:1              field_access: rw  
    field_name: cap                      field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060008, 0x0, (0x00000000 & 0x7ffffffe | 0), 0x0, 0x7ffffffe);

    REG_PWR_Double_Check(0x10060008, 0x0, (0xFFFFFFFF & 0x7ffffffe | 0), 0x7ffffffe, 0x7ffffffe);

    REG_PWR_Double_Check(0x10060008, 0x0, (0x55555555 & 0x7ffffffe | 0), 0x55555554, 0x7ffffffe);

    REG_PWR_Double_Check(0x10060008, 0x0, (0xAAAAAAAA & 0x7ffffffe | 0), 0x2aaaaaaa, 0x7ffffffe);

    /*testing for RO STAT: addr=0x1006000c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: rawabef                  field_range: 15:15            field_access: ro  
    field_name: jegabef                  field_range: 14:14            field_access: ro  
    field_name: rchabef                  field_range: 13:13            field_access: ro  
    field_name: gchabef                  field_range: 12:12            field_access: ro  
    field_name: bchabef                  field_range: 11:11            field_access: ro  
    field_name: rgb888abef               field_range: 10:10            field_access: ro  
    field_name: rgb565abef               field_range: 9:9              field_access: ro  
    field_name: grayscaabef              field_range: 8:8              field_access: ro  
    field_name: histabef                 field_range: 7:7              field_access: ro  
    field_name: oddevnflg                field_range: 6:6              field_access: ro  
    field_name: vs                       field_range: 5:5              field_access: ro  
    field_name: hs                       field_range: 4:4              field_access: ro  
    field_name: histerr                  field_range: 3:3              field_access: ro  
    field_name: vsf                      field_range: 2:2              field_access: ro  
    field_name: esef                     field_range: 1:1              field_access: ro  
    field_name: eff                      field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1006000c, 0x0, 0xFFFFFFFF);

    /*testing for  INTEN: addr=0x10060010*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elie                     field_range: 5:5              field_access: rw  
    field_name: vsie                     field_range: 4:4              field_access: rw  
    field_name: eseie                    field_range: 3:3              field_access: rw  
    field_name: efie                     field_range: 2:2              field_access: rw  
    field_name: ovrie                    field_range: 1:1              field_access: rw  
    field_name: busrie                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060010, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10060010, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10060010, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10060010, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for RO INTF: addr=0x10060014*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elmf                     field_range: 5:5              field_access: ro  
    field_name: vsmf                     field_range: 4:4              field_access: ro  
    field_name: esemf                    field_range: 3:3              field_access: ro  
    field_name: efmf                     field_range: 2:2              field_access: ro  
    field_name: ovrmf                    field_range: 1:1              field_access: ro  
    field_name: busrmf                   field_range: 0:0              field_access: ro  
    */
    REG_RO_Double_Check(0x10060014, 0x0, 0xFFFFFFFF);

    /*testing for  INTC: addr=0x10060018*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elfc                     field_range: 5:5              field_access: rw  
    field_name: vsfc                     field_range: 4:4              field_access: rw  
    field_name: esefc                    field_range: 3:3              field_access: rw  
    field_name: effc                     field_range: 2:2              field_access: rw  
    field_name: ovrfc                    field_range: 1:1              field_access: rw  
    field_name: busrfc                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060018, 0x0, (0x00000000 & 0x3f | 0), 0x0, 0x3f);

    REG_PWR_Double_Check(0x10060018, 0x0, (0xFFFFFFFF & 0x3f | 0), 0x3f, 0x3f);

    REG_PWR_Double_Check(0x10060018, 0x0, (0x55555555 & 0x3f | 0), 0x15, 0x3f);

    REG_PWR_Double_Check(0x10060018, 0x0, (0xAAAAAAAA & 0x3f | 0), 0x2a, 0x3f);

    /*testing for EWR SC: addr=0x1006001c*/
    /*
    field_name: fe                       field_range: 31:24            field_access: rw  
    field_name: le                       field_range: 23:16            field_access: rw  
    field_name: ls                       field_range: 15:8             field_access: rw  
    field_name: fs                       field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x1006001c, 0x0);

    /*testing for EWR SCUMSK: addr=0x10060020*/
    /*
    field_name: fem                      field_range: 31:24            field_access: rw  
    field_name: lem                      field_range: 23:16            field_access: rw  
    field_name: lsm                      field_range: 15:8             field_access: rw  
    field_name: fsm                      field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10060020, 0x0);

    /*testing for  CWSPOS: addr=0x10060024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsp                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsp                     field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10060024, 0x0, (0x00000000 & 0x3fff3fff | 0), 0x0, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060024, 0x0, (0xFFFFFFFF & 0x3fff3fff | 0), 0x3fff3fff, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060024, 0x0, (0x55555555 & 0x3fff3fff | 0), 0x15551555, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060024, 0x0, (0xAAAAAAAA & 0x3fff3fff | 0), 0x2aaa2aaa, 0x3fff3fff);

    /*testing for  CWSZ: addr=0x10060028*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsz                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsz                     field_range: 13:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10060028, 0x0, (0x00000000 & 0x3fff3fff | 0), 0x0, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060028, 0x0, (0xFFFFFFFF & 0x3fff3fff | 0), 0x3fff3fff, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060028, 0x0, (0x55555555 & 0x3fff3fff | 0), 0x15551555, 0x3fff3fff);

    REG_PWR_Double_Check(0x10060028, 0x0, (0xAAAAAAAA & 0x3fff3fff | 0), 0x2aaa2aaa, 0x3fff3fff);

    /*testing for EWR DATA: addr=0x1006002c*/
    /*
    field_name: alphch                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006002c, 0x0);

    /*testing for  OUT_CTL: addr=0x10060030*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: rawaben                  field_range: 17:17            field_access: rw  
    field_name: jegaben                  field_range: 16:16            field_access: rw  
    field_name: rchaben                  field_range: 15:15            field_access: rw  
    field_name: gchaben                  field_range: 14:14            field_access: rw  
    field_name: bchaben                  field_range: 13:13            field_access: rw  
    field_name: rgb888aben               field_range: 12:12            field_access: rw  
    field_name: rgb565aben               field_range: 11:11            field_access: rw  
    field_name: grayscaaben              field_range: 10:10            field_access: rw  
    field_name: histaben                 field_range: 9:9              field_access: rw  
    field_name: rawen                    field_range: 8:8              field_access: rw  
    field_name: jegen                    field_range: 7:7              field_access: rw  
    field_name: rchen                    field_range: 6:6              field_access: rw  
    field_name: gchen                    field_range: 5:5              field_access: rw  
    field_name: bchen                    field_range: 4:4              field_access: rw  
    field_name: rgb888en                 field_range: 3:3              field_access: rw  
    field_name: rgb565en                 field_range: 2:2              field_access: rw  
    field_name: grayscaen                field_range: 1:1              field_access: rw  
    field_name: histen                   field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10060030, 0x0, (0x00000000 & 0x3ffff | 0), 0x0, 0x3ffff);

    REG_PWR_Double_Check(0x10060030, 0x0, (0xFFFFFFFF & 0x3ffff | 0), 0x3ffff, 0x3ffff);

    REG_PWR_Double_Check(0x10060030, 0x0, (0x55555555 & 0x3ffff | 0), 0x15555, 0x3ffff);

    REG_PWR_Double_Check(0x10060030, 0x0, (0xAAAAAAAA & 0x3ffff | 0), 0x2aaaa, 0x3ffff);

    /*testing for EWR ADDR_HISTRLA: addr=0x10060034*/
    /*
    field_name: histrla                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060034, 0x0);

    /*testing for EWR ADDR_HISTRLB: addr=0x10060038*/
    /*
    field_name: histrlb                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060038, 0x0);

    /*testing for EWR ADDR_HISTGLA: addr=0x1006003c*/
    /*
    field_name: histgla                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006003c, 0x0);

    /*testing for EWR ADDR_HISTGLB: addr=0x10060040*/
    /*
    field_name: histglb                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060040, 0x0);

    /*testing for EWR ADDR_HISTBLA: addr=0x10060044*/
    /*
    field_name: histbla                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060044, 0x0);

    /*testing for EWR ADDR_HISTBLB: addr=0x10060048*/
    /*
    field_name: histblb                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060048, 0x0);

    /*testing for EWR ADDR_RAWLA: addr=0x1006004c*/
    /*
    field_name: rawla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006004c, 0x0);

    /*testing for EWR ADDR_RAWLB: addr=0x10060050*/
    /*
    field_name: rawlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060050, 0x0);

    /*testing for EWR ADDR_JPGLA: addr=0x10060054*/
    /*
    field_name: jpgla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060054, 0x0);

    /*testing for EWR ADDR_JPGLB: addr=0x10060058*/
    /*
    field_name: jpglb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060058, 0x0);

    /*testing for EWR ADDR_RCHLA: addr=0x1006005c*/
    /*
    field_name: rchla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006005c, 0x0);

    /*testing for EWR ADDR_RCHLB: addr=0x10060060*/
    /*
    field_name: rchlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060060, 0x0);

    /*testing for EWR ADDR_GCHLA: addr=0x10060064*/
    /*
    field_name: gchla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060064, 0x0);

    /*testing for EWR ADDR_GCHLB: addr=0x10060068*/
    /*
    field_name: gchlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060068, 0x0);

    /*testing for EWR ADDR_BCHLA: addr=0x1006006c*/
    /*
    field_name: bchla                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006006c, 0x0);

    /*testing for EWR ADDR_BCHLB: addr=0x10060070*/
    /*
    field_name: bchlb                    field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060070, 0x0);

    /*testing for EWR ADDR_ARGBLA: addr=0x10060074*/
    /*
    field_name: argbla                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060074, 0x0);

    /*testing for EWR ADDR_ARGBLB: addr=0x10060078*/
    /*
    field_name: argblb                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060078, 0x0);

    /*testing for EWR ADDR_RGB565LA: addr=0x1006007c*/
    /*
    field_name: rgb565la                 field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1006007c, 0x0);

    /*testing for EWR ADDR_RGB565LB: addr=0x10060080*/
    /*
    field_name: rgb565lb                 field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060080, 0x0);

    /*testing for EWR ADDR_GRAYLA: addr=0x10060084*/
    /*
    field_name: grayla                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060084, 0x0);

    /*testing for EWR ADDR_GRAYLB: addr=0x10060088*/
    /*
    field_name: graylb                   field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10060088, 0x0);

    /*testing for  LENTH: addr=0x1006008c*/
    /*
    field_name: reserved                 field_range: 31:25            field_access: ro  
    field_name: lenth                    field_range: 24:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1006008c, 0x0, (0x00000000 & 0x1ffffff | 0), 0x0, 0x1ffffff);

    REG_PWR_Double_Check(0x1006008c, 0x0, (0xFFFFFFFF & 0x1ffffff | 0), 0x1ffffff, 0x1ffffff);

    REG_PWR_Double_Check(0x1006008c, 0x0, (0x55555555 & 0x1ffffff | 0), 0x1555555, 0x1ffffff);

    REG_PWR_Double_Check(0x1006008c, 0x0, (0xAAAAAAAA & 0x1ffffff | 0), 0xaaaaaa, 0x1ffffff);

    /*testing for RO PIXNUM: addr=0x10060090*/
    /*
    field_name: pixnum                   field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10060090, 0x0, 0xFFFFFFFF);

    /*testing for RO LINENUM: addr=0x10060094*/
    /*
    field_name: linenum                  field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x10060094, 0x0, 0xFFFFFFFF);

    /*testing for  CAMDIV: addr=0x10060098*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: camdiv                   field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10060098, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10060098, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10060098, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10060098, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for RO VERSION: addr=0x1006009c*/
    /*
    field_name: version                  field_range: 31:0             field_access: ro  
    */
    REG_RO_Double_Check(0x1006009c, 0x10006, 0xFFFFFFFF);

    delta_mcycle2=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle2;

    dcmi0_clk_div(0);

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
    #ifdef MISC_HAS_DCMI0_HAS_CLK

    dcmi0_clk_en(DISABLE);

    /*testing for  CTL: addr=0x10060008*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: ofmt                     field_range: 30:30            field_access: rw  
    field_name: fmt565                   field_range: 29:27            field_access: rw  
    field_name: fmt422                   field_range: 26:24            field_access: rw  
    field_name: dcmien                   field_range: 23:23            field_access: rw  
    field_name: camclken                 field_range: 22:22            field_access: rw  
    field_name: histen                   field_range: 21:21            field_access: rw  
    field_name: wden                     field_range: 20:20            field_access: rw  
    field_name: snap                     field_range: 19:19            field_access: rw  
    field_name: dsr_x                    field_range: 18:17            field_access: rw  
    field_name: dsr_y                    field_range: 16:15            field_access: rw  
    field_name: dsen                     field_range: 14:14            field_access: rw  
    field_name: dcmif                    field_range: 13:11            field_access: rw  
    field_name: fr                       field_range: 10:9             field_access: rw  
    field_name: vps                      field_range: 8:8              field_access: rw  
    field_name: hps                      field_range: 7:7              field_access: rw  
    field_name: cks                      field_range: 6:6              field_access: rw  
    field_name: esm                      field_range: 5:5              field_access: rw  
    field_name: jm                       field_range: 4:4              field_access: rw  
    field_name: rawm                     field_range: 3:3              field_access: rw  
    field_name: to565888                 field_range: 2:2              field_access: rw  
    field_name: to422888                 field_range: 1:1              field_access: rw  
    field_name: cap                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060008);

    /*testing for RO STAT: addr=0x1006000c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: rawabef                  field_range: 15:15            field_access: ro  
    field_name: jegabef                  field_range: 14:14            field_access: ro  
    field_name: rchabef                  field_range: 13:13            field_access: ro  
    field_name: gchabef                  field_range: 12:12            field_access: ro  
    field_name: bchabef                  field_range: 11:11            field_access: ro  
    field_name: rgb888abef               field_range: 10:10            field_access: ro  
    field_name: rgb565abef               field_range: 9:9              field_access: ro  
    field_name: grayscaabef              field_range: 8:8              field_access: ro  
    field_name: histabef                 field_range: 7:7              field_access: ro  
    field_name: oddevnflg                field_range: 6:6              field_access: ro  
    field_name: vs                       field_range: 5:5              field_access: ro  
    field_name: hs                       field_range: 4:4              field_access: ro  
    field_name: histerr                  field_range: 3:3              field_access: ro  
    field_name: vsf                      field_range: 2:2              field_access: ro  
    field_name: esef                     field_range: 1:1              field_access: ro  
    field_name: eff                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1006000c);

    /*testing for  INTEN: addr=0x10060010*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elie                     field_range: 5:5              field_access: rw  
    field_name: vsie                     field_range: 4:4              field_access: rw  
    field_name: eseie                    field_range: 3:3              field_access: rw  
    field_name: efie                     field_range: 2:2              field_access: rw  
    field_name: ovrie                    field_range: 1:1              field_access: rw  
    field_name: busrie                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060010);

    /*testing for RO INTF: addr=0x10060014*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elmf                     field_range: 5:5              field_access: ro  
    field_name: vsmf                     field_range: 4:4              field_access: ro  
    field_name: esemf                    field_range: 3:3              field_access: ro  
    field_name: efmf                     field_range: 2:2              field_access: ro  
    field_name: ovrmf                    field_range: 1:1              field_access: ro  
    field_name: busrmf                   field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10060014);

    /*testing for  INTC: addr=0x10060018*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elfc                     field_range: 5:5              field_access: rw  
    field_name: vsfc                     field_range: 4:4              field_access: rw  
    field_name: esefc                    field_range: 3:3              field_access: rw  
    field_name: effc                     field_range: 2:2              field_access: rw  
    field_name: ovrfc                    field_range: 1:1              field_access: rw  
    field_name: busrfc                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060018);

    /*testing for EWR SC: addr=0x1006001c*/
    /*
    field_name: fe                       field_range: 31:24            field_access: rw  
    field_name: le                       field_range: 23:16            field_access: rw  
    field_name: ls                       field_range: 15:8             field_access: rw  
    field_name: fs                       field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006001c);

    /*testing for EWR SCUMSK: addr=0x10060020*/
    /*
    field_name: fem                      field_range: 31:24            field_access: rw  
    field_name: lem                      field_range: 23:16            field_access: rw  
    field_name: lsm                      field_range: 15:8             field_access: rw  
    field_name: fsm                      field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060020);

    /*testing for  CWSPOS: addr=0x10060024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsp                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsp                     field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060024);

    /*testing for  CWSZ: addr=0x10060028*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsz                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsz                     field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060028);

    /*testing for EWR DATA: addr=0x1006002c*/
    /*
    field_name: alphch                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006002c);

    /*testing for  OUT_CTL: addr=0x10060030*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: rawaben                  field_range: 17:17            field_access: rw  
    field_name: jegaben                  field_range: 16:16            field_access: rw  
    field_name: rchaben                  field_range: 15:15            field_access: rw  
    field_name: gchaben                  field_range: 14:14            field_access: rw  
    field_name: bchaben                  field_range: 13:13            field_access: rw  
    field_name: rgb888aben               field_range: 12:12            field_access: rw  
    field_name: rgb565aben               field_range: 11:11            field_access: rw  
    field_name: grayscaaben              field_range: 10:10            field_access: rw  
    field_name: histaben                 field_range: 9:9              field_access: rw  
    field_name: rawen                    field_range: 8:8              field_access: rw  
    field_name: jegen                    field_range: 7:7              field_access: rw  
    field_name: rchen                    field_range: 6:6              field_access: rw  
    field_name: gchen                    field_range: 5:5              field_access: rw  
    field_name: bchen                    field_range: 4:4              field_access: rw  
    field_name: rgb888en                 field_range: 3:3              field_access: rw  
    field_name: rgb565en                 field_range: 2:2              field_access: rw  
    field_name: grayscaen                field_range: 1:1              field_access: rw  
    field_name: histen                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060030);

    /*testing for EWR ADDR_HISTRLA: addr=0x10060034*/
    /*
    field_name: histrla                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060034);

    /*testing for EWR ADDR_HISTRLB: addr=0x10060038*/
    /*
    field_name: histrlb                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060038);

    /*testing for EWR ADDR_HISTGLA: addr=0x1006003c*/
    /*
    field_name: histgla                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006003c);

    /*testing for EWR ADDR_HISTGLB: addr=0x10060040*/
    /*
    field_name: histglb                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060040);

    /*testing for EWR ADDR_HISTBLA: addr=0x10060044*/
    /*
    field_name: histbla                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060044);

    /*testing for EWR ADDR_HISTBLB: addr=0x10060048*/
    /*
    field_name: histblb                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060048);

    /*testing for EWR ADDR_RAWLA: addr=0x1006004c*/
    /*
    field_name: rawla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006004c);

    /*testing for EWR ADDR_RAWLB: addr=0x10060050*/
    /*
    field_name: rawlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060050);

    /*testing for EWR ADDR_JPGLA: addr=0x10060054*/
    /*
    field_name: jpgla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060054);

    /*testing for EWR ADDR_JPGLB: addr=0x10060058*/
    /*
    field_name: jpglb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060058);

    /*testing for EWR ADDR_RCHLA: addr=0x1006005c*/
    /*
    field_name: rchla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006005c);

    /*testing for EWR ADDR_RCHLB: addr=0x10060060*/
    /*
    field_name: rchlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060060);

    /*testing for EWR ADDR_GCHLA: addr=0x10060064*/
    /*
    field_name: gchla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060064);

    /*testing for EWR ADDR_GCHLB: addr=0x10060068*/
    /*
    field_name: gchlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060068);

    /*testing for EWR ADDR_BCHLA: addr=0x1006006c*/
    /*
    field_name: bchla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006006c);

    /*testing for EWR ADDR_BCHLB: addr=0x10060070*/
    /*
    field_name: bchlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060070);

    /*testing for EWR ADDR_ARGBLA: addr=0x10060074*/
    /*
    field_name: argbla                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060074);

    /*testing for EWR ADDR_ARGBLB: addr=0x10060078*/
    /*
    field_name: argblb                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060078);

    /*testing for EWR ADDR_RGB565LA: addr=0x1006007c*/
    /*
    field_name: rgb565la                 field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006007c);

    /*testing for EWR ADDR_RGB565LB: addr=0x10060080*/
    /*
    field_name: rgb565lb                 field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060080);

    /*testing for EWR ADDR_GRAYLA: addr=0x10060084*/
    /*
    field_name: grayla                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060084);

    /*testing for EWR ADDR_GRAYLB: addr=0x10060088*/
    /*
    field_name: graylb                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060088);

    /*testing for  LENTH: addr=0x1006008c*/
    /*
    field_name: reserved                 field_range: 31:25            field_access: ro  
    field_name: lenth                    field_range: 24:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006008c);

    /*testing for RO PIXNUM: addr=0x10060090*/
    /*
    field_name: pixnum                   field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10060090);

    /*testing for RO LINENUM: addr=0x10060094*/
    /*
    field_name: linenum                  field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10060094);

    /*testing for  CAMDIV: addr=0x10060098*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: camdiv                   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060098);

    /*testing for RO VERSION: addr=0x1006009c*/
    /*
    field_name: version                  field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1006009c);

    dcmi0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR CLOCK RESET*********************/

    #ifdef MISC_HAS_DCMI0_RST

    dcmi0_set_rst(DISABLE);

    /*testing for  CTL: addr=0x10060008*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: ofmt                     field_range: 30:30            field_access: rw  
    field_name: fmt565                   field_range: 29:27            field_access: rw  
    field_name: fmt422                   field_range: 26:24            field_access: rw  
    field_name: dcmien                   field_range: 23:23            field_access: rw  
    field_name: camclken                 field_range: 22:22            field_access: rw  
    field_name: histen                   field_range: 21:21            field_access: rw  
    field_name: wden                     field_range: 20:20            field_access: rw  
    field_name: snap                     field_range: 19:19            field_access: rw  
    field_name: dsr_x                    field_range: 18:17            field_access: rw  
    field_name: dsr_y                    field_range: 16:15            field_access: rw  
    field_name: dsen                     field_range: 14:14            field_access: rw  
    field_name: dcmif                    field_range: 13:11            field_access: rw  
    field_name: fr                       field_range: 10:9             field_access: rw  
    field_name: vps                      field_range: 8:8              field_access: rw  
    field_name: hps                      field_range: 7:7              field_access: rw  
    field_name: cks                      field_range: 6:6              field_access: rw  
    field_name: esm                      field_range: 5:5              field_access: rw  
    field_name: jm                       field_range: 4:4              field_access: rw  
    field_name: rawm                     field_range: 3:3              field_access: rw  
    field_name: to565888                 field_range: 2:2              field_access: rw  
    field_name: to422888                 field_range: 1:1              field_access: rw  
    field_name: cap                      field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060008);

    /*testing for RO STAT: addr=0x1006000c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: rawabef                  field_range: 15:15            field_access: ro  
    field_name: jegabef                  field_range: 14:14            field_access: ro  
    field_name: rchabef                  field_range: 13:13            field_access: ro  
    field_name: gchabef                  field_range: 12:12            field_access: ro  
    field_name: bchabef                  field_range: 11:11            field_access: ro  
    field_name: rgb888abef               field_range: 10:10            field_access: ro  
    field_name: rgb565abef               field_range: 9:9              field_access: ro  
    field_name: grayscaabef              field_range: 8:8              field_access: ro  
    field_name: histabef                 field_range: 7:7              field_access: ro  
    field_name: oddevnflg                field_range: 6:6              field_access: ro  
    field_name: vs                       field_range: 5:5              field_access: ro  
    field_name: hs                       field_range: 4:4              field_access: ro  
    field_name: histerr                  field_range: 3:3              field_access: ro  
    field_name: vsf                      field_range: 2:2              field_access: ro  
    field_name: esef                     field_range: 1:1              field_access: ro  
    field_name: eff                      field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1006000c);

    /*testing for  INTEN: addr=0x10060010*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elie                     field_range: 5:5              field_access: rw  
    field_name: vsie                     field_range: 4:4              field_access: rw  
    field_name: eseie                    field_range: 3:3              field_access: rw  
    field_name: efie                     field_range: 2:2              field_access: rw  
    field_name: ovrie                    field_range: 1:1              field_access: rw  
    field_name: busrie                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060010);

    /*testing for RO INTF: addr=0x10060014*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elmf                     field_range: 5:5              field_access: ro  
    field_name: vsmf                     field_range: 4:4              field_access: ro  
    field_name: esemf                    field_range: 3:3              field_access: ro  
    field_name: efmf                     field_range: 2:2              field_access: ro  
    field_name: ovrmf                    field_range: 1:1              field_access: ro  
    field_name: busrmf                   field_range: 0:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10060014);

    /*testing for  INTC: addr=0x10060018*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elfc                     field_range: 5:5              field_access: rw  
    field_name: vsfc                     field_range: 4:4              field_access: rw  
    field_name: esefc                    field_range: 3:3              field_access: rw  
    field_name: effc                     field_range: 2:2              field_access: rw  
    field_name: ovrfc                    field_range: 1:1              field_access: rw  
    field_name: busrfc                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060018);

    /*testing for EWR SC: addr=0x1006001c*/
    /*
    field_name: fe                       field_range: 31:24            field_access: rw  
    field_name: le                       field_range: 23:16            field_access: rw  
    field_name: ls                       field_range: 15:8             field_access: rw  
    field_name: fs                       field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006001c);

    /*testing for EWR SCUMSK: addr=0x10060020*/
    /*
    field_name: fem                      field_range: 31:24            field_access: rw  
    field_name: lem                      field_range: 23:16            field_access: rw  
    field_name: lsm                      field_range: 15:8             field_access: rw  
    field_name: fsm                      field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060020);

    /*testing for  CWSPOS: addr=0x10060024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsp                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsp                     field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060024);

    /*testing for  CWSZ: addr=0x10060028*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsz                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsz                     field_range: 13:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060028);

    /*testing for EWR DATA: addr=0x1006002c*/
    /*
    field_name: alphch                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006002c);

    /*testing for  OUT_CTL: addr=0x10060030*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: rawaben                  field_range: 17:17            field_access: rw  
    field_name: jegaben                  field_range: 16:16            field_access: rw  
    field_name: rchaben                  field_range: 15:15            field_access: rw  
    field_name: gchaben                  field_range: 14:14            field_access: rw  
    field_name: bchaben                  field_range: 13:13            field_access: rw  
    field_name: rgb888aben               field_range: 12:12            field_access: rw  
    field_name: rgb565aben               field_range: 11:11            field_access: rw  
    field_name: grayscaaben              field_range: 10:10            field_access: rw  
    field_name: histaben                 field_range: 9:9              field_access: rw  
    field_name: rawen                    field_range: 8:8              field_access: rw  
    field_name: jegen                    field_range: 7:7              field_access: rw  
    field_name: rchen                    field_range: 6:6              field_access: rw  
    field_name: gchen                    field_range: 5:5              field_access: rw  
    field_name: bchen                    field_range: 4:4              field_access: rw  
    field_name: rgb888en                 field_range: 3:3              field_access: rw  
    field_name: rgb565en                 field_range: 2:2              field_access: rw  
    field_name: grayscaen                field_range: 1:1              field_access: rw  
    field_name: histen                   field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060030);

    /*testing for EWR ADDR_HISTRLA: addr=0x10060034*/
    /*
    field_name: histrla                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060034);

    /*testing for EWR ADDR_HISTRLB: addr=0x10060038*/
    /*
    field_name: histrlb                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060038);

    /*testing for EWR ADDR_HISTGLA: addr=0x1006003c*/
    /*
    field_name: histgla                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006003c);

    /*testing for EWR ADDR_HISTGLB: addr=0x10060040*/
    /*
    field_name: histglb                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060040);

    /*testing for EWR ADDR_HISTBLA: addr=0x10060044*/
    /*
    field_name: histbla                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060044);

    /*testing for EWR ADDR_HISTBLB: addr=0x10060048*/
    /*
    field_name: histblb                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060048);

    /*testing for EWR ADDR_RAWLA: addr=0x1006004c*/
    /*
    field_name: rawla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006004c);

    /*testing for EWR ADDR_RAWLB: addr=0x10060050*/
    /*
    field_name: rawlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060050);

    /*testing for EWR ADDR_JPGLA: addr=0x10060054*/
    /*
    field_name: jpgla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060054);

    /*testing for EWR ADDR_JPGLB: addr=0x10060058*/
    /*
    field_name: jpglb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060058);

    /*testing for EWR ADDR_RCHLA: addr=0x1006005c*/
    /*
    field_name: rchla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006005c);

    /*testing for EWR ADDR_RCHLB: addr=0x10060060*/
    /*
    field_name: rchlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060060);

    /*testing for EWR ADDR_GCHLA: addr=0x10060064*/
    /*
    field_name: gchla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060064);

    /*testing for EWR ADDR_GCHLB: addr=0x10060068*/
    /*
    field_name: gchlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060068);

    /*testing for EWR ADDR_BCHLA: addr=0x1006006c*/
    /*
    field_name: bchla                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006006c);

    /*testing for EWR ADDR_BCHLB: addr=0x10060070*/
    /*
    field_name: bchlb                    field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060070);

    /*testing for EWR ADDR_ARGBLA: addr=0x10060074*/
    /*
    field_name: argbla                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060074);

    /*testing for EWR ADDR_ARGBLB: addr=0x10060078*/
    /*
    field_name: argblb                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060078);

    /*testing for EWR ADDR_RGB565LA: addr=0x1006007c*/
    /*
    field_name: rgb565la                 field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006007c);

    /*testing for EWR ADDR_RGB565LB: addr=0x10060080*/
    /*
    field_name: rgb565lb                 field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060080);

    /*testing for EWR ADDR_GRAYLA: addr=0x10060084*/
    /*
    field_name: grayla                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060084);

    /*testing for EWR ADDR_GRAYLB: addr=0x10060088*/
    /*
    field_name: graylb                   field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060088);

    /*testing for  LENTH: addr=0x1006008c*/
    /*
    field_name: reserved                 field_range: 31:25            field_access: ro  
    field_name: lenth                    field_range: 24:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1006008c);

    /*testing for RO PIXNUM: addr=0x10060090*/
    /*
    field_name: pixnum                   field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10060090);

    /*testing for RO LINENUM: addr=0x10060094*/
    /*
    field_name: linenum                  field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x10060094);

    /*testing for  CAMDIV: addr=0x10060098*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: camdiv                   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10060098);

    /*testing for RO VERSION: addr=0x1006009c*/
    /*
    field_name: version                  field_range: 31:0             field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1006009c);

    dcmi0_set_rst(ENABLE);

    /*testing for  CTL: addr=0x10060008*/
    /*
    field_name: reserved                 field_range: 31:31            field_access: ro  
    field_name: ofmt                     field_range: 30:30            field_access: rw  
    field_name: fmt565                   field_range: 29:27            field_access: rw  
    field_name: fmt422                   field_range: 26:24            field_access: rw  
    field_name: dcmien                   field_range: 23:23            field_access: rw  
    field_name: camclken                 field_range: 22:22            field_access: rw  
    field_name: histen                   field_range: 21:21            field_access: rw  
    field_name: wden                     field_range: 20:20            field_access: rw  
    field_name: snap                     field_range: 19:19            field_access: rw  
    field_name: dsr_x                    field_range: 18:17            field_access: rw  
    field_name: dsr_y                    field_range: 16:15            field_access: rw  
    field_name: dsen                     field_range: 14:14            field_access: rw  
    field_name: dcmif                    field_range: 13:11            field_access: rw  
    field_name: fr                       field_range: 10:9             field_access: rw  
    field_name: vps                      field_range: 8:8              field_access: rw  
    field_name: hps                      field_range: 7:7              field_access: rw  
    field_name: cks                      field_range: 6:6              field_access: rw  
    field_name: esm                      field_range: 5:5              field_access: rw  
    field_name: jm                       field_range: 4:4              field_access: rw  
    field_name: rawm                     field_range: 3:3              field_access: rw  
    field_name: to565888                 field_range: 2:2              field_access: rw  
    field_name: to422888                 field_range: 1:1              field_access: rw  
    field_name: cap                      field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060008,0x0);

    /*testing for RO STAT: addr=0x1006000c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: rawabef                  field_range: 15:15            field_access: ro  
    field_name: jegabef                  field_range: 14:14            field_access: ro  
    field_name: rchabef                  field_range: 13:13            field_access: ro  
    field_name: gchabef                  field_range: 12:12            field_access: ro  
    field_name: bchabef                  field_range: 11:11            field_access: ro  
    field_name: rgb888abef               field_range: 10:10            field_access: ro  
    field_name: rgb565abef               field_range: 9:9              field_access: ro  
    field_name: grayscaabef              field_range: 8:8              field_access: ro  
    field_name: histabef                 field_range: 7:7              field_access: ro  
    field_name: oddevnflg                field_range: 6:6              field_access: ro  
    field_name: vs                       field_range: 5:5              field_access: ro  
    field_name: hs                       field_range: 4:4              field_access: ro  
    field_name: histerr                  field_range: 3:3              field_access: ro  
    field_name: vsf                      field_range: 2:2              field_access: ro  
    field_name: esef                     field_range: 1:1              field_access: ro  
    field_name: eff                      field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1006000c,0x0);

    /*testing for  INTEN: addr=0x10060010*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elie                     field_range: 5:5              field_access: rw  
    field_name: vsie                     field_range: 4:4              field_access: rw  
    field_name: eseie                    field_range: 3:3              field_access: rw  
    field_name: efie                     field_range: 2:2              field_access: rw  
    field_name: ovrie                    field_range: 1:1              field_access: rw  
    field_name: busrie                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060010,0x0);

    /*testing for RO INTF: addr=0x10060014*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elmf                     field_range: 5:5              field_access: ro  
    field_name: vsmf                     field_range: 4:4              field_access: ro  
    field_name: esemf                    field_range: 3:3              field_access: ro  
    field_name: efmf                     field_range: 2:2              field_access: ro  
    field_name: ovrmf                    field_range: 1:1              field_access: ro  
    field_name: busrmf                   field_range: 0:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x10060014,0x0);

    /*testing for  INTC: addr=0x10060018*/
    /*
    field_name: reserved                 field_range: 31:6             field_access: ro  
    field_name: elfc                     field_range: 5:5              field_access: rw  
    field_name: vsfc                     field_range: 4:4              field_access: rw  
    field_name: esefc                    field_range: 3:3              field_access: rw  
    field_name: effc                     field_range: 2:2              field_access: rw  
    field_name: ovrfc                    field_range: 1:1              field_access: rw  
    field_name: busrfc                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060018,0x0);

    /*testing for EWR SC: addr=0x1006001c*/
    /*
    field_name: fe                       field_range: 31:24            field_access: rw  
    field_name: le                       field_range: 23:16            field_access: rw  
    field_name: ls                       field_range: 15:8             field_access: rw  
    field_name: fs                       field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1006001c,0x0);

    /*testing for EWR SCUMSK: addr=0x10060020*/
    /*
    field_name: fem                      field_range: 31:24            field_access: rw  
    field_name: lem                      field_range: 23:16            field_access: rw  
    field_name: lsm                      field_range: 15:8             field_access: rw  
    field_name: fsm                      field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060020,0x0);

    /*testing for  CWSPOS: addr=0x10060024*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsp                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsp                     field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060024,0x0);

    /*testing for  CWSZ: addr=0x10060028*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: wvsz                     field_range: 29:16            field_access: rw  
    field_name: reserved                 field_range: 15:14            field_access: ro  
    field_name: whsz                     field_range: 13:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060028,0x0);

    /*testing for EWR DATA: addr=0x1006002c*/
    /*
    field_name: alphch                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006002c,0x0);

    /*testing for  OUT_CTL: addr=0x10060030*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: rawaben                  field_range: 17:17            field_access: rw  
    field_name: jegaben                  field_range: 16:16            field_access: rw  
    field_name: rchaben                  field_range: 15:15            field_access: rw  
    field_name: gchaben                  field_range: 14:14            field_access: rw  
    field_name: bchaben                  field_range: 13:13            field_access: rw  
    field_name: rgb888aben               field_range: 12:12            field_access: rw  
    field_name: rgb565aben               field_range: 11:11            field_access: rw  
    field_name: grayscaaben              field_range: 10:10            field_access: rw  
    field_name: histaben                 field_range: 9:9              field_access: rw  
    field_name: rawen                    field_range: 8:8              field_access: rw  
    field_name: jegen                    field_range: 7:7              field_access: rw  
    field_name: rchen                    field_range: 6:6              field_access: rw  
    field_name: gchen                    field_range: 5:5              field_access: rw  
    field_name: bchen                    field_range: 4:4              field_access: rw  
    field_name: rgb888en                 field_range: 3:3              field_access: rw  
    field_name: rgb565en                 field_range: 2:2              field_access: rw  
    field_name: grayscaen                field_range: 1:1              field_access: rw  
    field_name: histen                   field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10060030,0x0);

    /*testing for EWR ADDR_HISTRLA: addr=0x10060034*/
    /*
    field_name: histrla                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060034,0x0);

    /*testing for EWR ADDR_HISTRLB: addr=0x10060038*/
    /*
    field_name: histrlb                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060038,0x0);

    /*testing for EWR ADDR_HISTGLA: addr=0x1006003c*/
    /*
    field_name: histgla                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006003c,0x0);

    /*testing for EWR ADDR_HISTGLB: addr=0x10060040*/
    /*
    field_name: histglb                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060040,0x0);

    /*testing for EWR ADDR_HISTBLA: addr=0x10060044*/
    /*
    field_name: histbla                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060044,0x0);

    /*testing for EWR ADDR_HISTBLB: addr=0x10060048*/
    /*
    field_name: histblb                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060048,0x0);

    /*testing for EWR ADDR_RAWLA: addr=0x1006004c*/
    /*
    field_name: rawla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006004c,0x0);

    /*testing for EWR ADDR_RAWLB: addr=0x10060050*/
    /*
    field_name: rawlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060050,0x0);

    /*testing for EWR ADDR_JPGLA: addr=0x10060054*/
    /*
    field_name: jpgla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060054,0x0);

    /*testing for EWR ADDR_JPGLB: addr=0x10060058*/
    /*
    field_name: jpglb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060058,0x0);

    /*testing for EWR ADDR_RCHLA: addr=0x1006005c*/
    /*
    field_name: rchla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006005c,0x0);

    /*testing for EWR ADDR_RCHLB: addr=0x10060060*/
    /*
    field_name: rchlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060060,0x0);

    /*testing for EWR ADDR_GCHLA: addr=0x10060064*/
    /*
    field_name: gchla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060064,0x0);

    /*testing for EWR ADDR_GCHLB: addr=0x10060068*/
    /*
    field_name: gchlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060068,0x0);

    /*testing for EWR ADDR_BCHLA: addr=0x1006006c*/
    /*
    field_name: bchla                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006006c,0x0);

    /*testing for EWR ADDR_BCHLB: addr=0x10060070*/
    /*
    field_name: bchlb                    field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060070,0x0);

    /*testing for EWR ADDR_ARGBLA: addr=0x10060074*/
    /*
    field_name: argbla                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060074,0x0);

    /*testing for EWR ADDR_ARGBLB: addr=0x10060078*/
    /*
    field_name: argblb                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060078,0x0);

    /*testing for EWR ADDR_RGB565LA: addr=0x1006007c*/
    /*
    field_name: rgb565la                 field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006007c,0x0);

    /*testing for EWR ADDR_RGB565LB: addr=0x10060080*/
    /*
    field_name: rgb565lb                 field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060080,0x0);

    /*testing for EWR ADDR_GRAYLA: addr=0x10060084*/
    /*
    field_name: grayla                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060084,0x0);

    /*testing for EWR ADDR_GRAYLB: addr=0x10060088*/
    /*
    field_name: graylb                   field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060088,0x0);

    /*testing for  LENTH: addr=0x1006008c*/
    /*
    field_name: reserved                 field_range: 31:25            field_access: ro  
    field_name: lenth                    field_range: 24:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1006008c,0x0);

    /*testing for RO PIXNUM: addr=0x10060090*/
    /*
    field_name: pixnum                   field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10060090,0x0);

    /*testing for RO LINENUM: addr=0x10060094*/
    /*
    field_name: linenum                  field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x10060094,0x0);

    /*testing for  CAMDIV: addr=0x10060098*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: camdiv                   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10060098,0x0);

    /*testing for RO VERSION: addr=0x1006009c*/
    /*
    field_name: version                  field_range: 31:0             field_access: ro  
    */
    REG_DefVal_CHECK(0x1006009c,0x10006);

    #endif

    #ifdef MISC_HAS_DCMI0_CLK_DIV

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
