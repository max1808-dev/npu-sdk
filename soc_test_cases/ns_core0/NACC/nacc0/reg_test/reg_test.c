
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
    #ifdef MISC_HAS_NACC0_HAS_CLK

        nacc0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR POR DEVAL *********************/

    /*testing for EWR NACC_CTRL: addr=0x150a0000*/
    /*
    field_name: conv_ceil_en             field_range: 31:31            field_access: rw  
    field_name: data_out_form            field_range: 30:29            field_access: rw  
    field_name: broadcast_element        field_range: 28:28            field_access: rw  
    field_name: clk_bypass               field_range: 27:22            field_access: rw  
    field_name: data_form                field_range: 21:20            field_access: rw  
    field_name: element_input_quant_en   field_range: 19:19            field_access: rw  
    field_name: element_en               field_range: 18:18            field_access: rw  
    field_name: im2col_en                field_range: 17:17            field_access: rw  
    field_name: k_upd                    field_range: 16:16            field_access: rw  
    field_name: fm_upd                   field_range: 15:15            field_access: rw  
    field_name: bias_en                  field_range: 14:14            field_access: rw  
    field_name: quant_en                 field_range: 13:13            field_access: rw  
    field_name: start                    field_range: 12:12            field_access: rw  
    field_name: act_mode                 field_range: 11:8             field_access: rw  
    field_name: pool_mode                field_range: 7:4              field_access: rw  
    field_name: conv_mode                field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0000,0x425);

    /*testing for EWR NACC_KERNEL: addr=0x150a0004*/
    /*
    field_name: k_dilation_y             field_range: 31:28            field_access: rw  
    field_name: k_dilation_x             field_range: 27:24            field_access: rw  
    field_name: k_stride_y               field_range: 23:20            field_access: rw  
    field_name: k_stride_x               field_range: 19:16            field_access: rw  
    field_name: k_size_xy                field_range: 15:8             field_access: rw  
    field_name: k_size_y                 field_range: 7:4              field_access: rw  
    field_name: k_size_x                 field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0004,0x11110000);

    /*testing for EWR NACC_IN_FM: addr=0x150a0008*/
    /*
    field_name: in_fm_height             field_range: 31:16            field_access: rw  
    field_name: in_fm_width              field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0008,0x0);

    /*testing for EWR NACC_OUT_FM: addr=0x150a000c*/
    /*
    field_name: out_fm_height            field_range: 31:16            field_access: rw  
    field_name: out_fm_width             field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a000c,0x0);

    /*testing for  NACC_PADDING: addr=0x150a0010*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: pad_y                    field_range: 7:4              field_access: rw  
    field_name: pad_x                    field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0010,0x0);

    /*testing for  NACC_INT_EN: addr=0x150a0014*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr_en  field_range: 2:2              field_access: rw  
    field_name: bus_rd_err_intr_en       field_range: 1:1              field_access: rw  
    field_name: bus_wr_err_intr_en       field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0014,0x0);

    /*testing for  NACC_INT_STATUS: addr=0x150a0018*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr     field_range: 2:2              field_access: w0c 
    field_name: bus_rd_err_intr          field_range: 1:1              field_access: w0c 
    field_name: bus_wr_err_intr          field_range: 0:0              field_access: w0c 
    */
    REG_DefVal_CHECK(0x150a0018,0x0);

    /*testing for  NACC_ELEMENTWISE: addr=0x150a001c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: left_shift               field_range: 29:22            field_access: rw  
    field_name: in_element_offset2       field_range: 21:13            field_access: rw  
    field_name: in_element_offset1       field_range: 12:4             field_access: rw  
    field_name: elementwise_mode         field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a001c,0x0);

    /*testing for EWR NACC_QUANT_MUL_DMA_ADDR: addr=0x150a0020*/
    /*
    field_name: quant_mul_dma_addr       field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0020,0x0);

    /*testing for EWR NACC_QUANT_SHIFT_DMA_ADDR: addr=0x150a0024*/
    /*
    field_name: quant_shift_dma_addr     field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0024,0x0);

    /*testing for EWR NACC_ACT_MAX: addr=0x150a0028*/
    /*
    field_name: act_max                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0028,0x0);

    /*testing for EWR NACC_ACT_MIN: addr=0x150a002c*/
    /*
    field_name: act_min                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a002c,0x0);

    /*testing for EWR NACC_MATRIX_A: addr=0x150a0030*/
    /*
    field_name: matrix_a_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_a_xsize           field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0030,0x0);

    /*testing for EWR NACC_MATRIX_B: addr=0x150a0034*/
    /*
    field_name: matrix_b_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_b_xsize           field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0034,0x0);

    /*testing for  NACC_ACT_PARA: addr=0x150a0038*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: act_int_w                field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0038,0x0);

    /*testing for EWR NACC_IN_ACT_DMA_ADDR: addr=0x150a003c*/
    /*
    field_name: in_act_dma_addr          field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a003c,0x0);

    /*testing for EWR NACC_BIAS_DMA_ADDR: addr=0x150a0040*/
    /*
    field_name: bias_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0040,0x0);

    /*testing for EWR NACC_IN_K_DMA_ADDR: addr=0x150a0044*/
    /*
    field_name: in_k_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0044,0x0);

    /*testing for EWR NACC_IN_FM_DMA_ADDR: addr=0x150a0048*/
    /*
    field_name: in_fm_dma_addr           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0048,0x0);

    /*testing for EWR NACC_OUT_DMA_ADDR: addr=0x150a004c*/
    /*
    field_name: out_dma_addr             field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a004c,0x0);

    /*testing for  NACC_FM_OFFSET: addr=0x150a0064*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: out_fm_offset            field_range: 17:9             field_access: rw  
    field_name: in_fm_offset             field_range: 8:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0064,0x0);

    /*testing for EWR NACC_DMA_OFFSET: addr=0x150a0068*/
    /*
    field_name: in_dma_offset            field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0068,0x0);

    /*testing for  NACC_CONV_K_TRANS_LEN: addr=0x150a006c*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: k_trans_len              field_range: 19:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a006c,0x0);

    /*testing for  NACC_CONV_FM_TRANS_LEN: addr=0x150a0070*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: fm_trans_len             field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0070,0x0);

    /*testing for  NACC_DMA_OUT_TRANS_LEN: addr=0x150a0074*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: dma_out_trans_len        field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0074,0x0);

    /*testing for  NACC_FULL_CONV_PARA: addr=0x150a0078*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_shift                field_range: 23:16            field_access: rw  
    field_name: bias_shift               field_range: 15:8             field_access: rw  
    field_name: full_ker_size            field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0078,0x0);

    /*testing for EWR NACC_DMA_PARA1: addr=0x150a007c*/
    /*
    field_name: k_trans_end_size         field_range: 31:16            field_access: rw  
    field_name: ifm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a007c,0x0);

    /*testing for EWR NACC_DMA_PARA2: addr=0x150a0080*/
    /*
    field_name: fm_trans_offset          field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0080,0x0);

    /*testing for  NACC_DMA_PARA3: addr=0x150a0084*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: dw_ch_mult               field_range: 19:16            field_access: rw  
    field_name: ofm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0084,0x0);

    /*testing for EWR NACC_DMA_PARA4: addr=0x150a0088*/
    /*
    field_name: k_trans_offset           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0088,0x0);

    /*testing for  NACC_BATCH_SIZE: addr=0x150a008c*/
    /*
    field_name: temp_res_batch_size      field_range: 31:26            field_access: rw  
    field_name: k_one_batch_size         field_range: 25:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: in_ch_batch_size         field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a008c,0x0);

    /*testing for EWR NACC_MEM_RANGE: addr=0x150a0090*/
    /*
    field_name: k_batch_size             field_range: 31:22            field_access: rw  
    field_name: core_delay_cycle         field_range: 21:12            field_access: rw  
    field_name: k_mem_base               field_range: 11:2             field_access: rw  
    field_name: ifm_mem_base             field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0090,0x0);

    /*testing for EWR NACC_DMA_OFFSET1: addr=0x150a0094*/
    /*
    field_name: in_dma_row_offset        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0094,0x0);

    /*testing for EWR NACC_DMA_OFFSET2: addr=0x150a0098*/
    /*
    field_name: out_dma_offset           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0098,0x0);

    /*testing for EWR NACC_FIX_QUANT_MULT: addr=0x150a00a4*/
    /*
    field_name: fix_quant_mult           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00a4,0x0);

    /*testing for EWR NACC_FIX_QUANT_SHIFT: addr=0x150a00a8*/
    /*
    field_name: fix_quant_shift          field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00a8,0x0);

    /*testing for EWR NACC_FM_CH: addr=0x150a00ac*/
    /*
    field_name: out_fm_ch                field_range: 31:16            field_access: rw  
    field_name: in_fm_ch                 field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00ac,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT: addr=0x150a00b0*/
    /*
    field_name: in_fm_split_left_len     field_range: 31:16            field_access: rw  
    field_name: in_fm_split_left_width   field_range: 15:8             field_access: rw  
    field_name: in_fm_split_width        field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00b0,0x0);

    /*testing for  NACC_OUT_FM_SPLIT: addr=0x150a00b4*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_fm_split_left_width  field_range: 23:16            field_access: rw  
    field_name: out_fm_split_width       field_range: 15:8             field_access: rw  
    field_name: out_fm_split_size        field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00b4,0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_LEN: addr=0x150a00b8*/
    /*
    field_name: out_fm_split_left_len    field_range: 31:16            field_access: rw  
    field_name: out_fm_split_len         field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00b8,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET: addr=0x150a00bc*/
    /*
    field_name: in_fm_start_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00bc,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET1: addr=0x150a00c0*/
    /*
    field_name: in_fm_mid_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00c0,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET: addr=0x150a00c4*/
    /*
    field_name: in_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00c4,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET1: addr=0x150a00c8*/
    /*
    field_name: in_fm_mid_split_h_ov_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00c8,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET2: addr=0x150a00cc*/
    /*
    field_name: in_fm_mid_split_h_avg_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00cc,0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET: addr=0x150a00d0*/
    /*
    field_name: out_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00d0,0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET1: addr=0x150a00d4*/
    /*
    field_name: out_fm_mid_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00d4,0x0);

    /*testing for  NACC_BROADCAST_CTRL: addr=0x150a00d8*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: element_broadcast_mode   field_range: 19:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: broadcast_num            field_range: 7:2              field_access: rw  
    field_name: broadcast_mode           field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00d8,0x0);

    /*testing for EWR NACC_BROADCAST_CTRL1: addr=0x150a00dc*/
    /*
    field_name: broadcast_over_en        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00dc,0x0);

    /*testing for  NACC_BROADCAST_DMA: addr=0x150a00e0*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: eu_bias_start_offset     field_range: 27:20            field_access: rw  
    field_name: in_dma_unicast_avg_offset field_range: 19:10            field_access: rw  
    field_name: in_dma_unicast_ov_offset field_range: 9:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00e0,0x0);

    /*testing for EWR NACC_BROADCAST_SPLIT: addr=0x150a00e4*/
    /*
    field_name: out_fm_split_avg_height  field_range: 31:16            field_access: rw  
    field_name: out_fm_split_ov_height   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00e4,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_MULT: addr=0x150a00e8*/
    /*
    field_name: in_element_mult1         field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00e8,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_SHIFT: addr=0x150a00ec*/
    /*
    field_name: in_element_shift1        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00ec,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_MULT: addr=0x150a00f0*/
    /*
    field_name: in_element_mult2         field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00f0,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_SHIFT: addr=0x150a00f4*/
    /*
    field_name: in_element_shift2        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00f4,0x0);

    /*testing for  NACC_PARA_MEM_RANGE: addr=0x150a00f8*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: bias_mem_base            field_range: 29:20            field_access: rw  
    field_name: quant_shift_mem_base     field_range: 19:10            field_access: rw  
    field_name: quant_mult_mem_base      field_range: 9:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00f8,0x0);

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

    /*testing for EWR NACC_CTRL: addr=0x150a0000*/
    /*
    field_name: conv_ceil_en             field_range: 31:31            field_access: rw  
    field_name: data_out_form            field_range: 30:29            field_access: rw  
    field_name: broadcast_element        field_range: 28:28            field_access: rw  
    field_name: clk_bypass               field_range: 27:22            field_access: rw  
    field_name: data_form                field_range: 21:20            field_access: rw  
    field_name: element_input_quant_en   field_range: 19:19            field_access: rw  
    field_name: element_en               field_range: 18:18            field_access: rw  
    field_name: im2col_en                field_range: 17:17            field_access: rw  
    field_name: k_upd                    field_range: 16:16            field_access: rw  
    field_name: fm_upd                   field_range: 15:15            field_access: rw  
    field_name: bias_en                  field_range: 14:14            field_access: rw  
    field_name: quant_en                 field_range: 13:13            field_access: rw  
    field_name: start                    field_range: 12:12            field_access: rw  
    field_name: act_mode                 field_range: 11:8             field_access: rw  
    field_name: pool_mode                field_range: 7:4              field_access: rw  
    field_name: conv_mode                field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0000, 0x425);

    /*testing for EWR NACC_KERNEL: addr=0x150a0004*/
    /*
    field_name: k_dilation_y             field_range: 31:28            field_access: rw  
    field_name: k_dilation_x             field_range: 27:24            field_access: rw  
    field_name: k_stride_y               field_range: 23:20            field_access: rw  
    field_name: k_stride_x               field_range: 19:16            field_access: rw  
    field_name: k_size_xy                field_range: 15:8             field_access: rw  
    field_name: k_size_y                 field_range: 7:4              field_access: rw  
    field_name: k_size_x                 field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0004, 0x11110000);

    /*testing for EWR NACC_IN_FM: addr=0x150a0008*/
    /*
    field_name: in_fm_height             field_range: 31:16            field_access: rw  
    field_name: in_fm_width              field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0008, 0x0);

    /*testing for EWR NACC_OUT_FM: addr=0x150a000c*/
    /*
    field_name: out_fm_height            field_range: 31:16            field_access: rw  
    field_name: out_fm_width             field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a000c, 0x0);

    /*testing for  NACC_PADDING: addr=0x150a0010*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: pad_y                    field_range: 7:4              field_access: rw  
    field_name: pad_x                    field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0010, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x150a0010, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x150a0010, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x150a0010, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  NACC_INT_EN: addr=0x150a0014*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr_en  field_range: 2:2              field_access: rw  
    field_name: bus_rd_err_intr_en       field_range: 1:1              field_access: rw  
    field_name: bus_wr_err_intr_en       field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0014, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x150a0014, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x150a0014, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x150a0014, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for  NACC_INT_STATUS: addr=0x150a0018*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr     field_range: 2:2              field_access: w0c 
    field_name: bus_rd_err_intr          field_range: 1:1              field_access: w0c 
    field_name: bus_wr_err_intr          field_range: 0:0              field_access: w0c 
    */
    REG_PWR_Double_Check(0x150a0018, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x150a0018, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x150a0018, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x150a0018, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  NACC_ELEMENTWISE: addr=0x150a001c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: left_shift               field_range: 29:22            field_access: rw  
    field_name: in_element_offset2       field_range: 21:13            field_access: rw  
    field_name: in_element_offset1       field_range: 12:4             field_access: rw  
    field_name: elementwise_mode         field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a001c, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x150a001c, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x150a001c, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x150a001c, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    /*testing for EWR NACC_QUANT_MUL_DMA_ADDR: addr=0x150a0020*/
    /*
    field_name: quant_mul_dma_addr       field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0020, 0x0);

    /*testing for EWR NACC_QUANT_SHIFT_DMA_ADDR: addr=0x150a0024*/
    /*
    field_name: quant_shift_dma_addr     field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0024, 0x0);

    /*testing for EWR NACC_ACT_MAX: addr=0x150a0028*/
    /*
    field_name: act_max                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0028, 0x0);

    /*testing for EWR NACC_ACT_MIN: addr=0x150a002c*/
    /*
    field_name: act_min                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a002c, 0x0);

    /*testing for EWR NACC_MATRIX_A: addr=0x150a0030*/
    /*
    field_name: matrix_a_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_a_xsize           field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0030, 0x0);

    /*testing for EWR NACC_MATRIX_B: addr=0x150a0034*/
    /*
    field_name: matrix_b_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_b_xsize           field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0034, 0x0);

    /*testing for  NACC_ACT_PARA: addr=0x150a0038*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: act_int_w                field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0038, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x150a0038, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x150a0038, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x150a0038, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for EWR NACC_IN_ACT_DMA_ADDR: addr=0x150a003c*/
    /*
    field_name: in_act_dma_addr          field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a003c, 0x0);

    /*testing for EWR NACC_BIAS_DMA_ADDR: addr=0x150a0040*/
    /*
    field_name: bias_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0040, 0x0);

    /*testing for EWR NACC_IN_K_DMA_ADDR: addr=0x150a0044*/
    /*
    field_name: in_k_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0044, 0x0);

    /*testing for EWR NACC_IN_FM_DMA_ADDR: addr=0x150a0048*/
    /*
    field_name: in_fm_dma_addr           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0048, 0x0);

    /*testing for EWR NACC_OUT_DMA_ADDR: addr=0x150a004c*/
    /*
    field_name: out_dma_addr             field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a004c, 0x0);

    /*testing for  NACC_FM_OFFSET: addr=0x150a0064*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: out_fm_offset            field_range: 17:9             field_access: rw  
    field_name: in_fm_offset             field_range: 8:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0064, 0x0, (0x00000000 & 0x3ffff | 0), 0x0, 0x3ffff);

    REG_PWR_Double_Check(0x150a0064, 0x0, (0xFFFFFFFF & 0x3ffff | 0), 0x3ffff, 0x3ffff);

    REG_PWR_Double_Check(0x150a0064, 0x0, (0x55555555 & 0x3ffff | 0), 0x15555, 0x3ffff);

    REG_PWR_Double_Check(0x150a0064, 0x0, (0xAAAAAAAA & 0x3ffff | 0), 0x2aaaa, 0x3ffff);

    /*testing for EWR NACC_DMA_OFFSET: addr=0x150a0068*/
    /*
    field_name: in_dma_offset            field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0068, 0x0);

    /*testing for  NACC_CONV_K_TRANS_LEN: addr=0x150a006c*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: k_trans_len              field_range: 19:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a006c, 0x0, (0x00000000 & 0xfffff | 0), 0x0, 0xfffff);

    REG_PWR_Double_Check(0x150a006c, 0x0, (0xFFFFFFFF & 0xfffff | 0), 0xfffff, 0xfffff);

    REG_PWR_Double_Check(0x150a006c, 0x0, (0x55555555 & 0xfffff | 0), 0x55555, 0xfffff);

    REG_PWR_Double_Check(0x150a006c, 0x0, (0xAAAAAAAA & 0xfffff | 0), 0xaaaaa, 0xfffff);

    /*testing for  NACC_CONV_FM_TRANS_LEN: addr=0x150a0070*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: fm_trans_len             field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0070, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x150a0070, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x150a0070, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x150a0070, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  NACC_DMA_OUT_TRANS_LEN: addr=0x150a0074*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: dma_out_trans_len        field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0074, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x150a0074, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x150a0074, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x150a0074, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  NACC_FULL_CONV_PARA: addr=0x150a0078*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_shift                field_range: 23:16            field_access: rw  
    field_name: bias_shift               field_range: 15:8             field_access: rw  
    field_name: full_ker_size            field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0078, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x150a0078, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x150a0078, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x150a0078, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for EWR NACC_DMA_PARA1: addr=0x150a007c*/
    /*
    field_name: k_trans_end_size         field_range: 31:16            field_access: rw  
    field_name: ifm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a007c, 0x0);

    /*testing for EWR NACC_DMA_PARA2: addr=0x150a0080*/
    /*
    field_name: fm_trans_offset          field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0080, 0x0);

    /*testing for  NACC_DMA_PARA3: addr=0x150a0084*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: dw_ch_mult               field_range: 19:16            field_access: rw  
    field_name: ofm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0084, 0x0, (0x00000000 & 0xfffff | 0), 0x0, 0xfffff);

    REG_PWR_Double_Check(0x150a0084, 0x0, (0xFFFFFFFF & 0xfffff | 0), 0xfffff, 0xfffff);

    REG_PWR_Double_Check(0x150a0084, 0x0, (0x55555555 & 0xfffff | 0), 0x55555, 0xfffff);

    REG_PWR_Double_Check(0x150a0084, 0x0, (0xAAAAAAAA & 0xfffff | 0), 0xaaaaa, 0xfffff);

    /*testing for EWR NACC_DMA_PARA4: addr=0x150a0088*/
    /*
    field_name: k_trans_offset           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0088, 0x0);

    /*testing for  NACC_BATCH_SIZE: addr=0x150a008c*/
    /*
    field_name: temp_res_batch_size      field_range: 31:26            field_access: rw  
    field_name: k_one_batch_size         field_range: 25:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: in_ch_batch_size         field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a008c, 0x0, (0x00000000 & 0xffff00ff | 0), 0x0, 0xffff00ff);

    REG_PWR_Double_Check(0x150a008c, 0x0, (0xFFFFFFFF & 0xffff00ff | 0), 0xffff00ff, 0xffff00ff);

    REG_PWR_Double_Check(0x150a008c, 0x0, (0x55555555 & 0xffff00ff | 0), 0x55550055, 0xffff00ff);

    REG_PWR_Double_Check(0x150a008c, 0x0, (0xAAAAAAAA & 0xffff00ff | 0), 0xaaaa00aa, 0xffff00ff);

    /*testing for EWR NACC_MEM_RANGE: addr=0x150a0090*/
    /*
    field_name: k_batch_size             field_range: 31:22            field_access: rw  
    field_name: core_delay_cycle         field_range: 21:12            field_access: rw  
    field_name: k_mem_base               field_range: 11:2             field_access: rw  
    field_name: ifm_mem_base             field_range: 1:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0090, 0x0);

    /*testing for EWR NACC_DMA_OFFSET1: addr=0x150a0094*/
    /*
    field_name: in_dma_row_offset        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0094, 0x0);

    /*testing for EWR NACC_DMA_OFFSET2: addr=0x150a0098*/
    /*
    field_name: out_dma_offset           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0098, 0x0);

    /*testing for EWR NACC_FIX_QUANT_MULT: addr=0x150a00a4*/
    /*
    field_name: fix_quant_mult           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00a4, 0x0);

    /*testing for EWR NACC_FIX_QUANT_SHIFT: addr=0x150a00a8*/
    /*
    field_name: fix_quant_shift          field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00a8, 0x0);

    /*testing for EWR NACC_FM_CH: addr=0x150a00ac*/
    /*
    field_name: out_fm_ch                field_range: 31:16            field_access: rw  
    field_name: in_fm_ch                 field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00ac, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT: addr=0x150a00b0*/
    /*
    field_name: in_fm_split_left_len     field_range: 31:16            field_access: rw  
    field_name: in_fm_split_left_width   field_range: 15:8             field_access: rw  
    field_name: in_fm_split_width        field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00b0, 0x0);

    /*testing for  NACC_OUT_FM_SPLIT: addr=0x150a00b4*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_fm_split_left_width  field_range: 23:16            field_access: rw  
    field_name: out_fm_split_width       field_range: 15:8             field_access: rw  
    field_name: out_fm_split_size        field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00b4, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x150a00b4, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x150a00b4, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x150a00b4, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for EWR NACC_OUT_FM_SPLIT_LEN: addr=0x150a00b8*/
    /*
    field_name: out_fm_split_left_len    field_range: 31:16            field_access: rw  
    field_name: out_fm_split_len         field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00b8, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET: addr=0x150a00bc*/
    /*
    field_name: in_fm_start_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00bc, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET1: addr=0x150a00c0*/
    /*
    field_name: in_fm_mid_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00c0, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET: addr=0x150a00c4*/
    /*
    field_name: in_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00c4, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET1: addr=0x150a00c8*/
    /*
    field_name: in_fm_mid_split_h_ov_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00c8, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET2: addr=0x150a00cc*/
    /*
    field_name: in_fm_mid_split_h_avg_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00cc, 0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET: addr=0x150a00d0*/
    /*
    field_name: out_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00d0, 0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET1: addr=0x150a00d4*/
    /*
    field_name: out_fm_mid_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00d4, 0x0);

    /*testing for  NACC_BROADCAST_CTRL: addr=0x150a00d8*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: element_broadcast_mode   field_range: 19:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: broadcast_num            field_range: 7:2              field_access: rw  
    field_name: broadcast_mode           field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00d8, 0x0, (0x00000000 & 0xf00ff | 0), 0x0, 0xf00ff);

    REG_PWR_Double_Check(0x150a00d8, 0x0, (0xFFFFFFFF & 0xf00ff | 0), 0xf00ff, 0xf00ff);

    REG_PWR_Double_Check(0x150a00d8, 0x0, (0x55555555 & 0xf00ff | 0), 0x50055, 0xf00ff);

    REG_PWR_Double_Check(0x150a00d8, 0x0, (0xAAAAAAAA & 0xf00ff | 0), 0xa00aa, 0xf00ff);

    /*testing for EWR NACC_BROADCAST_CTRL1: addr=0x150a00dc*/
    /*
    field_name: broadcast_over_en        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00dc, 0x0);

    /*testing for  NACC_BROADCAST_DMA: addr=0x150a00e0*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: eu_bias_start_offset     field_range: 27:20            field_access: rw  
    field_name: in_dma_unicast_avg_offset field_range: 19:10            field_access: rw  
    field_name: in_dma_unicast_ov_offset field_range: 9:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00e0, 0x0, (0x00000000 & 0xfffffff | 0), 0x0, 0xfffffff);

    REG_PWR_Double_Check(0x150a00e0, 0x0, (0xFFFFFFFF & 0xfffffff | 0), 0xfffffff, 0xfffffff);

    REG_PWR_Double_Check(0x150a00e0, 0x0, (0x55555555 & 0xfffffff | 0), 0x5555555, 0xfffffff);

    REG_PWR_Double_Check(0x150a00e0, 0x0, (0xAAAAAAAA & 0xfffffff | 0), 0xaaaaaaa, 0xfffffff);

    /*testing for EWR NACC_BROADCAST_SPLIT: addr=0x150a00e4*/
    /*
    field_name: out_fm_split_avg_height  field_range: 31:16            field_access: rw  
    field_name: out_fm_split_ov_height   field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00e4, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_MULT: addr=0x150a00e8*/
    /*
    field_name: in_element_mult1         field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00e8, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_SHIFT: addr=0x150a00ec*/
    /*
    field_name: in_element_shift1        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00ec, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_MULT: addr=0x150a00f0*/
    /*
    field_name: in_element_mult2         field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00f0, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_SHIFT: addr=0x150a00f4*/
    /*
    field_name: in_element_shift2        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00f4, 0x0);

    /*testing for  NACC_PARA_MEM_RANGE: addr=0x150a00f8*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: bias_mem_base            field_range: 29:20            field_access: rw  
    field_name: quant_shift_mem_base     field_range: 19:10            field_access: rw  
    field_name: quant_mult_mem_base      field_range: 9:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00f8, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x150a00f8, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x150a00f8, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x150a00f8, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    delta_mcycle1=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle1;

    /*********************TEST FOR CLOCK DIVISION 36*********************/

    #ifdef MISC_HAS_NACC0_CLK_DIV

    nacc0_clk_div(35);

    start_mcycle2=__RV_CSR_READ(CSR_MCYCLE);

    /*testing for EWR NACC_CTRL: addr=0x150a0000*/
    /*
    field_name: conv_ceil_en             field_range: 31:31            field_access: rw  
    field_name: data_out_form            field_range: 30:29            field_access: rw  
    field_name: broadcast_element        field_range: 28:28            field_access: rw  
    field_name: clk_bypass               field_range: 27:22            field_access: rw  
    field_name: data_form                field_range: 21:20            field_access: rw  
    field_name: element_input_quant_en   field_range: 19:19            field_access: rw  
    field_name: element_en               field_range: 18:18            field_access: rw  
    field_name: im2col_en                field_range: 17:17            field_access: rw  
    field_name: k_upd                    field_range: 16:16            field_access: rw  
    field_name: fm_upd                   field_range: 15:15            field_access: rw  
    field_name: bias_en                  field_range: 14:14            field_access: rw  
    field_name: quant_en                 field_range: 13:13            field_access: rw  
    field_name: start                    field_range: 12:12            field_access: rw  
    field_name: act_mode                 field_range: 11:8             field_access: rw  
    field_name: pool_mode                field_range: 7:4              field_access: rw  
    field_name: conv_mode                field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0000, 0x425);

    /*testing for EWR NACC_KERNEL: addr=0x150a0004*/
    /*
    field_name: k_dilation_y             field_range: 31:28            field_access: rw  
    field_name: k_dilation_x             field_range: 27:24            field_access: rw  
    field_name: k_stride_y               field_range: 23:20            field_access: rw  
    field_name: k_stride_x               field_range: 19:16            field_access: rw  
    field_name: k_size_xy                field_range: 15:8             field_access: rw  
    field_name: k_size_y                 field_range: 7:4              field_access: rw  
    field_name: k_size_x                 field_range: 3:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0004, 0x11110000);

    /*testing for EWR NACC_IN_FM: addr=0x150a0008*/
    /*
    field_name: in_fm_height             field_range: 31:16            field_access: rw  
    field_name: in_fm_width              field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0008, 0x0);

    /*testing for EWR NACC_OUT_FM: addr=0x150a000c*/
    /*
    field_name: out_fm_height            field_range: 31:16            field_access: rw  
    field_name: out_fm_width             field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a000c, 0x0);

    /*testing for  NACC_PADDING: addr=0x150a0010*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: pad_y                    field_range: 7:4              field_access: rw  
    field_name: pad_x                    field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0010, 0x0, (0x00000000 & 0xff | 0), 0x0, 0xff);

    REG_PWR_Double_Check(0x150a0010, 0x0, (0xFFFFFFFF & 0xff | 0), 0xff, 0xff);

    REG_PWR_Double_Check(0x150a0010, 0x0, (0x55555555 & 0xff | 0), 0x55, 0xff);

    REG_PWR_Double_Check(0x150a0010, 0x0, (0xAAAAAAAA & 0xff | 0), 0xaa, 0xff);

    /*testing for  NACC_INT_EN: addr=0x150a0014*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr_en  field_range: 2:2              field_access: rw  
    field_name: bus_rd_err_intr_en       field_range: 1:1              field_access: rw  
    field_name: bus_wr_err_intr_en       field_range: 0:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0014, 0x0, (0x00000000 & 0x7 | 0), 0x0, 0x7);

    REG_PWR_Double_Check(0x150a0014, 0x0, (0xFFFFFFFF & 0x7 | 0), 0x7, 0x7);

    REG_PWR_Double_Check(0x150a0014, 0x0, (0x55555555 & 0x7 | 0), 0x5, 0x7);

    REG_PWR_Double_Check(0x150a0014, 0x0, (0xAAAAAAAA & 0x7 | 0), 0x2, 0x7);

    /*testing for  NACC_INT_STATUS: addr=0x150a0018*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr     field_range: 2:2              field_access: w0c 
    field_name: bus_rd_err_intr          field_range: 1:1              field_access: w0c 
    field_name: bus_wr_err_intr          field_range: 0:0              field_access: w0c 
    */
    REG_PWR_Double_Check(0x150a0018, 0x0, (0x00000000 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x150a0018, 0x0, (0xFFFFFFFF & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x150a0018, 0x0, (0x55555555 & 0x0 | 0), 0x0, 0x0);

    REG_PWR_Double_Check(0x150a0018, 0x0, (0xAAAAAAAA & 0x0 | 0), 0x0, 0x0);

    /*testing for  NACC_ELEMENTWISE: addr=0x150a001c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: left_shift               field_range: 29:22            field_access: rw  
    field_name: in_element_offset2       field_range: 21:13            field_access: rw  
    field_name: in_element_offset1       field_range: 12:4             field_access: rw  
    field_name: elementwise_mode         field_range: 3:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a001c, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x150a001c, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x150a001c, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x150a001c, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    /*testing for EWR NACC_QUANT_MUL_DMA_ADDR: addr=0x150a0020*/
    /*
    field_name: quant_mul_dma_addr       field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0020, 0x0);

    /*testing for EWR NACC_QUANT_SHIFT_DMA_ADDR: addr=0x150a0024*/
    /*
    field_name: quant_shift_dma_addr     field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0024, 0x0);

    /*testing for EWR NACC_ACT_MAX: addr=0x150a0028*/
    /*
    field_name: act_max                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0028, 0x0);

    /*testing for EWR NACC_ACT_MIN: addr=0x150a002c*/
    /*
    field_name: act_min                  field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a002c, 0x0);

    /*testing for EWR NACC_MATRIX_A: addr=0x150a0030*/
    /*
    field_name: matrix_a_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_a_xsize           field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0030, 0x0);

    /*testing for EWR NACC_MATRIX_B: addr=0x150a0034*/
    /*
    field_name: matrix_b_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_b_xsize           field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0034, 0x0);

    /*testing for  NACC_ACT_PARA: addr=0x150a0038*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: act_int_w                field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0038, 0x0, (0x00000000 & 0x3 | 0), 0x0, 0x3);

    REG_PWR_Double_Check(0x150a0038, 0x0, (0xFFFFFFFF & 0x3 | 0), 0x3, 0x3);

    REG_PWR_Double_Check(0x150a0038, 0x0, (0x55555555 & 0x3 | 0), 0x1, 0x3);

    REG_PWR_Double_Check(0x150a0038, 0x0, (0xAAAAAAAA & 0x3 | 0), 0x2, 0x3);

    /*testing for EWR NACC_IN_ACT_DMA_ADDR: addr=0x150a003c*/
    /*
    field_name: in_act_dma_addr          field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a003c, 0x0);

    /*testing for EWR NACC_BIAS_DMA_ADDR: addr=0x150a0040*/
    /*
    field_name: bias_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0040, 0x0);

    /*testing for EWR NACC_IN_K_DMA_ADDR: addr=0x150a0044*/
    /*
    field_name: in_k_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0044, 0x0);

    /*testing for EWR NACC_IN_FM_DMA_ADDR: addr=0x150a0048*/
    /*
    field_name: in_fm_dma_addr           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0048, 0x0);

    /*testing for EWR NACC_OUT_DMA_ADDR: addr=0x150a004c*/
    /*
    field_name: out_dma_addr             field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a004c, 0x0);

    /*testing for  NACC_FM_OFFSET: addr=0x150a0064*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: out_fm_offset            field_range: 17:9             field_access: rw  
    field_name: in_fm_offset             field_range: 8:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0064, 0x0, (0x00000000 & 0x3ffff | 0), 0x0, 0x3ffff);

    REG_PWR_Double_Check(0x150a0064, 0x0, (0xFFFFFFFF & 0x3ffff | 0), 0x3ffff, 0x3ffff);

    REG_PWR_Double_Check(0x150a0064, 0x0, (0x55555555 & 0x3ffff | 0), 0x15555, 0x3ffff);

    REG_PWR_Double_Check(0x150a0064, 0x0, (0xAAAAAAAA & 0x3ffff | 0), 0x2aaaa, 0x3ffff);

    /*testing for EWR NACC_DMA_OFFSET: addr=0x150a0068*/
    /*
    field_name: in_dma_offset            field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0068, 0x0);

    /*testing for  NACC_CONV_K_TRANS_LEN: addr=0x150a006c*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: k_trans_len              field_range: 19:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a006c, 0x0, (0x00000000 & 0xfffff | 0), 0x0, 0xfffff);

    REG_PWR_Double_Check(0x150a006c, 0x0, (0xFFFFFFFF & 0xfffff | 0), 0xfffff, 0xfffff);

    REG_PWR_Double_Check(0x150a006c, 0x0, (0x55555555 & 0xfffff | 0), 0x55555, 0xfffff);

    REG_PWR_Double_Check(0x150a006c, 0x0, (0xAAAAAAAA & 0xfffff | 0), 0xaaaaa, 0xfffff);

    /*testing for  NACC_CONV_FM_TRANS_LEN: addr=0x150a0070*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: fm_trans_len             field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0070, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x150a0070, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x150a0070, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x150a0070, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  NACC_DMA_OUT_TRANS_LEN: addr=0x150a0074*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: dma_out_trans_len        field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0074, 0x0, (0x00000000 & 0xffff | 0), 0x0, 0xffff);

    REG_PWR_Double_Check(0x150a0074, 0x0, (0xFFFFFFFF & 0xffff | 0), 0xffff, 0xffff);

    REG_PWR_Double_Check(0x150a0074, 0x0, (0x55555555 & 0xffff | 0), 0x5555, 0xffff);

    REG_PWR_Double_Check(0x150a0074, 0x0, (0xAAAAAAAA & 0xffff | 0), 0xaaaa, 0xffff);

    /*testing for  NACC_FULL_CONV_PARA: addr=0x150a0078*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_shift                field_range: 23:16            field_access: rw  
    field_name: bias_shift               field_range: 15:8             field_access: rw  
    field_name: full_ker_size            field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0078, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x150a0078, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x150a0078, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x150a0078, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for EWR NACC_DMA_PARA1: addr=0x150a007c*/
    /*
    field_name: k_trans_end_size         field_range: 31:16            field_access: rw  
    field_name: ifm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a007c, 0x0);

    /*testing for EWR NACC_DMA_PARA2: addr=0x150a0080*/
    /*
    field_name: fm_trans_offset          field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0080, 0x0);

    /*testing for  NACC_DMA_PARA3: addr=0x150a0084*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: dw_ch_mult               field_range: 19:16            field_access: rw  
    field_name: ofm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_PWR_Double_Check(0x150a0084, 0x0, (0x00000000 & 0xfffff | 0), 0x0, 0xfffff);

    REG_PWR_Double_Check(0x150a0084, 0x0, (0xFFFFFFFF & 0xfffff | 0), 0xfffff, 0xfffff);

    REG_PWR_Double_Check(0x150a0084, 0x0, (0x55555555 & 0xfffff | 0), 0x55555, 0xfffff);

    REG_PWR_Double_Check(0x150a0084, 0x0, (0xAAAAAAAA & 0xfffff | 0), 0xaaaaa, 0xfffff);

    /*testing for EWR NACC_DMA_PARA4: addr=0x150a0088*/
    /*
    field_name: k_trans_offset           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0088, 0x0);

    /*testing for  NACC_BATCH_SIZE: addr=0x150a008c*/
    /*
    field_name: temp_res_batch_size      field_range: 31:26            field_access: rw  
    field_name: k_one_batch_size         field_range: 25:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: in_ch_batch_size         field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a008c, 0x0, (0x00000000 & 0xffff00ff | 0), 0x0, 0xffff00ff);

    REG_PWR_Double_Check(0x150a008c, 0x0, (0xFFFFFFFF & 0xffff00ff | 0), 0xffff00ff, 0xffff00ff);

    REG_PWR_Double_Check(0x150a008c, 0x0, (0x55555555 & 0xffff00ff | 0), 0x55550055, 0xffff00ff);

    REG_PWR_Double_Check(0x150a008c, 0x0, (0xAAAAAAAA & 0xffff00ff | 0), 0xaaaa00aa, 0xffff00ff);

    /*testing for EWR NACC_MEM_RANGE: addr=0x150a0090*/
    /*
    field_name: k_batch_size             field_range: 31:22            field_access: rw  
    field_name: core_delay_cycle         field_range: 21:12            field_access: rw  
    field_name: k_mem_base               field_range: 11:2             field_access: rw  
    field_name: ifm_mem_base             field_range: 1:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0090, 0x0);

    /*testing for EWR NACC_DMA_OFFSET1: addr=0x150a0094*/
    /*
    field_name: in_dma_row_offset        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0094, 0x0);

    /*testing for EWR NACC_DMA_OFFSET2: addr=0x150a0098*/
    /*
    field_name: out_dma_offset           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a0098, 0x0);

    /*testing for EWR NACC_FIX_QUANT_MULT: addr=0x150a00a4*/
    /*
    field_name: fix_quant_mult           field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00a4, 0x0);

    /*testing for EWR NACC_FIX_QUANT_SHIFT: addr=0x150a00a8*/
    /*
    field_name: fix_quant_shift          field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00a8, 0x0);

    /*testing for EWR NACC_FM_CH: addr=0x150a00ac*/
    /*
    field_name: out_fm_ch                field_range: 31:16            field_access: rw  
    field_name: in_fm_ch                 field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00ac, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT: addr=0x150a00b0*/
    /*
    field_name: in_fm_split_left_len     field_range: 31:16            field_access: rw  
    field_name: in_fm_split_left_width   field_range: 15:8             field_access: rw  
    field_name: in_fm_split_width        field_range: 7:0              field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00b0, 0x0);

    /*testing for  NACC_OUT_FM_SPLIT: addr=0x150a00b4*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_fm_split_left_width  field_range: 23:16            field_access: rw  
    field_name: out_fm_split_width       field_range: 15:8             field_access: rw  
    field_name: out_fm_split_size        field_range: 7:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00b4, 0x0, (0x00000000 & 0xffffff | 0), 0x0, 0xffffff);

    REG_PWR_Double_Check(0x150a00b4, 0x0, (0xFFFFFFFF & 0xffffff | 0), 0xffffff, 0xffffff);

    REG_PWR_Double_Check(0x150a00b4, 0x0, (0x55555555 & 0xffffff | 0), 0x555555, 0xffffff);

    REG_PWR_Double_Check(0x150a00b4, 0x0, (0xAAAAAAAA & 0xffffff | 0), 0xaaaaaa, 0xffffff);

    /*testing for EWR NACC_OUT_FM_SPLIT_LEN: addr=0x150a00b8*/
    /*
    field_name: out_fm_split_left_len    field_range: 31:16            field_access: rw  
    field_name: out_fm_split_len         field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00b8, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET: addr=0x150a00bc*/
    /*
    field_name: in_fm_start_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00bc, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET1: addr=0x150a00c0*/
    /*
    field_name: in_fm_mid_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00c0, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET: addr=0x150a00c4*/
    /*
    field_name: in_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00c4, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET1: addr=0x150a00c8*/
    /*
    field_name: in_fm_mid_split_h_ov_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00c8, 0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET2: addr=0x150a00cc*/
    /*
    field_name: in_fm_mid_split_h_avg_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00cc, 0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET: addr=0x150a00d0*/
    /*
    field_name: out_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00d0, 0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET1: addr=0x150a00d4*/
    /*
    field_name: out_fm_mid_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00d4, 0x0);

    /*testing for  NACC_BROADCAST_CTRL: addr=0x150a00d8*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: element_broadcast_mode   field_range: 19:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: broadcast_num            field_range: 7:2              field_access: rw  
    field_name: broadcast_mode           field_range: 1:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00d8, 0x0, (0x00000000 & 0xf00ff | 0), 0x0, 0xf00ff);

    REG_PWR_Double_Check(0x150a00d8, 0x0, (0xFFFFFFFF & 0xf00ff | 0), 0xf00ff, 0xf00ff);

    REG_PWR_Double_Check(0x150a00d8, 0x0, (0x55555555 & 0xf00ff | 0), 0x50055, 0xf00ff);

    REG_PWR_Double_Check(0x150a00d8, 0x0, (0xAAAAAAAA & 0xf00ff | 0), 0xa00aa, 0xf00ff);

    /*testing for EWR NACC_BROADCAST_CTRL1: addr=0x150a00dc*/
    /*
    field_name: broadcast_over_en        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00dc, 0x0);

    /*testing for  NACC_BROADCAST_DMA: addr=0x150a00e0*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: eu_bias_start_offset     field_range: 27:20            field_access: rw  
    field_name: in_dma_unicast_avg_offset field_range: 19:10            field_access: rw  
    field_name: in_dma_unicast_ov_offset field_range: 9:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00e0, 0x0, (0x00000000 & 0xfffffff | 0), 0x0, 0xfffffff);

    REG_PWR_Double_Check(0x150a00e0, 0x0, (0xFFFFFFFF & 0xfffffff | 0), 0xfffffff, 0xfffffff);

    REG_PWR_Double_Check(0x150a00e0, 0x0, (0x55555555 & 0xfffffff | 0), 0x5555555, 0xfffffff);

    REG_PWR_Double_Check(0x150a00e0, 0x0, (0xAAAAAAAA & 0xfffffff | 0), 0xaaaaaaa, 0xfffffff);

    /*testing for EWR NACC_BROADCAST_SPLIT: addr=0x150a00e4*/
    /*
    field_name: out_fm_split_avg_height  field_range: 31:16            field_access: rw  
    field_name: out_fm_split_ov_height   field_range: 15:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00e4, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_MULT: addr=0x150a00e8*/
    /*
    field_name: in_element_mult1         field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00e8, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_SHIFT: addr=0x150a00ec*/
    /*
    field_name: in_element_shift1        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00ec, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_MULT: addr=0x150a00f0*/
    /*
    field_name: in_element_mult2         field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00f0, 0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_SHIFT: addr=0x150a00f4*/
    /*
    field_name: in_element_shift2        field_range: 31:0             field_access: rw  
    */
    REG_EWR_Double_Check(0x150a00f4, 0x0);

    /*testing for  NACC_PARA_MEM_RANGE: addr=0x150a00f8*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: bias_mem_base            field_range: 29:20            field_access: rw  
    field_name: quant_shift_mem_base     field_range: 19:10            field_access: rw  
    field_name: quant_mult_mem_base      field_range: 9:0              field_access: rw  
    */
    REG_PWR_Double_Check(0x150a00f8, 0x0, (0x00000000 & 0x3fffffff | 0), 0x0, 0x3fffffff);

    REG_PWR_Double_Check(0x150a00f8, 0x0, (0xFFFFFFFF & 0x3fffffff | 0), 0x3fffffff, 0x3fffffff);

    REG_PWR_Double_Check(0x150a00f8, 0x0, (0x55555555 & 0x3fffffff | 0), 0x15555555, 0x3fffffff);

    REG_PWR_Double_Check(0x150a00f8, 0x0, (0xAAAAAAAA & 0x3fffffff | 0), 0x2aaaaaaa, 0x3fffffff);

    delta_mcycle2=__RV_CSR_READ(CSR_MCYCLE)-start_mcycle2;

    nacc0_clk_div(0);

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
    #ifdef MISC_HAS_NACC0_HAS_CLK

    nacc0_clk_en(DISABLE);

    /*testing for EWR NACC_CTRL: addr=0x150a0000*/
    /*
    field_name: conv_ceil_en             field_range: 31:31            field_access: rw  
    field_name: data_out_form            field_range: 30:29            field_access: rw  
    field_name: broadcast_element        field_range: 28:28            field_access: rw  
    field_name: clk_bypass               field_range: 27:22            field_access: rw  
    field_name: data_form                field_range: 21:20            field_access: rw  
    field_name: element_input_quant_en   field_range: 19:19            field_access: rw  
    field_name: element_en               field_range: 18:18            field_access: rw  
    field_name: im2col_en                field_range: 17:17            field_access: rw  
    field_name: k_upd                    field_range: 16:16            field_access: rw  
    field_name: fm_upd                   field_range: 15:15            field_access: rw  
    field_name: bias_en                  field_range: 14:14            field_access: rw  
    field_name: quant_en                 field_range: 13:13            field_access: rw  
    field_name: start                    field_range: 12:12            field_access: rw  
    field_name: act_mode                 field_range: 11:8             field_access: rw  
    field_name: pool_mode                field_range: 7:4              field_access: rw  
    field_name: conv_mode                field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0000);

    /*testing for EWR NACC_KERNEL: addr=0x150a0004*/
    /*
    field_name: k_dilation_y             field_range: 31:28            field_access: rw  
    field_name: k_dilation_x             field_range: 27:24            field_access: rw  
    field_name: k_stride_y               field_range: 23:20            field_access: rw  
    field_name: k_stride_x               field_range: 19:16            field_access: rw  
    field_name: k_size_xy                field_range: 15:8             field_access: rw  
    field_name: k_size_y                 field_range: 7:4              field_access: rw  
    field_name: k_size_x                 field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0004);

    /*testing for EWR NACC_IN_FM: addr=0x150a0008*/
    /*
    field_name: in_fm_height             field_range: 31:16            field_access: rw  
    field_name: in_fm_width              field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0008);

    /*testing for EWR NACC_OUT_FM: addr=0x150a000c*/
    /*
    field_name: out_fm_height            field_range: 31:16            field_access: rw  
    field_name: out_fm_width             field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a000c);

    /*testing for  NACC_PADDING: addr=0x150a0010*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: pad_y                    field_range: 7:4              field_access: rw  
    field_name: pad_x                    field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0010);

    /*testing for  NACC_INT_EN: addr=0x150a0014*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr_en  field_range: 2:2              field_access: rw  
    field_name: bus_rd_err_intr_en       field_range: 1:1              field_access: rw  
    field_name: bus_wr_err_intr_en       field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0014);

    /*testing for  NACC_INT_STATUS: addr=0x150a0018*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr     field_range: 2:2              field_access: w0c 
    field_name: bus_rd_err_intr          field_range: 1:1              field_access: w0c 
    field_name: bus_wr_err_intr          field_range: 0:0              field_access: w0c 
    */
    REG_CLK_DIS_CHECK(0x150a0018);

    /*testing for  NACC_ELEMENTWISE: addr=0x150a001c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: left_shift               field_range: 29:22            field_access: rw  
    field_name: in_element_offset2       field_range: 21:13            field_access: rw  
    field_name: in_element_offset1       field_range: 12:4             field_access: rw  
    field_name: elementwise_mode         field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a001c);

    /*testing for EWR NACC_QUANT_MUL_DMA_ADDR: addr=0x150a0020*/
    /*
    field_name: quant_mul_dma_addr       field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0020);

    /*testing for EWR NACC_QUANT_SHIFT_DMA_ADDR: addr=0x150a0024*/
    /*
    field_name: quant_shift_dma_addr     field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0024);

    /*testing for EWR NACC_ACT_MAX: addr=0x150a0028*/
    /*
    field_name: act_max                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0028);

    /*testing for EWR NACC_ACT_MIN: addr=0x150a002c*/
    /*
    field_name: act_min                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a002c);

    /*testing for EWR NACC_MATRIX_A: addr=0x150a0030*/
    /*
    field_name: matrix_a_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_a_xsize           field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0030);

    /*testing for EWR NACC_MATRIX_B: addr=0x150a0034*/
    /*
    field_name: matrix_b_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_b_xsize           field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0034);

    /*testing for  NACC_ACT_PARA: addr=0x150a0038*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: act_int_w                field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0038);

    /*testing for EWR NACC_IN_ACT_DMA_ADDR: addr=0x150a003c*/
    /*
    field_name: in_act_dma_addr          field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a003c);

    /*testing for EWR NACC_BIAS_DMA_ADDR: addr=0x150a0040*/
    /*
    field_name: bias_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0040);

    /*testing for EWR NACC_IN_K_DMA_ADDR: addr=0x150a0044*/
    /*
    field_name: in_k_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0044);

    /*testing for EWR NACC_IN_FM_DMA_ADDR: addr=0x150a0048*/
    /*
    field_name: in_fm_dma_addr           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0048);

    /*testing for EWR NACC_OUT_DMA_ADDR: addr=0x150a004c*/
    /*
    field_name: out_dma_addr             field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a004c);

    /*testing for  NACC_FM_OFFSET: addr=0x150a0064*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: out_fm_offset            field_range: 17:9             field_access: rw  
    field_name: in_fm_offset             field_range: 8:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0064);

    /*testing for EWR NACC_DMA_OFFSET: addr=0x150a0068*/
    /*
    field_name: in_dma_offset            field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0068);

    /*testing for  NACC_CONV_K_TRANS_LEN: addr=0x150a006c*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: k_trans_len              field_range: 19:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a006c);

    /*testing for  NACC_CONV_FM_TRANS_LEN: addr=0x150a0070*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: fm_trans_len             field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0070);

    /*testing for  NACC_DMA_OUT_TRANS_LEN: addr=0x150a0074*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: dma_out_trans_len        field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0074);

    /*testing for  NACC_FULL_CONV_PARA: addr=0x150a0078*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_shift                field_range: 23:16            field_access: rw  
    field_name: bias_shift               field_range: 15:8             field_access: rw  
    field_name: full_ker_size            field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0078);

    /*testing for EWR NACC_DMA_PARA1: addr=0x150a007c*/
    /*
    field_name: k_trans_end_size         field_range: 31:16            field_access: rw  
    field_name: ifm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a007c);

    /*testing for EWR NACC_DMA_PARA2: addr=0x150a0080*/
    /*
    field_name: fm_trans_offset          field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0080);

    /*testing for  NACC_DMA_PARA3: addr=0x150a0084*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: dw_ch_mult               field_range: 19:16            field_access: rw  
    field_name: ofm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0084);

    /*testing for EWR NACC_DMA_PARA4: addr=0x150a0088*/
    /*
    field_name: k_trans_offset           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0088);

    /*testing for  NACC_BATCH_SIZE: addr=0x150a008c*/
    /*
    field_name: temp_res_batch_size      field_range: 31:26            field_access: rw  
    field_name: k_one_batch_size         field_range: 25:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: in_ch_batch_size         field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a008c);

    /*testing for EWR NACC_MEM_RANGE: addr=0x150a0090*/
    /*
    field_name: k_batch_size             field_range: 31:22            field_access: rw  
    field_name: core_delay_cycle         field_range: 21:12            field_access: rw  
    field_name: k_mem_base               field_range: 11:2             field_access: rw  
    field_name: ifm_mem_base             field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0090);

    /*testing for EWR NACC_DMA_OFFSET1: addr=0x150a0094*/
    /*
    field_name: in_dma_row_offset        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0094);

    /*testing for EWR NACC_DMA_OFFSET2: addr=0x150a0098*/
    /*
    field_name: out_dma_offset           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0098);

    /*testing for EWR NACC_FIX_QUANT_MULT: addr=0x150a00a4*/
    /*
    field_name: fix_quant_mult           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00a4);

    /*testing for EWR NACC_FIX_QUANT_SHIFT: addr=0x150a00a8*/
    /*
    field_name: fix_quant_shift          field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00a8);

    /*testing for EWR NACC_FM_CH: addr=0x150a00ac*/
    /*
    field_name: out_fm_ch                field_range: 31:16            field_access: rw  
    field_name: in_fm_ch                 field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00ac);

    /*testing for EWR NACC_IN_FM_SPLIT: addr=0x150a00b0*/
    /*
    field_name: in_fm_split_left_len     field_range: 31:16            field_access: rw  
    field_name: in_fm_split_left_width   field_range: 15:8             field_access: rw  
    field_name: in_fm_split_width        field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00b0);

    /*testing for  NACC_OUT_FM_SPLIT: addr=0x150a00b4*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_fm_split_left_width  field_range: 23:16            field_access: rw  
    field_name: out_fm_split_width       field_range: 15:8             field_access: rw  
    field_name: out_fm_split_size        field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00b4);

    /*testing for EWR NACC_OUT_FM_SPLIT_LEN: addr=0x150a00b8*/
    /*
    field_name: out_fm_split_left_len    field_range: 31:16            field_access: rw  
    field_name: out_fm_split_len         field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00b8);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET: addr=0x150a00bc*/
    /*
    field_name: in_fm_start_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00bc);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET1: addr=0x150a00c0*/
    /*
    field_name: in_fm_mid_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00c0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET: addr=0x150a00c4*/
    /*
    field_name: in_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00c4);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET1: addr=0x150a00c8*/
    /*
    field_name: in_fm_mid_split_h_ov_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00c8);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET2: addr=0x150a00cc*/
    /*
    field_name: in_fm_mid_split_h_avg_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00cc);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET: addr=0x150a00d0*/
    /*
    field_name: out_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00d0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET1: addr=0x150a00d4*/
    /*
    field_name: out_fm_mid_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00d4);

    /*testing for  NACC_BROADCAST_CTRL: addr=0x150a00d8*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: element_broadcast_mode   field_range: 19:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: broadcast_num            field_range: 7:2              field_access: rw  
    field_name: broadcast_mode           field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00d8);

    /*testing for EWR NACC_BROADCAST_CTRL1: addr=0x150a00dc*/
    /*
    field_name: broadcast_over_en        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00dc);

    /*testing for  NACC_BROADCAST_DMA: addr=0x150a00e0*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: eu_bias_start_offset     field_range: 27:20            field_access: rw  
    field_name: in_dma_unicast_avg_offset field_range: 19:10            field_access: rw  
    field_name: in_dma_unicast_ov_offset field_range: 9:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00e0);

    /*testing for EWR NACC_BROADCAST_SPLIT: addr=0x150a00e4*/
    /*
    field_name: out_fm_split_avg_height  field_range: 31:16            field_access: rw  
    field_name: out_fm_split_ov_height   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00e4);

    /*testing for EWR NACC_ELEMENT_QUANT1_MULT: addr=0x150a00e8*/
    /*
    field_name: in_element_mult1         field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00e8);

    /*testing for EWR NACC_ELEMENT_QUANT1_SHIFT: addr=0x150a00ec*/
    /*
    field_name: in_element_shift1        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00ec);

    /*testing for EWR NACC_ELEMENT_QUANT2_MULT: addr=0x150a00f0*/
    /*
    field_name: in_element_mult2         field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00f0);

    /*testing for EWR NACC_ELEMENT_QUANT2_SHIFT: addr=0x150a00f4*/
    /*
    field_name: in_element_shift2        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00f4);

    /*testing for  NACC_PARA_MEM_RANGE: addr=0x150a00f8*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: bias_mem_base            field_range: 29:20            field_access: rw  
    field_name: quant_shift_mem_base     field_range: 19:10            field_access: rw  
    field_name: quant_mult_mem_base      field_range: 9:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00f8);

    nacc0_clk_en(ENABLE);

    #endif

    /*********************TEST FOR CLOCK RESET*********************/

    #ifdef MISC_HAS_NACC0_RST

    nacc0_set_rst(DISABLE);

    /*testing for EWR NACC_CTRL: addr=0x150a0000*/
    /*
    field_name: conv_ceil_en             field_range: 31:31            field_access: rw  
    field_name: data_out_form            field_range: 30:29            field_access: rw  
    field_name: broadcast_element        field_range: 28:28            field_access: rw  
    field_name: clk_bypass               field_range: 27:22            field_access: rw  
    field_name: data_form                field_range: 21:20            field_access: rw  
    field_name: element_input_quant_en   field_range: 19:19            field_access: rw  
    field_name: element_en               field_range: 18:18            field_access: rw  
    field_name: im2col_en                field_range: 17:17            field_access: rw  
    field_name: k_upd                    field_range: 16:16            field_access: rw  
    field_name: fm_upd                   field_range: 15:15            field_access: rw  
    field_name: bias_en                  field_range: 14:14            field_access: rw  
    field_name: quant_en                 field_range: 13:13            field_access: rw  
    field_name: start                    field_range: 12:12            field_access: rw  
    field_name: act_mode                 field_range: 11:8             field_access: rw  
    field_name: pool_mode                field_range: 7:4              field_access: rw  
    field_name: conv_mode                field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0000);

    /*testing for EWR NACC_KERNEL: addr=0x150a0004*/
    /*
    field_name: k_dilation_y             field_range: 31:28            field_access: rw  
    field_name: k_dilation_x             field_range: 27:24            field_access: rw  
    field_name: k_stride_y               field_range: 23:20            field_access: rw  
    field_name: k_stride_x               field_range: 19:16            field_access: rw  
    field_name: k_size_xy                field_range: 15:8             field_access: rw  
    field_name: k_size_y                 field_range: 7:4              field_access: rw  
    field_name: k_size_x                 field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0004);

    /*testing for EWR NACC_IN_FM: addr=0x150a0008*/
    /*
    field_name: in_fm_height             field_range: 31:16            field_access: rw  
    field_name: in_fm_width              field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0008);

    /*testing for EWR NACC_OUT_FM: addr=0x150a000c*/
    /*
    field_name: out_fm_height            field_range: 31:16            field_access: rw  
    field_name: out_fm_width             field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a000c);

    /*testing for  NACC_PADDING: addr=0x150a0010*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: pad_y                    field_range: 7:4              field_access: rw  
    field_name: pad_x                    field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0010);

    /*testing for  NACC_INT_EN: addr=0x150a0014*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr_en  field_range: 2:2              field_access: rw  
    field_name: bus_rd_err_intr_en       field_range: 1:1              field_access: rw  
    field_name: bus_wr_err_intr_en       field_range: 0:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0014);

    /*testing for  NACC_INT_STATUS: addr=0x150a0018*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr     field_range: 2:2              field_access: w0c 
    field_name: bus_rd_err_intr          field_range: 1:1              field_access: w0c 
    field_name: bus_wr_err_intr          field_range: 0:0              field_access: w0c 
    */
    REG_CLK_DIS_CHECK(0x150a0018);

    /*testing for  NACC_ELEMENTWISE: addr=0x150a001c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: left_shift               field_range: 29:22            field_access: rw  
    field_name: in_element_offset2       field_range: 21:13            field_access: rw  
    field_name: in_element_offset1       field_range: 12:4             field_access: rw  
    field_name: elementwise_mode         field_range: 3:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a001c);

    /*testing for EWR NACC_QUANT_MUL_DMA_ADDR: addr=0x150a0020*/
    /*
    field_name: quant_mul_dma_addr       field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0020);

    /*testing for EWR NACC_QUANT_SHIFT_DMA_ADDR: addr=0x150a0024*/
    /*
    field_name: quant_shift_dma_addr     field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0024);

    /*testing for EWR NACC_ACT_MAX: addr=0x150a0028*/
    /*
    field_name: act_max                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0028);

    /*testing for EWR NACC_ACT_MIN: addr=0x150a002c*/
    /*
    field_name: act_min                  field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a002c);

    /*testing for EWR NACC_MATRIX_A: addr=0x150a0030*/
    /*
    field_name: matrix_a_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_a_xsize           field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0030);

    /*testing for EWR NACC_MATRIX_B: addr=0x150a0034*/
    /*
    field_name: matrix_b_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_b_xsize           field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0034);

    /*testing for  NACC_ACT_PARA: addr=0x150a0038*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: act_int_w                field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0038);

    /*testing for EWR NACC_IN_ACT_DMA_ADDR: addr=0x150a003c*/
    /*
    field_name: in_act_dma_addr          field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a003c);

    /*testing for EWR NACC_BIAS_DMA_ADDR: addr=0x150a0040*/
    /*
    field_name: bias_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0040);

    /*testing for EWR NACC_IN_K_DMA_ADDR: addr=0x150a0044*/
    /*
    field_name: in_k_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0044);

    /*testing for EWR NACC_IN_FM_DMA_ADDR: addr=0x150a0048*/
    /*
    field_name: in_fm_dma_addr           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0048);

    /*testing for EWR NACC_OUT_DMA_ADDR: addr=0x150a004c*/
    /*
    field_name: out_dma_addr             field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a004c);

    /*testing for  NACC_FM_OFFSET: addr=0x150a0064*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: out_fm_offset            field_range: 17:9             field_access: rw  
    field_name: in_fm_offset             field_range: 8:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0064);

    /*testing for EWR NACC_DMA_OFFSET: addr=0x150a0068*/
    /*
    field_name: in_dma_offset            field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0068);

    /*testing for  NACC_CONV_K_TRANS_LEN: addr=0x150a006c*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: k_trans_len              field_range: 19:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a006c);

    /*testing for  NACC_CONV_FM_TRANS_LEN: addr=0x150a0070*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: fm_trans_len             field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0070);

    /*testing for  NACC_DMA_OUT_TRANS_LEN: addr=0x150a0074*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: dma_out_trans_len        field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0074);

    /*testing for  NACC_FULL_CONV_PARA: addr=0x150a0078*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_shift                field_range: 23:16            field_access: rw  
    field_name: bias_shift               field_range: 15:8             field_access: rw  
    field_name: full_ker_size            field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0078);

    /*testing for EWR NACC_DMA_PARA1: addr=0x150a007c*/
    /*
    field_name: k_trans_end_size         field_range: 31:16            field_access: rw  
    field_name: ifm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a007c);

    /*testing for EWR NACC_DMA_PARA2: addr=0x150a0080*/
    /*
    field_name: fm_trans_offset          field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0080);

    /*testing for  NACC_DMA_PARA3: addr=0x150a0084*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: dw_ch_mult               field_range: 19:16            field_access: rw  
    field_name: ofm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0084);

    /*testing for EWR NACC_DMA_PARA4: addr=0x150a0088*/
    /*
    field_name: k_trans_offset           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0088);

    /*testing for  NACC_BATCH_SIZE: addr=0x150a008c*/
    /*
    field_name: temp_res_batch_size      field_range: 31:26            field_access: rw  
    field_name: k_one_batch_size         field_range: 25:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: in_ch_batch_size         field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a008c);

    /*testing for EWR NACC_MEM_RANGE: addr=0x150a0090*/
    /*
    field_name: k_batch_size             field_range: 31:22            field_access: rw  
    field_name: core_delay_cycle         field_range: 21:12            field_access: rw  
    field_name: k_mem_base               field_range: 11:2             field_access: rw  
    field_name: ifm_mem_base             field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0090);

    /*testing for EWR NACC_DMA_OFFSET1: addr=0x150a0094*/
    /*
    field_name: in_dma_row_offset        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0094);

    /*testing for EWR NACC_DMA_OFFSET2: addr=0x150a0098*/
    /*
    field_name: out_dma_offset           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a0098);

    /*testing for EWR NACC_FIX_QUANT_MULT: addr=0x150a00a4*/
    /*
    field_name: fix_quant_mult           field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00a4);

    /*testing for EWR NACC_FIX_QUANT_SHIFT: addr=0x150a00a8*/
    /*
    field_name: fix_quant_shift          field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00a8);

    /*testing for EWR NACC_FM_CH: addr=0x150a00ac*/
    /*
    field_name: out_fm_ch                field_range: 31:16            field_access: rw  
    field_name: in_fm_ch                 field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00ac);

    /*testing for EWR NACC_IN_FM_SPLIT: addr=0x150a00b0*/
    /*
    field_name: in_fm_split_left_len     field_range: 31:16            field_access: rw  
    field_name: in_fm_split_left_width   field_range: 15:8             field_access: rw  
    field_name: in_fm_split_width        field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00b0);

    /*testing for  NACC_OUT_FM_SPLIT: addr=0x150a00b4*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_fm_split_left_width  field_range: 23:16            field_access: rw  
    field_name: out_fm_split_width       field_range: 15:8             field_access: rw  
    field_name: out_fm_split_size        field_range: 7:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00b4);

    /*testing for EWR NACC_OUT_FM_SPLIT_LEN: addr=0x150a00b8*/
    /*
    field_name: out_fm_split_left_len    field_range: 31:16            field_access: rw  
    field_name: out_fm_split_len         field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00b8);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET: addr=0x150a00bc*/
    /*
    field_name: in_fm_start_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00bc);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET1: addr=0x150a00c0*/
    /*
    field_name: in_fm_mid_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00c0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET: addr=0x150a00c4*/
    /*
    field_name: in_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00c4);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET1: addr=0x150a00c8*/
    /*
    field_name: in_fm_mid_split_h_ov_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00c8);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET2: addr=0x150a00cc*/
    /*
    field_name: in_fm_mid_split_h_avg_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00cc);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET: addr=0x150a00d0*/
    /*
    field_name: out_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00d0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET1: addr=0x150a00d4*/
    /*
    field_name: out_fm_mid_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00d4);

    /*testing for  NACC_BROADCAST_CTRL: addr=0x150a00d8*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: element_broadcast_mode   field_range: 19:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: broadcast_num            field_range: 7:2              field_access: rw  
    field_name: broadcast_mode           field_range: 1:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00d8);

    /*testing for EWR NACC_BROADCAST_CTRL1: addr=0x150a00dc*/
    /*
    field_name: broadcast_over_en        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00dc);

    /*testing for  NACC_BROADCAST_DMA: addr=0x150a00e0*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: eu_bias_start_offset     field_range: 27:20            field_access: rw  
    field_name: in_dma_unicast_avg_offset field_range: 19:10            field_access: rw  
    field_name: in_dma_unicast_ov_offset field_range: 9:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00e0);

    /*testing for EWR NACC_BROADCAST_SPLIT: addr=0x150a00e4*/
    /*
    field_name: out_fm_split_avg_height  field_range: 31:16            field_access: rw  
    field_name: out_fm_split_ov_height   field_range: 15:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00e4);

    /*testing for EWR NACC_ELEMENT_QUANT1_MULT: addr=0x150a00e8*/
    /*
    field_name: in_element_mult1         field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00e8);

    /*testing for EWR NACC_ELEMENT_QUANT1_SHIFT: addr=0x150a00ec*/
    /*
    field_name: in_element_shift1        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00ec);

    /*testing for EWR NACC_ELEMENT_QUANT2_MULT: addr=0x150a00f0*/
    /*
    field_name: in_element_mult2         field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00f0);

    /*testing for EWR NACC_ELEMENT_QUANT2_SHIFT: addr=0x150a00f4*/
    /*
    field_name: in_element_shift2        field_range: 31:0             field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00f4);

    /*testing for  NACC_PARA_MEM_RANGE: addr=0x150a00f8*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: bias_mem_base            field_range: 29:20            field_access: rw  
    field_name: quant_shift_mem_base     field_range: 19:10            field_access: rw  
    field_name: quant_mult_mem_base      field_range: 9:0              field_access: rw  
    */
    REG_CLK_DIS_CHECK(0x150a00f8);

    nacc0_set_rst(ENABLE);

    /*testing for EWR NACC_CTRL: addr=0x150a0000*/
    /*
    field_name: conv_ceil_en             field_range: 31:31            field_access: rw  
    field_name: data_out_form            field_range: 30:29            field_access: rw  
    field_name: broadcast_element        field_range: 28:28            field_access: rw  
    field_name: clk_bypass               field_range: 27:22            field_access: rw  
    field_name: data_form                field_range: 21:20            field_access: rw  
    field_name: element_input_quant_en   field_range: 19:19            field_access: rw  
    field_name: element_en               field_range: 18:18            field_access: rw  
    field_name: im2col_en                field_range: 17:17            field_access: rw  
    field_name: k_upd                    field_range: 16:16            field_access: rw  
    field_name: fm_upd                   field_range: 15:15            field_access: rw  
    field_name: bias_en                  field_range: 14:14            field_access: rw  
    field_name: quant_en                 field_range: 13:13            field_access: rw  
    field_name: start                    field_range: 12:12            field_access: rw  
    field_name: act_mode                 field_range: 11:8             field_access: rw  
    field_name: pool_mode                field_range: 7:4              field_access: rw  
    field_name: conv_mode                field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0000,0x425);

    /*testing for EWR NACC_KERNEL: addr=0x150a0004*/
    /*
    field_name: k_dilation_y             field_range: 31:28            field_access: rw  
    field_name: k_dilation_x             field_range: 27:24            field_access: rw  
    field_name: k_stride_y               field_range: 23:20            field_access: rw  
    field_name: k_stride_x               field_range: 19:16            field_access: rw  
    field_name: k_size_xy                field_range: 15:8             field_access: rw  
    field_name: k_size_y                 field_range: 7:4              field_access: rw  
    field_name: k_size_x                 field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0004,0x11110000);

    /*testing for EWR NACC_IN_FM: addr=0x150a0008*/
    /*
    field_name: in_fm_height             field_range: 31:16            field_access: rw  
    field_name: in_fm_width              field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0008,0x0);

    /*testing for EWR NACC_OUT_FM: addr=0x150a000c*/
    /*
    field_name: out_fm_height            field_range: 31:16            field_access: rw  
    field_name: out_fm_width             field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a000c,0x0);

    /*testing for  NACC_PADDING: addr=0x150a0010*/
    /*
    field_name: reserved                 field_range: 31:8             field_access: ro  
    field_name: pad_y                    field_range: 7:4              field_access: rw  
    field_name: pad_x                    field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0010,0x0);

    /*testing for  NACC_INT_EN: addr=0x150a0014*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr_en  field_range: 2:2              field_access: rw  
    field_name: bus_rd_err_intr_en       field_range: 1:1              field_access: rw  
    field_name: bus_wr_err_intr_en       field_range: 0:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0014,0x0);

    /*testing for  NACC_INT_STATUS: addr=0x150a0018*/
    /*
    field_name: reserved                 field_range: 31:3             field_access: ro  
    field_name: full_trans_done_intr     field_range: 2:2              field_access: w0c 
    field_name: bus_rd_err_intr          field_range: 1:1              field_access: w0c 
    field_name: bus_wr_err_intr          field_range: 0:0              field_access: w0c 
    */
    REG_DefVal_CHECK(0x150a0018,0x0);

    /*testing for  NACC_ELEMENTWISE: addr=0x150a001c*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: left_shift               field_range: 29:22            field_access: rw  
    field_name: in_element_offset2       field_range: 21:13            field_access: rw  
    field_name: in_element_offset1       field_range: 12:4             field_access: rw  
    field_name: elementwise_mode         field_range: 3:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a001c,0x0);

    /*testing for EWR NACC_QUANT_MUL_DMA_ADDR: addr=0x150a0020*/
    /*
    field_name: quant_mul_dma_addr       field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0020,0x0);

    /*testing for EWR NACC_QUANT_SHIFT_DMA_ADDR: addr=0x150a0024*/
    /*
    field_name: quant_shift_dma_addr     field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0024,0x0);

    /*testing for EWR NACC_ACT_MAX: addr=0x150a0028*/
    /*
    field_name: act_max                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0028,0x0);

    /*testing for EWR NACC_ACT_MIN: addr=0x150a002c*/
    /*
    field_name: act_min                  field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a002c,0x0);

    /*testing for EWR NACC_MATRIX_A: addr=0x150a0030*/
    /*
    field_name: matrix_a_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_a_xsize           field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0030,0x0);

    /*testing for EWR NACC_MATRIX_B: addr=0x150a0034*/
    /*
    field_name: matrix_b_ysize           field_range: 31:16            field_access: rw  
    field_name: matrix_b_xsize           field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0034,0x0);

    /*testing for  NACC_ACT_PARA: addr=0x150a0038*/
    /*
    field_name: reserved                 field_range: 31:2             field_access: ro  
    field_name: act_int_w                field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0038,0x0);

    /*testing for EWR NACC_IN_ACT_DMA_ADDR: addr=0x150a003c*/
    /*
    field_name: in_act_dma_addr          field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a003c,0x0);

    /*testing for EWR NACC_BIAS_DMA_ADDR: addr=0x150a0040*/
    /*
    field_name: bias_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0040,0x0);

    /*testing for EWR NACC_IN_K_DMA_ADDR: addr=0x150a0044*/
    /*
    field_name: in_k_dma_addr            field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0044,0x0);

    /*testing for EWR NACC_IN_FM_DMA_ADDR: addr=0x150a0048*/
    /*
    field_name: in_fm_dma_addr           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0048,0x0);

    /*testing for EWR NACC_OUT_DMA_ADDR: addr=0x150a004c*/
    /*
    field_name: out_dma_addr             field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a004c,0x0);

    /*testing for  NACC_FM_OFFSET: addr=0x150a0064*/
    /*
    field_name: reserved                 field_range: 31:18            field_access: ro  
    field_name: out_fm_offset            field_range: 17:9             field_access: rw  
    field_name: in_fm_offset             field_range: 8:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0064,0x0);

    /*testing for EWR NACC_DMA_OFFSET: addr=0x150a0068*/
    /*
    field_name: in_dma_offset            field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0068,0x0);

    /*testing for  NACC_CONV_K_TRANS_LEN: addr=0x150a006c*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: k_trans_len              field_range: 19:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a006c,0x0);

    /*testing for  NACC_CONV_FM_TRANS_LEN: addr=0x150a0070*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: fm_trans_len             field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0070,0x0);

    /*testing for  NACC_DMA_OUT_TRANS_LEN: addr=0x150a0074*/
    /*
    field_name: reserved                 field_range: 31:16            field_access: ro  
    field_name: dma_out_trans_len        field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0074,0x0);

    /*testing for  NACC_FULL_CONV_PARA: addr=0x150a0078*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_shift                field_range: 23:16            field_access: rw  
    field_name: bias_shift               field_range: 15:8             field_access: rw  
    field_name: full_ker_size            field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0078,0x0);

    /*testing for EWR NACC_DMA_PARA1: addr=0x150a007c*/
    /*
    field_name: k_trans_end_size         field_range: 31:16            field_access: rw  
    field_name: ifm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a007c,0x0);

    /*testing for EWR NACC_DMA_PARA2: addr=0x150a0080*/
    /*
    field_name: fm_trans_offset          field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0080,0x0);

    /*testing for  NACC_DMA_PARA3: addr=0x150a0084*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: dw_ch_mult               field_range: 19:16            field_access: rw  
    field_name: ofm_trans_end_size       field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0084,0x0);

    /*testing for EWR NACC_DMA_PARA4: addr=0x150a0088*/
    /*
    field_name: k_trans_offset           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0088,0x0);

    /*testing for  NACC_BATCH_SIZE: addr=0x150a008c*/
    /*
    field_name: temp_res_batch_size      field_range: 31:26            field_access: rw  
    field_name: k_one_batch_size         field_range: 25:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: in_ch_batch_size         field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a008c,0x0);

    /*testing for EWR NACC_MEM_RANGE: addr=0x150a0090*/
    /*
    field_name: k_batch_size             field_range: 31:22            field_access: rw  
    field_name: core_delay_cycle         field_range: 21:12            field_access: rw  
    field_name: k_mem_base               field_range: 11:2             field_access: rw  
    field_name: ifm_mem_base             field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0090,0x0);

    /*testing for EWR NACC_DMA_OFFSET1: addr=0x150a0094*/
    /*
    field_name: in_dma_row_offset        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0094,0x0);

    /*testing for EWR NACC_DMA_OFFSET2: addr=0x150a0098*/
    /*
    field_name: out_dma_offset           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a0098,0x0);

    /*testing for EWR NACC_FIX_QUANT_MULT: addr=0x150a00a4*/
    /*
    field_name: fix_quant_mult           field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00a4,0x0);

    /*testing for EWR NACC_FIX_QUANT_SHIFT: addr=0x150a00a8*/
    /*
    field_name: fix_quant_shift          field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00a8,0x0);

    /*testing for EWR NACC_FM_CH: addr=0x150a00ac*/
    /*
    field_name: out_fm_ch                field_range: 31:16            field_access: rw  
    field_name: in_fm_ch                 field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00ac,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT: addr=0x150a00b0*/
    /*
    field_name: in_fm_split_left_len     field_range: 31:16            field_access: rw  
    field_name: in_fm_split_left_width   field_range: 15:8             field_access: rw  
    field_name: in_fm_split_width        field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00b0,0x0);

    /*testing for  NACC_OUT_FM_SPLIT: addr=0x150a00b4*/
    /*
    field_name: reserved                 field_range: 31:24            field_access: ro  
    field_name: out_fm_split_left_width  field_range: 23:16            field_access: rw  
    field_name: out_fm_split_width       field_range: 15:8             field_access: rw  
    field_name: out_fm_split_size        field_range: 7:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00b4,0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_LEN: addr=0x150a00b8*/
    /*
    field_name: out_fm_split_left_len    field_range: 31:16            field_access: rw  
    field_name: out_fm_split_len         field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00b8,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET: addr=0x150a00bc*/
    /*
    field_name: in_fm_start_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00bc,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_W_OFFSET1: addr=0x150a00c0*/
    /*
    field_name: in_fm_mid_split_w_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00c0,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET: addr=0x150a00c4*/
    /*
    field_name: in_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00c4,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET1: addr=0x150a00c8*/
    /*
    field_name: in_fm_mid_split_h_ov_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00c8,0x0);

    /*testing for EWR NACC_IN_FM_SPLIT_H_OFFSET2: addr=0x150a00cc*/
    /*
    field_name: in_fm_mid_split_h_avg_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00cc,0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET: addr=0x150a00d0*/
    /*
    field_name: out_fm_start_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00d0,0x0);

    /*testing for EWR NACC_OUT_FM_SPLIT_H_OFFSET1: addr=0x150a00d4*/
    /*
    field_name: out_fm_mid_split_h_offset field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00d4,0x0);

    /*testing for  NACC_BROADCAST_CTRL: addr=0x150a00d8*/
    /*
    field_name: reserved                 field_range: 31:20            field_access: ro  
    field_name: element_broadcast_mode   field_range: 19:16            field_access: rw  
    field_name: reserved                 field_range: 15:8             field_access: ro  
    field_name: broadcast_num            field_range: 7:2              field_access: rw  
    field_name: broadcast_mode           field_range: 1:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00d8,0x0);

    /*testing for EWR NACC_BROADCAST_CTRL1: addr=0x150a00dc*/
    /*
    field_name: broadcast_over_en        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00dc,0x0);

    /*testing for  NACC_BROADCAST_DMA: addr=0x150a00e0*/
    /*
    field_name: reserved                 field_range: 31:28            field_access: ro  
    field_name: eu_bias_start_offset     field_range: 27:20            field_access: rw  
    field_name: in_dma_unicast_avg_offset field_range: 19:10            field_access: rw  
    field_name: in_dma_unicast_ov_offset field_range: 9:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00e0,0x0);

    /*testing for EWR NACC_BROADCAST_SPLIT: addr=0x150a00e4*/
    /*
    field_name: out_fm_split_avg_height  field_range: 31:16            field_access: rw  
    field_name: out_fm_split_ov_height   field_range: 15:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00e4,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_MULT: addr=0x150a00e8*/
    /*
    field_name: in_element_mult1         field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00e8,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT1_SHIFT: addr=0x150a00ec*/
    /*
    field_name: in_element_shift1        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00ec,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_MULT: addr=0x150a00f0*/
    /*
    field_name: in_element_mult2         field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00f0,0x0);

    /*testing for EWR NACC_ELEMENT_QUANT2_SHIFT: addr=0x150a00f4*/
    /*
    field_name: in_element_shift2        field_range: 31:0             field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00f4,0x0);

    /*testing for  NACC_PARA_MEM_RANGE: addr=0x150a00f8*/
    /*
    field_name: reserved                 field_range: 31:30            field_access: ro  
    field_name: bias_mem_base            field_range: 29:20            field_access: rw  
    field_name: quant_shift_mem_base     field_range: 19:10            field_access: rw  
    field_name: quant_mult_mem_base      field_range: 9:0              field_access: rw  
    */
    REG_DefVal_CHECK(0x150a00f8,0x0);

    #endif

    #ifdef MISC_HAS_NACC0_CLK_DIV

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
