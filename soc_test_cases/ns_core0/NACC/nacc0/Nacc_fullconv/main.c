#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"

NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;
volatile uint8_t full_trans_done_flg = 0;

#include "simple_conv_bias_data_store.h"
#include "simple_conv_input_data_store.h"
#include "simple_conv_kernel_data_store.h"
#include "simple_conv_output_data_store.h"
#include "simple_conv_quant_mul_data_store.h"
#include "simple_conv_quant_shift_data_store.h"

#define DEBUG 0

void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
//    printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}

int main(void)
{
    #ifdef MISC_HAS_NACC0_HAS_CLK
    nacc0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
     MFlushInvalDCache();
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
     DisableDCache();
    #endif

    /* enable global interrupt */
    __enable_irq();
    /* register interrupt NACC_IRQn */
    ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                         ECLIC_LEVEL_TRIGGER, 1, 1,
                                         NACC0_IRQHandler);

    int32_t hard_start =0;
    int32_t hard_end =0;
    int32_t hard_time =0;
    srand(__get_rv_cycle()  | __get_rv_instret() | __RV_CSR_READ(CSR_MCYCLE));

    #define OUTPUT_DATA_ADDR  (0x30000000)
    uint8_t *output = ADDR8P(OUTPUT_DATA_ADDR);

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_FULLYCONNECT;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = ADDR32(basic_input);
    nacc_hdl.InFm.dims.h = BASIC_INPUT_H;
    nacc_hdl.InFm.dims.w = BASIC_INPUT_W;
    nacc_hdl.InFm.dims.c = BASIC_IN_CH;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = OUTPUT_DATA_ADDR;
    nacc_hdl.OutFm.dims.h = BASIC_OUTPUT_H;
    nacc_hdl.OutFm.dims.w = BASIC_OUTPUT_W;
    nacc_hdl.OutFm.dims.c = BASIC_OUT_CH;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addr = ADDR32(basic_weights);
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;
    nacc_hdl.Kernel.dims.c = BASIC_OUT_CH;
    nacc_hdl.Kernel.dilation.w = 1;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = BASIC_DILATION_X;
    nacc_hdl.Kernel.dilation.h = BASIC_DILATION_Y;
    nacc_hdl.Kernel.stride.w = 1;
    nacc_hdl.Kernel.stride.h = 1;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = BASIC_INPUT_OFFSET;
    nacc_hdl.ConParams.output_offset = BASIC_OUTPUT_OFFSET;
    nacc_hdl.ConParams.padding.w = BASIC_PAD_X;
    nacc_hdl.ConParams.padding.h = BASIC_PAD_Y;

    nacc_hdl.Broadcast.nacc_num  = BASIC_BROADCAST_NUM;
    nacc_hdl.Broadcast.nacc_mode = BASIC_BROADCAST_MODE;

    nacc_hdl.ConParams.out_act.min = BASIC_OUT_ACTIVATION_MIN;
    nacc_hdl.ConParams.out_act.max = BASIC_OUT_ACTIVATION_MAX;

    /* Convolution parameters configuration */
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addr = ADDR32(basic_bias);
    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_ENABLE;

    nacc_hdl.QuantParams.mult_addr = ADDR32(basic_output_mult);
    nacc_hdl.QuantParams.shift_addr = ADDR32(basic_output_shift);
    nacc_hdl.QuantParams.quant_en = NACC_CTRL_QUANT_ENABLE;

    hard_start = __get_rv_cycle();
    NACC_Init(&nacc_hdl);

    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);

    while(!full_trans_done_flg);  
#if DEBUG
    const int32_t *bias1 = basic_bias;
    const int32_t lhs_offset = BASIC_INPUT_OFFSET;
    const int32_t dst_offset = BASIC_OUTPUT_OFFSET;
    const int32_t dst_multiplier = basic_output_mult[0];
    const int32_t dst_shift = basic_output_shift[0];
    const int32_t rhs_cols = BASIC_IN_CH;
    const int32_t rhs_rows = BASIC_OUT_CH;
    const int32_t activation_min = BASIC_OUT_ACTIVATION_MIN;
    const int32_t activation_max = BASIC_OUT_ACTIVATION_MAX;
    
    printf("lhs_offset = %d\r\n", lhs_offset);
    printf("dst_offset = %d\r\n", dst_offset);
    printf("dst_multiplier = %d\r\n", dst_multiplier);
    printf("dst_shift = %d\r\n", dst_shift);
    printf("rhs_cols = %d\r\n", rhs_cols);
    printf("rhs_rows = %d\r\n", rhs_rows);
    printf("activation_min = %d, activation_max = %d\r\n", activation_min, activation_max);


    printf("bias(%d):\n", BASIC_OUT_CH);
    for (int i = 0; i < rhs_rows; i++) {
        printf("0x%x,\n", (uint8_t)bias1[i]);
    }
    printf("\r\n");

    printf("input(%d):\n", BASIC_IN_CH);
    for (int i = 0; i < rhs_cols; i++) {
        printf("0x%x,\n", (uint8_t)basic_input[i]);
    }
    printf("\r\n");
    printf("kernel(%d):\n", rhs_cols * rhs_rows);
    for (int i = 0; i < rhs_cols * rhs_rows; i++) {
        printf("0x%x,\n", (uint8_t)basic_weights[i]);
    }
    printf("\r\n");
    printf("output(%d):\n", rhs_rows);
    for (int i = 0; i < rhs_rows; i++) {
        printf("0x%x,\n", (uint8_t)output[i]);
    }
    printf("\r\n");
    for (int i = 0; i < 0xFF; i += 4) {
        printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
    }


#endif
    
    hard_end = __get_rv_cycle();
    hard_time = hard_end - hard_start;
    printf("hard_time is %d\r\n",hard_time);
    for (int i = 0; i < CONV_DST_SIZE; i++) {
       if (basic_output_ref[i] != output[i]) {
            printf("error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], output[i]);
            state0 = 0;
            break;
        }
    }
    printf("conv cmp complete!\r\n");
    delay_1ms(1); 
    
    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }   
    
    return 0;
}
