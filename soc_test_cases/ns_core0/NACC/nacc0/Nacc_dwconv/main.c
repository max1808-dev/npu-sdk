#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"

NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;
volatile uint8_t full_trans_done_flg = 0;

#include "riscv_nnfunctions.h"

#include "sigmoid_table.h"
#include "simple_conv_bias_data_store.h"
#include "simple_conv_input_data_store.h"
#include "simple_conv_kernel_data_store.h"
#include "simple_conv_output_data_store.h"
#include "simple_conv_quant_mul_data_store.h"
#include "simple_conv_quant_shift_data_store.h"

#if 0

#define MAX(A, B) ((A) > (B) ? (A) : (B))
#define MIN(A, B) ((A) < (B) ? (A) : (B))

typedef struct
{
    void *buf;    /**< Pointer to a buffer needed for the optimization */
    int32_t size; /**< Buffer size */
} nmsis_nn_context;

typedef struct
{
    int32_t n; /**< Generic dimension to contain either the batch size or output channels.
                     Please refer to the function documentation for more information */
    int32_t h; /**< Height */
    int32_t w; /**< Width */
    int32_t c; /**< Input channels */
} nmsis_nn_dims;

typedef struct
{
    int32_t w; /**< Width */
    int32_t h; /**< Height */
} nmsis_nn_tile;

typedef struct
{
    int32_t min; /**< Min value used to clamp the result */
    int32_t max; /**< Max value used to clamp the result */
} nmsis_nn_activation;

/** NMSIS-NN object for Depthwise convolution layer parameters */
typedef struct
{
    int32_t input_offset;  /**< Zero value for the input tensor */
    int32_t output_offset; /**< Zero value for the output tensor */
    int32_t ch_mult;       /**< Channel Multiplier. ch_mult * in_ch = out_ch */
    nmsis_nn_tile stride;
    nmsis_nn_tile padding;
    nmsis_nn_tile dilation;
    nmsis_nn_activation activation;
} nmsis_nn_dw_conv_params;

typedef struct
{
    int32_t *multiplier; /**< Multiplier values */
    int32_t *shift;      /**< Shift values */
} nmsis_nn_per_channel_quant_params;

///////////////////////////////////////////////////
typedef int32_t q31_t;
typedef int64_t q63_t;

#define LEFT_SHIFT(_shift) (_shift > 0 ? _shift : 0)
#define RIGHT_SHIFT(_shift) (_shift > 0 ? 0 : -_shift)

struct riscv_nn_double
{
    uint32_t low;
    int32_t high;
};

union riscv_nn_long_long
{
    int64_t long_long;
    struct riscv_nn_double word;
};
q31_t riscv_nn_doubling_high_mult_no_sat(const q31_t m1, const q31_t m2)
{
    q31_t result = 0;
    union riscv_nn_long_long mult;

    // Rounding offset to add for a right shift of 31
    mult.word.low = 1 << 30;
    mult.word.high = 0;

    // Gets resolved as a SMLAL instruction
    mult.long_long = mult.long_long + (q63_t)m1 * m2;

    // Utilize all of the upper 32 bits. This is the doubling step
    // as well.
    result = (int32_t)(mult.long_long >> 31);

    return result;
}

/**
 * @brief           Rounding divide by power of two.
 * @param[in]       dividend - Dividend
 * @param[in]       exponent - Divisor = power(2, exponent)
 *                             Range: [0, 31]
 * @return          Rounded result of division. Midpoint is rounded away from zero.
 *
 */
q31_t riscv_nn_divide_by_power_of_two(const q31_t dividend, const q31_t exponent)
{
    q31_t result = 0;
    const q31_t remainder_mask = (1 << exponent) - 1;
    int32_t remainder = remainder_mask & dividend;

    // Basic division
    result = dividend >> exponent;

    // Adjust 'result' for rounding (mid point away from zero)
    q31_t threshold = remainder_mask >> 1;
    if (result < 0)
    {
        threshold++;
    }
    if (remainder > threshold)
    {
        result++;
    }

    return result;
}

/**
 * @brief           Requantize a given value.
 * @param[in]       val         Value to be requantized
 * @param[in]       multiplier  multiplier. Range {NN_Q31_MIN + 1, Q32_MAX}
 * @param[in]       shift       left or right shift for 'val * multiplier'
 *
 * @return          Returns (val * multiplier)/(2 ^ shift)
 *
 */
q31_t riscv_nn_requantize(const q31_t val, const q31_t multiplier, const q31_t shift)
{
    return riscv_nn_divide_by_power_of_two(riscv_nn_doubling_high_mult_no_sat(val * (1 << LEFT_SHIFT(shift)), multiplier),
                                         RIGHT_SHIFT(shift));
}
#endif
///////////////////////////////////////////////////
#if 1
#if 0
int my_riscv_depthwise_conv_s8(const nmsis_nn_context *ctx,
                            const nmsis_nn_dw_conv_params *dw_conv_params,
                            const nmsis_nn_per_channel_quant_params *quant_params,
                            const nmsis_nn_dims *input_dims,
                            const int8_t *input,
                            const nmsis_nn_dims *filter_dims,
                            const int8_t *kernel,
                            const nmsis_nn_dims *bias_dims,
                            const int32_t *bias,
                            const nmsis_nn_dims *output_dims,
                            int8_t *output)

