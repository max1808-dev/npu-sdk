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
/*
 *  s8 Depthwise conv wrapper function
 *
 *  Refer header file for details.
 *
 */

// #define ENABLE_BENCH

extern NACC_HandleTypeDef nacc_hdl;
extern volatile uint8_t full_trans_done_flg;
uint32_t depthwise_layer_num = 0;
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
    depthwise_layer_num++;
    // printf("depthwise_layer_num = %d kernel = (%d, %d)\r\n", depthwise_layer_num, filter_dims->h, filter_dims->w);
    if (depthwise_layer_num >= 1) {

#ifdef ENABLE_BENCH
    BENCH_START(nacc_depthconv_s16);
#endif
//#ifdef NACC_DEPTH_CONV_ALT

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

    nacc_hdl.Broadcast.data_in_type = 1;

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
     BENCH_END(nacc_depthconv_s16);
#endif
    /* Return to application */
    return RISCV_NMSIS_NN_SUCCESS;

// #else
} else {
#ifdef ENABLE_BENCH
    BENCH_START(c_depthconv_s16);
#endif

    riscv_nmsis_nn_status status = RISCV_NMSIS_NN_SUCCESS;

    if (USE_FAST_DW_CONV_S16_FUNCTION(dw_conv_params, filter_dims, input_dims))
    {
        status = riscv_depthwise_conv_fast_s16(ctx,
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
        status = riscv_depthwise_conv_s16(ctx,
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
#ifdef ENABLE_BENCH
    BENCH_END(c_depthconv_s16);

#endif

    /* Return to application */
    return status;
}
// #endif /* #ifdef NACC_DEPTH_CONV_ALT */
}

#endif /* #ifdef USE_NACC */

/**
 * @} end of NNConv group
 */
