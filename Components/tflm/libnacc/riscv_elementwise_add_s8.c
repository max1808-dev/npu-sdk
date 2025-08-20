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
/*
 * s8 elementwise add
 *
 * Refer header file for details.
 *
 */

/* Note: __SHIFT is expected to be <=0 */
extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;
uint32_t element_add_layer_num = 0;

#define DEBUG 0

#define LAYER_NUM 0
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

        if (b <= max_B && b > best_B) {
            best_B = b;
            best_A = a;
            break;
        }
    }

    *A = best_A;
    *B = best_B;
}

riscv_nmsis_nn_status riscv_elementwise_add_s8(const int8_t *input_1_vect,
                                  const int8_t *input_2_vect,
                                  const int32_t input_1_offset,
                                  const int32_t input_1_mult,
                                  const int32_t input_1_shift,
                                  const int32_t input_2_offset,
                                  const int32_t input_2_mult,
                                  const int32_t input_2_shift,
                                  const int32_t left_shift,
                                  int8_t *output,
                                  const int32_t out_offset,
                                  const int32_t out_mult,
                                  const int32_t out_shift,
                                  const int32_t out_activation_min,
                                  const int32_t out_activation_max,
                                  const int32_t input1_ndims,
                                  const int32_t *input1_dims,
                                  const int32_t *input2_dims,
                                  const int32_t broadcast_flag)
{
    int32_t input1_block_size, input2_block_size;

    input1_block_size = input1_dims[0] * input1_dims[1] * input1_dims[2] * input1_dims[3];
    input2_block_size = input2_dims[0] * input2_dims[1] * input2_dims[2] * input2_dims[3];

  int32_t block_size = input1_block_size;
    element_add_layer_num++;
#ifdef NACC_ELEMENT_ADD_ALT

   if (element_add_layer_num >= 0) {
#if DEBUG
        int8_t *pinput_1_vect = input_1_vect;
        int8_t *pinput_2_vect = input_2_vect;
        int8_t *poutput = output;
#endif
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif
    int H, W, C;
    H = input1_dims[1];
    W = input1_dims[2];
    C = input1_dims[3];

#if 0
    if (broadcast_flag != 0) {
        H = input1_dims[1];
        W = input1_dims[2];
        C = input1_dims[3];
    } else {
        findClosestFactors(input1_block_size, &W, &C);
        H = W;
    }
#endif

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

    nacc_hdl.ConParams.element.input_1_offset = input_1_offset;
    nacc_hdl.ConParams.element.input_1_mult = input_1_mult;
    nacc_hdl.ConParams.element.input_1_shift = input_1_shift;
    nacc_hdl.ConParams.element.input_2_offset = input_2_offset;
    nacc_hdl.ConParams.element.input_2_mult = input_2_mult;
    nacc_hdl.ConParams.element.input_2_shift = input_2_shift;
    nacc_hdl.ConParams.element.left_shift = left_shift;
    nacc_hdl.ConParams.element.element_broadcast_mode = broadcast_flag;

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
    EnableDCache();

#if DEBUG
        printf("nacc element add layer = %d\r\n", element_add_layer_num);
        printf("input1_block_size = %d, input2_block_size = %d\r\n", input1_block_size, input2_block_size);
        printf("input1_h = %d, input1_w = %d, input1_c = %d\r\n", H, W, C);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d, input_1_mult = %d, input_1_shift = %d\r\n", input_1_offset, input_1_mult, input_1_shift);
        printf("input_2_offset = %d, input_2_mult = %d, input_2_shift = %d\r\n", input_2_offset, input_2_mult, input_2_shift);
        printf("left_shift = %d\r\n", left_shift);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = %d, out_shift = %d\r\n", out_mult, out_shift);

        if (element_add_layer_num == LAYER_NUM) {
    
            printf("input_1_vect(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_1_vect[i]);
            }
            printf("\r\n");
            printf("input_2_vect(%d):\n", input2_block_size);
            for (int i = 0; i < input2_block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_2_vect[i]);
            }
            printf("\r\n");
            printf("output(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint8_t)poutput[i]);
            }
            printf("\r\n");
            printf("Nacc regs:\r\n");
            for (int i = 0; i < 0xFF; i += 4) {
              printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
            }
        }
#endif


} else 
#endif
{
#if DEBUG
        int8_t *pinput_1_vect = input_1_vect;
        int8_t *pinput_2_vect = input_2_vect;
        int8_t *poutput = output;
#endif
    if (broadcast_flag != 0) { // broadcast mul
        int n1 = input1_dims[0];
        int h1 = input1_dims[1];
        int w1 = input1_dims[2];
        int c1 = input1_dims[3];

        int n2 = input2_dims[0];
        int h2 = input2_dims[1];
        int w2 = input2_dims[2];
        int c2 = input2_dims[3];
        int32_t sum = 0;
        for (int n = 0; n < n1; n++) {
            for (int h = 0; h < h1; h++) {
                for (int w = 0; w < w1; w++) {
                    for (int c = 0; c < c1; c++) {
                        int idx1 = ((n) * h1 + h) * w1 * c1 + (w) * c1 + c;

                        int n2_idx = (n2 == 1) ? 0 : n;
                        int h2_idx = (h2 == 1) ? 0 : h;
                        int w2_idx = (w2 == 1) ? 0 : w;
                        int c2_idx = (c2 == 1) ? 0 : c;

                        int idx2 = ((n2_idx) * h2 + h2_idx) * w2 * c2 + (w2_idx) * c2 + c2_idx;
                        int32_t input_1 = (input_1_vect[idx1] + input_1_offset) << left_shift;
                        int32_t input_2 = (input_2_vect[idx2] + input_2_offset) << left_shift;
                        input_1 = riscv_nn_requantize(input_1, input_1_mult, input_1_shift);
                        input_2 = riscv_nn_requantize(input_2, input_2_mult, input_2_shift);

                        sum = input_1 + input_2;
                        sum = riscv_nn_requantize(sum, out_mult, out_shift);
                        sum += out_offset;

                        sum = MAX(sum, out_activation_min);
                        sum = MIN(sum, out_activation_max);

                        *output++ = (q7_t)sum;
                    }
                }
            }
        }
#if DEBUG
        printf("c broadcast add layer = %d\r\n", element_add_layer_num);
        printf("input1_block_size = %d, input2_block_size = %d\r\n", input1_block_size, input2_block_size);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d, input_1_mult = %d, input_1_shift = %d\r\n", input_1_offset, input_1_mult, input_1_shift);
        printf("input_2_offset = %d, input_2_mult = %d, input_2_shift = %d\r\n", input_2_offset, input_2_mult, input_2_shift);
        printf("left_shift = %d\r\n", left_shift);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = %d, out_shift = %d\r\n", out_mult, out_shift);

        if (element_add_layer_num == LAYER_NUM) {
    
            printf("input_1_vect(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_1_vect[i]);
            }
            printf("\r\n");
            printf("input_2_vect(%d):\n", input2_block_size);
            for (int i = 0; i < input2_block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_2_vect[i]);
            }
            printf("\r\n");
            printf("output(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint8_t)poutput[i]);
            }
            printf("\r\n");
        }
#endif

  } else {
    int32_t loop_count;
    int32_t input_1;
    int32_t input_2;
    int32_t sum;

    loop_count = block_size;

    while (loop_count > 0)
    {
        /* C = A + B */

        input_1 = (*input_1_vect++ + input_1_offset) << left_shift;
        input_2 = (*input_2_vect++ + input_2_offset) << left_shift;

        input_1 = riscv_nn_requantize(input_1, input_1_mult, input_1_shift);
        input_2 = riscv_nn_requantize(input_2, input_2_mult, input_2_shift);

        sum = input_1 + input_2;
        sum = riscv_nn_requantize(sum, out_mult, out_shift);
        sum += out_offset;

        sum = MAX(sum, out_activation_min);
        sum = MIN(sum, out_activation_max);

        *output++ = (q7_t)sum;

        /* Decrement loop counter */
        loop_count--;
    }
  }

#if DEBUG
        printf("c element add layer = %d\r\n", element_add_layer_num);
        printf("input1_block_size = %d, input2_block_size = %d\r\n", input1_block_size, input2_block_size);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d, input_1_mult = %d, input_1_shift = %d\r\n", input_1_offset, input_1_mult, input_1_shift);
        printf("input_2_offset = %d, input_2_mult = %d, input_2_shift = %d\r\n", input_2_offset, input_2_mult, input_2_shift);
        printf("left_shift = %d\r\n", left_shift);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = %d, out_shift = %d\r\n", out_mult, out_shift);

        if (element_add_layer_num == LAYER_NUM) {
    
            printf("input_1_vect(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_1_vect[i]);
            }
            printf("\r\n");
            printf("input_2_vect(%d):\n", input2_block_size);
            for (int i = 0; i < input2_block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_2_vect[i]);
            }
            printf("\r\n");
            printf("output(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint8_t)poutput[i]);
            }
            printf("\r\n");
        }
#endif

} /* #ifdef NACC_ELEMENT_ADD_ALT */

  return RISCV_NMSIS_NN_SUCCESS;
}

#endif /* #ifdef USE_NACC */
/**
 * @} end of BasicMath group
 */
