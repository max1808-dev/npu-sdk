/*
 * Copyright (c) 2023 Nuclei Limited. All rights reserved.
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
#include "ns_nacc.h"

/**
  * \brief  Initialize NACC.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_Init(NACC_HandleTypeDef *hnacc)
{
    /* Set default config */
    NACC_SetDefaultConfig(hnacc);
    /* Input/Output */
    NACC_InOutFeatureImageConfig(hnacc);
    /* Kernel */
    NACC_ConvKernelConfig(hnacc);
    /* Bias */
    NACC_BiasConfig(hnacc);
    /* Conv Para */
    NACC_ConvParasConfig(hnacc);
    /* Quant */
    NACC_QuantConfig(hnacc);
    /* DMA Param */
    NACC_DMAParamsInit(hnacc);
}

/**
  * \brief  Enable the NACC functions.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_FcnStart(NACC_HandleTypeDef *hnacc)
{
    NACC_FcnOpsTypedef ops = hnacc->FcnOps;

    if (hnacc->Broadcast.data_in_type == 1) {
       hnacc->reg->NACC_CTRL |= BIT(20);
    } else {
        hnacc->reg->NACC_CTRL &= ~BIT(20);
    }
    if (hnacc->Broadcast.data_out_type == 1) {
       hnacc->reg->NACC_CTRL |= BIT(29);
    } else {
        hnacc->reg->NACC_CTRL &= ~BIT(29);
    }

    switch (ops) {
      case NACC_CONVOLUTION:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_CONV;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_K_UPD_ENABLE;
      break;
      case NACC_CONVOLUTION_RGB:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_RGB;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_K_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_IM2COL_EN_ENABLE;
      break;
      case NACC_DEPTHWISE_CONV:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_DEPWISE_CONV;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_K_UPD_ENABLE;
      break;
      case NACC_POOLING_MAX:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_POOL_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_POOL_MODE_MAX;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      break;
      case NACC_POOLING_AVG:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_POOL_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_POOL_MODE_AVG;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      break;
      case NACC_FULLYCONNECT:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_FULL_CONNECT;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_K_UPD_ENABLE;
      break;
      case NACC_ELEMENT_ADD:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_NONE;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_K_UPD_ENABLE;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_ELEMENT_EN_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_ELEMENT_INPUT_QUANT_EN_ENABLE;
      hnacc->reg->NACC_ELEMENTWISE |= NACC_ELEMENTWISE_ELEMENTWISE_MODE_ADD;
      break;
      case NACC_ELEMENT_MUL:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_NONE;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_K_UPD_ENABLE;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_ELEMENT_EN_ENABLE;
      hnacc->reg->NACC_ELEMENTWISE |= NACC_ELEMENTWISE_ELEMENTWISE_MODE_MUL;
      break;
      case NACC_MAT_MULT:
      hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_MATRIX;

      hnacc->reg->NACC_CTRL |= NACC_CTRL_FM_UPD_ENABLE;
      hnacc->reg->NACC_CTRL |= NACC_CTRL_K_UPD_ENABLE;
      break;
    }
    /* Enable func */
    hnacc->reg->NACC_CTRL |= NACC_CTRL_START_ENABLE;
}

/**
  * \brief  Disable the NACC functions.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_FcnStop(NACC_HandleTypeDef *hnacc)
{
  hnacc->reg->NACC_CTRL &= ~NACC_CTRL_START_ENABLE;
}

/**
  * \brief  Set Default Config for NACC.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_SetDefaultConfig(NACC_HandleTypeDef *hnacc)
{
    /* Conv mode set None */
    hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
    hnacc->reg->NACC_CTRL |= NACC_CTRL_CONV_MODE_NONE;
    /* Pool mode set None */
    hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_POOL_MODE_MASK;
    hnacc->reg->NACC_CTRL |= NACC_CTRL_POOL_MODE_NONE;
    /* Act mode set None */
    hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_ACT_MODE_MASK;
    hnacc->reg->NACC_CTRL |= NACC_CTRL_ACT_MODE_NONE;
}

int NACC_MAX_DIVISORS(int dividend,int mem_max_value, int val)
{
    int max_divisors = 0;
    for (int i = 1; i <= dividend; i++) {
        if (dividend % i == 0 && i <= val && i <= mem_max_value) {
            max_divisors = i;
        }
    }

    return max_divisors;
}

int NACC_MAX_SQRT(int sqrt_vlue)
{
    int cnt=0;
    for (int i = 1; i <=4 ; i++) {
        if (sqrt_vlue/2 != 0) {
            cnt=cnt+1;
            sqrt_vlue = sqrt_vlue/2;
        }
    }

    return cnt;
}

int NACC_BROADCAST_OVER_EN(int max_bit, int para)
{
    int broadcast_over_en =0;
    int broadcast_over_en_value;
    if((para & max_bit) == 0){
      broadcast_over_en = 0;   
    } else {
      broadcast_over_en_value = (para & max_bit) - 1;
      broadcast_over_en = BITS(0,broadcast_over_en_value); 
    }

    return broadcast_over_en;
}