{
    const int32_t input_batches = input_dims->n;
    const uint16_t input_x = input_dims->w;
    const uint16_t input_y = input_dims->h;
    const uint16_t input_ch = input_dims->c;
    const uint16_t kernel_x = filter_dims->w;
    const uint16_t kernel_y = filter_dims->h;
    const uint16_t output_x = output_dims->w;
    const uint16_t output_y = output_dims->h;
    const uint16_t output_ch = output_dims->c;

    const uint16_t pad_x = dw_conv_params->padding.w;
    const uint16_t pad_y = dw_conv_params->padding.h;
    const uint16_t stride_x = dw_conv_params->stride.w;
    const uint16_t stride_y = dw_conv_params->stride.h;
    const int32_t dilation_x = dw_conv_params->dilation.w;
    const int32_t dilation_y = dw_conv_params->dilation.h;
    const int32_t output_offset = dw_conv_params->output_offset;
    const int32_t output_activation_min = dw_conv_params->activation.min;
    const int32_t output_activation_max = dw_conv_params->activation.max;
    const int32_t input_offset = dw_conv_params->input_offset;
    const int32_t ch_mult = dw_conv_params->ch_mult;

    int32_t *output_mult = quant_params->multiplier;
    int32_t *output_shift = quant_params->shift;

    int i_out = 0;
    int i_batch;

    for (i_batch = 0; i_batch < input_batches; i_batch++)
    {
        for (int i_out_y = 0; i_out_y < output_y; i_out_y++)
        {
            const int16_t base_idx_y = (i_out_y * stride_y) - pad_y;
            for (int i_out_x = 0; i_out_x < output_x; i_out_x++)
            {
                const int16_t base_idx_x = (i_out_x * stride_x) - pad_x;
                for (int i_input_ch = 0; i_input_ch < input_ch; i_input_ch++)
                {
                    for (int i_ch_mult = 0; i_ch_mult < ch_mult; i_ch_mult++)
                    {
                        const int idx_out_ch = i_ch_mult + i_input_ch * ch_mult;
                        int32_t acc_0 = 0;

                        int ker_y_start;
                        int ker_x_start;
                        int ker_y_end;
                        int ker_x_end;

                        if (dilation_x > 1)
                        {
                            const int32_t start_x_max = (-base_idx_x + dilation_x - 1) / dilation_x;
                            ker_x_start = MAX(0, start_x_max);
                            const int32_t end_min_x = (input_x - base_idx_x + dilation_x - 1) / dilation_x;
                            ker_x_end = MIN(kernel_x, end_min_x);
                        }
                        else
                        {
                            ker_x_start = MAX(0, -base_idx_x);
                            ker_x_end = MIN(kernel_x, input_x - base_idx_x);
                        }

                        if (dilation_y > 1)
                        {
                            const int32_t start_y_max = (-base_idx_y + dilation_y - 1) / dilation_y;
                            ker_y_start = MAX(0, start_y_max);
                            const int32_t end_min_y = (input_y - base_idx_y + dilation_y - 1) / dilation_y;
                            ker_y_end = MIN(kernel_y, end_min_y);
                        }
                        else
                        {
                            ker_y_start = MAX(0, -base_idx_y);
                            ker_y_end = MIN(kernel_y, input_y - base_idx_y);
                        }

                        if (bias)
                        {
                            acc_0 = bias[idx_out_ch];
                        }

                        for (int i_ker_y = ker_y_start; i_ker_y < ker_y_end; i_ker_y++)
                        {
                            const int32_t idx_y = base_idx_y + dilation_y * i_ker_y;
                            for (int i_ker_x = ker_x_start; i_ker_x < ker_x_end; i_ker_x++)
                            {
                                const int32_t idx_x = base_idx_x + dilation_x * i_ker_x;
                                int32_t idx_0 = (idx_y * input_x + idx_x) * input_ch + i_input_ch;
                                int32_t ker_idx_0 = (i_ker_y * kernel_x + i_ker_x) * (input_ch * ch_mult) + idx_out_ch;

                                acc_0 += (input[idx_0] + input_offset) * kernel[ker_idx_0];
                            }
                        }

                        /* Requantize and clamp output to provided range */
                        acc_0 = riscv_nn_requantize(acc_0, output_mult[idx_out_ch], output_shift[idx_out_ch]);
                        acc_0 += output_offset;
                        acc_0 = MAX(acc_0, output_activation_min);
                        acc_0 = MIN(acc_0, output_activation_max);

                        output[i_out++] = acc_0;
                    }
                }
            }
        }
        /* Advance to the next batch */
        input += (input_x * input_y * input_ch);
    }

    /* Return to application */
    return 0;
}
#endif
#else
int my_riscv_depthwise_conv_s8_1(const nmsis_nn_context *ctx,
                            const nmsis_nn_dw_conv_params *dw_conv_params,
                            const nmsis_nn_per_channel_quant_params *quant_params,
                            const nmsis_nn_dims *input_dims,
                            const int8_t *input,
                            const nmsis_nn_dims *filter_dims,
                            const int8_t *kernel,
                            const nmsis_nn_dims *bias_dims,
                            const int32_t *bias,
                            const nmsis_nn_dims *output_dims,
                            int8_t *output)

