#ifdef USE_NACC
#include <stdint.h>
#include <stdio.h>

#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"

extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;

#define DEBUG 0
#define LAYER_NUM 0

uint32_t logistic_layer_num = 0;

static inline int32_t riscv_nn_exp_on_negative_values_t(int32_t val)
{
    int32_t mask = 0;
    int32_t shift = 25;

    const int32_t val_mod_minus_quarter = (val & ((1 << shift) - 1)) - (1 << shift);
    const int32_t remainder = val_mod_minus_quarter - val;
    const int32_t x = (val_mod_minus_quarter << 4) + (1 << 28);
    const int32_t x2 = MUL_SAT(x, x);

    int32_t result = 1895147668 +
        MUL_SAT(1895147668, x + DIV_POW2(MUL_SAT(DIV_POW2(MUL_SAT(x2, x2), 2) + MUL_SAT(x2, x), 715827883) + x2, 1));

#define SELECT_IF_NON_ZERO(x)                                                                                          \
    {                                                                                                                  \
        mask = MASK_IF_NON_ZERO(remainder & (1 << shift++));                                                           \
        result = SELECT_USING_MASK(mask, MUL_SAT(result, x), result);                                                  \
    }

    SELECT_IF_NON_ZERO(1672461947)
    SELECT_IF_NON_ZERO(1302514674)
    SELECT_IF_NON_ZERO(790015084)
    SELECT_IF_NON_ZERO(290630308)
    SELECT_IF_NON_ZERO(39332535)
    SELECT_IF_NON_ZERO(720401)
    SELECT_IF_NON_ZERO(242)

#undef SELECT_IF_NON_ZERO

    mask = MASK_IF_ZERO(val);
    return SELECT_USING_MASK(mask, NN_Q31_MAX, result);
}

// input: q4.27, output: q0.31
static inline int32_t logistic_on_positive_values_t(int32_t a) {
  return riscv_nn_one_over_one_plus_x_for_x_in_0_1(riscv_nn_exp_on_negative_values_t(-a));
 }

int32_t gemmlowp_logistic_s8(int32_t input_q4_27) {

    int32_t abs_input;
    if (input_q4_27 > 0) {
        abs_input = input_q4_27;
    } else {
        abs_input = -input_q4_27;
    }
    int32_t result_if_positive = logistic_on_positive_values_t(abs_input);
    const int32_t ONE_Q031 = 0x7fffffff;
    int32_t result_if_negative = ONE_Q031 - result_if_positive;

    const int32_t HALF_Q031 = 0x40000000;

    int32_t result;
    
    if (input_q4_27 == 0) {
        result = HALF_Q031;
    } else if (input_q4_27 > 0) {
        result = result_if_positive;
    } else {
        result = result_if_negative;
    }

    return result;
}

int32_t MultiplyByQuantizedMultiplier_t(int32_t x, int32_t quantized_multiplier, int shift) {
    int left_shift = (shift > 0) ? shift : 0;
    int right_shift = (shift > 0) ? 0 : -shift;

    int32_t mul_result = MUL_SAT((int32_t)(x * (1 << left_shift)), quantized_multiplier);

    return DIV_POW2(mul_result, right_shift);
}

/*
 * @Brief: Search for positive integers A, B, and C that satisfy A*B*C = N.
 *  Here, A = B, and C <= 2048.
 */
#define MAX_CHANEL 2048
static void findClosestFactors(int N, int *A, int *B, int *C) {
    int max_C = MAX_CHANEL;
    int best_A = 1;
    int best_C = 1;

    int max_A = (int)sqrtf((float32_t)N);

    for (int a = 1; a <= max_A; a++) {
        int square = a * a;
        if (N % square != 0)
            continue;

        int c = N / square;

        if (c <= max_C) {
            best_C = c;
            best_A = a;
            break;
        }
    }

    *A = best_A;
    *B = best_A;
    *C = best_C;
}

riscv_nmsis_nn_status riscv_logistic_s8(int32_t input_zero_point, int32_t input_range_radius,
                          int32_t input_multiplier, int32_t input_left_shift,
                          int input_size, const int8_t* input_data, int8_t* output_data) {
    logistic_layer_num++;
#ifdef NACC_LOGISTIC_ALT
    if (logistic_layer_num >= 0) {

    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif
    int H, W, C;
    findClosestFactors(input_size, &H, &W, &C);

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_ELEMENT_MUL;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = input_data;
    nacc_hdl.InFm.dims.h = H;
    nacc_hdl.InFm.dims.w = W;
    nacc_hdl.InFm.dims.c = C;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = output_data;
    nacc_hdl.OutFm.dims.h = H;
    nacc_hdl.OutFm.dims.w = W;
    nacc_hdl.OutFm.dims.c = C;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addrL = input_data; /* ignore */
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;

    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = 1;
    nacc_hdl.Kernel.stride.h = 1;
    nacc_hdl.Kernel.stride.w = 1;

    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0 || H <= BASIC_BROADCAST_NUM) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }

    nacc_hdl.ConParams.element.input_1_offset = 0;
    nacc_hdl.ConParams.element.input_2_offset = 0;
    nacc_hdl.ConParams.element.element_broadcast_mode = 3;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = input_zero_point;
    nacc_hdl.ConParams.output_offset = 0;
    nacc_hdl.ConParams.padding.h = 0;
    nacc_hdl.ConParams.padding.w = 0;

    nacc_hdl.ConParams.out_act.min = INT8_MIN;
    nacc_hdl.ConParams.out_act.max = INT8_MAX;

    nacc_hdl.ConParams.actmode.mode = ACT_MODE_LOGISTIC;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_DISABLE;

    nacc_hdl.QuantParams.mult_val = input_multiplier;
    nacc_hdl.QuantParams.shift_val = input_left_shift;

    nacc_hdl.QuantParams.quant_en = NACC_REG_NACC_CTRL_QUANT_EN_ENABLE;

    MFlushInvalDCache();
    DisableDCache();

    int8_t ret = NACC_Init(&nacc_hdl);
    if (ret != 0) {
        printf("goto scalar handler!\r\n");
        goto scalar_handler;
    }
    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);

    while(!full_trans_done_flg);
    full_trans_done_flg = 0;
    EnableDCache();
} else
#endif
  {
    scalar_handler:
    // Integer bits must be in sync with Prepare() function.
    static int32_t kOutputIntegerBits = 8;
    static int32_t kOutputZeroPoint = -128;

    for (int i = 0; i < input_size; ++i) {
        const int32_t input =(int32_t)(input_data[i]) - input_zero_point;
        if (input <= -input_range_radius) {
            output_data[i] = INT8_MIN;
        } else if (input >= input_range_radius) {
            output_data[i] = INT8_MAX;
        } else {
            const int32_t input_in_q4 = MultiplyByQuantizedMultiplier_t(
                input, input_multiplier, input_left_shift);

            const int32_t output_in_q0 = gemmlowp_logistic_s8(input_in_q4);

            // Rescale and downcast.
            int32_t output_in_q23 = DIV_POW2(output_in_q0, 31 - kOutputIntegerBits);
            output_in_q23 += kOutputZeroPoint;
            output_in_q23 = MAX(output_in_q23, INT8_MIN);
            output_in_q23 = MIN(output_in_q23, INT8_MAX);
            output_data[i] = (int8_t)(output_in_q23);
        }
    }
  }
  return (RISCV_NMSIS_NN_SUCCESS);
}
#endif /* #ifdef USE_NACC */
