#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"
#include "config_data.h"

NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;
volatile uint8_t full_trans_done_flg = 0;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

int32_t generate_rand_1_int32(int32_t min, int32_t max)
{
    return rand() % (max - min + 1) + min;
}
void generate_rand_uint8(uint8_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = (uint8_t)(rand() % UINT8_MAX - UINT8_MAX / 2);
    }
}

void generate_rand_uint32(uint32_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = (uint32_t)(rand() % UINT32_MAX - UINT32_MAX / 2);
    }
}

void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}

/**
 * @addtogroup FC
 * @{
 */
riscv_nmsis_nn_status riscv_nn_vec_mat_mult_t_s8(const int8_t *lhs,
                                             const int8_t *rhs,
                                             const int32_t *kernel_sum,
                                             const int32_t *bias,
                                             int8_t *dst,
                                             const int32_t lhs_offset,
                                             const int32_t dst_offset,
                                             const int32_t dst_multiplier,
                                             const int32_t dst_shift,
                                             const int32_t rhs_cols,
                                             const int32_t rhs_rows,
                                             const int32_t activation_min,
                                             const int32_t activation_max,
                                             const int32_t address_offset,
                                             const int32_t rhs_offset)
{
    const int32_t row_loop_cnt = rhs_rows / 3;

    for (int i_row_loop_cnt = 0; i_row_loop_cnt < row_loop_cnt; i_row_loop_cnt++)
    {
        const int8_t *lhs_ptr = lhs;
        const int8_t *rhs_ptr_0 = &rhs[0];
        const int8_t *rhs_ptr_1 = &rhs[rhs_cols];
        const int8_t *rhs_ptr_2 = &rhs[rhs_cols * 2];

        int32_t res00 = 0;
        int32_t res01 = 0;
        int32_t res02 = 0;
        if (bias)
        {
            res00 = *bias++;
            res01 = *bias++;
            res02 = *bias++;
        }
        for (int32_t rhs_cols_idx = 0; rhs_cols_idx < rhs_cols; ++rhs_cols_idx)
        {
            const int32_t rhs_value0 = (int8_t)*rhs_ptr_0;
            const int32_t rhs_value1 = (int8_t)*rhs_ptr_1;
            const int32_t rhs_value2 = (int8_t)*rhs_ptr_2;
            const int32_t lhs_value = (int8_t)*lhs_ptr + lhs_offset;

            res00 += lhs_value * rhs_value0;
            res01 += lhs_value * rhs_value1;
            res02 += lhs_value * rhs_value2;

            ++rhs_ptr_0;
            ++rhs_ptr_1;
            ++rhs_ptr_2;
            ++lhs_ptr;
        }
        // Quantize down
        res00 = riscv_nn_requantize(res00, dst_multiplier, dst_shift);
        res01 = riscv_nn_requantize(res01, dst_multiplier, dst_shift);
        res02 = riscv_nn_requantize(res02, dst_multiplier, dst_shift);

        // Add offset
        res00 += dst_offset;
        res01 += dst_offset;
        res02 += dst_offset;

        // Clamp the result
        res00 = MAX(res00, activation_min);
        res00 = MIN(res00, activation_max);
        res01 = MAX(res01, activation_min);
        res01 = MIN(res01, activation_max);
        res02 = MAX(res02, activation_min);
        res02 = MIN(res02, activation_max);

        *dst = (int8_t)res00;
        *(dst + address_offset) = (int8_t)res01;
        *(dst + 2 * address_offset) = (int8_t)res02;
        dst += 3 * address_offset;

        rhs += 3 * rhs_cols;
    }

    const int loop_cnt = rhs_rows % 3;

    for (int i_loop_cnt = 0; i_loop_cnt < loop_cnt; i_loop_cnt++)
    {
        const int8_t *lhs_ptr = &lhs[0];
        const int8_t *rhs_ptr = &rhs[0];

        int32_t res00 = 0;
        if (bias)
        {
            res00 = *bias++;
        }

        for (int32_t rhs_cols_idx = 0; rhs_cols_idx < rhs_cols; ++rhs_cols_idx)
        {
            int32_t rhs_value0 = (int8_t)rhs_ptr[0];
            int32_t lhs_value = (int8_t)lhs_ptr[0] + lhs_offset;

            res00 += lhs_value * rhs_value0;

            ++rhs_ptr;
            ++lhs_ptr;
        }

        // Quantize down
        res00 = riscv_nn_requantize(res00, dst_multiplier, dst_shift);

        // Add offset
        res00 += dst_offset;

        // Clamp the result
        res00 = MAX(res00, activation_min);
        res00 = MIN(res00, activation_max);

        *dst = (int8_t)res00;
        dst += address_offset;
        rhs += rhs_cols;
    }

    return RISCV_NMSIS_NN_SUCCESS;
}


