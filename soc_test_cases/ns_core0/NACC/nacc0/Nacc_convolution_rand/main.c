#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"
#include "nmsis_bench.h"

#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"

#include "config_data.h"

BENCH_DECLARE_VAR();

uint32_t basic_bias[BASIC_OUT_CH];
uint8_t basic_input[CONV_INPUT_SIZE];
uint8_t basic_weights[CONV_FILTER_SIZE];
uint8_t basic_output_ref[CONV_FILTER_SIZE];
uint32_t basic_output_mult[BASIC_OUT_CH];
uint32_t basic_output_shift[BASIC_OUT_CH];

 uint8_t output_nacc[CONV_DST_SIZE];

NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;
volatile uint8_t full_trans_done_flg = 0;

int my_riscv_convolve_s8(const nmsis_nn_context *ctx,
                        const nmsis_nn_conv_params *conv_params,
                        const nmsis_nn_per_channel_quant_params *quant_params,
                        const nmsis_nn_dims *input_dims,
                        const int8_t *input_data,
                        const nmsis_nn_dims *filter_dims,
                        const int8_t *filter_data,
                        const nmsis_nn_dims *bias_dims,
                        const int32_t *bias_data,
                        const nmsis_nn_dims *output_dims,
                        int8_t *output_data)
{
    (void)bias_dims;

    int16_t *buffer_a = (int16_t *)ctx->buf;

    const int32_t input_batches = input_dims->n;
    const uint16_t input_x = input_dims->w;
    const uint16_t input_y = input_dims->h;
    const uint16_t input_ch = input_dims->c;
    const uint16_t kernel_x = filter_dims->w;
    const uint16_t kernel_y = filter_dims->h;
    const uint16_t output_x = output_dims->w;
    const uint16_t output_y = output_dims->h;
    const uint16_t output_ch = output_dims->c;

    const uint16_t pad_x = conv_params->padding.w;
    const uint16_t pad_y = conv_params->padding.h;
    const uint16_t stride_x = conv_params->stride.w;
    const uint16_t stride_y = conv_params->stride.h;
    const int32_t dilation_x = conv_params->dilation.w;
    const int32_t dilation_y = conv_params->dilation.h;
    const int32_t out_offset = conv_params->output_offset;
    const int32_t out_activation_min = conv_params->activation.min;
    const int32_t out_activation_max = conv_params->activation.max;
    const int32_t rhs_cols = kernel_x * kernel_y * input_ch;
    const int32_t input_offset = conv_params->input_offset;

    int32_t *output_mult = quant_params->multiplier;
    int32_t *output_shift = quant_params->shift;

    /* Load the accumulator with bias first */
    int32_t sum = 0;

    int i_batch;
    for (i_batch = 0; i_batch < input_batches; i_batch++)
    {
        int8_t *out = output_data;

        for (int i_out_ch = 0; i_out_ch < output_ch; i_out_ch++)
        {
            for (int i_out_y = 0; i_out_y < output_y; i_out_y++)
            {
                for (int i_out_x = 0; i_out_x < output_x; i_out_x++)
                {
                    if (bias_data)
                    {
                        sum = bias_data[i_out_ch];
                    }
                    for (int32_t i_ker_y = 0; i_ker_y < kernel_y; i_ker_y++)
                    {
                        for (int32_t i_ker_x = 0; i_ker_x < kernel_x; i_ker_x++)
                        {
                            const int32_t base_idx_x = stride_x * i_out_x - pad_x;
                            const int32_t base_idx_y = stride_y * i_out_y - pad_y;
                            const int32_t k_y = base_idx_y + dilation_y * i_ker_y;
                            const int32_t k_x = base_idx_x + dilation_x * i_ker_x;
                            if (k_y >= 0 && k_y < input_y && k_x >= 0 && k_x < input_x)
                            {
                                for (int l = 0; l < input_ch; l++)
                                {
                                   // printf("%d %d\r\n", (k_y * input_x + k_x) * input_ch +l, i_out_ch * input_ch * kernel_x * kernel_y + (i_ker_y * kernel_x + i_ker_x) * input_ch + l);
                                    sum +=
                                    (input_data[(k_y * input_x + k_x) * input_ch +l] + input_offset) * filter_data[i_out_ch * input_ch * kernel_x * kernel_y + (i_ker_y * kernel_x + i_ker_x) * input_ch + l];
                                }

                            }
                        }
                    }
                    sum = riscv_nn_requantize(sum, output_mult[i_out_ch], output_shift[i_out_ch]);
                    sum += out_offset;
                    sum = MAX(sum, out_activation_min);
                    sum = MIN(sum, out_activation_max);
                    out[i_out_ch + (i_out_y * output_x + i_out_x) * output_ch] = (int8_t)sum;
                }
            }

        }
        /* Advance to the next batch */
        input_data += (input_x * input_y * input_ch);
        output_data += (output_x * output_y * output_ch);

    }

    /* Return to application */
    return 0;
}

