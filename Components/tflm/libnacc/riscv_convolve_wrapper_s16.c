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
 * Title:        riscv_convolve_wrapper_s8.c
 * Description:  s8 convolution layer wrapper function with the main purpose to call the optimal kernel available in
 * nmsis-nn to perform the convolution.
 *
 * $Date:        8 March 2023
 * $Revision:    V.2.4.0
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

#include "nmsis_bench.h"

BENCH_DECLARE_VAR()
/*
 * Convolution layer
 *
 * Refer header file for details.
 *
 */

extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;
uint32_t layer_num = 0;

#define DEBUG 0
// #define ENABLE_BENCH
riscv_nmsis_nn_status riscv_convolve_wrapper_s16(const nmsis_nn_context *ctx,
                                             const nmsis_nn_conv_params *conv_params,
                                             const nmsis_nn_per_channel_quant_params *quant_params,
                                             const nmsis_nn_dims *input_dims,
                                             const int16_t *input_data,
                                             const nmsis_nn_dims *filter_dims,
                                             const int8_t *filter_data,
                                             const nmsis_nn_dims *bias_dims,
                                             const nmsis_nn_bias_data *bias_data,
                                             const nmsis_nn_dims *output_dims,
                                             int16_t *output_data)
{

    layer_num++;
    // printf("layer_num = %d kernel = (%d, %d)\r\n", layer_num, filter_dims->h, filter_dims->w);
    if (layer_num >= 0) {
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

    const uint16_t pad_x = conv_params->padding.w;
    const uint16_t pad_y = conv_params->padding.h;
    const uint16_t stride_x = conv_params->stride.w;
    const uint16_t stride_y = conv_params->stride.h;
    const int32_t dilation_x = conv_params->dilation.w;
    const int32_t dilation_y = conv_params->dilation.h;
    const int32_t out_offset = conv_params->output_offset;
    const int32_t out_activation_min = conv_params->activation.min;
    const int32_t out_activation_max = conv_params->activation.max;
    const int32_t rhs_cols = kernel_x * kernel_y * input_ch;
    const int32_t input_offset = conv_params->input_offset;

    int32_t *output_mult = quant_params->multiplier;
    int32_t *output_shift = quant_params->shift;

    printf("nacc layer = %d\r\n", layer_num);
    printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
    printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
    printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
    printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
    printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
    printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
    printf("input_data = %x, filter_data = %x, output_mult = %x, output_shift = %x, bias_data = %x \r\n", input_data, filter_data, output_mult, output_shift, bias_data);


#endif

#ifdef ENABLE_BENCH
    BENCH_START(nacc_convolve_s16);
#endif
// #ifdef NACC_CONV_ALT
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_CONVOLUTION;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = input_data;
    nacc_hdl.InFm.dims.h = input_dims->h;
    nacc_hdl.InFm.dims.w = input_dims->w;
    nacc_hdl.InFm.dims.c = input_dims->c;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = output_data;
    nacc_hdl.OutFm.dims.h = output_dims->h;
    nacc_hdl.OutFm.dims.w = output_dims->w;
    nacc_hdl.OutFm.dims.c = output_dims->c;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addr = filter_data;
    nacc_hdl.Kernel.dims.h = filter_dims->h;
    nacc_hdl.Kernel.dims.w = filter_dims->w;
    nacc_hdl.Kernel.dims.c = filter_dims->c;
    nacc_hdl.Kernel.dilation.w = conv_params->dilation.w;
    nacc_hdl.Kernel.dilation.h = conv_params->dilation.h;
    nacc_hdl.Kernel.stride.w = conv_params->stride.w;
    nacc_hdl.Kernel.stride.h = conv_params->stride.h;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        if ((output_dims->h) / (BASIC_BROADCAST_NUM + 1) == 0) {
            nacc_hdl.Broadcast.nacc_mode  = 0;
        } else if ((output_dims->c) > 64 || (input_dims->c) == 3) {
            nacc_hdl.Broadcast.nacc_mode = 1;
        } else {
            nacc_hdl.Broadcast.nacc_mode = 2;
        }
    }

    nacc_hdl.Broadcast.data_in_type = 1;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = conv_params->input_offset;
    nacc_hdl.ConParams.output_offset = conv_params->output_offset;
    nacc_hdl.ConParams.padding.w = conv_params->padding.w;
    nacc_hdl.ConParams.padding.h = conv_params->padding.h;

    nacc_hdl.ConParams.out_act.min = conv_params->activation.min;
    nacc_hdl.ConParams.out_act.max = conv_params->activation.max;

    /* Convolution parameters configuration */
    //nacc_hdl.ConParams.actmode.lut_addr = ADDR32(sigmoidTable_q7);
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addr = bias_data;
    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_ENABLE;

    nacc_hdl.QuantParams.mult_addr = quant_params->multiplier;
    nacc_hdl.QuantParams.shift_addr = quant_params->shift;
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

#ifdef ENABLE_BENCH
     BENCH_END(nacc_convolve);
#endif
    /* Return to application */
    return RISCV_NMSIS_NN_SUCCESS;

// #else
} else {
#ifdef ENABLE_BENCH
    BENCH_START(c_convolve_s16);
#endif
    riscv_nmsis_nn_status ret;

    ret = riscv_convolve_s16(ctx,
                            conv_params,
                            quant_params,
                            input_dims,
                            input_data,
                            filter_dims,
                            filter_data,
                            bias_dims,
                            bias_data,
                            output_dims,
                            output_data);
#ifdef ENABLE_BENCH
    BENCH_END(c_convolve_s16);

#endif


    return ret;
    }
// #endif /* #ifdef NACC_CONV_ALT */
}

#endif /* #ifdef USE_NACC */
/**
 * @} end of NNConv group
 */

