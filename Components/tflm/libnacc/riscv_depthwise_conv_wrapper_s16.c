/*
 * SPDX-FileCopyrightText: Copyright 2010-2023 Arm Limited and/or its affiliates <open-source-office@arm.com>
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
 * Title:        riscv_depthwise_conv_wrapper_s8.c
 * Description:  Wrapper API to select appropriate depthwise conv API based
 *               on dimensions.
 *
 * $Date:        13 January 2023
 * $Revision:    V.2.1.0
 *
 * Target Processor: RISC-V Cores
 *
 * -------------------------------------------------------------------- */

/**
 *  @ingroup Public
 */

/**
 * @addtogroup NNConv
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

static void depthwise_conv_s16_generic_s16(const int16_t *input,
                                           const uint16_t input_batches,
                                           const uint16_t input_x,
                                           const uint16_t input_y,
                                           const uint16_t input_ch,
                                           const int8_t *kernel,
                                           const uint16_t ch_mult,
                                           const uint16_t kernel_x,
                                           const uint16_t kernel_y,
                                           const uint16_t pad_x,
                                           const uint16_t pad_y,
                                           const uint16_t stride_x,
                                           const uint16_t stride_y,
                                           const int64_t *bias,
                                           int16_t *output,
                                           const int32_t *output_shift,
                                           const int32_t *output_mult,
                                           const uint16_t output_x,
                                           const uint16_t output_y,
                                           const int32_t output_activation_min,
                                           const int32_t output_activation_max,
                                           const uint16_t dilation_x,
                                           const uint16_t dilation_y)

{
    for (int i_batch = 0; i_batch < input_batches; i_batch++)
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

                        const int32_t reduced_multiplier = REDUCE_MULTIPLIER(output_mult[idx_out_ch]);
                        int64_t acc_0 = 0;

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

                                acc_0 += input[idx_0] * kernel[ker_idx_0];
                            }
                        }

                        /* Requantize and clamp output to provided range */
                        int32_t result = riscv_nn_requantize_s64(acc_0, reduced_multiplier, output_shift[idx_out_ch]);
                        result = MAX(result, output_activation_min);
                        result = MIN(result, output_activation_max);
                        *output++ = (int16_t)result;
                    }
                }
            }
        }
        /* Advance to the next batch */
        input += (input_x * input_y * input_ch);
    }
}

extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;
uint32_t depth_s16_layer_num = 0;
#define DEBUG 0

#define LAYER_NUM 0
riscv_nmsis_nn_status riscv_depthwise_conv_s16(const nmsis_nn_context *ctx,
                                                   const nmsis_nn_dw_conv_params *dw_conv_params,
                                                   const nmsis_nn_per_channel_quant_params *quant_params,
                                                   const nmsis_nn_dims *input_dims,
                                                   const int16_t *input,
                                                   const nmsis_nn_dims *filter_dims,
                                                   const int8_t *filter,
                                                   const nmsis_nn_dims *bias_dims,
                                                   const int64_t *bias,
                                                   const nmsis_nn_dims *output_dims,
                                                   int16_t *output)
{
    depth_s16_layer_num++;
#ifdef NACC_DEPTH_CONV_ALT
    if (depth_s16_layer_num >= 0) {
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_DEPTHWISE_CONV;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = input;
    nacc_hdl.InFm.dims.h = input_dims->h;
    nacc_hdl.InFm.dims.w = input_dims->w;
    nacc_hdl.InFm.dims.c = input_dims->c;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = output;
    nacc_hdl.OutFm.dims.h = output_dims->h;
    nacc_hdl.OutFm.dims.w = output_dims->w;
    nacc_hdl.OutFm.dims.c = output_dims->c;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addr = filter;
    nacc_hdl.Kernel.dims.h = filter_dims->h;
    nacc_hdl.Kernel.dims.w = filter_dims->w;
    nacc_hdl.Kernel.dims.c = filter_dims->c;

    nacc_hdl.Kernel.dilation.h = dw_conv_params->dilation.h;
    nacc_hdl.Kernel.dilation.w = dw_conv_params->dilation.w;
    nacc_hdl.Kernel.stride.h = dw_conv_params->stride.h;
    nacc_hdl.Kernel.stride.w = dw_conv_params->stride.w;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = dw_conv_params->input_offset;
    nacc_hdl.ConParams.output_offset = dw_conv_params->output_offset;
    nacc_hdl.ConParams.padding.h = dw_conv_params->padding.h;
    nacc_hdl.ConParams.padding.w = dw_conv_params->padding.w;

    nacc_hdl.Broadcast.data_in_type = 1;
    nacc_hdl.Broadcast.data_out_type = 1;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }

    nacc_hdl.ConParams.out_act.min = dw_conv_params->activation.min;
    nacc_hdl.ConParams.out_act.max = dw_conv_params->activation.max;

    /* Convolution parameters configuration */
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addr = bias;
    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_ENABLE;

    nacc_hdl.QuantParams.mult_addr = quant_params->multiplier;
    nacc_hdl.QuantParams.shift_addr = quant_params->shift;
    nacc_hdl.QuantParams.quant_en = NACC_CTRL_QUANT_ENABLE;

    MFlushInvalDCache();
    DisableDCache();

    NACC_Init(&nacc_hdl);
	  /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);

    while(!full_trans_done_flg);
    full_trans_done_flg = 0;

    EnableDCache();