/**
 * @} end of Doxygen group
 */


/*
 * S8 basic fully-connected and matrix multiplication layer function for TensorFlow Lite
 *
 * Refer header file for details.
 *
 */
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


uint32_t basic_bias[BASIC_OUT_CH_MAX];
uint8_t basic_input[CONV_INPUT_SIZE];
uint8_t basic_weights[CONV_FILTER_SIZE];

uint8_t basic_output_nacc[CONV_DST_SIZE];
uint8_t basic_output_ref[CONV_DST_SIZE];

#define DEBUG_NACC_LOG 0
#define DEBUG_REF_LOG 0
#define LAYER_NUM 0

int main(void)
{
    int32_t input_batches = BASIC_INPUT_BATCHES;

   for (int test_num = 0; test_num < TEST_LOOPNUM; test_num++) {
    srand(test_num);

    generate_rand_uint8(basic_input, CONV_INPUT_SIZE);
    generate_rand_uint8(basic_weights, CONV_FILTER_SIZE);
    int32_t lhs_offset = generate_rand_1_int32(BASIC_INPUT_OFFSET_MIN, BASIC_INPUT_OFFSET_MAX);
    int32_t dst_offset = generate_rand_1_int32(BASIC_OUTPUT_OFFSET_MIN, BASIC_OUTPUT_OFFSET_MAX);

    uint16_t input_h = generate_rand_1_int32(BASIC_INPUT_H_MIN, BASIC_INPUT_H_MAX);
    uint16_t input_w = generate_rand_1_int32(BASIC_INPUT_W_MIN, BASIC_INPUT_W_MAX);
    uint16_t input_c = generate_rand_1_int32(BASIC_IN_CH_MIN, BASIC_IN_CH_MAX);

    int32_t dst_multiplier = generate_rand_1_int32(BASIC_OUTPUT_MULT_MIN, BASIC_OUTPUT_MULT_MAX);
    int32_t dst_shift = generate_rand_1_int32(BASIC_OUTPUT_SHIFT_MIN, BASIC_OUTPUT_SHIFT_MAX);
    int32_t rhs_cols = input_h * input_w * input_c;
    int32_t block_size = rhs_cols;

    int32_t output_y = 1;
    int32_t output_x = 1;
    int32_t rhs_rows = generate_rand_1_int32(BASIC_OUT_CH_MIN, BASIC_OUT_CH_MAX);

    generate_rand_uint32(basic_bias, rhs_rows);

    int32_t activation_min = BASIC_OUT_ACTIVATION_MIN;
    int32_t activation_max = BASIC_OUT_ACTIVATION_MAX;

    int8_t *input = basic_input;
    int8_t *kernel = basic_weights;
    int32_t *bias = basic_bias;
    int8_t *output = basic_output_nacc;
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

    int H, W, C;
    findClosestFactors(block_size, &H, &W, &C);

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_FULLYCONNECT;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = input;
    nacc_hdl.InFm.dims.h = H;
    nacc_hdl.InFm.dims.w = W;
    nacc_hdl.InFm.dims.c = C;

    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = output;
    nacc_hdl.OutFm.dims.h = output_y;
    nacc_hdl.OutFm.dims.w = output_x;
    nacc_hdl.OutFm.dims.c = rhs_rows;

    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addrL = kernel;
    nacc_hdl.Kernel.dims.c = rhs_cols;
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = 1;

    nacc_hdl.Kernel.stride.h = 1;
    nacc_hdl.Kernel.stride.w = 1;


    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = lhs_offset;
    nacc_hdl.ConParams.output_offset = dst_offset;
    nacc_hdl.ConParams.padding.h = 0;
    nacc_hdl.ConParams.padding.w = 0;
    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0 || rhs_rows <= 16) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 1;
    }

    nacc_hdl.ConParams.out_act.min = BASIC_OUT_ACTIVATION_MIN;
    nacc_hdl.ConParams.out_act.max = BASIC_OUT_ACTIVATION_MAX;

    /* Broadcast configuration */
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addrL = bias;
    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_ENABLE;

    nacc_hdl.QuantParams.mult_val = dst_multiplier;
    nacc_hdl.QuantParams.shift_val = dst_shift;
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
#if DEBUG_NACC_LOG
    if (test_num == LAYER_NUM) {
        printf("nacc fullyconnect layer = %d\r\n", test_num);
        printf("lhs_offset = %d\r\n", lhs_offset);
        printf("dst_offset = %d\r\n", dst_offset);
        printf("dst_multiplier = 0x%x\r\n", dst_multiplier);
        printf("dst_shift = 0x%x\r\n", dst_shift);
        printf("rhs_cols = %d\r\n", rhs_cols);
        printf("rhs_rows = %d\r\n", rhs_rows);
        printf("activation_min = %d, activation_max = %d\r\n", activation_min, activation_max);

        if (bias != NULL) {
            printf("bias(%d):\n", rhs_rows);
            for (int i = 0; i < rhs_rows; i++) {
                printf("0x%x,\n", bias[i]);
            }
            printf("\r\n");
        }
        printf("input(%d):\n", rhs_cols);
        for (int i = 0; i < rhs_cols; i++) {
            printf("0x%x,\n", (uint8_t)input[i]);
        }
        printf("\r\n");
        printf("kernel(%d):\n", rhs_cols * rhs_rows);
        for (int i = 0; i < rhs_cols * rhs_rows; i++) {
            printf("0x%x,\n", (uint8_t)kernel[i]);
        }
        printf("\r\n");
        printf("output(%d):\n", rhs_rows);
        for (int i = 0; i < rhs_rows; i++) {
            printf("0x%x,\n", (uint8_t)output[i]);
        }
        printf("\r\n");
        printf("Nacc regs:\r\n");
        for (int i = 0; i < 0xFF; i += 4) {
            printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
        }
    }
