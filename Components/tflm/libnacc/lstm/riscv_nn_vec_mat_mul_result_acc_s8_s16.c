/*
 * SPDX-FileCopyrightText: Copyright 2022-2024 Arm Limited and/or its affiliates <open-source-office.com>
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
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
 * Title:        riscv_nn_vec_mat_mul_result_acc_s8_s16.c
 * Description:  Multiplies a matrix by a vector and accumulate with output.
 *
 * $Date:        19 January 2024
 * $Revision:    V.2.0.0
 *
 * Target : RISC-V Cores
 *
 * -------------------------------------------------------------------- */
 #ifdef USE_NACC
#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"
#include <stdlib.h>

extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;

#define DEBUG 0
#define LAYER_NUM 0

uint32_t lstm_fully_layer_num = 0;

/**
 * @ingroup groupSupport
 */

/**
 * @addtogroup supportLSTM
 * @{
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

/*
 *  Refer to header file for details.
 */
riscv_nmsis_nn_status riscv_nn_vec_mat_mul_result_acc_s8_s16(const int8_t *lhs,
                                                         const int8_t *rhs,
                                                         const int32_t *effective_bias,
                                                         int16_t *dst,
                                                         const int32_t dst_multiplier,
                                                         const int32_t dst_shift,
                                                         const int32_t rhs_cols,
                                                         const int32_t rhs_rows,
                                                         const int32_t batches,
                                                         const int32_t batch_offset)
{
    for (int batch = 0; batch < batches; batch++)
    {
        const int8_t *rhs_ptr = &rhs[0];
        const int32_t *effective_bias_ptr = &effective_bias[0];

   lstm_fully_layer_num++;
#ifdef NACC_FULLYCONNECT_ALT
    if (lstm_fully_layer_num >= 0) {

    int16_t *dst_data_t = (int16_t *)malloc(rhs_rows * sizeof(int16_t));
    if (dst_data_t == NULL) {
        printf("%s malloc fail!\r\n", __func__);
        goto scalar_handler;
    }

    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    int H, W, C;

    findClosestFactors(rhs_cols, &H, &W, &C);

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_FULLYCONNECT;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = lhs;
    nacc_hdl.InFm.dims.h = H;
    nacc_hdl.InFm.dims.w = W;
    nacc_hdl.InFm.dims.c = C;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = dst_data_t;
    nacc_hdl.OutFm.dims.h = 1;
    nacc_hdl.OutFm.dims.w = 1;
    nacc_hdl.OutFm.dims.c = rhs_rows;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addrL = rhs_ptr;
    // nacc_hdl.Kernel.dims.c = filter_dims->c;
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = 1;

    nacc_hdl.Kernel.stride.h = 1;
    nacc_hdl.Kernel.stride.w = 1;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = 0;
    nacc_hdl.ConParams.output_offset = 0;

    nacc_hdl.ConParams.padding.h = 0;
    nacc_hdl.ConParams.padding.w = 0;

    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 1;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 1;
    }


    nacc_hdl.ConParams.out_act.min = NN_Q15_MIN;
    nacc_hdl.ConParams.out_act.max = NN_Q15_MAX;

    /* Broadcast configuration */
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addrL = effective_bias_ptr;
    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_ENABLE;

    nacc_hdl.QuantParams.mult_val = dst_multiplier;
    nacc_hdl.QuantParams.shift_val = dst_shift;
    nacc_hdl.QuantParams.quant_en = NACC_REG_NACC_CTRL_QUANT_EN_ENABLE;

    MFlushInvalDCache();
    DisableDCache();

    int8_t ret = NACC_Init(&nacc_hdl);
    if (ret != 0) {
        free(dst_data_t);
        printf("goto scalar handler!\r\n");
        goto scalar_handler;
    }
    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);

    while(!full_trans_done_flg);
    full_trans_done_flg = 0;
    for (int i = 0; i < rhs_rows; i++) {
        int32_t dst_t = (int32_t)dst[i] + dst_data_t[i];
        dst_t = CLAMP(dst_t, NN_Q15_MAX, NN_Q15_MIN);
        dst[i] = dst_t;
    }
    free(dst_data_t);
#if DEBUG

    if (lstm_fully_layer_num == LAYER_NUM) {

        printf("nacc lstm fullyconnect layer = %d\r\n", lstm_fully_layer_num);
        printf("dst_multiplier = 0x%x\r\n", dst_multiplier);
        printf("dst_shift = 0x%x\r\n", dst_shift);
        printf("rhs_cols = %d\r\n", rhs_cols);
        printf("rhs_rows = %d\r\n", rhs_rows);
        if (bias != NULL) {
            printf("bias(%d):\n", rhs_rows);
            for (int i = 0; i < rhs_rows; i++) {
                printf("0x%x,\n", effective_bias_ptr[i]);
            }
            printf("\r\n");
        }

        printf("input(%d):\n", rhs_cols);
        for (int i = 0; i < rhs_cols; i++) {
            printf("0x%x,\n", (uint8_t)lhs[i]);
        }
        printf("\r\n");
        printf("kernel(%d):\n", rhs_cols * rhs_rows);
        for (int i = 0; i < rhs_cols * rhs_rows; i++) {
            printf("0x%x,\n", (uint8_t)rhs_ptr[i]);
        }
        printf("\r\n");
        printf("output(%d):\n", rhs_rows);
        for (int i = 0; i < rhs_rows; i++) {
            printf("0x%x,\n", (uint16_t)dst[i]);
        }
        printf("\r\n");
        printf("Nacc regs:\r\n");
        for (int i = 0; i < 0xFF; i += 4) {
            printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
        }
    }
#endif
    EnableDCache();
  } else