/**
  * \brief  Initialize NACC dependent parameters.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_DMAParamsInit(NACC_HandleTypeDef *hnacc)
{
    uint32_t k_one_batch_size = 0;
    uint32_t k_one_batch_size_max = 0;
    uint32_t k_one_batch_size_max_temp = 0;
    uint32_t k_batch_size = 0;
    uint32_t k_trans_len = 0;
    uint32_t k_trans_end_size = 0;
    uint32_t k_trans_offset = 0;
    uint32_t k_size_x, k_size_y = 0;
    uint32_t k_stride_x, k_stride_y = 0;
    uint32_t padding_x, padding_y = 0;
    uint32_t fm_trans_len = 0;
    uint32_t fm_trans_offset = 0;
    uint32_t in_ch_batch_size = 0;
    uint32_t in_fm_ch = 0;
    uint32_t in_fm_width = 0;
    uint32_t in_fm_height = 0;
    uint32_t out_fm_ch = 0;
    uint32_t out_fm_width = 0;
    uint32_t out_fm_height = 0;
    uint32_t ifm_trans_end_size = 0;
    uint32_t ofm_trans_end_size = 0;
    uint32_t dma_out_trans_len = 0;
    uint32_t in_dma_offset = 0;
    uint32_t dma_in_row_offset = 0;
    uint32_t out_dma_offset = 0;
    uint32_t temp_res_batch_size = 0;
    uint32_t dw_ch_mult = 0;
    uint32_t ifm_mem_base = 0;
    uint32_t k_mem_base = 0;
    uint32_t ofm_mem_base = 0;
    uint32_t temp_mem_base = 0;

    uint32_t bias_mem_base = 0;
    uint32_t quant_mult_mem_base = 0;
    uint32_t quant_shift_mem_base = 0;

    uint32_t out_fm_split_bit = 0;
    uint32_t in_fm_split_width = 0;
    uint32_t in_fm_split_left_width = 0;
    uint32_t in_fm_split_left_len = 0;
    uint32_t in_fm_start_split_w_offset = 0;
    uint32_t in_fm_mid_split_w_offset = 0;

    uint32_t out_fm_split_size = 0;
    uint32_t out_fm_split_width = 0;
    uint32_t out_fm_split_left_width = 0;
    uint32_t out_fm_split_len = 0;
    uint32_t out_fm_split_left_len = 0;

    uint32_t broadcast_over_en = 0;
    uint32_t broadcast_num = 0;
    uint32_t broadcast_mode = 0;
    uint32_t in_dma_unicast_ov_offset = 0;
    uint32_t in_dma_unicast_avg_offset = 0;
    uint32_t eu_bias_start_offset = 0;
    uint32_t in_fm_start_split_h_offset = 0;
    uint32_t in_fm_mid_split_h_ov_offset = 0;
    uint32_t in_fm_mid_split_h_avg_offset = 0;
    uint32_t out_fm_start_split_h_offset = 0;
    uint32_t out_fm_mid_split_h_offset = 0;
    uint32_t out_fm_split_ov_height = 0;
    uint32_t out_fm_split_avg_height = 0;
    uint32_t full_ker_size = 0;

    uint32_t val;

    NACC_FcnOpsTypedef ops = hnacc->FcnOps;

    k_size_x = hnacc->Kernel.dims.w;
    k_size_y = hnacc->Kernel.dims.h;
    k_stride_x = hnacc->Kernel.stride.w;
    k_stride_y = hnacc->Kernel.stride.h;
    padding_x = hnacc->ConParams.padding.w;
    padding_y = hnacc->ConParams.padding.h;
    broadcast_num  = hnacc->Broadcast.nacc_num;
    broadcast_mode = hnacc->Broadcast.nacc_mode;
    in_fm_ch = hnacc->InFm.dims.c;
    in_fm_width = hnacc->InFm.dims.w;
    in_fm_height = hnacc->InFm.dims.h;
    out_fm_ch = hnacc->OutFm.dims.c;
    out_fm_width = hnacc->OutFm.dims.w;
    out_fm_height = hnacc->OutFm.dims.h;

    uint32_t origin_out_fm_ch = out_fm_ch;
    uint32_t origin_in_fm_ch = in_fm_ch;

    if (hnacc->Broadcast.data_in_type == 1) {
      out_fm_ch *= 2;
      in_fm_ch *= 2;
    }

    bias_mem_base = 511 - ((origin_out_fm_ch + 15) / 16);
    quant_shift_mem_base = bias_mem_base - ((origin_out_fm_ch + 15) / 16);
    quant_mult_mem_base = quant_shift_mem_base - ((origin_out_fm_ch + 15) / 16);

    switch (ops) {
      /* conv */
      case NACC_CONVOLUTION:
        in_ch_batch_size = (in_fm_ch + 63) / 64;  
        for (out_fm_split_bit = 64; out_fm_split_bit > 0; out_fm_split_bit -= 1) {
            if (in_fm_width <= out_fm_split_bit || out_fm_width <= out_fm_split_bit) {
              out_fm_split_size = 0;
              out_fm_split_width = out_fm_width;
              out_fm_split_left_width = out_fm_width;
              out_fm_split_left_len = 0;
            } else {
              out_fm_split_size = ((out_fm_width + out_fm_split_bit - 1) / out_fm_split_bit) - 1;
              out_fm_split_width = out_fm_split_bit;
              if (out_fm_width % out_fm_split_bit == 0) {
                out_fm_split_left_width = out_fm_split_bit;
              } else {
                out_fm_split_left_width = out_fm_width % out_fm_split_bit;
              }
              out_fm_split_left_len = out_fm_split_left_width * out_fm_ch;
            }

            if (out_fm_split_size == 0) {
              in_fm_split_width = in_fm_width;
              in_fm_split_left_width = in_fm_width;
            } else {
              in_fm_split_width = (out_fm_split_width - 1) * k_stride_x + k_size_x;
              in_fm_split_left_width = (out_fm_split_left_width - 1) * k_stride_x + k_size_x - padding_x;
            }

            k_one_batch_size_max_temp =  (quant_mult_mem_base - k_size_y * in_fm_split_width - out_fm_split_width) / (k_size_x * k_size_y * in_ch_batch_size + out_fm_split_width/16);
            if(broadcast_mode == 1) {
               k_one_batch_size_max = k_one_batch_size_max_temp * (broadcast_num + 1);
               k_one_batch_size = NACC_MAX_DIVISORS(origin_out_fm_ch, k_one_batch_size_max, 128 * (broadcast_num + 1));
            } else {
               k_one_batch_size_max = k_one_batch_size_max_temp;
               k_one_batch_size = NACC_MAX_DIVISORS(origin_out_fm_ch, k_one_batch_size_max, 128);
            }    

            if(broadcast_mode == 1) {
               eu_bias_start_offset = k_one_batch_size/(broadcast_num+1);
            } else {
               eu_bias_start_offset = k_one_batch_size;
            }
            if (hnacc->Broadcast.data_in_type == 1) {
              temp_res_batch_size = (eu_bias_start_offset + 7) / 8;
            } else {
              temp_res_batch_size = (eu_bias_start_offset + 15) / 16;
            }
            k_batch_size = origin_out_fm_ch / k_one_batch_size;
            if (in_fm_ch != 3) {
                if ((k_one_batch_size_max_temp < quant_mult_mem_base) && (k_one_batch_size_max_temp > 0) && (out_fm_width % out_fm_split_bit > padding_x) && (out_fm_split_width * temp_res_batch_size <= 256))
                  break;
            } else {
                if ((k_one_batch_size_max_temp < quant_mult_mem_base) && (k_one_batch_size_max_temp > 0) && (out_fm_width % out_fm_split_bit > padding_x) && (in_fm_split_width <= 20) && (out_fm_split_size > 0) && (out_fm_split_width * temp_res_batch_size <= 256))
                  break;
            }
        }

        uint32_t conv_ceil_en = out_fm_width - ((in_fm_width + 2 * padding_x - k_size_x) / k_stride_x + 1);
        if (conv_ceil_en != 0) {
           hnacc->reg->NACC_CTRL |= BIT(31);
        }

        if(broadcast_mode == 1){
          if (origin_in_fm_ch != 3) {
            in_dma_unicast_ov_offset  = in_fm_split_width * k_size_y - 1 + k_size_x*k_size_y*(eu_bias_start_offset+1)*((in_fm_ch+63)/64);
            in_dma_unicast_avg_offset = in_fm_split_width * k_size_y - 1 + k_size_x*k_size_y*eu_bias_start_offset*((in_fm_ch+63)/64);
          } else {
            in_dma_unicast_ov_offset  = in_fm_split_width * k_size_y - 1 + k_size_y*(eu_bias_start_offset+1)*((in_fm_ch+63)/64);
            in_dma_unicast_avg_offset = in_fm_split_width * k_size_y - 1 + k_size_y*eu_bias_start_offset*((in_fm_ch+63)/64);
          }
        } else {
            in_dma_unicast_ov_offset  = 0;
            in_dma_unicast_avg_offset = 0;
        } 

        // printf("eu_bias_start_offset = %d\r\n", eu_bias_start_offset);
        ifm_mem_base = 0;
        k_mem_base = in_fm_split_width * k_size_y;
        ofm_mem_base = 0;
        temp_mem_base = 0;

#if 0
        printf("out_fm_split_bit = %d k_one_batch_size_max = %d k_one_batch_size = %d k_size_y = %d in_fm_split_width = %d out_fm_split_width = %d k_size_x = %d k_size_y = %d in_ch_batch_size = %d\r\n", 
                out_fm_split_bit, k_one_batch_size_max, k_one_batch_size, k_size_y, in_fm_split_width, out_fm_split_width, k_size_x, k_size_y, in_ch_batch_size);