#endif

  }

  {
scalar_handler:
    output = basic_output_ref;
    int32_t *pbias = bias;
    int8_t *pinput = input;
    int8_t *pkernel = kernel;
    int8_t *poutput = output;

    int32_t batch_cnt = input_batches;
    const int32_t *kernel_sum = NULL;
    while (batch_cnt)
    {
        riscv_nn_vec_mat_mult_t_s8(input,
                                 kernel,
                                 kernel_sum,
                                 bias,
                                 output,
                                 lhs_offset,
                                 dst_offset,
                                 dst_multiplier,
                                 dst_shift,
                                 rhs_cols, /* col_dim or accum_depth */
                                 rhs_rows, /* row_dim or output_depth */
                                 activation_min,
                                 activation_max,
                                 1L,
                                 0L);
        input += rhs_cols;
        output += rhs_rows;
        batch_cnt--;
    }
#if DEBUG_REF_LOG
    if (test_num == LAYER_NUM) {
        printf("c fullyconnect layer = %d\r\n", test_num);
        printf("lhs_offset = %d\r\n", lhs_offset);
        printf("dst_offset = %d\r\n", dst_offset);
        printf("dst_multiplier = 0x%x\r\n", dst_multiplier);
        printf("dst_shift = 0x%x\r\n", dst_shift);
        printf("rhs_cols = %d\r\n", rhs_cols);
        printf("rhs_rows = %d\r\n", rhs_rows);
        printf("activation_min = %d, activation_max = %d\r\n", activation_min, activation_max);
        if (bias != NULL) {
            printf("bias(%d):\n", rhs_rows);
            for (int i = 0; i < rhs_rows; i++) {
                printf("0x%x,\n", pbias[i]);
            }
            printf("\r\n");
        }

        printf("input(%d):\n", rhs_cols);
        for (int i = 0; i < rhs_cols; i++) {
            printf("0x%x,\n", (uint8_t)pinput[i]);
        }
        printf("\r\n");
        printf("kernel(%d):\n", rhs_cols * rhs_rows);
        for (int i = 0; i < rhs_cols * rhs_rows; i++) {
            printf("0x%x,\n", (uint8_t)pkernel[i]);
        }
        printf("\r\n");
        printf("output(%d):\n", rhs_rows);
        for (int i = 0; i < rhs_rows; i++) {
            printf("0x%x,\n", (uint8_t)poutput[i]);
        }
        printf("\r\n");
    }
#endif
  }

    // compare
    for (int i = 0; i < rhs_rows; i++) {
        if (basic_output_ref[i] != basic_output_nacc[i]) {
                printf("error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], basic_output_nacc[i]);
                state0 = 0;
                break;
        }   
    }
    if (state0) {
        printf("loop%d fullyconnect cmp complete!\r\n", test_num);
    } else {
        printf("loop%d fullyconnect cmp error!\r\n", test_num);
        break;
    }
    delay_1ms(1); 

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }
  }
    return 0;
}