#endif /* #ifdef NACC_FULLYCONNECT_ALT */
  {
scalar_handler:
#if DEBUG
        const int8_t *plhs = lhs;
        const int8_t *prhs_ptr = rhs_ptr;
        int32_t *peffective_bias_ptr = effective_bias_ptr;
        int16_t *pdst = dst;
#endif
        const int32_t row_loop_cnt = rhs_rows / 3;

        for (int i_row_loop_cnt = 0; i_row_loop_cnt < row_loop_cnt; i_row_loop_cnt++)
        {
            const int8_t *lhs_ptr = lhs;
            const int8_t *rhs_ptr_0 = rhs_ptr;
            rhs_ptr += rhs_cols;
            const int8_t *rhs_ptr_1 = rhs_ptr;
            rhs_ptr += rhs_cols;
            const int8_t *rhs_ptr_2 = rhs_ptr;
            rhs_ptr += rhs_cols;

            int32_t res00 = *effective_bias_ptr++;
            int32_t res01 = *effective_bias_ptr++;
            int32_t res02 = *effective_bias_ptr++;

            for (int32_t rhs_cols_idx = 0; rhs_cols_idx < rhs_cols; ++rhs_cols_idx)
            {
                const int32_t rhs_value0 = (int8_t)*rhs_ptr_0;
                const int32_t rhs_value1 = (int8_t)*rhs_ptr_1;
                const int32_t rhs_value2 = (int8_t)*rhs_ptr_2;
                const int32_t lhs_value = (int8_t)*lhs_ptr;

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
            res00 += (int32_t)*dst;
            res00 = CLAMP(res00, NN_Q15_MAX, NN_Q15_MIN);
            *dst++ = (int16_t)res00;

            res01 += (int32_t)*dst;
            res01 = CLAMP(res01, NN_Q15_MAX, NN_Q15_MIN);
            *dst++ = (int16_t)res01;

            res02 += (int32_t)*dst;
            res02 = CLAMP(res02, NN_Q15_MAX, NN_Q15_MIN);
            *dst++ = (int16_t)res02;
        }

        const int loop_cnt = rhs_rows % 3;

        for (int i_loop_cnt = 0; i_loop_cnt < loop_cnt; i_loop_cnt++)
        {
            const int8_t *lhs_ptr = &lhs[0];
            const int8_t *rhs_ptr_0 = &rhs_ptr[0];

            int32_t res00 = *effective_bias_ptr++;

            for (int32_t rhs_cols_idx = 0; rhs_cols_idx < rhs_cols; ++rhs_cols_idx)
            {
                int32_t rhs_value0 = (int8_t)rhs_ptr_0[0];
                int32_t lhs_value = (int8_t)lhs_ptr[0];

                res00 += lhs_value * rhs_value0;

                ++rhs_ptr_0;
                ++lhs_ptr;
            }

            // Quantize down
            res00 = riscv_nn_requantize(res00, dst_multiplier, dst_shift);

            // Accumulate
            res00 += (int32_t)dst[0];

            // Clamp the result
            res00 = CLAMP(res00, NN_Q15_MAX, NN_Q15_MIN);

            *dst++ = (int16_t)res00;
            rhs_ptr += rhs_cols;
        }

#if DEBUG

    if (lstm_fully_layer_num == LAYER_NUM) {

        printf("c lstm fullyconnect layer = %d\r\n", lstm_fully_layer_num);
        printf("dst_multiplier = 0x%x\r\n", dst_multiplier);
        printf("dst_shift = 0x%x\r\n", dst_shift);
        printf("rhs_cols = %d\r\n", rhs_cols);
        printf("rhs_rows = %d\r\n", rhs_rows);
        if (bias != NULL) {
            printf("bias(%d):\n", rhs_rows);
            for (int i = 0; i < rhs_rows; i++) {
                printf("0x%x,\n", peffective_bias_ptr[i]);
            }
            printf("\r\n");
        }

        printf("input(%d):\n", rhs_cols);
        for (int i = 0; i < rhs_cols; i++) {
            printf("0x%x,\n", (uint8_t)plhs[i]);
        }
        printf("\r\n");
        printf("kernel(%d):\n", rhs_cols * rhs_rows);
        for (int i = 0; i < rhs_cols * rhs_rows; i++) {
            printf("0x%x,\n", (uint8_t)prhs_ptr[i]);
        }
        printf("\r\n");
        printf("output(%d):\n", rhs_rows);
        for (int i = 0; i < rhs_rows; i++) {
            printf("0x%x,\n", (uint16_t)pdst[i]);
        }
        printf("\r\n");
    }
#endif

  }

  lhs += rhs_cols * batch_offset;

  }
    return RISCV_NMSIS_NN_SUCCESS;
}

#endif /* #ifdef USE_NACC */
/**
 * @} end of supportLSTM group
 */