#endif      
        if (out_fm_split_bit == 0) {
          printf("Line[%d] Constraint: k_one_batch_size_max = %d out_fm_width = %d out_fm_split_bit = %d padding_x = %d!!\r\n", __LINE__, k_one_batch_size_max, out_fm_width, out_fm_split_bit, padding_x);
        }

        k_trans_len = k_size_x * k_size_y * origin_in_fm_ch * k_one_batch_size;
        k_trans_end_size = 1;

        if (in_fm_ch <= 64) {
          if (out_fm_split_size == 0) {
            fm_trans_len = k_size_y * in_fm_width * in_fm_ch;
            ifm_trans_end_size = 1;
          } else {
            fm_trans_len = in_fm_split_width * in_fm_ch;
            ifm_trans_end_size = 1;
          }
        } else {
          fm_trans_len = 64;
          if (out_fm_split_size == 0) {
            ifm_trans_end_size = k_size_y * in_fm_width;
          } else {
            ifm_trans_end_size = in_fm_split_width;
          }
        }

        if(broadcast_mode == 1){
           if(broadcast_num == 0){
              broadcast_over_en = 0;
           } else if (broadcast_num == 1){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1,k_one_batch_size);
           } else if (broadcast_num == 3){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x3,k_one_batch_size);
           } else if (broadcast_num == 7){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x7,k_one_batch_size);
           } else if (broadcast_num == 15){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0xf,k_one_batch_size);
           } else if (broadcast_num == 31){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1f,k_one_batch_size);
           }
           if (k_one_batch_size/(broadcast_num+1) == 0) {
             printf("Line[%d] Constraint: k_one_batch_size should be divisible by broadcast_num  k_one_batch_size = %d broadcast_num = %d!!\r\n",__LINE__, k_one_batch_size, broadcast_num+1);
           }
        }else if(broadcast_mode == 2){
           if(broadcast_num == 0){
              broadcast_over_en = 0;
           } else if (broadcast_num == 1){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1,out_fm_height);
           } else if (broadcast_num == 3){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x3,out_fm_height);
           } else if (broadcast_num == 7){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x7,out_fm_height);
           } else if (broadcast_num == 15){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0xf,out_fm_height);
           } else if (broadcast_num == 31){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1f,out_fm_height);
           }
          //  if (out_fm_height/(broadcast_num+1) == 0) {
          //    printf("Line[%d] Constraint: out_fm_height should be divisible by broadcast_num  out_fm_height = %d broadcast_num = %d!!\r\n", __LINE__, out_fm_height, broadcast_num+1);
          //  }
        }else{
             broadcast_over_en = 0;
        }
  
        if(broadcast_mode == 2){
            out_fm_split_ov_height  = ((out_fm_height+broadcast_num)/(broadcast_num +1));
            out_fm_split_avg_height = (out_fm_height/(broadcast_num +1));
        }else{
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        } 
  
        if((out_fm_split_ov_height*k_stride_y) >= padding_y){
            in_fm_start_split_h_offset = in_fm_ch*((out_fm_split_ov_height*k_stride_y)-padding_y)*in_fm_width;
        }else{
            in_fm_start_split_h_offset = 0;
        }
        in_fm_mid_split_h_ov_offset  = in_fm_ch*(out_fm_split_ov_height*k_stride_y)*in_fm_width;
        in_fm_mid_split_h_avg_offset = in_fm_ch*(out_fm_split_avg_height*k_stride_y)*in_fm_width;
        out_fm_start_split_h_offset  = out_fm_ch*out_fm_split_ov_height*out_fm_width;
        out_fm_mid_split_h_offset    = out_fm_ch*out_fm_split_avg_height*out_fm_width;
  
       if (k_one_batch_size == origin_out_fm_ch && eu_bias_start_offset % 16 == 0) {
            ofm_trans_end_size = 1;
            dma_out_trans_len = out_fm_split_width * out_fm_ch;
        } else {
            if (out_fm_split_size == 0) {
            ofm_trans_end_size = out_fm_width;
            } else {
              ofm_trans_end_size = out_fm_split_width;
            }
            if (broadcast_mode == 1 && eu_bias_start_offset % 16 != 0) {
              if (hnacc->Broadcast.data_in_type == 1) {
                dma_out_trans_len = eu_bias_start_offset * 2;
              } else {
                dma_out_trans_len = eu_bias_start_offset;
              }
            } else {
              if (hnacc->Broadcast.data_in_type == 1) {
                dma_out_trans_len = k_one_batch_size * 2;
              } else {
                dma_out_trans_len = k_one_batch_size;
              }
            }
        }

        fm_trans_offset = in_fm_ch;
        k_trans_offset = origin_in_fm_ch * k_one_batch_size;

        in_dma_offset = in_fm_ch * k_stride_y * in_fm_width;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        out_dma_offset = out_fm_ch * out_fm_width;

        in_fm_start_split_w_offset =  in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x) - padding_x);
        in_fm_mid_split_w_offset = in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x));
        if (in_fm_ch <= 64) {
            in_fm_split_left_len = in_fm_ch * in_fm_split_left_width;
        } else {
            in_fm_split_left_len = 64;
        }
        /* NACC memory base configuration */

      break;
      /* depthwise conv */
      case NACC_DEPTHWISE_CONV:
        k_one_batch_size = out_fm_ch / in_fm_ch; 
        in_ch_batch_size = (in_fm_ch + 63) / 64;  
        dw_ch_mult = NACC_MAX_SQRT(k_one_batch_size);
        if (dw_ch_mult > 3) {
          printf("Line[%d] Constraint: dw_ch_mult must be <=3!!\r\n", __LINE__);
        }

        for (out_fm_split_bit = 64; out_fm_split_bit > 0; out_fm_split_bit -= 1) {    
           if (in_fm_width <= out_fm_split_bit || out_fm_width <= out_fm_split_bit) {
             out_fm_split_size = 0;
             out_fm_split_width = out_fm_width;
             out_fm_split_left_width = out_fm_width;
           } else {
             out_fm_split_size = ((out_fm_width + out_fm_split_bit - 1) / out_fm_split_bit) - 1;
             out_fm_split_width = out_fm_split_bit;
             if (out_fm_width % out_fm_split_bit == 0) {
               out_fm_split_left_width = out_fm_split_bit;
             } else {
               out_fm_split_left_width = out_fm_width % out_fm_split_bit;
             }
           }
           if (out_fm_split_size == 0) {
             in_fm_split_width = in_fm_width;
             in_fm_split_left_width = in_fm_width;
           } else {
             in_fm_split_width = (out_fm_split_width - 1) * k_stride_x + k_size_x;
             in_fm_split_left_width = (out_fm_split_left_width - 1) * k_stride_x + k_size_x - padding_x;
           }
            if ((k_size_y * in_fm_split_width + k_size_x * k_size_y * k_one_batch_size * in_ch_batch_size + out_fm_split_width * k_one_batch_size < quant_mult_mem_base) && (out_fm_width%out_fm_split_bit > padding_x))
              break;
        }

        if (out_fm_split_bit == 0) {
          printf("Line[%d] Constraint: memory overflow!!\r\n", __LINE__);
        }
        uint32_t conv_ceil_en1 = out_fm_width - ((in_fm_width + 2 * padding_x - k_size_x) / k_stride_x + 1);
        if (conv_ceil_en1 != 0) {
            hnacc->reg->NACC_CTRL |= BIT(31);
        }

        if (out_fm_ch == 64 && k_one_batch_size == 1) {
            dma_out_trans_len = out_fm_split_width * out_fm_ch;
        } else {
            dma_out_trans_len = out_fm_ch;
        }

        if (out_fm_ch == 64 && k_one_batch_size == 1) {
            ofm_trans_end_size = 1;
        } else {
            ofm_trans_end_size = out_fm_split_width;
        }

        k_batch_size = 1;
        k_trans_len = k_size_x * k_size_y * origin_in_fm_ch * k_one_batch_size;
        if (in_fm_ch <= 64) {
          if (out_fm_split_size == 0) {
            fm_trans_len = k_size_y * in_fm_width * in_fm_ch;
            ifm_trans_end_size = 1;
          } else {
            fm_trans_len = in_fm_split_width * in_fm_ch;
            ifm_trans_end_size = 1;
          }
        } else {
          if (out_fm_split_size == 0) {
            ifm_trans_end_size = k_size_y * in_fm_width;
          } else {
            ifm_trans_end_size = in_fm_split_width;
          }
            fm_trans_len = 64;
        }

        if (out_fm_split_size == 0) {
            out_fm_split_len = 0;
            out_fm_split_left_len = 0;
        } else {
            out_fm_split_len = out_fm_split_width * out_fm_ch;
            out_fm_split_left_len = out_fm_split_left_width * out_fm_ch;
        }

        k_trans_end_size = 1;

        fm_trans_offset = in_fm_ch;
        k_trans_offset = origin_in_fm_ch * k_one_batch_size;
        in_dma_offset = in_fm_ch * k_stride_y * in_fm_width;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        out_dma_offset = out_fm_ch * out_fm_width;

        in_fm_start_split_w_offset =  in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x) - padding_x);
        in_fm_mid_split_w_offset = in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x));
        in_fm_split_left_len = in_fm_ch * in_fm_split_left_width;

        /* NACC memory base configuration */
        ifm_mem_base = 0;
        k_mem_base = k_size_y * in_fm_split_width;
        ofm_mem_base = 0;
        temp_mem_base = ofm_mem_base;

        if(broadcast_mode == 2){
           if(broadcast_num == 0){
              broadcast_over_en = 0;
           } else if (broadcast_num == 1){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1,out_fm_height);
           } else if (broadcast_num == 3){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x3,out_fm_height);
           } else if (broadcast_num == 7){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x7,out_fm_height);
           } else if (broadcast_num == 15){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0xf,out_fm_height);
           } else if (broadcast_num == 31){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1f,out_fm_height);
           }
            if (out_fm_height/(broadcast_num+1) == 0) {
             printf("Line[%d] Constraint: out_fm_height should be divisible by broadcast_num  out_fm_height = %d broadcast_num = %d!!\r\n", __LINE__, out_fm_height, broadcast_num+1);
           }
        }else{
             broadcast_over_en = 0;
             broadcast_num = 0;
        }
  
        in_dma_unicast_ov_offset  = 0;
        in_dma_unicast_avg_offset = 0;
        eu_bias_start_offset      = 0;
  
        if(broadcast_mode == 2){
            out_fm_split_ov_height  = ((out_fm_height+broadcast_num)/(broadcast_num +1));
            out_fm_split_avg_height = (out_fm_height/(broadcast_num +1));
        }else{
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        } 
  
        if((out_fm_split_ov_height*k_stride_y) >= padding_y){
            in_fm_start_split_h_offset = in_fm_ch*((out_fm_split_ov_height*k_stride_y)-padding_y)*in_fm_width;
        }else{
            in_fm_start_split_h_offset = 0;
        }
        in_fm_mid_split_h_ov_offset  = in_fm_ch*(out_fm_split_ov_height*k_stride_y)*in_fm_width;
        in_fm_mid_split_h_avg_offset = in_fm_ch*(out_fm_split_avg_height*k_stride_y)*in_fm_width;
        out_fm_start_split_h_offset  = out_fm_ch*out_fm_split_ov_height*out_fm_width;
        out_fm_mid_split_h_offset    = out_fm_ch*out_fm_split_avg_height*out_fm_width;
  
      break;
      /* conv RGB */
      case NACC_CONVOLUTION_RGB:
        if (in_fm_ch != 3 ) {
           printf("Line[%d] Constraint: RGB in_fm_ch(%d) should be 3 !!\r\n", __LINE__, in_fm_ch);
        }

        uint32_t matrix_a_xsize = k_size_x * k_size_y * in_fm_ch;
        uint32_t matrix_a_ysize = out_fm_width * out_fm_height;
        uint32_t matrix_b_xsize = out_fm_ch;
        uint32_t matrix_b_ysize = k_size_x * k_size_y * in_fm_ch;

        val = NACC_REG_NACC_MATRIX_A_MATRIX_A_XSIZE(matrix_a_xsize) |
              NACC_REG_NACC_MATRIX_A_MATRIX_A_YSIZE(matrix_a_ysize);
        hnacc->reg->NACC_MATRIX_A = val;
        val = NACC_REG_NACC_MATRIX_B_MATRIX_B_XSIZE(matrix_b_xsize) |
              NACC_REG_NACC_MATRIX_B_MATRIX_B_YSIZE(matrix_b_ysize);
        hnacc->reg->NACC_MATRIX_B = val;

        /* NACC memory base configuration */
        ifm_mem_base = 0;
        k_mem_base = out_fm_width;
        k_one_batch_size_max = (quant_mult_mem_base - k_mem_base)/((matrix_b_ysize+15)/16);
        if ((k_one_batch_size_max > quant_mult_mem_base) || (k_one_batch_size_max == 0)) {
          printf("Line[%d] Constraint: memory overflow rgb!!\r\n", __LINE__);
        }

        k_one_batch_size = NACC_MAX_DIVISORS(out_fm_ch,k_one_batch_size_max,128);
        k_batch_size = out_fm_ch / k_one_batch_size;
        ofm_mem_base = 0;
        temp_mem_base = ofm_mem_base;

        out_fm_split_bit = 64;
        if (in_fm_width <= out_fm_split_bit || out_fm_width <= out_fm_split_bit) {
          out_fm_split_size = 0;
          out_fm_split_width = out_fm_width;
          out_fm_split_left_width = out_fm_width;
          out_fm_split_len = 0;
          out_fm_split_left_len = 0;
        } else {
          out_fm_split_size = ((out_fm_width + out_fm_split_bit - 1) / out_fm_split_bit) - 1;
          out_fm_split_width = out_fm_split_bit;
          if (out_fm_width % out_fm_split_bit == 0) {
            out_fm_split_left_width = out_fm_split_bit;
          } else {
            out_fm_split_left_width = out_fm_width % out_fm_split_bit;
        }
          out_fm_split_len = k_size_x * k_size_y * in_fm_ch * out_fm_split_width;
          out_fm_split_left_len = k_size_x * k_size_y * in_fm_ch * out_fm_split_left_width;
        }

        if (out_fm_split_size == 0) {
          in_fm_split_width = in_fm_width;
          in_fm_split_left_width = in_fm_width;
        } else {
          in_fm_split_width = (out_fm_split_width - 1) * k_stride_x + k_size_x;
          in_fm_split_left_width = (out_fm_split_left_width - 1) * k_stride_x + k_size_x - padding_x;
        }

        k_trans_end_size = k_one_batch_size;
        ifm_trans_end_size = out_fm_width;
        k_trans_len = k_size_x * k_size_y * in_fm_ch * k_one_batch_size;
        fm_trans_len = k_size_x * k_size_y * in_fm_ch * out_fm_width;

        ofm_trans_end_size = out_fm_width;
        dma_out_trans_len = k_one_batch_size;

        fm_trans_offset = k_size_x * k_size_y * in_fm_ch;
        k_trans_offset = k_size_x * k_size_y * in_fm_ch;
        in_dma_offset = (k_size_x * k_size_y * in_fm_ch) % 16;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        out_dma_offset = out_fm_ch * out_fm_width;

        in_fm_start_split_w_offset =  in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x) - padding_x);
        in_fm_mid_split_w_offset = in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x));
        in_fm_split_left_len = in_fm_ch * in_fm_split_left_width;

        in_ch_batch_size = (matrix_a_xsize + 15) / 16;  

        if (hnacc->Broadcast.data_in_type == 1) {
          temp_res_batch_size = (k_one_batch_size + 7) / 8;
        } else {
          temp_res_batch_size = (k_one_batch_size + 15) / 16;
        }

        if(broadcast_mode == 2){
           if(broadcast_num == 0){
              broadcast_over_en = 0;
           } else if (broadcast_num == 1){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1,out_fm_height);
           } else if (broadcast_num == 3){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x3,out_fm_height);
           } else if (broadcast_num == 7){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x7,out_fm_height);
           } else if (broadcast_num == 15){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0xf,out_fm_height);
           } else if (broadcast_num == 31){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1f,out_fm_height);
           }
            if (out_fm_height/(broadcast_num+1) == 0) {
             printf("Line[%d] Constraint: out_fm_height should be divisible by broadcast_num  out_fm_height = %d broadcast_num = %d!!\r\n", __LINE__, out_fm_height, broadcast_num+1);
           }
        }else{
             broadcast_over_en = 0;
             broadcast_num = 0;
        }
  
        in_dma_unicast_ov_offset  = 0;
        in_dma_unicast_avg_offset = 0;
        eu_bias_start_offset      = 0;
  
        if(broadcast_mode == 2){
            out_fm_split_ov_height  = ((out_fm_height+broadcast_num)/(broadcast_num +1));
            out_fm_split_avg_height = (out_fm_height/(broadcast_num +1));
        }else{
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        } 
  
        in_fm_start_split_h_offset  = matrix_a_xsize*out_fm_split_ov_height*out_fm_width;
        in_fm_mid_split_h_ov_offset = matrix_a_xsize*out_fm_split_ov_height*out_fm_width;
        in_fm_mid_split_h_avg_offset= matrix_a_xsize*out_fm_split_avg_height*out_fm_width;
        out_fm_start_split_h_offset = matrix_b_xsize*out_fm_split_ov_height*out_fm_width;
        out_fm_mid_split_h_offset   = matrix_b_xsize*out_fm_split_avg_height*out_fm_width;

      break;
      /* pool */
      case NACC_POOLING_MAX:
      case NACC_POOLING_AVG:
        k_one_batch_size = 1;
        k_batch_size = 1;
        if (out_fm_ch != in_fm_ch) {
            printf("Line[%d] Constraint: pooling out_fm_ch(%d) should equal in_fm_ch(%d)!!\r\n",__LINE__, out_fm_ch, in_fm_ch);
        }
        if (in_fm_ch == 64) {
            ofm_trans_end_size = 1;
            dma_out_trans_len = out_fm_width * in_fm_ch;
        } else {
            ofm_trans_end_size = out_fm_width;
            dma_out_trans_len = in_fm_ch;
        }
        if (in_fm_ch <= 64) {
            fm_trans_len = k_size_y * in_fm_width * in_fm_ch;
        } else {
            fm_trans_len = 64;
        }
        in_ch_batch_size = (in_fm_ch + 63) / 64;  
        fm_trans_offset = in_fm_ch;
        out_dma_offset = out_fm_ch * out_fm_width;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        in_dma_offset = in_fm_ch * k_stride_y * in_fm_width;
        if (in_fm_ch <= 64) {
            ifm_trans_end_size = 1;
        } else {
            ifm_trans_end_size = k_size_y * in_fm_width;
        }
        in_fm_split_width = in_fm_width;
        in_fm_split_left_width = in_fm_width;      
        out_fm_split_size = 0;
        out_fm_split_left_width = out_fm_width;   
        out_fm_split_width = out_fm_width; 

        /* NACC memory base configuration */
        ifm_mem_base = 0;
        k_mem_base = k_size_y * in_fm_width;
        ofm_mem_base = 0;
        temp_mem_base = ofm_mem_base;
        bias_mem_base = 511;
        quant_shift_mem_base = bias_mem_base;
        quant_mult_mem_base = quant_shift_mem_base;
        if (k_mem_base > quant_mult_mem_base) {
          printf("Line[%d] Constraint: memory overflow!! ofm_mem_base(%d) > quant_mult_mem_base(%d)\r\n", __LINE__, ofm_mem_base, quant_mult_mem_base);
        }

        if(broadcast_mode == 2){
           if(broadcast_num == 0){
              broadcast_over_en = 0;
           } else if (broadcast_num == 1){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1,out_fm_height);
           } else if (broadcast_num == 3){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x3,out_fm_height);
           } else if (broadcast_num == 7){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x7,out_fm_height);
           } else if (broadcast_num == 15){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0xf,out_fm_height);
           } else if (broadcast_num == 31){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1f,out_fm_height);
           }
            if (out_fm_height/(broadcast_num+1) == 0) {
             printf("Line[%d] Constraint: out_fm_height should be divisible by broadcast_num  out_fm_height = %d broadcast_num = %d!!\r\n", __LINE__, out_fm_height, broadcast_num+1);
           }
        }else{
             broadcast_over_en = 0;
             broadcast_num = 0;
        }
  
        in_dma_unicast_ov_offset  = 0;
        in_dma_unicast_avg_offset = 0;
        eu_bias_start_offset      = 0;
  
        if(broadcast_mode == 2){
            out_fm_split_ov_height  = ((out_fm_height+broadcast_num)/(broadcast_num +1));
            out_fm_split_avg_height = (out_fm_height/(broadcast_num +1));
        }else{
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        } 
  
        if((out_fm_split_ov_height*k_stride_y) >= padding_y){
            in_fm_start_split_h_offset = in_fm_ch*((out_fm_split_ov_height*k_stride_y)-padding_y)*in_fm_width;
        }else{
            in_fm_start_split_h_offset = 0;
        }
        in_fm_mid_split_h_ov_offset  = in_fm_ch*(out_fm_split_ov_height*k_stride_y)*in_fm_width;
        in_fm_mid_split_h_avg_offset = in_fm_ch*(out_fm_split_avg_height*k_stride_y)*in_fm_width;
        out_fm_start_split_h_offset  = out_fm_ch*out_fm_split_ov_height*out_fm_width;
        out_fm_mid_split_h_offset    = out_fm_ch*out_fm_split_avg_height*out_fm_width;
  
      break;
      /* fully connect */
      case NACC_FULLYCONNECT:
        in_fm_split_width = in_fm_width;
        in_fm_split_left_width = in_fm_width;
        out_fm_split_size = 0;
        out_fm_split_left_width = out_fm_width;   
        out_fm_split_width = out_fm_width;       
        
        full_ker_size = in_fm_width*((in_fm_ch+63)/64) - 1;
        val = NACC_REG_NACC_FULL_CONV_PARA_FULL_KER_SIZE(full_ker_size) |
              NACC_REG_NACC_FULL_CONV_PARA_BIAS_SHIFT(0) |
              NACC_REG_NACC_FULL_CONV_PARA_OUT_SHIFT(0);
        hnacc->reg->NACC_FULL_CONV_PARA = val;
  
        k_trans_len = in_fm_width*origin_in_fm_ch;
        fm_trans_len = in_fm_width*in_fm_ch;
  
        bias_mem_base = 511-(origin_out_fm_ch+15)/16;
        quant_shift_mem_base = bias_mem_base;
        quant_mult_mem_base = quant_shift_mem_base;
        k_one_batch_size_max = ((quant_mult_mem_base - out_fm_width*4)/(in_fm_width*((in_fm_ch+63)/64))-1); 
        if ((k_one_batch_size_max > quant_mult_mem_base) || (k_one_batch_size_max == 0)) {
          printf("Line[%d] Constraint: memory overflow k_one_batch_size_max = %d out_fm_width = %d in_fm_width = %d!!\r\n", __LINE__, k_one_batch_size_max, out_fm_width, in_fm_width);
        }
        if(broadcast_mode == 1) {
            k_one_batch_size_max *= (broadcast_num + 1);
            k_one_batch_size = NACC_MAX_DIVISORS(out_fm_ch,k_one_batch_size_max, 128 * (broadcast_num + 1)); 
        } else {
            k_one_batch_size = NACC_MAX_DIVISORS(out_fm_ch,k_one_batch_size_max, 128); 
        }

        k_batch_size = origin_out_fm_ch/k_one_batch_size;

        k_trans_end_size = k_one_batch_size;
        ifm_trans_end_size = 1;
        ofm_trans_end_size = 1;
  
        k_trans_offset = in_fm_width*in_fm_height*origin_in_fm_ch;
        if (in_fm_ch%64 == 0) {
            fm_trans_offset = 64;
        } else {
            fm_trans_offset = in_fm_ch & 0x3f;
        }

        in_dma_offset = in_fm_ch*in_fm_width;
        out_dma_offset = 0;

        if (hnacc->Broadcast.data_in_type == 1) {
          temp_res_batch_size = (k_one_batch_size + 7) / 8;
        } else {
          temp_res_batch_size = (k_one_batch_size + 15) / 16;
        }
        in_ch_batch_size = 1;

        if(broadcast_mode == 1){
           if(broadcast_num == 0){
              broadcast_over_en = 0;
           } else if (broadcast_num == 1){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1,k_one_batch_size);
           } else if (broadcast_num == 3){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x3,k_one_batch_size);
           } else if (broadcast_num == 7){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x7,k_one_batch_size);
           } else if (broadcast_num == 15){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0xf,k_one_batch_size);
           } else if (broadcast_num == 31){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1f,k_one_batch_size);
           }
           if (k_one_batch_size/(broadcast_num+1) == 0) {
             printf("Line[%d] Constraint: k_one_batch_size should be divisible by broadcast_num  k_one_batch_size = %d broadcast_num = %d!!\r\n", __LINE__, k_one_batch_size, broadcast_num+1);
           }
        }else{
             broadcast_over_en = 0;
        }

        ifm_mem_base = 0;
        k_mem_base    = in_fm_width*((in_fm_ch+63)/64);
        ofm_mem_base  = 0;
        temp_mem_base = ofm_mem_base;
        if (broadcast_mode == 0) {
           eu_bias_start_offset = k_one_batch_size;
        } else {
           eu_bias_start_offset = k_one_batch_size/(broadcast_num+1);
        }

        in_dma_unicast_ov_offset  = k_mem_base -1 + (full_ker_size+1)*(eu_bias_start_offset+1);
        in_dma_unicast_avg_offset = k_mem_base -1 + (full_ker_size+1)*eu_bias_start_offset;

        out_fm_split_ov_height  = out_fm_height; 

        out_fm_split_ov_height  = out_fm_height;
        out_fm_split_avg_height = out_fm_height;
  
        in_fm_start_split_h_offset   = 0;
        in_fm_mid_split_h_ov_offset  = 0;
        in_fm_mid_split_h_avg_offset = 0;
        out_fm_start_split_h_offset  = 0;
        out_fm_mid_split_h_offset    = 0;
  
        dma_out_trans_len = eu_bias_start_offset;

      break;
      case NACC_ELEMENT_ADD:
      case NACC_ELEMENT_MUL:
        for (out_fm_split_bit = 250; out_fm_split_bit > 0; out_fm_split_bit -= 1) {
            if (in_fm_width <= out_fm_split_bit  || out_fm_width <= out_fm_split_bit) {
              out_fm_split_size = 0;
              out_fm_split_width = out_fm_width;
              out_fm_split_left_width = out_fm_width;
              out_fm_split_len   = 0;
            } else {
              out_fm_split_size = ((out_fm_width + out_fm_split_bit - 1) / out_fm_split_bit) - 1;
              out_fm_split_width = out_fm_split_bit;
              if (out_fm_width % out_fm_split_bit == 0) {
                out_fm_split_left_width = out_fm_split_bit;
              } else {
                out_fm_split_left_width = out_fm_width % out_fm_split_bit;
              }
              out_fm_split_len = out_fm_split_width*out_fm_ch;
            }
            out_fm_split_left_len = out_fm_split_left_width*out_fm_ch;
            if(out_fm_split_size == 0){
              in_fm_split_width = in_fm_width;
              in_fm_split_left_width = in_fm_width;
            }else{
              in_fm_split_width = out_fm_split_width;
              in_fm_split_left_width = out_fm_split_left_width ;
            }         
            ifm_mem_base = 0;
            k_mem_base = in_fm_split_width;
            ofm_mem_base = 0;
            temp_mem_base = ofm_mem_base;
            bias_mem_base = 511;
            quant_shift_mem_base = bias_mem_base;
            quant_mult_mem_base = quant_shift_mem_base;
            if (k_mem_base < quant_mult_mem_base)
               break;
            }
            if (k_mem_base > quant_mult_mem_base) {
               printf("Line[%d] Constraint: memory overflow!!\r\n", __LINE__);
            }
      if(broadcast_mode == 2){
           if(broadcast_num == 0){
              broadcast_over_en = 0;
           } else if (broadcast_num == 1){

              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1,out_fm_height);
           } else if (broadcast_num == 3){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x3,out_fm_height);
           } else if (broadcast_num == 7){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x7,out_fm_height);
           } else if (broadcast_num == 15){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0xf,out_fm_height);
           } else if (broadcast_num == 31){
              broadcast_over_en = NACC_BROADCAST_OVER_EN(0x1f,out_fm_height);
           }
           if (out_fm_height/(broadcast_num+1) == 0) {
             printf("Line[%d] Constraint: out_fm_height should be divisible by broadcast_num  out_fm_height = %d broadcast_num = %d!!\r\n", __LINE__, out_fm_height, broadcast_num+1);
           }
        }else{
             broadcast_over_en = 0;
             broadcast_num = 0;
        }
  
        in_dma_unicast_ov_offset  = 0;
        in_dma_unicast_avg_offset = 0;
        eu_bias_start_offset      = 0;
  
        if(broadcast_mode == 2){
            out_fm_split_ov_height  = ((out_fm_height+broadcast_num)/(broadcast_num +1));
            out_fm_split_avg_height = (out_fm_height/(broadcast_num +1));
        }else{
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        }

        in_fm_start_split_h_offset  = in_fm_ch*out_fm_split_ov_height*in_fm_width;
        in_fm_mid_split_h_ov_offset = in_fm_ch*out_fm_split_ov_height*in_fm_width;
        in_fm_mid_split_h_avg_offset= in_fm_ch*out_fm_split_avg_height*in_fm_width;
        out_fm_start_split_h_offset = out_fm_ch*out_fm_split_ov_height*out_fm_width;
        out_fm_mid_split_h_offset   = out_fm_ch*out_fm_split_avg_height*out_fm_width;

        if(in_fm_ch <= 64){
           k_trans_end_size = 1;
           ifm_trans_end_size = 1;
           k_trans_len = in_fm_split_width*in_fm_ch;
           fm_trans_len = in_fm_split_width*in_fm_ch;
           in_fm_split_left_len  = in_fm_ch*in_fm_split_left_width;
        }else{
           k_trans_end_size = in_fm_split_width;
           ifm_trans_end_size = in_fm_split_width;
           k_trans_len = 64;
           fm_trans_len = 64;
           in_fm_split_left_len  = 64;
        }
        // broadcast

        int32_t element_broadcast_mode = hnacc->ConParams.element.element_broadcast_mode;
        if (element_broadcast_mode != 0) {
            hnacc->reg->NACC_CTRL |= BIT(28);
            if (element_broadcast_mode == 4) {
                hnacc->reg->NACC_BROADCAST_CTRL |= NACC_REG_NACC_ELEMENTWISE_BROADCAST_MODE(3);
            } else if (element_broadcast_mode == 1) { // Broadcast ch
                hnacc->reg->NACC_BROADCAST_CTRL |= NACC_REG_NACC_ELEMENTWISE_BROADCAST_MODE(0);
            } else if (element_broadcast_mode == 2) { // broadcast w_ch
                hnacc->reg->NACC_BROADCAST_CTRL |= NACC_REG_NACC_ELEMENTWISE_BROADCAST_MODE(1);
            } else if (element_broadcast_mode == 3) { // broadcast h_ch
                hnacc->reg->NACC_BROADCAST_CTRL |= NACC_REG_NACC_ELEMENTWISE_BROADCAST_MODE(2);
            }

          if (element_broadcast_mode == 1 || element_broadcast_mode == 2 || element_broadcast_mode == 4) {
            in_fm_start_split_h_offset  = 0;
            in_fm_mid_split_h_ov_offset = 0;
            in_fm_mid_split_h_avg_offset= 0;
          }

           if (element_broadcast_mode == 1 || element_broadcast_mode == 4) {
              k_trans_end_size = 1;
              k_trans_len = in_fm_ch;
           } else if (element_broadcast_mode == 3) {
              k_trans_end_size = 1;
              k_trans_len = 64;
           } else if (element_broadcast_mode == 6) {
              k_trans_len = 1;
           } else if (element_broadcast_mode == 5 || element_broadcast_mode == 5) {
              if (in_fm_ch <= 64) {
                k_trans_end_size = 1;
                k_trans_len = in_fm_split_width;
              } else {
                k_trans_end_size = in_fm_split_width;
                k_trans_len = 1;
              }
           }
        }
  
        k_trans_offset = in_fm_ch;
        fm_trans_offset = in_fm_ch;
  
        if(out_fm_ch == 64){
          ofm_trans_end_size = 1;
          dma_out_trans_len = out_fm_split_width*64;
        }else{
          ofm_trans_end_size = out_fm_split_width;
          dma_out_trans_len = 64;
        }

        in_dma_offset = in_fm_ch*in_fm_width;
        out_dma_offset = out_fm_ch*out_fm_width;
        dma_in_row_offset = in_fm_ch*in_fm_width;
        in_fm_start_split_w_offset = in_fm_ch*in_fm_split_width;
        in_fm_mid_split_w_offset = in_fm_ch*in_fm_split_width;

        k_one_batch_size = 1;
        temp_res_batch_size = 1; 
        in_ch_batch_size = (in_fm_ch+63)/64;
        k_batch_size = 1;

      break;
      /* mat mult */
      case NACC_MAT_MULT:
      break;
      
    }

    val = NACC_REG_NACC_CONV_K_TRANS_LEN_K_TRANS_LEN(k_trans_len);
    hnacc->reg->NACC_CONV_K_TRANS_LEN = val;

    val = NACC_REG_NACC_CONV_FM_TRANS_LEN_FM_TRANS_LEN(fm_trans_len);
    hnacc->reg->NACC_CONV_FM_TRANS_LEN = val;

    val = NACC_REG_NACC_DMA_OUT_TRANS_LEN_DMA_OUT_TRANS_LEN(dma_out_trans_len);
    hnacc->reg->NACC_DMA_OUT_TRANS_LEN = val;

    val = NACC_REG_NACC_DMA_OFFSET_IN_DMA_OFFSET(in_dma_offset);
    hnacc->reg->NACC_DMA_OFFSET = val;

    val = NACC_REG_NACC_DMA_OFFSET2_OUT_DMA_OFFSET(out_dma_offset);
    hnacc->reg->NACC_DMA_OFFSET2 = val;

    val = NACC_REG_NACC_DMA_OFFSET1_IN_DMA_ROW_OFFSET(dma_in_row_offset);
    hnacc->reg->NACC_DMA_OFFSET1 = val;

    val = NACC_REG_NACC_DMA_PARA1_IFM_TRANS_END_SIZE(ifm_trans_end_size) |
          NACC_REG_NACC_DMA_PARA1_K_TRANS_END_SIZE(k_trans_end_size);
    hnacc->reg->NACC_DMA_PARA1 = val;

    val = NACC_REG_NACC_DMA_PARA2_FM_TRANS_OFFSET(fm_trans_offset);
    hnacc->reg->NACC_DMA_PARA2 = val;

    val = NACC_REG_NACC_DMA_PARA4_K_TRANS_OFFSET(k_trans_offset);
    hnacc->reg->NACC_DMA_PARA4 = val;

    val = NACC_REG_NACC_DMA_PARA3_OFM_TRANS_END_SIZE(ofm_trans_end_size) |
          NACC_REG_NACC_DMA_PARA3_DW_CH_MULT(dw_ch_mult);
    hnacc->reg->NACC_DMA_PARA3 = val;

    val = NACC_REG_NACC_BATCH_SIZE_IN_CH_BATCH_SIZE(in_ch_batch_size) |
          NACC_REG_NACC_BATCH_SIZE_K_ONE_BATCH_SIZE(k_one_batch_size) |
          NACC_REG_NACC_BATCH_SIZE_TEMP_RES_BATCH_SIZE(temp_res_batch_size);

    hnacc->reg->NACC_BATCH_SIZE = val;

    /* NACC memory base configuration */
    val = NACC_REG_NACC_MEM_RANGE_IFM_MEM_BASE(ifm_mem_base) |
          NACC_REG_NACC_MEM_RANGE_K_MEM_BASE(k_mem_base) |
          NACC_REG_NACC_MEM_RANGE_OFM_MEM_BASE(ofm_mem_base) |
          NACC_REG_NACC_BATCH_SIZE_K_BATCH_SIZE(k_batch_size);
    hnacc->reg->NACC_MEM_RANGE = val;
    val = NACC_REG_NACC_PARA_MEM_RANGE_QUANT_MULT_MEM_BASE(quant_mult_mem_base) |
          NACC_REG_NACC_PARA_MEM_RANGE_QUANT_SHIFT_MEM_BASE(quant_shift_mem_base) |
          NACC_REG_NACC_PARA_MEM_RANGE_BIAS_MEM_BASE(bias_mem_base);
    hnacc->reg->NACC_PARA_MEM_RANGE = val;

    val = NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_WIDTH(in_fm_split_width) |
          NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_WIDTH(in_fm_split_left_width) |
          NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_LEN(in_fm_split_left_len);
    hnacc->reg->NACC_IN_FM_SPLIT = val;

    val = NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET_IN_FM_START_SPLIT_W_OFFSET(in_fm_start_split_w_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_W_OFFSET = val;

    val = NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET1_IN_FM_MID_SPLIT_W_OFFSET(in_fm_mid_split_w_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_W_OFFSET1 = val;

    val = NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_SIZE(out_fm_split_size) |
          NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_WIDTH(out_fm_split_width) |
          NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_LEFT_WIDTH(out_fm_split_left_width);
    hnacc->reg->NACC_OUT_FM_SPLIT = val;

    val = NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEN(out_fm_split_len) |
          NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEFT_LEN(out_fm_split_left_len);
    hnacc->reg->NACC_OUT_FM_SPLIT_LEN = val;

    val = NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_OV_OFFSET (in_dma_unicast_ov_offset)  |
          NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_AVG_OFFSET(in_dma_unicast_avg_offset) |
          NACC_REG_NACC_BROADCAST_DMA_EU_BIAS_START_OFFSET(eu_bias_start_offset);
    hnacc->reg->NACC_BROADCAST_DMA = val; 
    val = NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE(broadcast_mode) |
          NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_NUM(broadcast_num);
    hnacc->reg->NACC_BROADCAST_CTRL |= val; 
    val = NACC_REG_NACC_BROADCAST_CTRL1_BROADCAST_OVER_EN (broadcast_over_en);
    hnacc->reg->NACC_BROADCAST_CTRL1 = val; 
    val = NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_OV_HEIGHT  (out_fm_split_ov_height) |
          NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_AVG_HEIGHT (out_fm_split_avg_height);
    hnacc->reg->NACC_BROADCAST_SPLIT = val;       
    val = NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET_IN_FM_START_SPLIT_H_OFFSET(in_fm_start_split_h_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_H_OFFSET = val;   
    val = NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET1_IN_FM_MID_SPLIT_H_OV_OFFSET(in_fm_mid_split_h_ov_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_H_OFFSET1 = val; 
    val = NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET2_IN_FM_MID_SPLIT_H_AVG_OFFSET(in_fm_mid_split_h_avg_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_H_OFFSET2 = val;      
    val = NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET_OUT_FM_START_SPLIT_H_OFFSET(out_fm_start_split_h_offset);
    hnacc->reg->NACC_OUT_FM_SPLIT_H_OFFSET = val; 
    val = NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET1_OUT_FM_MID_SPLIT_H_OFFSET(out_fm_mid_split_h_offset);
    hnacc->reg->NACC_OUT_FM_SPLIT_H_OFFSET1 = val; 

}

/**
  * \brief  Set the starting address of Bias data
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  addr the starting address of Bias data
  */
void NACC_SetBiasStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr)
{
    hnacc->reg->NACC_BIAS_DMA_ADDR = ADDR32(addr);
}

/**
  * \brief  Bias Configuration
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_BiasConfig(NACC_HandleTypeDef *hnacc)
{
    // printf("ops = %d hnacc->Bias.bias_en = %d\r\n", hnacc->FcnOps, hnacc->Bias.bias_en);
    if (hnacc->Bias.bias_en == NACC_CTRL_BIAS_DISABLE) {
        return;
    }

    NACC_SetBiasStartAddr(hnacc, hnacc->Bias.addr);
    hnacc->reg->NACC_CTRL |= NACC_CTRL_BIAS_ENABLE;
}

/**
  * \brief  Quant params Configuration
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_QuantConfig(NACC_HandleTypeDef *hnacc)
{
    if (hnacc->QuantParams.quant_en == NACC_CTRL_QUANT_DISABLE) {
        return;
    }

    hnacc->reg->NACC_QUANT_MUL_DMA_ADDR = ADDR32(hnacc->QuantParams.mult_addr);
    hnacc->reg->NACC_QUANT_SHIFT_DMA_ADDR = ADDR32(hnacc->QuantParams.shift_addr);
    hnacc->reg->NACC_FIX_QUANT_MULT = hnacc->QuantParams.mult_val;
    hnacc->reg->NACC_FIX_QUANT_SHIFT = hnacc->QuantParams.shift_val;

    hnacc->reg->NACC_CTRL |= NACC_CTRL_QUANT_ENABLE;
}

/**
  * \brief  Configurates the Matrix
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_MatrixSizeConfig(NACC_HandleTypeDef *hnacc)
{
    uint32_t val;

    val = NACC_REG_NACC_MATRIX_A_MATRIX_A_XSIZE(hnacc->Mat.matrix_a.w) |
          NACC_REG_NACC_MATRIX_A_MATRIX_A_YSIZE(hnacc->Mat.matrix_a.h);
    hnacc->reg->NACC_MATRIX_A = val;

    val = NACC_REG_NACC_MATRIX_B_MATRIX_B_XSIZE(hnacc->Mat.matrix_b.w) |
          NACC_REG_NACC_MATRIX_B_MATRIX_B_YSIZE(hnacc->Mat.matrix_b.h);
    hnacc->reg->NACC_MATRIX_B = val;
}

/**
  * \brief  Set the starting address of feature Image data
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  addr the starting address of feature image data
  */
void NACC_SetInFeatureImageStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr)
{
    hnacc->reg->NACC_IN_FM_DMA_ADDR = ADDR32(addr);
}

/**
  * \brief  Set the starting address of calculation result data
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  addr the starting address of calculation result data
  */
void NACC_SetOutFeatureImageStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr)
{
    hnacc->reg->NACC_OUT_DMA_ADDR = ADDR32(addr);
}

/**
  * \brief  Input/Output feature image configuration
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_InOutFeatureImageConfig(NACC_HandleTypeDef *hnacc)
{
    uint32_t val;

    NACC_SetInFeatureImageStartAddr(hnacc, hnacc->InFm.addr);
    val = NACC_REG_NACC_IN_FM_IN_FM_WIDTH(hnacc->InFm.dims.w) |
          NACC_REG_NACC_IN_FM_IN_FM_HEIGHT(hnacc->InFm.dims.h);
    hnacc->reg->NACC_IN_FM = val;

    NACC_SetOutFeatureImageStartAddr(hnacc, hnacc->OutFm.addr);
    val = NACC_REG_NACC_OUT_FM_OUT_FM_WIDTH(hnacc->OutFm.dims.w) |
          NACC_REG_NACC_OUT_FM_OUT_FM_HEIGHT(hnacc->OutFm.dims.h);
    hnacc->reg->NACC_OUT_FM = val;

    val = NACC_REG_NACC_FM_CH_IN_FM_CH(hnacc->InFm.dims.c) |
          NACC_REG_NACC_FM_CH_OUT_FM_CH(hnacc->OutFm.dims.c);
    hnacc->reg->NACC_FM_CH = val;
}

/**
  * \brief  Set the starting address of kernel data
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  addr the starting address of kernel data
  */
void NACC_SetConvKernelStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr)
{
    hnacc->reg->NACC_IN_K_DMA_ADDR = ADDR32(addr);
}
/**
  * \brief  Convolution kernel configuration
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_ConvKernelConfig(NACC_HandleTypeDef *hnacc)
{
    uint32_t val;
    uint32_t k_size_xy;

    NACC_SetConvKernelStartAddr(hnacc, hnacc->Kernel.addr);
    k_size_xy = (hnacc->Kernel.dims.w) * (hnacc->Kernel.dims.h) - 1;

    val = NACC_REG_NACC_KERNEL_K_SIZE_X(hnacc->Kernel.dims.w) |
          NACC_REG_NACC_KERNEL_K_SIZE_Y(hnacc->Kernel.dims.h) |
          NACC_REG_NACC_KERNEL_K_SIZE_XY(k_size_xy) |
          NACC_REG_NACC_KERNEL_K_STRIDE_X(hnacc->Kernel.stride.w) |
          NACC_REG_NACC_KERNEL_K_STRIDE_Y(hnacc->Kernel.stride.h) |
          NACC_REG_NACC_KERNEL_K_DILATION_X(hnacc->Kernel.dilation.w) |
          NACC_REG_NACC_KERNEL_K_DILATION_Y(hnacc->Kernel.dilation.h);

    hnacc->reg->NACC_KERNEL = val;
}

/**
  * \brief  Set the starting address of activate function lookup table data
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  addr the starting address of activate function lookup table data
  */