{
    const int32_t input_batches = input_dims->n;
    const uint16_t input_x = input_dims->w;
    const uint16_t input_y = input_dims->h;
    const uint16_t input_ch = input_dims->c;
    const uint16_t kernel_x = filter_dims->w;
    const uint16_t kernel_y = filter_dims->h;
    const uint16_t output_x = output_dims->w;
    const uint16_t output_y = output_dims->h;
    const uint16_t output_ch = output_dims->c;

    const uint16_t pad_x = dw_conv_params->padding.w;
    const uint16_t pad_y = dw_conv_params->padding.h;
    const uint16_t stride_x = dw_conv_params->stride.w;
    const uint16_t stride_y = dw_conv_params->stride.h;
    const int32_t dilation_x = dw_conv_params->dilation.w;
    const int32_t dilation_y = dw_conv_params->dilation.h;
    const int32_t output_offset = dw_conv_params->output_offset;
    const int32_t output_activation_min = dw_conv_params->activation.min;
    const int32_t output_activation_max = dw_conv_params->activation.max;
    const int32_t input_offset = dw_conv_params->input_offset;
    const int32_t ch_mult = dw_conv_params->ch_mult;

    int32_t *output_mult = quant_params->multiplier;
    int32_t *output_shift = quant_params->shift;

    int i_out = 0;
    int i_out_tmp = 0;
    int i_batch;

    for (i_batch = 0; i_batch < input_batches; i_batch++)
    {
        for (int i_out_y = 0; i_out_y < output_y; i_out_y++)
        {
            const int16_t base_idx_y = (i_out_y * stride_y) - pad_y;
            for (int i_out_x = 0; i_out_x < output_x; i_out_x++)
            {
                const int16_t base_idx_x = (i_out_x * stride_x) - pad_x;
                for (int i_input_ch = 0; i_input_ch < input_ch; i_input_ch++)
                {
                    for (int i_ch_mult = 0; i_ch_mult < ch_mult; i_ch_mult++)
                    {
                        const int idx_out_ch = i_ch_mult + i_input_ch * ch_mult;
                        int32_t acc_0 = 0;
                        int32_t tmp_acc = 0;

                        if (bias)
                        {
                            acc_0 = bias[idx_out_ch];
                        }

                        for (int i_ker_y = 0; i_ker_y < kernel_y; i_ker_y++)
                        {
                            for (int i_ker_x = 0; i_ker_x < kernel_x; i_ker_x++)
                            {
                                const int32_t base_idx_x = stride_x * i_out_x - pad_x;
                                const int32_t base_idx_y = stride_y * i_out_y - pad_y;
                                const int32_t k_y = base_idx_y + dilation_y * i_ker_y;
                                const int32_t k_x = base_idx_x + dilation_x * i_ker_x;
                                if (k_y >= 0 && k_y < input_y && k_x >= 0 && k_x < input_x)
                                {
                                    acc_0 +=
                                    (input[(k_y * input_x + k_x) * input_ch + i_input_ch] + input_offset) * kernel[(i_ker_y * kernel_x + i_ker_x) * (input_ch * ch_mult) + idx_out_ch];

                                }

                            }
                        }
                        // tmp_acc = acc_0;
                        /* Requantize and clamp output to provided range */
                        acc_0 = riscv_nn_requantize(acc_0, output_mult[idx_out_ch], output_shift[idx_out_ch]);
                        acc_0 += output_offset;
                        acc_0 = MAX(acc_0, output_activation_min);
                        acc_0 = MIN(acc_0, output_activation_max);

                        output[i_out++] = acc_0;
                    //    output_before_quant[i_out_tmp++] = tmp_acc;

                    }
                }
            }
        }
        /* Advance to the next batch */
        input += (input_x * input_y * input_ch);
    }

    /* Return to application */
    return 0;
}
#endif

void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}

int main(void)
{
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
     DisableDCache();
     MFlushInvalDCache();
    #endif

    /* enable global interrupt */
    __enable_irq();
    /* register interrupt NACC_IRQn */
    ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                         ECLIC_LEVEL_TRIGGER, 1, 1,
                                         NACC0_IRQHandler);

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_DEPTHWISE_CONV;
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

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    nacc_hdl.Broadcast.nacc_mode = BASIC_BROADCAST_MODE;
    nacc_hdl.Broadcast.data_in_type = 1;
    nacc_hdl.Broadcast.data_out_type = 1;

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

    DisableDCache();
    MFlushInvalDCache();
  //  printf("start nacc\r\n");
    NACC_Init(&nacc_hdl);
	  /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);
    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);

    while(!full_trans_done_flg);
    full_trans_done_flg = 0;
    EnableDCache();

    printf("depthwise conv cmp complete!\r\n");
    delay_1ms(1);


    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    return 0;
}
