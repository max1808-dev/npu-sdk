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
 * Title:        riscv_avgpool_s8.c
 * Description:  Pooling function implementations
 *
 * $Date:        30 January 2023
 * $Revision:    V.3.2.0
 *
 * Target Processor: RISC-V Cores
 *
 * -------------------------------------------------------------------- */

/**
 *  @ingroup Public
 */

/**
 * @addtogroup Pooling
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

uint32_t avg_pool_s16_layer_num = 0;

/*
 * s16 average pooling function
 *
 * Refer to header file for details.
 *
 */
riscv_nmsis_nn_status riscv_avgpool_s16(const nmsis_nn_context *ctx,
                                   const nmsis_nn_pool_params *pool_params,
                                   const nmsis_nn_dims *input_dims,
                                    const int16_t *src,
                                   const nmsis_nn_dims *filter_dims,
                                   const nmsis_nn_dims *output_dims,
                                    int16_t *dst)

{
    const int32_t input_y = input_dims->h;
    const int32_t input_x = input_dims->w;
    const int32_t output_y = output_dims->h;
    const int32_t output_x = output_dims->w;
    const int32_t stride_y = pool_params->stride.h;
    const int32_t stride_x = pool_params->stride.w;
    const int32_t kernel_y = filter_dims->h;
    const int32_t kernel_x = filter_dims->w;
    const int32_t pad_y = pool_params->padding.h;
    const int32_t pad_x = pool_params->padding.w;
    const int32_t act_min = pool_params->activation.min;
    const int32_t act_max = pool_params->activation.max;
    const int32_t ch_src = input_dims->c;

  avg_pool_s16_layer_num++;
#ifdef NACC_AVGPOOL_ALT
  /* The average pooling only support 2x2 */
  if (kernel_x == 2 && kernel_y == 2 && (avg_pool_s16_layer_num >= 0)) {
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_POOLING_AVG;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = src;
    nacc_hdl.InFm.dims.h = input_y;
    nacc_hdl.InFm.dims.w = input_x;
    nacc_hdl.InFm.dims.c = ch_src;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = dst;
    nacc_hdl.OutFm.dims.h = output_y;
    nacc_hdl.OutFm.dims.w = output_x;
    nacc_hdl.OutFm.dims.c = ch_src;
    /* kernel configuration */
    nacc_hdl.Kernel.dims.h = kernel_y;
    nacc_hdl.Kernel.dims.w = kernel_x;
    nacc_hdl.Kernel.stride.h = stride_y;
    nacc_hdl.Kernel.stride.w = stride_x;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = 1;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = 0;
    nacc_hdl.ConParams.output_offset = 0;
    nacc_hdl.ConParams.padding.h = pad_y;
    nacc_hdl.ConParams.padding.w = pad_x;

    nacc_hdl.ConParams.out_act.min = act_min;
    nacc_hdl.ConParams.out_act.max = act_max;

    /* Broadcast configuration */
    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }

    nacc_hdl.Broadcast.data_in_type = 1;
    nacc_hdl.Broadcast.data_out_type = 1;

    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_DISABLE;

    nacc_hdl.QuantParams.quant_en = NACC_CTRL_QUANT_DISABLE;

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

    if (avg_pool_s16_layer_num == LAYER_NUM) {

        printf("nacc max pool layer = %d\r\n", avg_pool_s16_layer_num);
        printf("input(%dx%dx%d):\n", input_y, input_x, ch_src);
        printf("kernel(%dx%d):\n",  kernel_y, kernel_x);
        printf("output(%dx%dx%d)\r\n", output_y, output_x, ch_src);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("act_min = %d, act_max = %d\r\n", act_min, act_max);

        printf("input(%dx%dx%d):\n", input_y, input_x, ch_src);
        for (int i = 0; i < input_y * input_x * ch_src; i++) {
            printf("0x%x,\n", (uint16_t)src[i]);
        }
        printf("\r\n");
        printf("output(%dx%dx%d):\n", output_y, output_x, ch_src);
        for (int i = 0; i < output_y * output_x * ch_src; i++) {
            printf("0x%x,\n", (uint16_t)dst[i]);
        }
        printf("\r\n");
        printf("Nacc regs:\r\n");
        for (int i = 0; i < 0xFF; i += 4) {
            printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
        }
    }
#endif

    return RISCV_NMSIS_NN_SUCCESS;
 } else
#endif
  {
scalar_handler:
    for (int i_y = 0; i_y < output_y; i_y++)
    {
        for (int i_x = 0; i_x < output_x; i_x++)
        {
            for (int i_ch_in = 0; i_ch_in < ch_src; i_ch_in++)
            {
                int sum = 0;
                int count = 0;
                for (int k_y = i_y * stride_y - pad_y; k_y < i_y * stride_y - pad_y + kernel_y; k_y++)
                {
                    for (int k_x = i_x * stride_x - pad_x; k_x < i_x * stride_x - pad_x + kernel_x; k_x++)
                    {
                        if (k_y >= 0 && k_x >= 0 && k_y < input_y && k_x < input_x)
                        {
                            sum += src[i_ch_in + ch_src * (k_x + k_y * input_x)];
                            count++;
                        }
                    }
                }

                // Prevent static code issue DIVIDE_BY_ZERO.
                if (count == 0)
                {
                    return RISCV_NMSIS_NN_ARG_ERROR;
                }

                sum = sum > 0 ? (sum + count / 2) / count : (sum - count / 2) / count;
                sum = MAX(sum, act_min);
                sum = MIN(sum, act_max);

                dst[i_ch_in + ch_src * (i_x + i_y * output_x)] = sum;
            }
        }
    }
#if DEBUG

    if (avg_pool_s16_layer_num == LAYER_NUM) {
        printf("c max pool layer = %d\r\n", avg_pool_s16_layer_num);
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, ch_src);
        printf("kernel(%dx%d):\n",  kernel_y, kernel_x);
        printf("output_dims = %dx%dx%d\r\n", output_y, output_x, ch_src);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("act_min = %d, act_max = %d\r\n", act_min, act_max);

        printf("input(%dx%dx%d):\n", input_y, input_x, ch_src);
        for (int i = 0; i < input_y * input_x * ch_src; i++) {
            printf("0x%x,\n", (uint16_t)src[i]);
        }
        printf("\r\n");
        printf("output(%dx%dx%d):\n", output_y, output_x, ch_src);
        for (int i = 0; i < output_y * output_x * ch_src; i++) {
            printf("0x%x,\n", (uint16_t)dst[i]);
        }
        printf("\r\n");
    }

#endif
  }
  return RISCV_NMSIS_NN_SUCCESS;
}

#endif /* #ifdef USE_NACC */
/**
 * @} end of Pooling group
 */