void NACC_SetActFcnLutStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr)
{
    hnacc->reg->NACC_IN_ACT_DMA_ADDR = ADDR32(addr);
}

/**
  * \brief  Active function configuration
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  config point to the configuration struct of the NACC activate function
  */
void NACC_ActiveFcnConfig(NACC_HandleTypeDef *hnacc)
{
    NACC_ActModeTypedef mode;

    mode = hnacc->ConParams.actmode.mode;
    if (mode == ACT_MODE_NONE) {
      return;
    }

    NACC_SetActFcnLutStartAddr(hnacc, hnacc->ConParams.actmode.lut_addr);
    /* Set act mode */
    hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_ACT_MODE(mode);
    hnacc->reg->NACC_ACT_PARA = NACC_REG_NACC_ACT_PARA_ACT_INT_W(hnacc->ConParams.actmode.para);
}

/**
  * \brief  Convolution parameters configuration
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void NACC_ConvParasConfig(NACC_HandleTypeDef *hnacc)
{
    uint32_t val;

    val = NACC_REG_NACC_FM_OFFSET_IN_FM_OFFSET(hnacc->ConParams.input_offset) |
          NACC_REG_NACC_FM_OFFSET_OUT_FM_OFFSET(hnacc->ConParams.output_offset);
    hnacc->reg->NACC_FM_OFFSET = val;

    hnacc->reg->NACC_ACT_MIN = hnacc->ConParams.out_act.min;
    hnacc->reg->NACC_ACT_MAX = hnacc->ConParams.out_act.max;

    val = NACC_REG_NACC_PADDING_PAD_X(hnacc->ConParams.padding.w) |
          NACC_REG_NACC_PADDING_PAD_Y(hnacc->ConParams.padding.h);
    hnacc->reg->NACC_PADDING = val;

    val = NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET1(hnacc->ConParams.element.input_1_offset) |
          NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET2(hnacc->ConParams.element.input_2_offset) |
          NACC_REG_NACC_ELEMENTWISE_LEFT_SHIFT(hnacc->ConParams.element.left_shift);
    hnacc->reg->NACC_ELEMENTWISE |= val;

    if (hnacc->FcnOps == NACC_ELEMENT_ADD) {
      val = NACC_REG_NACC_ELEMENT_QUANT1_MULT_IN_ELEMENT_MULT1(hnacc->ConParams.element.input_1_mult);
      hnacc->reg->NACC_ELEMENT_QUANT1_MULT = val;
      val = NACC_REG_NACC_ELEMENT_QUANT1_SHIFT_IN_ELEMENT_SHIFT1(hnacc->ConParams.element.input_1_shift);
      hnacc->reg->NACC_ELEMENT_QUANT1_SHIFT = val;
      val = NACC_REG_NACC_ELEMENT_QUANT2_MULT_IN_ELEMENT_MULT2(hnacc->ConParams.element.input_2_mult);
      hnacc->reg->NACC_ELEMENT_QUANT2_MULT = val;
      val = NACC_REG_NACC_ELEMENT_QUANT2_SHIFT_IN_ELEMENT_SHIFT2(hnacc->ConParams.element.input_2_shift);
      hnacc->reg->NACC_ELEMENT_QUANT2_SHIFT = val;
    }

    NACC_ActiveFcnConfig(hnacc);
}

/**
  * \brief  NACC full connect configuration
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  size full connect size
  * \param  bias full connect bias shift
  * \param  out full connect out shift
  */
