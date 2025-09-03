#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"

#include "riscv_nnfunctions.h"

NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;
volatile uint8_t full_trans_done_flg = 0;

#include "sigmoid_table.h"
#include "simple_conv_bias_data_store.h"
#include "simple_conv_input_data_store.h"
#include "simple_conv_kernel_data_store.h"
#include "simple_conv_output_data_store.h"
#include "simple_conv_quant_mul_data_store.h"
#include "simple_conv_quant_shift_data_store.h"

#include "nmsis_bench.h"

BENCH_DECLARE_VAR()

void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}

uint8_t buffer[1024];

int main(void)
{
#if 0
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

//    #define OUTPUT_DATA_ADDR  (0x30000000)
//    uint8_t *output = ADDR8P(OUTPUT_DATA_ADDR);
    printf("CONV_DST_SIZE = %d\r\n", CONV_DST_SIZE);
    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_CONVOLUTION;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = ADDR32(basic_input);
    nacc_hdl.InFm.dims.h = BASIC_INPUT_H;
    nacc_hdl.InFm.dims.w = BASIC_INPUT_W;
    nacc_hdl.InFm.dims.c = BASIC_IN_CH;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = ADDR32(output);
    nacc_hdl.OutFm.dims.h = BASIC_OUTPUT_H;
    nacc_hdl.OutFm.dims.w = BASIC_OUTPUT_W;
    nacc_hdl.OutFm.dims.c = BASIC_OUT_CH;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addr = ADDR32(basic_weights);
    nacc_hdl.Kernel.dims.h = BASIC_FILTER_Y;
    nacc_hdl.Kernel.dims.w = BASIC_FILTER_X;
    nacc_hdl.Kernel.dims.c = BASIC_OUT_CH;
    nacc_hdl.Kernel.dilation.w = BASIC_DILATION_X;
    nacc_hdl.Kernel.dilation.h = BASIC_DILATION_Y;
    nacc_hdl.Kernel.stride.w = BASIC_STRIDE_X;
    nacc_hdl.Kernel.stride.h = BASIC_STRIDE_Y;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = BASIC_INPUT_OFFSET;
    nacc_hdl.ConParams.output_offset = BASIC_OUTPUT_OFFSET;
    nacc_hdl.ConParams.padding.w = BASIC_PAD_X;
    nacc_hdl.ConParams.padding.h = BASIC_PAD_Y;

    nacc_hdl.Broadcast.nacc_num = 0;
    nacc_hdl.Broadcast.nacc_mode = 0;
    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    nacc_hdl.ConParams.out_act.min = BASIC_OUT_ACTIVATION_MIN;
    nacc_hdl.ConParams.out_act.max = BASIC_OUT_ACTIVATION_MAX;

    /* Convolution parameters configuration */
    nacc_hdl.ConParams.actmode.lut_addr = ADDR32(sigmoidTable_q7);
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addr = ADDR64(basic_bias);
    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_ENABLE;

    nacc_hdl.QuantParams.mult_addr = ADDR32(basic_output_mult);
    nacc_hdl.QuantParams.shift_addr = ADDR32(basic_output_shift);
    nacc_hdl.QuantParams.quant_en = NACC_CTRL_QUANT_ENABLE;

    NACC_Init(&nacc_hdl);

    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);
    // hard_start = __get_rv_cycle();
    /* Update kernel & feature imgae data, and enable NACC */
#if 1
    for (int i = 0; i < 0xFF; i += 4) {
       printf("reg(%x) = 0x%8x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
    }
#endif

    BENCH_START(nacc_conv);
    NACC_FcnStart(&nacc_hdl);
    while(!full_trans_done_flg);
    BENCH_END(nacc_conv);
    full_trans_done_flg = 0;
#if 0
    for (int i = 0; i < 0xFF; i += 4) {
       printf("reg(%x) = 0x%8x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
    }
#endif


#else

    nmsis_nn_context ctx = {buffer, 1024};
    nmsis_nn_conv_params conv_params;
    nmsis_nn_per_channel_quant_params quant_params;
    nmsis_nn_dims input_dims;
    nmsis_nn_dims filter_dims;
    nmsis_nn_dims bias_dims;
    nmsis_nn_dims output_dims;

    const int32_t *bias_data = basic_bias;
    const int8_t *kernel_data = basic_weights;
    const int8_t *input_data = basic_input;

    input_dims.n = BASIC_INPUT_BATCHES;
    input_dims.w = BASIC_INPUT_W;
    input_dims.h = BASIC_INPUT_H;
    input_dims.c = BASIC_IN_CH;
    filter_dims.w = BASIC_FILTER_X;
    filter_dims.h = BASIC_FILTER_Y;
    filter_dims.c = BASIC_IN_CH;
    output_dims.w = BASIC_OUTPUT_W;
    output_dims.h = BASIC_OUTPUT_H;
    output_dims.c = BASIC_OUT_CH;

    conv_params.padding.w = BASIC_PAD_X;
    conv_params.padding.h = BASIC_PAD_Y;
    conv_params.stride.w = BASIC_STRIDE_X;
    conv_params.stride.h = BASIC_STRIDE_Y;
    conv_params.dilation.w = BASIC_DILATION_X;
    conv_params.dilation.h = BASIC_DILATION_Y;

    conv_params.input_offset = BASIC_INPUT_OFFSET;
    conv_params.output_offset = BASIC_OUTPUT_OFFSET;
    conv_params.activation.min = BASIC_OUT_ACTIVATION_MIN;
    conv_params.activation.max = BASIC_OUT_ACTIVATION_MAX;
    quant_params.multiplier = (int32_t *)basic_output_mult;
    quant_params.shift = (int32_t *)basic_output_shift;

    int result = riscv_convolve_s8(&ctx,
                            &conv_params,
                            &quant_params,
                            &input_dims,
                            input_data,
                            &filter_dims,
                            kernel_data,
                            &bias_dims,
                            bias_data,
                            NULL,
                            &output_dims,
                            output);
    printf("result = %d\r\n", result);

#endif

    printf("basic_input = %x basic_bias = %x basic_weights = %x output = %x \r\n",
          basic_input, basic_bias, basic_weights, output);

    
    
    printf("basic_output_mult = %x basic_output_shift = %x \r\n",
          basic_output_mult, basic_output_shift);
    
    // hard_end = __get_rv_cycle();
    // hard_time = hard_end - hard_start;
    // printf("hard_time is %d\r\n",hard_time);
#if 1
    int cnt = 0;
    for (int i = 0; i < CONV_DST_SIZE; i++) {
       if (basic_output_ref[i] != (uint8_t)output[i]) {
            printf("error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], (uint8_t)output[i]);
            state0 = 0;
            cnt++;
            if (cnt >= 32)
            break;
        }
    }
#endif
    // printf("output = 0x%x\r\n", output);
    // for (int i = 0; i < CONV_DST_SIZE; i++) {
    //     printf("0x%x,\n", (uint8_t)output[i]);
    // }
    // printf("\r\n");

    printf("conv cmp complete CONV_DST_SIZE = %d!\r\n", CONV_DST_SIZE);
    delay_1ms(1); 
    
    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }   
    
    return 0;
}