#if DEBUG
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
    const int32_t out_offset = dw_conv_params->output_offset;
    const int32_t out_activation_min = dw_conv_params->activation.min;
    const int32_t out_activation_max = dw_conv_params->activation.max;
    const int32_t rhs_cols = kernel_x * kernel_y * input_ch;
    const int32_t input_offset = dw_conv_params->input_offset;

    int32_t *output_mult = quant_params->multiplier;
    int32_t *output_shift = quant_params->shift;

    if (depth_s16_layer_num == LAYER_NUM) {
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

        printf("nacc dwconv layer = %d\r\n", depth_s16_layer_num);
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
        printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
        printf("output_activation_min = %d, output_activation_max = %d\r\n", output_activation_min, output_activation_max);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("input_offset = %d, output_offset = %d\r\n", input_offset, output_offset);
        printf("ch_mult = %d\r\n", ch_mult);

        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%llx,\n", (uint64_t)bias[i]);
        }
        printf("\r\n");

        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        for (int i = 0; i < input_y * input_x * input_ch; i++) {
            printf("0x%x,\n", (uint16_t)input[i]);
        }
        printf("\r\n");
        printf("basic_weights(%dx%dx%d):\n", kernel_y, kernel_x, output_ch);
        for (int i = 0; i < kernel_y * kernel_x * output_ch; i++) {
            printf("0x%x,\n", (uint8_t)filter[i]);
        }
        printf("\r\n");
        printf("basic_output_mult(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_mult[i]);
        }
        printf("\r\n");
        printf("basic_output_shift(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_shift[i]);
        }
        printf("output(%dx%dx%d):\n", output_y, output_x, output_ch);
        for (int i = 0; i < output_y * output_x * output_ch; i++) {
            printf("0x%x,\n", (uint16_t)output[i]);
        }
        printf("\r\n");

        printf("Nacc regs:\r\n");
        for (int i = 0; i < 0xFF; i += 4) {
              printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
        }

     }
#endif
    /* Return to application */
    return RISCV_NMSIS_NN_SUCCESS;

} else
#endif /* #ifdef NACC_DEPTH_CONV_ALT */
  {

    const uint16_t dilation_x = dw_conv_params->dilation.w;
    const uint16_t dilation_y = dw_conv_params->dilation.h;

    (void)bias_dims;
    (void)ctx;

    depthwise_conv_s16_generic_s16(input,
                                   input_dims->n,
                                   input_dims->w,
                                   input_dims->h,
                                   input_dims->c,
                                   filter,
                                   dw_conv_params->ch_mult,
                                   filter_dims->w,
                                   filter_dims->h,
                                   dw_conv_params->padding.w,
                                   dw_conv_params->padding.h,
                                   dw_conv_params->stride.w,
                                   dw_conv_params->stride.h,
                                   bias,
                                   output,
                                   quant_params->shift,
                                   quant_params->multiplier,
                                   output_dims->w,
                                   output_dims->h,
                                   dw_conv_params->activation.min,
                                   dw_conv_params->activation.max,
                                   dilation_x,
                                   dilation_y);

      if (depth_s16_layer_num == LAYER_NUM) {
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

        printf("c depthwise layer = %d, ctx_size = %d\r\n", depth_s16_layer_num, ctx->size);
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
        printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
        printf("output_activation_min = %d, output_activation_max = %d\r\n", output_activation_min, output_activation_max);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("input_offset = %d, output_offset = %d\r\n", input_offset, output_offset);
        printf("ch_mult = %d\r\n", ch_mult);

        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%llx,\n", (uint64_t)bias[i]);
        }
        printf("\r\n");

        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        for (int i = 0; i < input_y * input_x * input_ch; i++) {
            printf("0x%x,\n", (uint16_t)input[i]);
        }
        printf("\r\n");
        printf("basic_weights(%dx%dx%d):\n", kernel_y, kernel_x, output_ch);
        for (int i = 0; i < kernel_y * kernel_x * output_ch; i++) {
            printf("0x%x,\n", (uint8_t)filter[i]);
        }
        printf("\r\n");
        printf("basic_output_mult(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_mult[i]);
        }
        printf("\r\n");
        printf("basic_output_shift(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_shift[i]);
        }
        printf("output(%dx%dx%d):\n", output_y, output_x, output_ch);
        for (int i = 0; i < output_y * output_x * output_ch; i++) {
            printf("0x%x,\n", (uint16_t)output[i]);
        }
        printf("\r\n");

     }

    /* Return to application */
    return RISCV_NMSIS_NN_SUCCESS;

  }
}

#endif /* #ifdef USE_NACC */

/**
 * @} end of NNConv group
 */