void NACC_FullConnectConfig(NACC_HandleTypeDef *hnacc, uint16_t size, uint16_t bias, uint16_t out)
{
    uint32_t val = 0;

    val = NACC_REG_NACC_FULL_CONV_PARA_FULL_KER_SIZE(size * size - 1) |
          NACC_REG_NACC_FULL_CONV_PARA_BIAS_SHIFT(bias) |
          NACC_REG_NACC_FULL_CONV_PARA_OUT_SHIFT(out);

    hnacc->reg->NACC_FULL_CONV_PARA = val;
}

/**
  * \brief  Clear the specified NACC interrupt status.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  NACC_IT specifies the NACC interrupt source to clear.
  *          This parameter can be combine of the following values:
  *            \arg NACC_INT_STATUS_BUS_WR_ERR_INTR: Dma bus write error interrupt flag status.
  *            \arg NACC_INT_STATUS_BUS_RD_ERR_INTR: Dma bus read error interrupt flag status.
  *            \arg NACC_INT_STATUS_FULL_TRANS_DONE_INTR: Calculation done interrupt flag status.
  */
void NACC_ClearITPendingBit(NACC_HandleTypeDef *hnacc, uint32_t NACC_IT)
{
    /* write 0 to clear */
    hnacc->reg->NACC_INT_STATUS &= ~NACC_IT;
}