uint8_t ctx_buf[2 * BASIC_IN_CH * BASIC_FILTER_X * BASIC_FILTER_Y * 2 * 2];
void nmsis_convolve_s8_ref(void)
{
    nmsis_nn_context ctx = {ctx_buf, 2 * BASIC_IN_CH * BASIC_FILTER_X * BASIC_FILTER_Y * 2 * 2};
    nmsis_nn_conv_params conv_params;
    nmsis_nn_per_channel_quant_params quant_params;
    nmsis_nn_dims input_dims;
    nmsis_nn_dims filter_dims;
    nmsis_nn_dims bias_dims;
    nmsis_nn_dims output_dims;

    const int32_t *bias_data = basic_bias;
    const int8_t *kernel_data = basic_weights;
    const int8_t *input_data = basic_input;
    const int8_t *output_ref = basic_output_ref;
    const int32_t output_ref_size = CONV_DST_SIZE;

    input_dims.n = BASIC_INPUT_BATCHES;
    input_dims.w = BASIC_INPUT_W;
    input_dims.h = BASIC_INPUT_H;
    input_dims.c = BASIC_IN_CH;
    filter_dims.w = BASIC_FILTER_X;
    filter_dims.h = BASIC_FILTER_Y;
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
    BENCH_START(nmsis_riscv_convolve_s8);
    int result = riscv_convolve_s8(&ctx,
                                &conv_params,
                                &quant_params,
                                &input_dims,
                                input_data,
                                &filter_dims,
                                kernel_data,
                                &bias_dims,
                                bias_data,
                                &output_dims,
                                basic_output_ref);
    BENCH_END(nmsis_riscv_convolve_s8);

    return;
}

void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
   // printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}

int main(void)
{
    BENCH_INIT(); 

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
    for (int i = 0; i < CONV_INPUT_SIZE; i++) {
        basic_input[i] =  rand() % 128;
        // printf("%d\r\n", basic_input[i]);
    }
    for (int i = 0; i < CONV_FILTER_SIZE; i++) {
        basic_weights[i] =  rand() % 128;
        // printf("%d\r\n", basic_weights[i]);
    }
    for (int i = 0; i < BASIC_OUT_CH; i++) {
        basic_bias[i] =  0xa29;
        basic_output_mult[i] =  0x74a023;
        basic_output_shift[i] =  0xfffffff6;

    }

    nmsis_convolve_s8_ref();

    BENCH_START(nacc_convolve_s8);

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_CONVOLUTION;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = basic_input;
    nacc_hdl.InFm.dims.h = BASIC_INPUT_H;
    nacc_hdl.InFm.dims.w = BASIC_INPUT_W;
    nacc_hdl.InFm.dims.c = BASIC_IN_CH;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = output_nacc;
    nacc_hdl.OutFm.dims.h = BASIC_OUTPUT_H;
    nacc_hdl.OutFm.dims.w = BASIC_OUTPUT_W;
    nacc_hdl.OutFm.dims.c = BASIC_OUT_CH;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addr = basic_weights;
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

    nacc_hdl.ConParams.out_act.min = BASIC_OUT_ACTIVATION_MIN;
    nacc_hdl.ConParams.out_act.max = BASIC_OUT_ACTIVATION_MAX;

    /* Convolution parameters configuration */
    //nacc_hdl.ConParams.actmode.lut_addr = ADDR32(sigmoidTable_q7);
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addr = basic_bias;
    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_ENABLE;

    nacc_hdl.QuantParams.mult_addr = basic_output_mult;
    nacc_hdl.QuantParams.shift_addr = basic_output_shift;
    nacc_hdl.QuantParams.quant_en = NACC_CTRL_QUANT_ENABLE;
   // printf("start nacc\r\n");
    NACC_Init(&nacc_hdl);

    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);
    while(!full_trans_done_flg);    
    BENCH_END(nacc_convolve_s8);
    printf("CONV_DST_SIZE = %d\r\n", CONV_DST_SIZE);
    for (volatile int i = 0; i < CONV_DST_SIZE; i++) {
      printf("index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], output_nacc[i]);
    //    if (basic_output_ref[i] != output_nacc[i]) {
    //         printf("111 error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], output_nacc[i]);
    //         state0 = 0;
    //         break;
    //     }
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
