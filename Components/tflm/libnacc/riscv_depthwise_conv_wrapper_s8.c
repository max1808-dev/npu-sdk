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

/*
 *  s8 Depthwise conv wrapper function
 *
 *  Refer header file for details.
 *
 */
#define DEBUG 0

#define LAYER_NUM 0
uint32_t depth_layer_num = 0;
extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;

riscv_nmsis_nn_status riscv_depthwise_conv_wrapper_s8(const nmsis_nn_context *ctx,
                                                  const nmsis_nn_dw_conv_params *dw_conv_params,
                                                  const nmsis_nn_per_channel_quant_params *quant_params,
                                                  const nmsis_nn_dims *input_dims,
                                                  const int8_t *input,
                                                  const nmsis_nn_dims *filter_dims,
                                                  const int8_t *filter,
                                                  const nmsis_nn_dims *bias_dims,
                                                  const int32_t *bias,
                                                  const nmsis_nn_dims *output_dims,
                                                  int8_t *output)
{
    depth_layer_num++;
#ifdef NACC_DEPTH_CONV_ALT
    if (depth_layer_num >= 0) {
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


    printf("nacc dwconv layer = %d\r\n", depth_layer_num);
    printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
    printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
    printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
    printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
    printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
    printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);


#endif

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
    nacc_hdl.Kernel.dilation.w = dw_conv_params->dilation.w;
    nacc_hdl.Kernel.dilation.h = dw_conv_params->dilation.h;
    nacc_hdl.Kernel.stride.w = dw_conv_params->stride.w;
    nacc_hdl.Kernel.stride.h = dw_conv_params->stride.h;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = dw_conv_params->input_offset;
    nacc_hdl.ConParams.output_offset = dw_conv_params->output_offset;
    nacc_hdl.ConParams.padding.w = dw_conv_params->padding.w;
    nacc_hdl.ConParams.padding.h = dw_conv_params->padding.h;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }

    nacc_hdl.ConParams.out_act.min = dw_conv_params->activation.min;
    nacc_hdl.ConParams.out_act.max = dw_conv_params->activation.max;

    /* Convolution parameters configuration */
    //nacc_hdl.ConParams.actmode.lut_addr = ADDR32(sigmoidTable_q7);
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
    if (depth_layer_num == LAYER_NUM) {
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

        printf("nacc depthwise layer = %d\r\n", depth_layer_num);
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        printf("basic_weights(%dx%dx%d):\n", kernel_y, kernel_x, output_ch);
        printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
        printf("output_activation_min = %d, output_activation_max = %d\r\n", output_activation_min, output_activation_max);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("input_offset = %d, output_offset = %d\r\n", input_offset, output_offset);
        printf("ch_mult = %d\r\n", ch_mult);

    //     for (int i = 0; i < 0xFF; i += 4) {
    //     printf("reg(%x) = 0x%8x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
    //    }

        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", bias[i]);
        }
        printf("\r\n");

        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        for (int i = 0; i < input_y * input_x * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)input[i]);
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
            printf("0x%x,\n", (uint8_t)output[i]);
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
#endif
  {
    riscv_nmsis_nn_status status = RISCV_NMSIS_NN_SUCCESS;
    if (1 == dw_conv_params->ch_mult && input_dims->n == 1 && dw_conv_params->dilation.w == 1 &&
        dw_conv_params->dilation.h == 1)
    {
        if (filter_dims->w == 3 && filter_dims->h == 3 && dw_conv_params->padding.h <= 1 &&
            dw_conv_params->padding.w <= 1)
        {
            status = riscv_depthwise_conv_3x3_s8(ctx,
                                               dw_conv_params,
                                               quant_params,
                                               input_dims,
                                               input,
                                               filter_dims,
                                               filter,
                                               bias_dims,
                                               bias,
                                               output_dims,
                                               output);
        }
        else
        {
            status = riscv_depthwise_conv_s8_opt(ctx,
                                               dw_conv_params,
                                               quant_params,
                                               input_dims,
                                               input,
                                               filter_dims,
                                               filter,
                                               bias_dims,
                                               bias,
                                               output_dims,
                                               output);
        }
    }
    else
    {
        status = riscv_depthwise_conv_s8(ctx,
                                       dw_conv_params,
                                       quant_params,
                                       input_dims,
                                       input,
                                       filter_dims,
                                       filter,
                                       bias_dims,
                                       bias,
                                       output_dims,
                                       output);
    }

      if (depth_layer_num == LAYER_NUM) {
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

        printf("c depthwise layer = %d, ctx_size = %d\r\n", depth_layer_num, ctx->size);
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        printf("basic_weights(%dx%dx%d):\n", kernel_y, kernel_x, output_ch);
        printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
        printf("output_activation_min = %d, output_activation_max = %d\r\n", output_activation_min, output_activation_max);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("input_offset = %d, output_offset = %d\r\n", input_offset, output_offset);
        printf("ch_mult = %d\r\n", ch_mult);


#if 1
        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", bias[i]);
        }
        printf("\r\n");

        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        for (int i = 0; i < input_y * input_x * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)input[i]);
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
            printf("0x%x,\n", (uint8_t)output[i]);
        }
        printf("\r\n");
#endif
     }
    /* Return to application */
    return status;
  }
}

#endif /* #ifdef USE_NACC */

/**
 * @} end of NNConv group
 */