/**
  * \brief  Enable or disable the specified NACC interrupts.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  NewState new state of the specified NACC interrupt.
  *            \arg ENABLE: Enable the specified interrupt.
  *            \arg DISABLE: Disable the specified interrupt.
  * \param  NACC_IT specifies the NACC interrupt source to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *            \arg NACC_INT_EN_BUS_WR_ERR_INT: Dma bus write error interrupt.
  *            \arg NACC_INT_EN_BUS_RD_ERR_INT: Dma bus read error interrupt.
  *            \arg NACC_INT_EN_FULL_TRANS_DONE_INT: Calculation done interrupt.
  */
void NACC_ITConfig(NACC_HandleTypeDef *hnacc, ControlStatus NewState, uint32_t NACC_IT)
{
    if (NewState != DISABLE) {
        /* Enable the NACC interrupt */
        hnacc->reg->NACC_INT_EN |= NACC_IT;
    } else {
        /* Mask the NACC interrupt */
        hnacc->reg->NACC_INT_EN &= ~NACC_IT;
    }
}

/**
  * \brief  Checks whether the specified NACC interrupt has occurred or not.
  *
  * \param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * \param  NACC_IT specifies the NACC interrupt source to check.
  *          This parameter can be one of the following values:
  *            \arg NACC_INT_STATUS_BUS_WR_ERR_INTR: Dma bus write error interrupt flag status.
  *            \arg NACC_INT_STATUS_BUS_RD_ERR_INTR: Dma bus read error interrupt flag status.
  *            \arg NACC_INT_STATUS_FULL_TRANS_DONE_INTR: Calculation done interrupt flag status.
  *
  * \retval SET The specified interrupt has occurred
  * \retval RESET The specified interrupt has not occurred
  */
FlagStatus NACC_GetITStatus(NACC_HandleTypeDef *hnacc, uint32_t NACC_IT)
{
    FlagStatus bitstatus = RESET;
    uint32_t int_status = hnacc->reg->NACC_INT_STATUS;

    /* Check the status of interrupt */
    if ((int_status & NACC_IT) != (uint8_t)RESET) {
        bitstatus = SET;
    } else {
        bitstatus = RESET;
    }
    /* Return the NACC_IT status */
    return bitstatus;
}
