/*
 * SPDX-FileCopyrightText: Copyright 2010-2024 Arm Limited and/or its affiliates <open-source-office@arm.com>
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
 * Title:        riscv_fully_connected_s8
 * Description:  Fully connected function compatible with TF Lite.
 *
 * $Date:        6 February 2024
 * $Revision:    V.5.3.0
 *
 * Target : RISC-V Cores
 *
 * -------------------------------------------------------------------- */

#ifdef USE_NACC
#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"

extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;

#define DEBUG 0
#define LAYER_NUM 0

uint32_t fullyconnect_layer_num = 0;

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

riscv_nmsis_nn_status riscv_fully_connected_s8(const nmsis_nn_context *ctx,
                                           const nmsis_nn_fc_params *fc_params,
                                           const nmsis_nn_per_tensor_quant_params *quant_params,
                                           const nmsis_nn_dims *input_dims,
                                           const int8_t *input,
                                           const nmsis_nn_dims *filter_dims,
                                           const int8_t *kernel,
                                           const nmsis_nn_dims *bias_dims,
                                           const int32_t *bias,
                                           const nmsis_nn_dims *output_dims,
                                           int8_t *output)
{
    fullyconnect_layer_num++;
#ifdef NACC_FULLYCONNECT_ALT
    if (fullyconnect_layer_num >= 0) {

    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    int H, W, C;
    int32_t block_size = input_dims->h * input_dims->w * input_dims->c;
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
    nacc_hdl.OutFm.dims.h = output_dims->h;
    nacc_hdl.OutFm.dims.w = output_dims->w;
    nacc_hdl.OutFm.dims.c = output_dims->c;

    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addrL = kernel;
    nacc_hdl.Kernel.dims.c = filter_dims->c;
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = 1;

    nacc_hdl.Kernel.stride.h = 1;
    nacc_hdl.Kernel.stride.w = 1;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = fc_params->input_offset;
    nacc_hdl.ConParams.output_offset = fc_params->output_offset;
    nacc_hdl.ConParams.padding.h = 0;
    nacc_hdl.ConParams.padding.w = 0;
    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0 || output_dims->c <= 16) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 1;
    }

    nacc_hdl.ConParams.out_act.min = fc_params->activation.min;
    nacc_hdl.ConParams.out_act.max = fc_params->activation.max;

    /* Broadcast configuration */
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addrL = bias;
    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_ENABLE;

    nacc_hdl.QuantParams.mult_val = quant_params->multiplier;
    nacc_hdl.QuantParams.shift_val = quant_params->shift;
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

#if DEBUG
    const int32_t lhs_offset = fc_params->input_offset;
    const int32_t dst_offset = fc_params->output_offset;
    const int32_t dst_multiplier = quant_params->multiplier;
    const int32_t dst_shift = quant_params->shift;
    const int32_t rhs_cols = filter_dims->n;
    const int32_t rhs_rows = output_dims->c;
    const int32_t activation_min = fc_params->activation.min;
    const int32_t activation_max = fc_params->activation.max;
    
    if (fullyconnect_layer_num == LAYER_NUM) {

        printf("nacc fullyconnect layer = %d\r\n", fullyconnect_layer_num);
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

    return (RISCV_NMSIS_NN_SUCCESS);

  } else

#endif /* #ifdef NACC_FULLYCONNECT_ALT */
  {
scalar_handler:
    uint32_t *pbias = bias;
    uint8_t *pinput = input;
    uint8_t *pkernel = kernel;
    uint8_t *poutput = output;
    (void)bias_dims;

    int32_t batch_cnt = input_dims->n;
    const int32_t *kernel_sum = (const int32_t *)ctx->buf;
    while (batch_cnt)
    {
        riscv_nn_vec_mat_mult_t_s8(input,
                                 kernel,
                                 kernel_sum,
                                 bias,
                                 output,
                                 fc_params->input_offset,
                                 fc_params->output_offset,
                                 quant_params->multiplier,
                                 quant_params->shift,
                                 filter_dims->n, /* col_dim or accum_depth */
                                 output_dims->c, /* row_dim or output_depth */
                                 fc_params->activation.min,
                                 fc_params->activation.max,
                                 1L,
                                 fc_params->filter_offset);
        input += filter_dims->n;
        output += output_dims->c;
        batch_cnt--;
    }
#if DEBUG
    const int32_t lhs_offset = fc_params->input_offset;
    const int32_t dst_offset = fc_params->output_offset;
    const int32_t dst_multiplier = quant_params->multiplier;
    const int32_t dst_shift = quant_params->shift;
    const int32_t rhs_cols = filter_dims->n;
    const int32_t rhs_rows = output_dims->c;
    const int32_t activation_min = fc_params->activation.min;
    const int32_t activation_max = fc_params->activation.max;

    if (fullyconnect_layer_num == LAYER_NUM) {

        printf("c fullyconnect layer = %d\r\n", fullyconnect_layer_num);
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
    return (RISCV_NMSIS_NN_SUCCESS);
  }

}

#endif /* #ifdef USE_NACC */
/**
 * @} end of FC group
 */
