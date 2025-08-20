/*
 * Copyright (C) 2010-2022 Arm Limited or its affiliates.
 * Copyright (c) 2022 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/* ----------------------------------------------------------------------
 * Project:      NMSIS NN Library
 * Title:        riscv_elementwise_add_s8
 * Description:  Elementwise add
 *
 * $Date:        3 Februari 2022
 * $Revision:    V.2.6.0
 *
 * Target Processor: RISC-V Cores
 *
 * -------------------------------------------------------------------- */

/**
 *  @ingroup groupNN
 */

/**
 * @addtogroup BasicMath
 * @{
 */

#ifdef USE_NACC
#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"
#include "nmsis_bench.h"

BENCH_DECLARE_VAR()
/*
 * s8 elementwise add
 *
 * Refer header file for details.
 *
 */

// #define ENABLE_BENCH

/* Note: __SHIFT is expected to be <=0 */
extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;
uint32_t add_layer_num = 0;

#define MAX_CHANEL 2048
static void findClosestFactors(int N, int *A, int *B) {
    int max_B = MAX_CHANEL;
    int best_A = 1;
    int best_B = 1;

    int max_A = (int)sqrt((double)N);

    for (int a = 1; a <= max_A; a++) {
        long long square = (long long)a * a;
        if (square > N)
            break;
        if (N % square != 0)
            continue;

        int b = N / square;

        // printf("best_B = %d, best_A = %d\r\n", best_B, best_A);
        if (b <= max_B && b > best_B) {
            best_B = b;
            best_A = a;
            break;
        }
    }

    *A = best_A;
    *B = best_B;
}

riscv_nmsis_nn_status riscv_elementwise_add_s16(const int16_t *input_1_vect,
                                            const int16_t *input_2_vect,
                                            const int32_t input_1_offset,
                                            const int32_t input_1_mult,
                                            const int32_t input_1_shift,
                                            const int32_t input_2_offset,
                                            const int32_t input_2_mult,
                                            const int32_t input_2_shift,
                                            const int32_t left_shift,
                                            int16_t *output,
                                            const int32_t out_offset,
                                            const int32_t out_mult,
                                            const int32_t out_shift,
                                            const int32_t out_activation_min,
                                            const int32_t out_activation_max,
                                            const int32_t block_size)
{


//   printf("input1_h = %d input1_w = %d input1_c = %d\r\n", input1_h, input1_w, input1_c);
    add_layer_num++;
    if (add_layer_num >= 1) {

#ifdef ENABLE_BENCH
    BENCH_START(nacc_add_s16);
#endif
//#ifdef NACC_ELEMENT_ADD_ALT


    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif
    int H, W, C;
    findClosestFactors(block_size, &H, &C);
    W = H;

    // H = input1_h;
    // W = input1_w;
    // C = input1_c;

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_ELEMENT_ADD;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = input_1_vect;
    nacc_hdl.InFm.dims.h = H;
    nacc_hdl.InFm.dims.w = W;
    nacc_hdl.InFm.dims.c = C;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = output;
    nacc_hdl.OutFm.dims.h = H;
    nacc_hdl.OutFm.dims.w = W;
    nacc_hdl.OutFm.dims.c = C;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addr = input_2_vect;
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;
//    nacc_hdl.Kernel.dims.c = 1;
    nacc_hdl.Kernel.dilation.w = 1;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.stride.w = 1;
    nacc_hdl.Kernel.stride.h = 1;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }
    NACC_HandleTypeDef *hnacc = &nacc_hdl;
    // if (input1_block_size != input2_block_size) { // Broadcast add
    //    hnacc->reg->NACC_CTRL |= BIT(28);
    // }
    nacc_hdl.Broadcast.data_in_type = 1;
    nacc_hdl.Broadcast.data_out_type = 1;

    nacc_hdl.ConParams.element.input_1_offset = input_1_offset;
    nacc_hdl.ConParams.element.input_1_mult = input_1_mult;
    nacc_hdl.ConParams.element.input_1_shift = input_1_shift;
    nacc_hdl.ConParams.element.input_2_offset = input_2_offset;
    nacc_hdl.ConParams.element.input_2_mult = input_2_mult;
    nacc_hdl.ConParams.element.input_2_shift = input_2_shift;
    nacc_hdl.ConParams.element.left_shift = left_shift;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = 0;
    nacc_hdl.ConParams.output_offset = out_offset;
    nacc_hdl.ConParams.padding.w = 0;
    nacc_hdl.ConParams.padding.h = 0;

    nacc_hdl.ConParams.out_act.min = out_activation_min;
    nacc_hdl.ConParams.out_act.max = out_activation_max;

    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_DISABLE;

    nacc_hdl.QuantParams.mult_val = out_mult;
    nacc_hdl.QuantParams.shift_val = out_shift;

    nacc_hdl.QuantParams.quant_en = NACC_CTRL_QUANT_ENABLE;

    DisableDCache();
    MFlushInvalDCache();

    NACC_Init(&nacc_hdl);

    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);
    while(!full_trans_done_flg);
    full_trans_done_flg = 0;

    // if (input1_block_size != input2_block_size) { // Broadcast add
    //    hnacc->reg->NACC_CTRL &= ~BIT(28);
    // }
    EnableDCache();
#ifdef ENABLE_BENCH
    BENCH_END(nacc_add_s16);
#endif
//#else
} else {

#ifdef ENABLE_BENCH
    BENCH_START(c_add_s16);
#endif
    int32_t loop_count;
    int32_t input_1;
    int32_t input_2;
    int32_t sum;

    loop_count = block_size;

    while (loop_count > 0)
    {
        /* C = A + B */
        input_1 = *input_1_vect++ << left_shift;
        input_2 = *input_2_vect++ << left_shift;

        input_1 = riscv_nn_requantize(input_1, input_1_mult, input_1_shift);
        input_2 = riscv_nn_requantize(input_2, input_2_mult, input_2_shift);

        sum = input_1 + input_2;
        sum = riscv_nn_requantize(sum, out_mult, out_shift);

        sum = MAX(sum, out_activation_min);
        sum = MIN(sum, out_activation_max);

        *output++ = (int16_t)sum;

        /* Decrement loop counter */
        loop_count--;
    }
#ifdef ENABLE_BENCH
    BENCH_END(c_add_s16);
#endif
}
// #endif /* #ifdef NACC_ELEMENT_ADD_ALT */

  return RISCV_NMSIS_NN_SUCCESS;

}

#endif /* #ifdef USE_NACC */
/**
 * @} end of BasicMath group
 */
