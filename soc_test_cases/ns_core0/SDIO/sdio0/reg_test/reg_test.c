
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
    #ifdef MISC_HAS_SDIO0_HAS_CLK

        sdio0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR POR DEVAL *********************/

    /*testing for EWR CMD_ARG: addr=0x10030024*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030024,0x0);

    /*testing for EWR DATA_SETUP: addr=0x10030028*/
    /*
    field_name: block_size               field_range: 31:20            field_access: rw  
    field_name: block_num                field_range: 19:4             field_access: rw  
    field_name: data_mode                field_range: 3:2              field_access: rw  
    field_name: data_rwn                 field_range: 1:1              field_access: rw  
    field_name: data_en                  field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030028,0x0);

    /*testing for  START: addr=0x1003002c*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: start                    field_range: 0:0              field_access: w1c 
    */
    REG_DefVal_CHECK(0x1003002c,0x0);

    /*testing for EWR CLK_DIV: addr=0x10030040*/
    /*
    field_name: div                      field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030040,0x0);

    /*testing for  STOP_CMD_OP: addr=0x10030048*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: cmd_op                   field_range: 13:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: type_crc_check_err       field_range: 5:5              field_access: rw  
    field_name: type_power_up            field_range: 4:4              field_access: rw  
    field_name: type_busy                field_range: 3:3              field_access: rw  
    field_name: type_crc                 field_range: 2:2              field_access: rw  
    field_name: type_136bit              field_range: 1:1              field_access: rw  
    field_name: type_no_rsp              field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030048,0x0);

    /*testing for EWR STOP_CMD_ARG: addr=0x1003004c*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1003004c,0x0);

    /*testing for EWR DATA_TIMEOUT: addr=0x10030050*/
    /*
    field_name: data_timeout_cnt         field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030050,0x7ff);

    /*testing for  CMD_POWERUP: addr=0x10030054*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_powerup_cnt          field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030054,0x49);

    /*testing for  CMD_WAIT_RSP: addr=0x10030058*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_rsp_cnt         field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030058,0x64);

    /*testing for  CMD_WAIT_EOT: addr=0x1003005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_eot_cnt         field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1003005c,0x10);

    /*testing for  TX_DATA: addr=0x10030060*/
    /*
    field_name: tx_data                  field_range: 31:0             field_access: wo  
    */
    REG_DefVal_CHECK(0x10030060,0x0);

    /*testing for  TX_MARK: addr=0x10030068*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: tx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030068,0x0);

    /*testing for  RX_MARK: addr=0x1003006c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: rx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1003006c,0x0);

    /*testing for  IE: addr=0x10030074*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: boot_ack_fail_en         field_range: 14:14            field_access: rw  
    field_name: boot_ack_pass_en         field_range: 13:13            field_access: rw  
    field_name: voltage_switch_fail_en   field_range: 12:12            field_access: rw  
    field_name: voltage_switch_pass_en   field_range: 11:11            field_access: rw  
    field_name: busy0_end_en             field_range: 10:10            field_access: rw  
    field_name: block_done_en            field_range: 9:9              field_access: rw  
    field_name: irq_check_en             field_range: 8:8              field_access: rw  
    field_name: rxovf_err_en             field_range: 7:7              field_access: rw  
    field_name: rxudr_err_en             field_range: 6:6              field_access: rw  
    field_name: txovf_err_en             field_range: 5:5              field_access: rw  
    field_name: txudr_err_en             field_range: 4:4              field_access: rw  
    field_name: err_irq_en               field_range: 3:3              field_access: rw  
    field_name: eot_irq_en               field_range: 2:2              field_access: rw  
    field_name: rx_irq_en                field_range: 1:1              field_access: rw  
    field_name: tx_irq_en                field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030074,0x0);

    /*testing for EWR SAMPLE_DDR: addr=0x10030078*/
    /*
    field_name: ddr_delay                field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030078,0x0);

    /*testing for EWR DATA_TX_DELAY: addr=0x10030084*/
    /*
    field_name: data_tx_delay_cnt        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030084,0x7);

    /*testing for  DATA_CRC_TOKEN: addr=0x10030088*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: data_crc_token_cnt       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030088,0x20);

    /*testing for RO CRC_VALUE: addr=0x1003008c*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: stop_cmd_crc             field_range: 14:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: cmd_crc                  field_range: 6:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1003008c,0x0);

    /*testing for  STOP: addr=0x10030094*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: stop                     field_range: 0:0              field_access: w1c 
    */
    REG_DefVal_CHECK(0x10030094,0x0);

    /*testing for  PAD_CTRL: addr=0x10030098*/
    /*
    field_name: reserved                 field_range: 31:10            field_access: ro  
    field_name: pad_ctrl                 field_range: 9:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030098,0x3ff);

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

    /*testing for EWR CMD_ARG: addr=0x10030024*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030024, 0x0);

    /*testing for EWR DATA_SETUP: addr=0x10030028*/
    /*
    field_name: block_size               field_range: 31:20            field_access: rw  
    field_name: block_num                field_range: 19:4             field_access: rw  
    field_name: data_mode                field_range: 3:2              field_access: rw  
    field_name: data_rwn                 field_range: 1:1              field_access: rw  
    field_name: data_en                  field_range: 0:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10030028, 0x0);

    /*testing for  START: addr=0x1003002c*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: start                    field_range: 0:0              field_access: w1c 
    */
    REG_PWR_Double_Check(0x1003002c, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1003002c, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1003002c, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1003002c, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for EWR CLK_DIV: addr=0x10030040*/
    /*
    field_name: div                      field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030040, 0x0);

    /*testing for  STOP_CMD_OP: addr=0x10030048*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: cmd_op                   field_range: 13:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: type_crc_check_err       field_range: 5:5              field_access: rw  
    field_name: type_power_up            field_range: 4:4              field_access: rw  
    field_name: type_busy                field_range: 3:3              field_access: rw  
    field_name: type_crc                 field_range: 2:2              field_access: rw  
    field_name: type_136bit              field_range: 1:1              field_access: rw  
    field_name: type_no_rsp              field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030048, 0x0, (0x00000000 & 0x3f3f | 0), 0x0, 0x3f3f);

    REG_PWR_Double_Check(0x10030048, 0x0, (0xFFFFFFFF & 0x3f3f | 0), 0x3f3f, 0x3f3f);

    REG_PWR_Double_Check(0x10030048, 0x0, (0x55555555 & 0x3f3f | 0), 0x1515, 0x3f3f);

    REG_PWR_Double_Check(0x10030048, 0x0, (0xAAAAAAAA & 0x3f3f | 0), 0x2a2a, 0x3f3f);

    /*testing for EWR STOP_CMD_ARG: addr=0x1003004c*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1003004c, 0x0);

    /*testing for EWR DATA_TIMEOUT: addr=0x10030050*/
    /*
    field_name: data_timeout_cnt         field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030050, 0x7ff);

    /*testing for  CMD_POWERUP: addr=0x10030054*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_powerup_cnt          field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10030054, 0x49, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10030054, 0x49, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10030054, 0x49, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10030054, 0x49, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  CMD_WAIT_RSP: addr=0x10030058*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_rsp_cnt         field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10030058, 0x64, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10030058, 0x64, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10030058, 0x64, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10030058, 0x64, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  CMD_WAIT_EOT: addr=0x1003005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_eot_cnt         field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1003005c, 0x10, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x1003005c, 0x10, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x1003005c, 0x10, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x1003005c, 0x10, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  TX_DATA: addr=0x10030060*/
    /*
    field_name: tx_data                  field_range: 31:0             field_access: wo  
    */
    REG_PWR_Double_Check(0x10030060, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030060, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030060, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030060, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  TX_MARK: addr=0x10030068*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: tx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030068, 0x0, (0x00000000 & 0x7f | 0), 0x0, 0x7f);

    REG_PWR_Double_Check(0x10030068, 0x0, (0xFFFFFFFF & 0x7f | 0), 0x7f, 0x7f);

    REG_PWR_Double_Check(0x10030068, 0x0, (0x55555555 & 0x7f | 0), 0x55, 0x7f);

    REG_PWR_Double_Check(0x10030068, 0x0, (0xAAAAAAAA & 0x7f | 0), 0x2a, 0x7f);

    /*testing for  RX_MARK: addr=0x1003006c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: rx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1003006c, 0x0, (0x00000000 & 0x7f | 0), 0x0, 0x7f);

    REG_PWR_Double_Check(0x1003006c, 0x0, (0xFFFFFFFF & 0x7f | 0), 0x7f, 0x7f);

    REG_PWR_Double_Check(0x1003006c, 0x0, (0x55555555 & 0x7f | 0), 0x55, 0x7f);

    REG_PWR_Double_Check(0x1003006c, 0x0, (0xAAAAAAAA & 0x7f | 0), 0x2a, 0x7f);

    /*testing for  IE: addr=0x10030074*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: boot_ack_fail_en         field_range: 14:14            field_access: rw  
    field_name: boot_ack_pass_en         field_range: 13:13            field_access: rw  
    field_name: voltage_switch_fail_en   field_range: 12:12            field_access: rw  
    field_name: voltage_switch_pass_en   field_range: 11:11            field_access: rw  
    field_name: busy0_end_en             field_range: 10:10            field_access: rw  
    field_name: block_done_en            field_range: 9:9              field_access: rw  
    field_name: irq_check_en             field_range: 8:8              field_access: rw  
    field_name: rxovf_err_en             field_range: 7:7              field_access: rw  
    field_name: rxudr_err_en             field_range: 6:6              field_access: rw  
    field_name: txovf_err_en             field_range: 5:5              field_access: rw  
    field_name: txudr_err_en             field_range: 4:4              field_access: rw  
    field_name: err_irq_en               field_range: 3:3              field_access: rw  
    field_name: eot_irq_en               field_range: 2:2              field_access: rw  
    field_name: rx_irq_en                field_range: 1:1              field_access: rw  
    field_name: tx_irq_en                field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030074, 0x0, (0x00000000 & 0x7fff | 0), 0x0, 0x7fff);

    REG_PWR_Double_Check(0x10030074, 0x0, (0xFFFFFFFF & 0x7fff | 0), 0x7fff, 0x7fff);

    REG_PWR_Double_Check(0x10030074, 0x0, (0x55555555 & 0x7fff | 0), 0x5555, 0x7fff);

    REG_PWR_Double_Check(0x10030074, 0x0, (0xAAAAAAAA & 0x7fff | 0), 0x2aaa, 0x7fff);

    /*testing for EWR SAMPLE_DDR: addr=0x10030078*/
    /*
    field_name: ddr_delay                field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030078, 0x0);

    /*testing for EWR DATA_TX_DELAY: addr=0x10030084*/
    /*
    field_name: data_tx_delay_cnt        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030084, 0x7);

    /*testing for  DATA_CRC_TOKEN: addr=0x10030088*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: data_crc_token_cnt       field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10030088, 0x20, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10030088, 0x20, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10030088, 0x20, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10030088, 0x20, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for RO CRC_VALUE: addr=0x1003008c*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: stop_cmd_crc             field_range: 14:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: cmd_crc                  field_range: 6:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1003008c, 0x0, 0xFFFFFFFF);

    /*testing for  STOP: addr=0x10030094*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: stop                     field_range: 0:0              field_access: w1c 
    */
    REG_PWR_Double_Check(0x10030094, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030094, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030094, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030094, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  PAD_CTRL: addr=0x10030098*/
    /*
    field_name: reserved                 field_range: 31:10            field_access: ro  
    field_name: pad_ctrl                 field_range: 9:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030098, 0x3ff, (0x00000000 & 0x3ff | 0), 0x0, 0x3ff);

    REG_PWR_Double_Check(0x10030098, 0x3ff, (0xFFFFFFFF & 0x3ff | 0), 0x3ff, 0x3ff);

    REG_PWR_Double_Check(0x10030098, 0x3ff, (0x55555555 & 0x3ff | 0), 0x155, 0x3ff);

    REG_PWR_Double_Check(0x10030098, 0x3ff, (0xAAAAAAAA & 0x3ff | 0), 0x2aa, 0x3ff);

    delta_mcycle1=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle1;

    /*********************TEST FOR CLOCK DIVISION 36*********************/

    #ifdef MISC_HAS_SDIO0_CLK_DIV

    sdio0_clk_div(35);

    start_mcycle2=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for EWR CMD_ARG: addr=0x10030024*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030024, 0x0);

    /*testing for EWR DATA_SETUP: addr=0x10030028*/
    /*
    field_name: block_size               field_range: 31:20            field_access: rw  
    field_name: block_num                field_range: 19:4             field_access: rw  
    field_name: data_mode                field_range: 3:2              field_access: rw  
    field_name: data_rwn                 field_range: 1:1              field_access: rw  
    field_name: data_en                  field_range: 0:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x10030028, 0x0);

    /*testing for  START: addr=0x1003002c*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: start                    field_range: 0:0              field_access: w1c 
    */
    REG_PWR_Double_Check(0x1003002c, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1003002c, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1003002c, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x1003002c, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for EWR CLK_DIV: addr=0x10030040*/
    /*
    field_name: div                      field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030040, 0x0);

    /*testing for  STOP_CMD_OP: addr=0x10030048*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: cmd_op                   field_range: 13:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: type_crc_check_err       field_range: 5:5              field_access: rw  
    field_name: type_power_up            field_range: 4:4              field_access: rw  
    field_name: type_busy                field_range: 3:3              field_access: rw  
    field_name: type_crc                 field_range: 2:2              field_access: rw  
    field_name: type_136bit              field_range: 1:1              field_access: rw  
    field_name: type_no_rsp              field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030048, 0x0, (0x00000000 & 0x3f3f | 0), 0x0, 0x3f3f);

    REG_PWR_Double_Check(0x10030048, 0x0, (0xFFFFFFFF & 0x3f3f | 0), 0x3f3f, 0x3f3f);

    REG_PWR_Double_Check(0x10030048, 0x0, (0x55555555 & 0x3f3f | 0), 0x1515, 0x3f3f);

    REG_PWR_Double_Check(0x10030048, 0x0, (0xAAAAAAAA & 0x3f3f | 0), 0x2a2a, 0x3f3f);

    /*testing for EWR STOP_CMD_ARG: addr=0x1003004c*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x1003004c, 0x0);

    /*testing for EWR DATA_TIMEOUT: addr=0x10030050*/
    /*
    field_name: data_timeout_cnt         field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030050, 0x7ff);

    /*testing for  CMD_POWERUP: addr=0x10030054*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_powerup_cnt          field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10030054, 0x49, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10030054, 0x49, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10030054, 0x49, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10030054, 0x49, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  CMD_WAIT_RSP: addr=0x10030058*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_rsp_cnt         field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10030058, 0x64, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10030058, 0x64, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10030058, 0x64, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10030058, 0x64, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  CMD_WAIT_EOT: addr=0x1003005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_eot_cnt         field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x1003005c, 0x10, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x1003005c, 0x10, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x1003005c, 0x10, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x1003005c, 0x10, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  TX_DATA: addr=0x10030060*/
    /*
    field_name: tx_data                  field_range: 31:0             field_access: wo  
    */
    REG_PWR_Double_Check(0x10030060, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030060, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030060, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030060, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  TX_MARK: addr=0x10030068*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: tx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030068, 0x0, (0x00000000 & 0x7f | 0), 0x0, 0x7f);

    REG_PWR_Double_Check(0x10030068, 0x0, (0xFFFFFFFF & 0x7f | 0), 0x7f, 0x7f);

    REG_PWR_Double_Check(0x10030068, 0x0, (0x55555555 & 0x7f | 0), 0x55, 0x7f);

    REG_PWR_Double_Check(0x10030068, 0x0, (0xAAAAAAAA & 0x7f | 0), 0x2a, 0x7f);

    /*testing for  RX_MARK: addr=0x1003006c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: rx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x1003006c, 0x0, (0x00000000 & 0x7f | 0), 0x0, 0x7f);

    REG_PWR_Double_Check(0x1003006c, 0x0, (0xFFFFFFFF & 0x7f | 0), 0x7f, 0x7f);

    REG_PWR_Double_Check(0x1003006c, 0x0, (0x55555555 & 0x7f | 0), 0x55, 0x7f);

    REG_PWR_Double_Check(0x1003006c, 0x0, (0xAAAAAAAA & 0x7f | 0), 0x2a, 0x7f);

    /*testing for  IE: addr=0x10030074*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: boot_ack_fail_en         field_range: 14:14            field_access: rw  
    field_name: boot_ack_pass_en         field_range: 13:13            field_access: rw  
    field_name: voltage_switch_fail_en   field_range: 12:12            field_access: rw  
    field_name: voltage_switch_pass_en   field_range: 11:11            field_access: rw  
    field_name: busy0_end_en             field_range: 10:10            field_access: rw  
    field_name: block_done_en            field_range: 9:9              field_access: rw  
    field_name: irq_check_en             field_range: 8:8              field_access: rw  
    field_name: rxovf_err_en             field_range: 7:7              field_access: rw  
    field_name: rxudr_err_en             field_range: 6:6              field_access: rw  
    field_name: txovf_err_en             field_range: 5:5              field_access: rw  
    field_name: txudr_err_en             field_range: 4:4              field_access: rw  
    field_name: err_irq_en               field_range: 3:3              field_access: rw  
    field_name: eot_irq_en               field_range: 2:2              field_access: rw  
    field_name: rx_irq_en                field_range: 1:1              field_access: rw  
    field_name: tx_irq_en                field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030074, 0x0, (0x00000000 & 0x7fff | 0), 0x0, 0x7fff);

    REG_PWR_Double_Check(0x10030074, 0x0, (0xFFFFFFFF & 0x7fff | 0), 0x7fff, 0x7fff);

    REG_PWR_Double_Check(0x10030074, 0x0, (0x55555555 & 0x7fff | 0), 0x5555, 0x7fff);

    REG_PWR_Double_Check(0x10030074, 0x0, (0xAAAAAAAA & 0x7fff | 0), 0x2aaa, 0x7fff);

    /*testing for EWR SAMPLE_DDR: addr=0x10030078*/
    /*
    field_name: ddr_delay                field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030078, 0x0);

    /*testing for EWR DATA_TX_DELAY: addr=0x10030084*/
    /*
    field_name: data_tx_delay_cnt        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x10030084, 0x7);

    /*testing for  DATA_CRC_TOKEN: addr=0x10030088*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: data_crc_token_cnt       field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x10030088, 0x20, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x10030088, 0x20, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x10030088, 0x20, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x10030088, 0x20, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for RO CRC_VALUE: addr=0x1003008c*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: stop_cmd_crc             field_range: 14:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: cmd_crc                  field_range: 6:0              field_access: ro  
    */
    REG_RO_Double_Check(0x1003008c, 0x0, 0xFFFFFFFF);

    /*testing for  STOP: addr=0x10030094*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: stop                     field_range: 0:0              field_access: w1c 
    */
    REG_PWR_Double_Check(0x10030094, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030094, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030094, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x10030094, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  PAD_CTRL: addr=0x10030098*/
    /*
    field_name: reserved                 field_range: 31:10            field_access: ro  
    field_name: pad_ctrl                 field_range: 9:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x10030098, 0x3ff, (0x00000000 & 0x3ff | 0), 0x0, 0x3ff);

    REG_PWR_Double_Check(0x10030098, 0x3ff, (0xFFFFFFFF & 0x3ff | 0), 0x3ff, 0x3ff);

    REG_PWR_Double_Check(0x10030098, 0x3ff, (0x55555555 & 0x3ff | 0), 0x155, 0x3ff);

    REG_PWR_Double_Check(0x10030098, 0x3ff, (0xAAAAAAAA & 0x3ff | 0), 0x2aa, 0x3ff);

    delta_mcycle2=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle2;

    sdio0_clk_div(0);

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
    #ifdef MISC_HAS_SDIO0_HAS_CLK

    sdio0_clk_en(DISABLE);

    /*testing for EWR CMD_ARG: addr=0x10030024*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030024);

    /*testing for EWR DATA_SETUP: addr=0x10030028*/
    /*
    field_name: block_size               field_range: 31:20            field_access: rw  
    field_name: block_num                field_range: 19:4             field_access: rw  
    field_name: data_mode                field_range: 3:2              field_access: rw  
    field_name: data_rwn                 field_range: 1:1              field_access: rw  
    field_name: data_en                  field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030028);

    /*testing for  START: addr=0x1003002c*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: start                    field_range: 0:0              field_access: w1c 
    */
    REG_CLK_DIS_CHECK(0x1003002c);

    /*testing for EWR CLK_DIV: addr=0x10030040*/
    /*
    field_name: div                      field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030040);

    /*testing for  STOP_CMD_OP: addr=0x10030048*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: cmd_op                   field_range: 13:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: type_crc_check_err       field_range: 5:5              field_access: rw  
    field_name: type_power_up            field_range: 4:4              field_access: rw  
    field_name: type_busy                field_range: 3:3              field_access: rw  
    field_name: type_crc                 field_range: 2:2              field_access: rw  
    field_name: type_136bit              field_range: 1:1              field_access: rw  
    field_name: type_no_rsp              field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030048);

    /*testing for EWR STOP_CMD_ARG: addr=0x1003004c*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1003004c);

    /*testing for EWR DATA_TIMEOUT: addr=0x10030050*/
    /*
    field_name: data_timeout_cnt         field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030050);

    /*testing for  CMD_POWERUP: addr=0x10030054*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_powerup_cnt          field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030054);

    /*testing for  CMD_WAIT_RSP: addr=0x10030058*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_rsp_cnt         field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030058);

    /*testing for  CMD_WAIT_EOT: addr=0x1003005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_eot_cnt         field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1003005c);

    /*testing for  TX_DATA: addr=0x10030060*/
    /*
    field_name: tx_data                  field_range: 31:0             field_access: wo  
    */
    REG_CLK_DIS_CHECK(0x10030060);

    /*testing for  TX_MARK: addr=0x10030068*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: tx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030068);

    /*testing for  RX_MARK: addr=0x1003006c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: rx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1003006c);

    /*testing for  IE: addr=0x10030074*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: boot_ack_fail_en         field_range: 14:14            field_access: rw  
    field_name: boot_ack_pass_en         field_range: 13:13            field_access: rw  
    field_name: voltage_switch_fail_en   field_range: 12:12            field_access: rw  
    field_name: voltage_switch_pass_en   field_range: 11:11            field_access: rw  
    field_name: busy0_end_en             field_range: 10:10            field_access: rw  
    field_name: block_done_en            field_range: 9:9              field_access: rw  
    field_name: irq_check_en             field_range: 8:8              field_access: rw  
    field_name: rxovf_err_en             field_range: 7:7              field_access: rw  
    field_name: rxudr_err_en             field_range: 6:6              field_access: rw  
    field_name: txovf_err_en             field_range: 5:5              field_access: rw  
    field_name: txudr_err_en             field_range: 4:4              field_access: rw  
    field_name: err_irq_en               field_range: 3:3              field_access: rw  
    field_name: eot_irq_en               field_range: 2:2              field_access: rw  
    field_name: rx_irq_en                field_range: 1:1              field_access: rw  
    field_name: tx_irq_en                field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030074);

    /*testing for EWR SAMPLE_DDR: addr=0x10030078*/
    /*
    field_name: ddr_delay                field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030078);

    /*testing for EWR DATA_TX_DELAY: addr=0x10030084*/
    /*
    field_name: data_tx_delay_cnt        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030084);

    /*testing for  DATA_CRC_TOKEN: addr=0x10030088*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: data_crc_token_cnt       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030088);

    /*testing for RO CRC_VALUE: addr=0x1003008c*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: stop_cmd_crc             field_range: 14:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: cmd_crc                  field_range: 6:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1003008c);

    /*testing for  STOP: addr=0x10030094*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: stop                     field_range: 0:0              field_access: w1c 
    */
    REG_CLK_DIS_CHECK(0x10030094);

    /*testing for  PAD_CTRL: addr=0x10030098*/
    /*
    field_name: reserved                 field_range: 31:10            field_access: ro  
    field_name: pad_ctrl                 field_range: 9:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030098);

    sdio0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR CLOCK RESET*********************/

    #ifdef MISC_HAS_SDIO0_RST

    sdio0_set_rst(DISABLE);

    /*testing for EWR CMD_ARG: addr=0x10030024*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030024);

    /*testing for EWR DATA_SETUP: addr=0x10030028*/
    /*
    field_name: block_size               field_range: 31:20            field_access: rw  
    field_name: block_num                field_range: 19:4             field_access: rw  
    field_name: data_mode                field_range: 3:2              field_access: rw  
    field_name: data_rwn                 field_range: 1:1              field_access: rw  
    field_name: data_en                  field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030028);

    /*testing for  START: addr=0x1003002c*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: start                    field_range: 0:0              field_access: w1c 
    */
    REG_CLK_DIS_CHECK(0x1003002c);

    /*testing for EWR CLK_DIV: addr=0x10030040*/
    /*
    field_name: div                      field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030040);

    /*testing for  STOP_CMD_OP: addr=0x10030048*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: cmd_op                   field_range: 13:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: type_crc_check_err       field_range: 5:5              field_access: rw  
    field_name: type_power_up            field_range: 4:4              field_access: rw  
    field_name: type_busy                field_range: 3:3              field_access: rw  
    field_name: type_crc                 field_range: 2:2              field_access: rw  
    field_name: type_136bit              field_range: 1:1              field_access: rw  
    field_name: type_no_rsp              field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030048);

    /*testing for EWR STOP_CMD_ARG: addr=0x1003004c*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1003004c);

    /*testing for EWR DATA_TIMEOUT: addr=0x10030050*/
    /*
    field_name: data_timeout_cnt         field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030050);

    /*testing for  CMD_POWERUP: addr=0x10030054*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_powerup_cnt          field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030054);

    /*testing for  CMD_WAIT_RSP: addr=0x10030058*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_rsp_cnt         field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030058);

    /*testing for  CMD_WAIT_EOT: addr=0x1003005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_eot_cnt         field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1003005c);

    /*testing for  TX_DATA: addr=0x10030060*/
    /*
    field_name: tx_data                  field_range: 31:0             field_access: wo  
    */
    REG_CLK_DIS_CHECK(0x10030060);

    /*testing for  TX_MARK: addr=0x10030068*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: tx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030068);

    /*testing for  RX_MARK: addr=0x1003006c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: rx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x1003006c);

    /*testing for  IE: addr=0x10030074*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: boot_ack_fail_en         field_range: 14:14            field_access: rw  
    field_name: boot_ack_pass_en         field_range: 13:13            field_access: rw  
    field_name: voltage_switch_fail_en   field_range: 12:12            field_access: rw  
    field_name: voltage_switch_pass_en   field_range: 11:11            field_access: rw  
    field_name: busy0_end_en             field_range: 10:10            field_access: rw  
    field_name: block_done_en            field_range: 9:9              field_access: rw  
    field_name: irq_check_en             field_range: 8:8              field_access: rw  
    field_name: rxovf_err_en             field_range: 7:7              field_access: rw  
    field_name: rxudr_err_en             field_range: 6:6              field_access: rw  
    field_name: txovf_err_en             field_range: 5:5              field_access: rw  
    field_name: txudr_err_en             field_range: 4:4              field_access: rw  
    field_name: err_irq_en               field_range: 3:3              field_access: rw  
    field_name: eot_irq_en               field_range: 2:2              field_access: rw  
    field_name: rx_irq_en                field_range: 1:1              field_access: rw  
    field_name: tx_irq_en                field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030074);

    /*testing for EWR SAMPLE_DDR: addr=0x10030078*/
    /*
    field_name: ddr_delay                field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030078);

    /*testing for EWR DATA_TX_DELAY: addr=0x10030084*/
    /*
    field_name: data_tx_delay_cnt        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030084);

    /*testing for  DATA_CRC_TOKEN: addr=0x10030088*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: data_crc_token_cnt       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030088);

    /*testing for RO CRC_VALUE: addr=0x1003008c*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: stop_cmd_crc             field_range: 14:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: cmd_crc                  field_range: 6:0              field_access: ro  
    */
    REG_CLK_DIS_CHECK(0x1003008c);

    /*testing for  STOP: addr=0x10030094*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: stop                     field_range: 0:0              field_access: w1c 
    */
    REG_CLK_DIS_CHECK(0x10030094);

    /*testing for  PAD_CTRL: addr=0x10030098*/
    /*
    field_name: reserved                 field_range: 31:10            field_access: ro  
    field_name: pad_ctrl                 field_range: 9:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x10030098);

    sdio0_set_rst(ENABLE);

    /*testing for EWR CMD_ARG: addr=0x10030024*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030024,0x0);

    /*testing for EWR DATA_SETUP: addr=0x10030028*/
    /*
    field_name: block_size               field_range: 31:20            field_access: rw  
    field_name: block_num                field_range: 19:4             field_access: rw  
    field_name: data_mode                field_range: 3:2              field_access: rw  
    field_name: data_rwn                 field_range: 1:1              field_access: rw  
    field_name: data_en                  field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030028,0x0);

    /*testing for  START: addr=0x1003002c*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: start                    field_range: 0:0              field_access: w1c 
    */
    REG_DefVal_CHECK(0x1003002c,0x0);

    /*testing for EWR CLK_DIV: addr=0x10030040*/
    /*
    field_name: div                      field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030040,0x0);

    /*testing for  STOP_CMD_OP: addr=0x10030048*/
    /*
    field_name: reserved                 field_range: 31:14            field_access: ro  
    field_name: cmd_op                   field_range: 13:8             field_access: rw  
    field_name: reserved                 field_range: 7:6              field_access: ro  
    field_name: type_crc_check_err       field_range: 5:5              field_access: rw  
    field_name: type_power_up            field_range: 4:4              field_access: rw  
    field_name: type_busy                field_range: 3:3              field_access: rw  
    field_name: type_crc                 field_range: 2:2              field_access: rw  
    field_name: type_136bit              field_range: 1:1              field_access: rw  
    field_name: type_no_rsp              field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030048,0x0);

    /*testing for EWR STOP_CMD_ARG: addr=0x1003004c*/
    /*
    field_name: cmd_arg                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1003004c,0x0);

    /*testing for EWR DATA_TIMEOUT: addr=0x10030050*/
    /*
    field_name: data_timeout_cnt         field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030050,0x7ff);

    /*testing for  CMD_POWERUP: addr=0x10030054*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_powerup_cnt          field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030054,0x49);

    /*testing for  CMD_WAIT_RSP: addr=0x10030058*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_rsp_cnt         field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030058,0x64);

    /*testing for  CMD_WAIT_EOT: addr=0x1003005c*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: cmd_wait_eot_cnt         field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x1003005c,0x10);

    /*testing for  TX_DATA: addr=0x10030060*/
    /*
    field_name: tx_data                  field_range: 31:0             field_access: wo  
    */
    REG_DefVal_CHECK(0x10030060,0x0);

    /*testing for  TX_MARK: addr=0x10030068*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: tx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030068,0x0);

    /*testing for  RX_MARK: addr=0x1003006c*/
    /*
    field_name: reserved                 field_range: 31:7             field_access: ro  
    field_name: rx_mark                  field_range: 6:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x1003006c,0x0);

    /*testing for  IE: addr=0x10030074*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: boot_ack_fail_en         field_range: 14:14            field_access: rw  
    field_name: boot_ack_pass_en         field_range: 13:13            field_access: rw  
    field_name: voltage_switch_fail_en   field_range: 12:12            field_access: rw  
    field_name: voltage_switch_pass_en   field_range: 11:11            field_access: rw  
    field_name: busy0_end_en             field_range: 10:10            field_access: rw  
    field_name: block_done_en            field_range: 9:9              field_access: rw  
    field_name: irq_check_en             field_range: 8:8              field_access: rw  
    field_name: rxovf_err_en             field_range: 7:7              field_access: rw  
    field_name: rxudr_err_en             field_range: 6:6              field_access: rw  
    field_name: txovf_err_en             field_range: 5:5              field_access: rw  
    field_name: txudr_err_en             field_range: 4:4              field_access: rw  
    field_name: err_irq_en               field_range: 3:3              field_access: rw  
    field_name: eot_irq_en               field_range: 2:2              field_access: rw  
    field_name: rx_irq_en                field_range: 1:1              field_access: rw  
    field_name: tx_irq_en                field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030074,0x0);

    /*testing for EWR SAMPLE_DDR: addr=0x10030078*/
    /*
    field_name: ddr_delay                field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030078,0x0);

    /*testing for EWR DATA_TX_DELAY: addr=0x10030084*/
    /*
    field_name: data_tx_delay_cnt        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030084,0x7);

    /*testing for  DATA_CRC_TOKEN: addr=0x10030088*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: data_crc_token_cnt       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x10030088,0x20);

    /*testing for RO CRC_VALUE: addr=0x1003008c*/
    /*
    field_name: reserved                 field_range: 31:15            field_access: ro  
    field_name: stop_cmd_crc             field_range: 14:8             field_access: ro  
    field_name: reserved                 field_range: 7:7              field_access: ro  
    field_name: cmd_crc                  field_range: 6:0              field_access: ro  
    */
    REG_DefVal_CHECK(0x1003008c,0x0);

    /*testing for  STOP: addr=0x10030094*/
    /*
    field_name: reserved                 field_range: 31:1             field_access: ro  
    field_name: stop                     field_range: 0:0              field_access: w1c 
    */
    REG_DefVal_CHECK(0x10030094,0x0);

    /*testing for  PAD_CTRL: addr=0x10030098*/
    /*
    field_name: reserved                 field_range: 31:10            field_access: ro  
    field_name: pad_ctrl                 field_range: 9:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x10030098,0x3ff);

    #endif

    #ifdef MISC_HAS_SDIO0_CLK_DIV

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
