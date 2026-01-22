/*
 * Copyright (C) 2010-2022 Arm Limited or its affiliates.
 * Copyright (c) 2020 Nuclei Limited. All rights reserved.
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
 * Title:        riscv_elementwise_mul_s16
 * Description:  Element wise multiplication
 *
 * $Date:        3 Februari 2022
 * $Revision:    V.1.1.0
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
#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"

extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;

#define DEBUG 0
#define LAYER_NUM 0

uint32_t mul_s16_layer_num = 0;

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

/**
 * @brief s16 element wise multiplication of two vectors
 *
 * @note   Refer header file for details.
 *
 */
riscv_nmsis_nn_status riscv_elementwise_mul_s16(const int16_t *input_1_vect,
                                            const int16_t *input_2_vect,
                                            const int32_t input_1_offset,
                                            const int32_t input_2_offset,
                                            int16_t *output,
                                            const int32_t out_offset,
                                            const int32_t out_mult,
                                            const int32_t out_shift,
                                            const int32_t out_activation_min,
                                            const int32_t out_activation_max,
                                            const int32_t block_size)
{
  mul_s16_layer_num++;
#ifdef NACC_ELEMENT_MUL_ALT
  if (mul_s16_layer_num >= 0) {
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif
    int H, W, C;
    findClosestFactors(block_size, &H, &C);
    W = H;

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_ELEMENT_MUL;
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

    nacc_hdl.Kernel.dilation.w = 1;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.stride.w = 1;
    nacc_hdl.Kernel.stride.h = 1;

    nacc_hdl.Broadcast.data_in_type = 1;
    nacc_hdl.Broadcast.data_out_type = 1;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0 || H <= BASIC_BROADCAST_NUM) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }
    nacc_hdl.ConParams.element.input_1_offset = input_1_offset;
    nacc_hdl.ConParams.element.input_2_offset = input_2_offset;
    nacc_hdl.ConParams.element.element_broadcast_mode = -1;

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

    MFlushInvalDCache();
    DisableDCache();

    int8_t ret = NACC_Init(&nacc_hdl);
    if (ret != 0) {
        printf("goto scalar handler!\r\n");
        goto scalar_handler;
    }

    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);

    while(!full_trans_done_flg);
    full_trans_done_flg = 0;
    EnableDCache();
#if DEBUG
        printf("nacc element mul layer = %d \r\n", mul_s16_layer_num);
        printf("block_size = %d \r\n", block_size);
        printf("input1_h = %d, input1_w = %d, input1_c = %d\r\n", H,  W, C);
        printf("input2_h = %d, input2_w = %d, input2_c = %d\r\n", H,  W, C);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d\r\n", input_1_offset);
        printf("input_2_offset = %d\n", input_2_offset);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = 0x%x, out_shift = 0x%x\r\n", out_mult, out_shift);

        if (element_mul_layer_num == LAYER_NUM) {

            printf("input_1_vect(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint16_t)input_1_vect[i]);
            }
            printf("\r\n");
            printf("input_2_vect(%d):\n", input2_block_size);
            for (int i = 0; i < input2_block_size; i++) {
                printf("0x%x,\n", (uint16_t)input_2_vect[i]);
            }
            printf("\r\n");
            printf("output(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint16_t)output[i]);
            }
            printf("\r\n");
            printf("Nacc regs:\r\n");
            for (int i = 0; i < 0xFF; i += 4) {
              printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
            }
        }
#endif
} else
#endif  /* #ifdef NACC_ELEMENT_MUL_ALT*/
  {
scalar_handler:
#if DEBUG
        int16_t *pinput_1_vect = input_1_vect;
        int16_t *pinput_2_vect = input_2_vect;
        int16_t *poutput = output;
#endif
    int32_t loop_count;
    int32_t input_1;
    int32_t input_2;
    int32_t mul_res;

    loop_count = block_size;

    while (loop_count > 0)
    {
        /* C = A * B */

        input_1 = *input_1_vect++;
        input_2 = *input_2_vect++;

        mul_res = input_1 * input_2;
        mul_res = riscv_nn_requantize(mul_res, out_mult, out_shift);

        mul_res = MAX(mul_res, out_activation_min);
        mul_res = MIN(mul_res, out_activation_max);

        *output++ = (int16_t)mul_res;

        /* Decrement loop counter */
        loop_count--;
    }
#if DEBUG
        printf("c element mul layer = %d \r\n", mul_s16_layer_num);
        printf("block_size = %d \r\n", block_size);

        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d\r\n", input_1_offset);
        printf("input_2_offset = %d\r\n", input_2_offset);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = 0x%x, out_shift = 0x%x\r\n", out_mult, out_shift);

        if (mul_s16_layer_num == LAYER_NUM) {

            printf("input_1_vect(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint16_t)pinput_1_vect[i]);
            }
            printf("\r\n");
            printf("input_2_vect(%d):\n", input2_block_size);
            for (int i = 0; i < input2_block_size; i++) {
                printf("0x%x,\n", (uint16_t)pinput_2_vect[i]);
            }
            printf("\r\n");
            printf("output(%d):\n", input1_block_size);
            for (int i = 0; i < input1_block_size; i++) {
                printf("0x%x,\n", (uint16_t)poutput[i]);
            }
        }
#endif
  }

  return RISCV_NMSIS_NN_SUCCESS;
}

#endif /* #ifdef USE_NACC */
/**
 * @} end of BasicMath group
 */
