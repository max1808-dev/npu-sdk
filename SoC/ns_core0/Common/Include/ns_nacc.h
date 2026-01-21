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

#ifndef _NS_NACC_H_
#define _NS_NACC_H_

/*!
 * \file     ns_nacc.h
 * \brief    This file contains all the functions prototypes for the NACC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"

typedef enum {
    NACC_CONVOLUTION,
    NACC_CONVOLUTION_RGB,
    NACC_DEPTHWISE_CONV,
    NACC_POOLING_MAX,
    NACC_POOLING_AVG,
    NACC_FULLYCONNECT,
    NACC_ELEMENT_ADD,
    NACC_ELEMENT_MUL,   
    NACC_MAT_MULT
} NACC_FcnOpsTypedef;

/**
  * @brief   NACC input/output feature image configuration structure definition
  */
typedef struct {
    int32_t n; /**< Batches */
    int32_t h; /**< Height */
    int32_t w; /**< Width */
    int32_t c; /**< Channels */
} NACC_NNDimsTypedef;

typedef struct {
    int32_t h; /**< Height */
    int32_t w; /**< Width */
} NACC_NNTileTypedef;

typedef struct {
    int32_t nacc_num; /**< Nacc number */
    int32_t nacc_mode; /**< Nacc mode */
    int32_t data_in_type; /**< 0: int8, 1: int16 */
    int32_t data_out_type; /**< 0: int8, 1: int16 */
} NACC_BroadcastTypedef;

typedef struct {
    int32_t min; /**< Min value used to clamp the result */
    int32_t max; /**< Max value used to clamp the result */
} NACC_NNActivationTypedef;

typedef struct{
    uint32_t addr;   /*!< Configure the starting address of feature image data */
    NACC_NNDimsTypedef dims;
} NACC_FmDataTypedef;

typedef struct{
    uint32_t addr;    /*!< Configure the starting address of feature image data */
    NACC_NNDimsTypedef dims;
    NACC_NNTileTypedef stride;
    NACC_NNTileTypedef dilation;
} NACC_FmKerTypedef;

typedef struct{
    uint32_t bias_en;
    uint32_t addr;    /*!< Configure the starting address of bias data */
} NACC_FmBiasTypedef;

typedef struct{
    NACC_NNTileTypedef matrix_a;
    NACC_NNTileTypedef matrix_b;
} NACC_MatrixTypedef;

/**
  * @brief   NACC activate function configuration structure definition
  */
typedef enum {
    ACT_MODE_RELU = 0,    /**< Relu activation function */
    ACT_MODE_RELU6 = 1,   /**< Relu6 activation function */
    ACT_MODE_TANH = 2,    /**< Tanh activation function */
    ACT_MODE_SIGMOID = 3, /**< Sigmoid activation function */
    ACT_MODE_NONE = 4,    /**< None */
} NACC_ActModeTypedef;

typedef struct{
    uint32_t lut_addr;    /*!< Configure the starting address of activate function lookup table data */
    NACC_ActModeTypedef mode;  /*!< Configure the activate function calculation mode */
    uint32_t para;             /*!< Configure the activate function parameter */
} NACC_ActFcnConfigTypedef;

typedef struct {
    int32_t input_1_offset;
    int32_t input_1_mult;
    int32_t input_1_shift;
    int32_t input_2_offset;
    int32_t input_2_mult;
    int32_t input_2_shift;
    int32_t left_shift;
    int32_t element_broadcast_mode;
} NACC_ElementParamsTypedef;

typedef struct {
    uint32_t im2col_dma_addr;
    int32_t input_offset;
    int32_t output_offset;
    int32_t ch_mult;       /**< depthwise conv, ch_mult * in_ch = out_ch */
    NACC_ElementParamsTypedef element;
    NACC_NNTileTypedef padding;
    NACC_NNActivationTypedef out_act;
    NACC_ActFcnConfigTypedef actmode;
} NACC_NNParamsTypedef;

typedef struct {
    uint32_t quant_en;
    uint32_t mult_addr;     /**< Multiplier array addr */
    uint32_t shift_addr;    /**< Shift array addr */
    int32_t mult_val;       /**< Multiplier value */
    int32_t shift_val;      /**< Shift value */
} NACC_NNPerChannelQuantParamsTypedef;

/**
  * @brief   NACC memory base configuration structure definition
  */
typedef struct {
    uint16_t ifm;         /*!< The base address of input feature image data to store */
    uint16_t kernel;      /*!< The base address of convolution kernel data to store */
    uint16_t ofm;         /*!< The base address of output feature image data to store */
    uint16_t temp;        /*!< The base address of temporary data to store */
} NACC_MemBaseConfigTypedef;

/**
  * @brief  NACC handle structure definition
  */
typedef struct {
    NACC_TypeDef           *reg;                /*!< Register base address */
    NACC_BroadcastTypedef  Broadcast;
    NACC_FcnOpsTypedef     FcnOps;
    NACC_FmDataTypedef     InFm;                /*!< Input feature image configuration to Get */
    NACC_FmDataTypedef     OutFm;               /*!< Output feature image configuration to Get */
    NACC_FmKerTypedef      Kernel;              /*!< Convolution kernel configuration to Get */
    NACC_FmBiasTypedef     Bias;                /*!< Convolution Bias configuration to Get */
    NACC_NNParamsTypedef   ConParams;
    NACC_ElementParamsTypedef ElementParams;
    NACC_NNPerChannelQuantParamsTypedef QuantParams;
    NACC_MatrixTypedef     Mat;
} NACC_HandleTypeDef;

#define NACC_REG_NACC_CTRL_OFFSET                                          0x0 /*!< NACC Computation Mode Configuration */
#define NACC_REG_NACC_KERNEL_OFFSET                                        0x4 /*!< NACC Convolution kernel size */
#define NACC_REG_NACC_IN_FM_OFFSET                                         0x8 /*!< NACC Input Feature Map size */
#define NACC_REG_NACC_OUT_FM_OFFSET                                        0xc /*!< NACC Output Feature Map size */
#define NACC_REG_NACC_PADDING_OFFSET                                       0x10 /*!< NACC padding size */
#define NACC_REG_NACC_INT_EN_OFFSET                                        0x14 /*!< NACC ICB Bus interrupt configuration */
#define NACC_REG_NACC_INT_STATUS_OFFSET                                    0x18 /*!< NACC ICB Bus interrupt status */
#define NACC_REG_NACC_ELEMENTWISE_OFFSET                                   0x1c /*!< NACC ELEMENTWISE configuration */
#define NACC_REG_NACC_QUANT_MUL_DMA_ADDR_OFFSET                            0x20 /*!< NACC Quant_Mul  data ICB Bus Source Address  */
#define NACC_REG_NACC_QUANT_SHIFT_DMA_ADDR_OFFSET                          0x24 /*!< NACC Quant_Shift data ICB Bus Source Address  */
#define NACC_REG_NACC_ACT_MAX_OFFSET                                       0x28 /*!< NACC Active MAX Parameter */
#define NACC_REG_NACC_ACT_MIN_OFFSET                                       0x2c /*!< NACC Active MIN Parameter */
#define NACC_REG_NACC_MATRIX_A_OFFSET                                      0x30 /*!< NACC MATRIX A Size */
#define NACC_REG_NACC_MATRIX_B_OFFSET                                      0x34 /*!< NACC MATRIX B Size */
#define NACC_REG_NACC_ACT_PARA_OFFSET                                      0x38 /*!< NACC Activation Parameter */
#define NACC_REG_NACC_IN_ACT_DMA_ADDR_OFFSET                               0x3c /*!< NACC Activation data ICB Bus Source Address  */
#define NACC_REG_NACC_BIAS_DMA_ADDR_OFFSET                                 0x40 /*!< NACC Bias data  ICB Bus Source Address  */
#define NACC_REG_NACC_IN_K_DMA_ADDR_OFFSET                                 0x44 /*!< NACC kernel data ICB Bus Source Address  */
#define NACC_REG_NACC_IN_FM_DMA_ADDR_OFFSET                                0x48 /*!< NACC Input Feture Map data ICB Bus Source Address  */
#define NACC_REG_NACC_OUT_DMA_ADDR_OFFSET                                  0x4c /*!< NACC Output Feture Map data ICB Bus Source Address  */
#define NACC_REG_NACC_FM_OFFSET_OFFSET                                     0x64 /*!< NACC Feture Map data Offset  */
#define NACC_REG_NACC_DMA_OFFSET_OFFSET                                    0x68 /*!< NACC Each Batch Trans INPUT DMA Address Offset  */
#define NACC_REG_NACC_CONV_K_TRANS_LEN_OFFSET                              0x6c /*!< NACC CONV DMA Ker Trans LEN  */
#define NACC_REG_NACC_CONV_FM_TRANS_LEN_OFFSET                             0x70 /*!< NACC CONV DMA Feture Map Trans LEN  */
#define NACC_REG_NACC_DMA_OUT_TRANS_LEN_OFFSET                             0x74 /*!< NACC Output DMA Trans LEN  */
#define NACC_REG_NACC_FULL_CONV_PARA_OFFSET                                0x78 /*!< NACC Full Connect Parameter */
#define NACC_REG_NACC_DMA_PARA1_OFFSET                                     0x7c /*!< NACC DMA Trans Batch size */
#define NACC_REG_NACC_DMA_PARA2_OFFSET                                     0x80 /*!< NACC Input Feture Map data Offset (discontinuous address) */
#define NACC_REG_NACC_DMA_PARA3_OFFSET                                     0x84 /*!< NACC DMA Trans Parameter */
#define NACC_REG_NACC_DMA_PARA4_OFFSET                                     0x88 /*!< NACC Kernel data Offset */
#define NACC_REG_NACC_BATCH_SIZE_OFFSET                                    0x8c /*!< NACC Batch Parameter */
#define NACC_REG_NACC_MEM_RANGE_OFFSET                                     0x90 /*!< NACC SRAM Parameter */
#define NACC_REG_NACC_DMA_OFFSET1_OFFSET                                   0x94 /*!< NACC Input Feture Map single line data Offset */
#define NACC_REG_NACC_DMA_OFFSET2_OFFSET                                   0x98 /*!< NACC Output Feture Map data Offset  */
#define NACC_REG_NACC_FIX_QUANT_MULT_OFFSET                                0xa4 /*!< NACC Fix Quant Mult */
#define NACC_REG_NACC_FIX_QUANT_SHIFT_OFFSET                               0xa8 /*!< NACC Fix Quant Shift */
#define NACC_REG_NACC_FM_CH_OFFSET                                         0xac /*!< NACC Feature Map channel size */
#define NACC_REG_NACC_IN_FM_SPLIT_OFFSET                                   0xb0 /*!< NACC Input Feature Map Split size */
#define NACC_REG_NACC_OUT_FM_SPLIT_OFFSET                                  0xb4 /*!< NACC Output Feature Map Split size */
#define NACC_REG_NACC_OUT_FM_SPLIT_LEN_OFFSET                              0xb8 /*!< NACC Output Feature Map Split Len */
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET_OFFSET                          0xbc /*!< NACC Input Feature Map Split Width Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET1_OFFSET                         0xc0 /*!< NACC Input Feature Map Split Width Offset1 */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET_OFFSET                          0xc4 /*!< NACC Input Feature Map Split Height Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET1_OFFSET                         0xc8 /*!< NACC Input Feature Map Split Height Oveflow Offset1 */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET2_OFFSET                         0xcc /*!< NACC Input Feature Map Split Height  Average Offset2 */
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET_OFFSET                         0xd0 /*!< NACC Output Feature Map Split Height Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET1_OFFSET                        0xd4 /*!< NACC Output Feature Map Split Height Offset1 */
#define NACC_REG_NACC_BROADCAST_CTRL_OFFSET                                0xd8 /*!< NACC Broadcast Mode Configuration */
#define NACC_REG_NACC_BROADCAST_CTRL1_OFFSET                               0xdc /*!< NACC Broadcast Mode Configuration1 */
#define NACC_REG_NACC_BROADCAST_DMA_OFFSET                                 0xe0 /*!< NACC Broadcast DMA Offset */
#define NACC_REG_NACC_BROADCAST_SPLIT_OFFSET                               0xe4 /*!< NACC Broadcast Split Height Offset */
#define NACC_REG_NACC_ELEMENT_QUANT1_MULT_OFFSET                           0xe8 /*!< NACC Elementwise input1 mult */
#define NACC_REG_NACC_ELEMENT_QUANT1_SHIFT_OFFSET                          0xec /*!< NACC Elementwise input1 shift */
#define NACC_REG_NACC_ELEMENT_QUANT2_MULT_OFFSET                           0xf0 /*!< NACC Elementwise input2 mult */
#define NACC_REG_NACC_ELEMENT_QUANT2_SHIFT_OFFSET                          0xf4 /*!< NACC Elementwise input2 shift */
#define NACC_REG_NACC_PARA_MEM_RANGE_OFFSET                                0xf8 /*!< NACC PARA MEM RANGE */
#define NACC_REG_NACC_VERSION_OFFSET                                       0xfc /*!< NACC IP VERSION REG */

 /* ===== NACC REG NACC_CTRL Register definition ===== */
#define NACC_REG_NACC_CTRL_CONV_MODE_MASK               BITS(0,3)                                   /*!< NACC REG NACC CTRL: CONV_MODE Bit Mask */  
#define NACC_REG_NACC_CTRL_CONV_MODE_OFS                0U                                          /*!< NACC REG NACC CTRL: CONV_MODE Bit Offset */
#define NACC_REG_NACC_CTRL_CONV_MODE(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC CTRL: CONV_MODE Bit Value */  
#define NACC_REG_NACC_CTRL_CONV_MODE_CONV                    NACC_REG_NACC_CTRL_CONV_MODE(0)                                             /*!< CONV */
#define NACC_REG_NACC_CTRL_CONV_MODE_MATRIX                  NACC_REG_NACC_CTRL_CONV_MODE(1)                                             /*!< MATRIX */
#define NACC_REG_NACC_CTRL_CONV_MODE_RGB                     NACC_REG_NACC_CTRL_CONV_MODE(2)                                             /*!< RGB */
#define NACC_REG_NACC_CTRL_CONV_MODE_DEPWISE_CONV             NACC_REG_NACC_CTRL_CONV_MODE(3)                                             /*!< DEPWISE_CONV */
#define NACC_REG_NACC_CTRL_CONV_MODE_FULL_CONNECT             NACC_REG_NACC_CTRL_CONV_MODE(4)                                             /*!< FULL_CONNECT */
#define NACC_REG_NACC_CTRL_CONV_MODE_NONE                    NACC_REG_NACC_CTRL_CONV_MODE(5)                                             /*!< NONE */

/**
  * \brief Check the NACC_REG nacc_ctrl conv_mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid conv_mode bits.
  * \retval 1 This is a valid conv_mode bits.
  */
#define IS_NACC_REG_NACC_CTRL_CONV_MODE(regval)              (\
                                        ((regval) == NACC_REG_NACC_CTRL_CONV_MODE_CONV                ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_CONV_MODE_MATRIX              ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_CONV_MODE_RGB                 ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_CONV_MODE_DEPWISE_CONV        ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_CONV_MODE_FULL_CONNECT        ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_CONV_MODE_NONE                )  \
                                                 )

#define NACC_REG_NACC_CTRL_POOL_MODE_MASK               BITS(4,7)                                   /*!< NACC REG NACC CTRL: POOL_MODE Bit Mask */  
#define NACC_REG_NACC_CTRL_POOL_MODE_OFS                4U                                          /*!< NACC REG NACC CTRL: POOL_MODE Bit Offset */
#define NACC_REG_NACC_CTRL_POOL_MODE(regval)            (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< NACC REG NACC CTRL: POOL_MODE Bit Value */  
#define NACC_REG_NACC_CTRL_POOL_MODE_MAX                     NACC_REG_NACC_CTRL_POOL_MODE(0)                                             /*!< MAX */
#define NACC_REG_NACC_CTRL_POOL_MODE_AVG                     NACC_REG_NACC_CTRL_POOL_MODE(1)                                             /*!< AVG */
#define NACC_REG_NACC_CTRL_POOL_MODE_NONE                    NACC_REG_NACC_CTRL_POOL_MODE(2)                                             /*!< NONE */

/**
  * \brief Check the NACC_REG nacc_ctrl pool_mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid pool_mode bits.
  * \retval 1 This is a valid pool_mode bits.
  */
#define IS_NACC_REG_NACC_CTRL_POOL_MODE(regval)              (\
                                        ((regval) == NACC_REG_NACC_CTRL_POOL_MODE_MAX                 ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_POOL_MODE_AVG                 ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_POOL_MODE_NONE                )  \
                                                 )

#define NACC_REG_NACC_CTRL_ACT_MODE_MASK                BITS(8,11)                                   /*!< NACC REG NACC CTRL: ACT_MODE Bit Mask */  
#define NACC_REG_NACC_CTRL_ACT_MODE_OFS                 8U                                          /*!< NACC REG NACC CTRL: ACT_MODE Bit Offset */
#define NACC_REG_NACC_CTRL_ACT_MODE(regval)             (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< NACC REG NACC CTRL: ACT_MODE Bit Value */  
#define NACC_REG_NACC_CTRL_ACT_MODE_RELU                     NACC_REG_NACC_CTRL_ACT_MODE(0)                                             /*!< RELU */
#define NACC_REG_NACC_CTRL_ACT_MODE_RELU6                    NACC_REG_NACC_CTRL_ACT_MODE(1)                                             /*!< RELU6 */
#define NACC_REG_NACC_CTRL_ACT_MODE_TANH                     NACC_REG_NACC_CTRL_ACT_MODE(2)                                             /*!< TANH */
#define NACC_REG_NACC_CTRL_ACT_MODE_SIGMOD                   NACC_REG_NACC_CTRL_ACT_MODE(3)                                             /*!< SIGMOD */
#define NACC_REG_NACC_CTRL_ACT_MODE_NONE                     NACC_REG_NACC_CTRL_ACT_MODE(4)                                             /*!< NONE */

/**
  * \brief Check the NACC_REG nacc_ctrl act_mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid act_mode bits.
  * \retval 1 This is a valid act_mode bits.
  */
#define IS_NACC_REG_NACC_CTRL_ACT_MODE(regval)               (\
                                         ((regval) == NACC_REG_NACC_CTRL_ACT_MODE_RELU                ) || \
                                         ((regval) == NACC_REG_NACC_CTRL_ACT_MODE_RELU6               ) || \
                                         ((regval) == NACC_REG_NACC_CTRL_ACT_MODE_TANH                ) || \
                                         ((regval) == NACC_REG_NACC_CTRL_ACT_MODE_SIGMOD              ) || \
                                         ((regval) == NACC_REG_NACC_CTRL_ACT_MODE_NONE                )  \
                                                 )

#define NACC_REG_NACC_CTRL_START                        BIT(12)                                      /*!< NACC start work enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable */
#define NACC_REG_NACC_CTRL_START_OFS                    12U                                          /*!< NACC REG NACC CTRL: START Bit Offset */
#define NACC_REG_NACC_CTRL_START_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< NACC REG NACC CTRL: START Bit Value */  
#define NACC_REG_NACC_CTRL_START_DISABLE                     0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_START_ENABLE                      BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl start bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid start bit.
  * \retval 1 This is a valid start bit.
  */
#define IS_NACC_REG_NACC_CTRL_START(regval)                  (\
                                            ((regval) == NACC_REG_NACC_CTRL_START_DISABLE             ) || \
                                            ((regval) == NACC_REG_NACC_CTRL_START_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_QUANT_EN                     BIT(13)                                      /*!< NACC quant enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable */
#define NACC_REG_NACC_CTRL_QUANT_EN_OFS                 13U                                          /*!< NACC REG NACC CTRL: QUANT_EN Bit Offset */
#define NACC_REG_NACC_CTRL_QUANT_EN_VAL(regval)             (BIT(13) & ((uint32_t)(regval) << 13))        /*!< NACC REG NACC CTRL: QUANT_EN Bit Value */  
#define NACC_REG_NACC_CTRL_QUANT_EN_DISABLE                  0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_QUANT_EN_ENABLE                   BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl quant_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid quant_en bit.
  * \retval 1 This is a valid quant_en bit.
  */
#define IS_NACC_REG_NACC_CTRL_QUANT_EN(regval)               (\
                                         ((regval) == NACC_REG_NACC_CTRL_QUANT_EN_DISABLE             ) || \
                                         ((regval) == NACC_REG_NACC_CTRL_QUANT_EN_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_BIAS_EN                      BIT(14)                                      /*!< NACC bias enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable */
#define NACC_REG_NACC_CTRL_BIAS_EN_OFS                  14U                                          /*!< NACC REG NACC CTRL: BIAS_EN Bit Offset */
#define NACC_REG_NACC_CTRL_BIAS_EN_VAL(regval)              (BIT(14) & ((uint32_t)(regval) << 14))        /*!< NACC REG NACC CTRL: BIAS_EN Bit Value */  
#define NACC_REG_NACC_CTRL_BIAS_EN_DISABLE                   0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_BIAS_EN_ENABLE                    BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl bias_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bias_en bit.
  * \retval 1 This is a valid bias_en bit.
  */
#define IS_NACC_REG_NACC_CTRL_BIAS_EN(regval)                (\
                                          ((regval) == NACC_REG_NACC_CTRL_BIAS_EN_DISABLE             ) || \
                                          ((regval) == NACC_REG_NACC_CTRL_BIAS_EN_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_FM_UPD                       BIT(15)                                      /*!< NACC feture map updata ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable */
#define NACC_REG_NACC_CTRL_FM_UPD_OFS                   15U                                          /*!< NACC REG NACC CTRL: FM_UPD Bit Offset */
#define NACC_REG_NACC_CTRL_FM_UPD_VAL(regval)               (BIT(15) & ((uint32_t)(regval) << 15))        /*!< NACC REG NACC CTRL: FM_UPD Bit Value */  
#define NACC_REG_NACC_CTRL_FM_UPD_DISABLE                    0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_FM_UPD_ENABLE                     BIT(15)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl fm_upd bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fm_upd bit.
  * \retval 1 This is a valid fm_upd bit.
  */
#define IS_NACC_REG_NACC_CTRL_FM_UPD(regval)                 (\
                                           ((regval) == NACC_REG_NACC_CTRL_FM_UPD_DISABLE             ) || \
                                           ((regval) == NACC_REG_NACC_CTRL_FM_UPD_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_K_UPD                        BIT(16)                                      /*!< NACC Convolution kernel  updata ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable */
#define NACC_REG_NACC_CTRL_K_UPD_OFS                    16U                                          /*!< NACC REG NACC CTRL: K_UPD Bit Offset */
#define NACC_REG_NACC_CTRL_K_UPD_VAL(regval)                (BIT(16) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC CTRL: K_UPD Bit Value */  
#define NACC_REG_NACC_CTRL_K_UPD_DISABLE                     0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_K_UPD_ENABLE                      BIT(16)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl k_upd bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid k_upd bit.
  * \retval 1 This is a valid k_upd bit.
  */
#define IS_NACC_REG_NACC_CTRL_K_UPD(regval)                  (\
                                            ((regval) == NACC_REG_NACC_CTRL_K_UPD_DISABLE             ) || \
                                            ((regval) == NACC_REG_NACC_CTRL_K_UPD_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_IM2COL_EN                    BIT(17)                                      /*!< NACC im2col mode enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable */
#define NACC_REG_NACC_CTRL_IM2COL_EN_OFS                17U                                          /*!< NACC REG NACC CTRL: IM2COL_EN Bit Offset */
#define NACC_REG_NACC_CTRL_IM2COL_EN_VAL(regval)            (BIT(17) & ((uint32_t)(regval) << 17))        /*!< NACC REG NACC CTRL: IM2COL_EN Bit Value */  
#define NACC_REG_NACC_CTRL_IM2COL_EN_DISABLE                 0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_IM2COL_EN_ENABLE                  BIT(17)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl im2col_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid im2col_en bit.
  * \retval 1 This is a valid im2col_en bit.
  */
#define IS_NACC_REG_NACC_CTRL_IM2COL_EN(regval)              (\
                                        ((regval) == NACC_REG_NACC_CTRL_IM2COL_EN_DISABLE             ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_IM2COL_EN_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_ELEMENT_EN                   BIT(18)                                      /*!< NACC element mode enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable  */
#define NACC_REG_NACC_CTRL_ELEMENT_EN_OFS               18U                                          /*!< NACC REG NACC CTRL: ELEMENT_EN Bit Offset */
#define NACC_REG_NACC_CTRL_ELEMENT_EN_VAL(regval)           (BIT(18) & ((uint32_t)(regval) << 18))        /*!< NACC REG NACC CTRL: ELEMENT_EN Bit Value */  
#define NACC_REG_NACC_CTRL_ELEMENT_EN_DISABLE                0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_ELEMENT_EN_ENABLE                 BIT(18)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl element_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid element_en bit.
  * \retval 1 This is a valid element_en bit.
  */
#define IS_NACC_REG_NACC_CTRL_ELEMENT_EN(regval)             (\
                                       ((regval) == NACC_REG_NACC_CTRL_ELEMENT_EN_DISABLE             ) || \
                                       ((regval) == NACC_REG_NACC_CTRL_ELEMENT_EN_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN         BIT(19)                                      /*!< NACC element mode input quant enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable  */
#define NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_OFS     19U                                          /*!< NACC REG NACC CTRL: ELEMENT_INPUT_QUANT_EN Bit Offset */
#define NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_VAL(regval) (BIT(19) & ((uint32_t)(regval) << 19))        /*!< NACC REG NACC CTRL: ELEMENT_INPUT_QUANT_EN Bit Value */  
#define NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_DISABLE             0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_ENABLE             BIT(19)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl element_input_quant_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid element_input_quant_en bit.
  * \retval 1 This is a valid element_input_quant_en bit.
  */
#define IS_NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN(regval)   (\
                             ((regval) == NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_DISABLE             ) || \
                             ((regval) == NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_DATA_FORM_MASK               BITS(20,21)                                   /*!< NACC REG NACC CTRL: DATA_FORM Bit Mask */  
#define NACC_REG_NACC_CTRL_DATA_FORM_OFS                20U                                          /*!< NACC REG NACC CTRL: DATA_FORM Bit Offset */
#define NACC_REG_NACC_CTRL_DATA_FORM(regval)            (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< NACC REG NACC CTRL: DATA_FORM Bit Value */  
#define NACC_REG_NACC_CTRL_DATA_FORM_INT8                    NACC_REG_NACC_CTRL_DATA_FORM(0)                                             /*!< INT8 */
#define NACC_REG_NACC_CTRL_DATA_FORM_INT16                   NACC_REG_NACC_CTRL_DATA_FORM(1)                                             /*!< INT16 */
#define NACC_REG_NACC_CTRL_DATA_FORM_INT4                    NACC_REG_NACC_CTRL_DATA_FORM(2)                                             /*!< INT4 */

/**
  * \brief Check the NACC_REG nacc_ctrl data_form bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid data_form bits.
  * \retval 1 This is a valid data_form bits.
  */
#define IS_NACC_REG_NACC_CTRL_DATA_FORM(regval)              (\
                                        ((regval) == NACC_REG_NACC_CTRL_DATA_FORM_INT8                ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_DATA_FORM_INT16               ) || \
                                        ((regval) == NACC_REG_NACC_CTRL_DATA_FORM_INT4                )  \
                                                 )

#define NACC_REG_NACC_CTRL_CLK_BYPASS_MASK              BITS(22,27)                                   /*!< NACC REG NACC CTRL: CLK_BYPASS Bit Mask */  
#define NACC_REG_NACC_CTRL_CLK_BYPASS_OFS               22U                                          /*!< NACC REG NACC CTRL: CLK_BYPASS Bit Offset */
#define NACC_REG_NACC_CTRL_CLK_BYPASS(regval)           (BITS(22,27) & ((uint32_t)(regval) << 22))        /*!< NACC REG NACC CTRL: CLK_BYPASS Bit Value */  
#define NACC_REG_NACC_CTRL_CLK_BYPASS_QUANT                  NACC_REG_NACC_CTRL_CLK_BYPASS(1)                                             /*!< QUANT */
#define NACC_REG_NACC_CTRL_CLK_BYPASS_ACC_ADD                NACC_REG_NACC_CTRL_CLK_BYPASS(2)                                             /*!< ACC_ADD */
#define NACC_REG_NACC_CTRL_CLK_BYPASS_POOL                   NACC_REG_NACC_CTRL_CLK_BYPASS(4)                                             /*!< POOL */
#define NACC_REG_NACC_CTRL_CLK_BYPASS_DW_CONV                NACC_REG_NACC_CTRL_CLK_BYPASS(8)                                             /*!< DW_CONV */
#define NACC_REG_NACC_CTRL_CLK_BYPASS_TOP                    NACC_REG_NACC_CTRL_CLK_BYPASS(16)                                             /*!< TOP */

/**
  * \brief Check the NACC_REG nacc_ctrl clk_bypass bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid clk_bypass bits.
  * \retval 1 This is a valid clk_bypass bits.
  */
#define IS_NACC_REG_NACC_CTRL_CLK_BYPASS(regval)             (\
                                       ((regval) == NACC_REG_NACC_CTRL_CLK_BYPASS_QUANT               ) || \
                                       ((regval) == NACC_REG_NACC_CTRL_CLK_BYPASS_ACC_ADD             ) || \
                                       ((regval) == NACC_REG_NACC_CTRL_CLK_BYPASS_POOL                ) || \
                                       ((regval) == NACC_REG_NACC_CTRL_CLK_BYPASS_DW_CONV             ) || \
                                       ((regval) == NACC_REG_NACC_CTRL_CLK_BYPASS_TOP                 )  \
                                                 )

#define NACC_REG_NACC_CTRL_BROADCAST_ELEMENT            BIT(28)                                      /*!< NACC broadcast element mode enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable  */
#define NACC_REG_NACC_CTRL_BROADCAST_ELEMENT_OFS        28U                                          /*!< NACC REG NACC CTRL: BROADCAST_ELEMENT Bit Offset */
#define NACC_REG_NACC_CTRL_BROADCAST_ELEMENT_VAL(regval)    (BIT(28) & ((uint32_t)(regval) << 28))   /*!< NACC REG NACC CTRL: BROADCAST_ELEMENT Bit Value */  
#define NACC_REG_NACC_CTRL_BROADCAST_ELEMENT_DISABLE             0x0UL                               /*!< DISABLE */
#define NACC_REG_NACC_CTRL_BROADCAST_ELEMENT_ENABLE             BIT(28)                              /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl broadcast_element bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid broadcast_element bit.
  * \retval 1 This is a valid broadcast_element bit.
  */
#define IS_NACC_REG_NACC_CTRL_BROADCAST_ELEMENT(regval)      (\
                                ((regval) == NACC_REG_NACC_CTRL_BROADCAST_ELEMENT_DISABLE             ) || \
                                ((regval) == NACC_REG_NACC_CTRL_BROADCAST_ELEMENT_ENABLE              )  \
                                                 )

#define NACC_REG_NACC_CTRL_DATA_OUT_FORM_MASK           BITS(29,30)                                   /*!< NACC REG NACC CTRL: DATA_OUT_FORM Bit Mask */  
#define NACC_REG_NACC_CTRL_DATA_OUT_FORM_OFS            29U                                           /*!< NACC REG NACC CTRL: DATA_OUT_FORM Bit Offset */
#define NACC_REG_NACC_CTRL_DATA_OUT_FORM(regval)        (BITS(29,30) & ((uint32_t)(regval) << 29))    /*!< NACC REG NACC CTRL: DATA_OUT_FORM Bit Value */  
#define NACC_REG_NACC_CTRL_DATA_OUT_FORM_S8                  NACC_REG_NACC_CTRL_DATA_OUT_FORM(0)                                             /*!< S8 */
#define NACC_REG_NACC_CTRL_DATA_OUT_FORM_S16                 NACC_REG_NACC_CTRL_DATA_OUT_FORM(1)                                             /*!< S16 */

/**
  * \brief Check the NACC_REG nacc_ctrl data_out_form bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid data_out_form bits.
  * \retval 1 This is a valid data_out_form bits.
  */
#define IS_NACC_REG_NACC_CTRL_DATA_OUT_FORM(regval)          (\
                                    ((regval) == NACC_REG_NACC_CTRL_DATA_OUT_FORM_S8                  ) || \
                                    ((regval) == NACC_REG_NACC_CTRL_DATA_OUT_FORM_S16                 )  \
                                                 )

#define NACC_REG_NACC_CTRL_CONV_CEIL_EN                 BIT(31)                                      /*!< NACC conv ceil enable ctrl: -1'b0: Disable: Disable -1'b1: Enable: Enable  */
#define NACC_REG_NACC_CTRL_CONV_CEIL_EN_OFS             31U                                          /*!< NACC REG NACC CTRL: CONV_CEIL_EN Bit Offset */
#define NACC_REG_NACC_CTRL_CONV_CEIL_EN_VAL(regval)         (BIT(31) & ((uint32_t)(regval) << 31))        /*!< NACC REG NACC CTRL: CONV_CEIL_EN Bit Value */  
#define NACC_REG_NACC_CTRL_CONV_CEIL_EN_DISABLE              0x0UL                                           /*!< DISABLE */
#define NACC_REG_NACC_CTRL_CONV_CEIL_EN_ENABLE               BIT(31)                                                  /*!< ENABLE */

/**
  * \brief Check the NACC_REG nacc_ctrl conv_ceil_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid conv_ceil_en bit.
  * \retval 1 This is a valid conv_ceil_en bit.
  */
#define IS_NACC_REG_NACC_CTRL_CONV_CEIL_EN(regval)           (\
                                     ((regval) == NACC_REG_NACC_CTRL_CONV_CEIL_EN_DISABLE             ) || \
                                     ((regval) == NACC_REG_NACC_CTRL_CONV_CEIL_EN_ENABLE              )  \
                                                 )

 /* ===== NACC REG NACC_KERNEL Register definition ===== */
#define NACC_REG_NACC_KERNEL_K_SIZE_X_MASK                BITS(0,3)                                   /*!< NACC REG NACC KERNEL: K_SIZE_X Bit Mask */  
#define NACC_REG_NACC_KERNEL_K_SIZE_X_OFS                 0U                                          /*!< NACC REG NACC KERNEL: K_SIZE_X Bit Offset */
#define NACC_REG_NACC_KERNEL_K_SIZE_X(regval)             (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC KERNEL: K_SIZE_X Bit Value */  
#define NACC_REG_NACC_KERNEL_K_SIZE_Y_MASK                BITS(4,7)                                   /*!< NACC REG NACC KERNEL: K_SIZE_Y Bit Mask */  
#define NACC_REG_NACC_KERNEL_K_SIZE_Y_OFS                 4U                                          /*!< NACC REG NACC KERNEL: K_SIZE_Y Bit Offset */
#define NACC_REG_NACC_KERNEL_K_SIZE_Y(regval)             (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< NACC REG NACC KERNEL: K_SIZE_Y Bit Value */  
#define NACC_REG_NACC_KERNEL_K_SIZE_XY_MASK               BITS(8,15)                                   /*!< NACC REG NACC KERNEL: K_SIZE_XY Bit Mask */  
#define NACC_REG_NACC_KERNEL_K_SIZE_XY_OFS                8U                                          /*!< NACC REG NACC KERNEL: K_SIZE_XY Bit Offset */
#define NACC_REG_NACC_KERNEL_K_SIZE_XY(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< NACC REG NACC KERNEL: K_SIZE_XY Bit Value */  
#define NACC_REG_NACC_KERNEL_K_STRIDE_X_MASK              BITS(16,19)                                   /*!< NACC REG NACC KERNEL: K_STRIDE_X Bit Mask */  
#define NACC_REG_NACC_KERNEL_K_STRIDE_X_OFS               16U                                          /*!< NACC REG NACC KERNEL: K_STRIDE_X Bit Offset */
#define NACC_REG_NACC_KERNEL_K_STRIDE_X(regval)           (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC KERNEL: K_STRIDE_X Bit Value */  
#define NACC_REG_NACC_KERNEL_K_STRIDE_Y_MASK              BITS(20,23)                                   /*!< NACC REG NACC KERNEL: K_STRIDE_Y Bit Mask */  
#define NACC_REG_NACC_KERNEL_K_STRIDE_Y_OFS               20U                                          /*!< NACC REG NACC KERNEL: K_STRIDE_Y Bit Offset */
#define NACC_REG_NACC_KERNEL_K_STRIDE_Y(regval)           (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< NACC REG NACC KERNEL: K_STRIDE_Y Bit Value */  
#define NACC_REG_NACC_KERNEL_K_DILATION_X_MASK            BITS(24,27)                                   /*!< NACC REG NACC KERNEL: K_DILATION_X Bit Mask */  
#define NACC_REG_NACC_KERNEL_K_DILATION_X_OFS             24U                                          /*!< NACC REG NACC KERNEL: K_DILATION_X Bit Offset */
#define NACC_REG_NACC_KERNEL_K_DILATION_X(regval)         (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< NACC REG NACC KERNEL: K_DILATION_X Bit Value */  
#define NACC_REG_NACC_KERNEL_K_DILATION_Y_MASK            BITS(28,31)                                   /*!< NACC REG NACC KERNEL: K_DILATION_Y Bit Mask */  
#define NACC_REG_NACC_KERNEL_K_DILATION_Y_OFS             28U                                          /*!< NACC REG NACC KERNEL: K_DILATION_Y Bit Offset */
#define NACC_REG_NACC_KERNEL_K_DILATION_Y(regval)         (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< NACC REG NACC KERNEL: K_DILATION_Y Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM Register definition ===== */
#define NACC_REG_NACC_IN_FM_IN_FM_WIDTH_MASK             BITS(0,15)                                   /*!< NACC REG NACC IN FM: IN_FM_WIDTH Bit Mask */  
#define NACC_REG_NACC_IN_FM_IN_FM_WIDTH_OFS              0U                                          /*!< NACC REG NACC IN FM: IN_FM_WIDTH Bit Offset */
#define NACC_REG_NACC_IN_FM_IN_FM_WIDTH(regval)          (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM: IN_FM_WIDTH Bit Value */  
#define NACC_REG_NACC_IN_FM_IN_FM_HEIGHT_MASK            BITS(16,31)                                   /*!< NACC REG NACC IN FM: IN_FM_HEIGHT Bit Mask */  
#define NACC_REG_NACC_IN_FM_IN_FM_HEIGHT_OFS             16U                                          /*!< NACC REG NACC IN FM: IN_FM_HEIGHT Bit Offset */
#define NACC_REG_NACC_IN_FM_IN_FM_HEIGHT(regval)         (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC IN FM: IN_FM_HEIGHT Bit Value */  
 
 /* ===== NACC REG NACC_OUT_FM Register definition ===== */
#define NACC_REG_NACC_OUT_FM_OUT_FM_WIDTH_MASK            BITS(0,15)                                   /*!< NACC REG NACC OUT FM: OUT_FM_WIDTH Bit Mask */  
#define NACC_REG_NACC_OUT_FM_OUT_FM_WIDTH_OFS             0U                                          /*!< NACC REG NACC OUT FM: OUT_FM_WIDTH Bit Offset */
#define NACC_REG_NACC_OUT_FM_OUT_FM_WIDTH(regval)         (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC OUT FM: OUT_FM_WIDTH Bit Value */  
#define NACC_REG_NACC_OUT_FM_OUT_FM_HEIGHT_MASK           BITS(16,31)                                   /*!< NACC REG NACC OUT FM: OUT_FM_HEIGHT Bit Mask */  
#define NACC_REG_NACC_OUT_FM_OUT_FM_HEIGHT_OFS            16U                                          /*!< NACC REG NACC OUT FM: OUT_FM_HEIGHT Bit Offset */
#define NACC_REG_NACC_OUT_FM_OUT_FM_HEIGHT(regval)        (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC OUT FM: OUT_FM_HEIGHT Bit Value */  
 
 /* ===== NACC REG NACC_PADDING Register definition ===== */
#define NACC_REG_NACC_PADDING_PAD_X_MASK                   BITS(0,3)                                   /*!< NACC REG NACC PADDING: PAD_X Bit Mask */  
#define NACC_REG_NACC_PADDING_PAD_X_OFS                    0U                                          /*!< NACC REG NACC PADDING: PAD_X Bit Offset */
#define NACC_REG_NACC_PADDING_PAD_X(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC PADDING: PAD_X Bit Value */  
#define NACC_REG_NACC_PADDING_PAD_Y_MASK                   BITS(4,7)                                   /*!< NACC REG NACC PADDING: PAD_Y Bit Mask */  
#define NACC_REG_NACC_PADDING_PAD_Y_OFS                    4U                                          /*!< NACC REG NACC PADDING: PAD_Y Bit Offset */
#define NACC_REG_NACC_PADDING_PAD_Y(regval)                (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< NACC REG NACC PADDING: PAD_Y Bit Value */  
 
 /* ===== NACC REG NACC_INT_EN Register definition ===== */
#define NACC_REG_NACC_INT_EN_BUS_WR_ERR_INTR_EN           BIT(0)                                      /*!< Interrupt Enable for ICB Bus Write Error */
#define NACC_REG_NACC_INT_EN_BUS_WR_ERR_INTR_EN_OFS       0U                                          /*!< NACC REG NACC INT EN: BUS_WR_ERR_INTR_EN Bit Offset */
#define NACC_REG_NACC_INT_EN_BUS_WR_ERR_INTR_EN_VAL(regval)   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC INT EN: BUS_WR_ERR_INTR_EN Bit Value */  
#define NACC_REG_NACC_INT_EN_BUS_RD_ERR_INTR_EN           BIT(1)                                      /*!< Interrupt Enable for ICB Bus Read Error */
#define NACC_REG_NACC_INT_EN_BUS_RD_ERR_INTR_EN_OFS       1U                                          /*!< NACC REG NACC INT EN: BUS_RD_ERR_INTR_EN Bit Offset */
#define NACC_REG_NACC_INT_EN_BUS_RD_ERR_INTR_EN_VAL(regval)   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< NACC REG NACC INT EN: BUS_RD_ERR_INTR_EN Bit Value */  
#define NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN         BIT(2)                                      /*!< Interrupt Enable for NACC Trans Done */
#define NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN_OFS     2U                                          /*!< NACC REG NACC INT EN: FULL_TRANS_DONE_INTR_EN Bit Offset */
#define NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2))        /*!< NACC REG NACC INT EN: FULL_TRANS_DONE_INTR_EN Bit Value */  
 
 /* ===== NACC REG NACC_INT_STATUS Register definition ===== */
#define NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR              BIT(0)                                      /*!< Interrupt for ICB Bus Write Error */
#define NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR_OFS          0U                                          /*!< NACC REG NACC INT STATUS: BUS_WR_ERR_INTR Bit Offset */
#define NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC INT STATUS: BUS_WR_ERR_INTR Bit Value */  
#define NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR              BIT(1)                                      /*!< Interrupt for ICB Bus Read Error */
#define NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR_OFS          1U                                          /*!< NACC REG NACC INT STATUS: BUS_RD_ERR_INTR Bit Offset */
#define NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< NACC REG NACC INT STATUS: BUS_RD_ERR_INTR Bit Value */  
#define NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR         BIT(2)                                      /*!< Interrupt for NACC  Trans Done */
#define NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR_OFS     2U                                          /*!< NACC REG NACC INT STATUS: FULL_TRANS_DONE_INTR Bit Offset */
#define NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2))        /*!< NACC REG NACC INT STATUS: FULL_TRANS_DONE_INTR Bit Value */  
 
 /* ===== NACC REG NACC_ELEMENTWISE Register definition ===== */
#define NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_MASK        BITS(0,3)                                   /*!< NACC REG NACC ELEMENTWISE: ELEMENTWISE_MODE Bit Mask */  
#define NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_OFS         0U                                          /*!< NACC REG NACC ELEMENTWISE: ELEMENTWISE_MODE Bit Offset */
#define NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE(regval)     (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ELEMENTWISE: ELEMENTWISE_MODE Bit Value */  
#define NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_ADD              NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE(2)                                      /*!< ADD */
#define NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_MUL              NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE(8)                                      /*!< MUL */

/**
  * \brief Check the NACC_REG nacc_elementwise elementwise_mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid elementwise_mode bits.
  * \retval 1 This is a valid elementwise_mode bits.
  */
#define IS_NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE(regval)       (\
                                 ((regval) == NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_ADD                 ) || \
                                 ((regval) == NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_MUL                 )  \
                                                 )

#define NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET1_MASK      BITS(4,12)                                   /*!< NACC REG NACC ELEMENTWISE: IN_ELEMENT_OFFSET1 Bit Mask */  
#define NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET1_OFS       4U                                          /*!< NACC REG NACC ELEMENTWISE: IN_ELEMENT_OFFSET1 Bit Offset */
#define NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET1(regval)   (BITS(4,12) & ((uint32_t)(regval) << 4))        /*!< NACC REG NACC ELEMENTWISE: IN_ELEMENT_OFFSET1 Bit Value */  
#define NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET2_MASK      BITS(13,21)                                   /*!< NACC REG NACC ELEMENTWISE: IN_ELEMENT_OFFSET2 Bit Mask */  
#define NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET2_OFS       13U                                          /*!< NACC REG NACC ELEMENTWISE: IN_ELEMENT_OFFSET2 Bit Offset */
#define NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET2(regval)   (BITS(13,21) & ((uint32_t)(regval) << 13))        /*!< NACC REG NACC ELEMENTWISE: IN_ELEMENT_OFFSET2 Bit Value */  
#define NACC_REG_NACC_ELEMENTWISE_LEFT_SHIFT_MASK              BITS(22,29)                                   /*!< NACC REG NACC ELEMENTWISE: LEFT_SHIFT Bit Mask */  
#define NACC_REG_NACC_ELEMENTWISE_LEFT_SHIFT_OFS               22U                                          /*!< NACC REG NACC ELEMENTWISE: LEFT_SHIFT Bit Offset */
#define NACC_REG_NACC_ELEMENTWISE_LEFT_SHIFT(regval)           (BITS(22,29) & ((uint32_t)(regval) << 22))        /*!< NACC REG NACC ELEMENTWISE: LEFT_SHIFT Bit Value */  
 
 /* ===== NACC REG NACC_QUANT_MUL_DMA_ADDR Register definition ===== */
#define NACC_REG_NACC_QUANT_MUL_DMA_ADDR_QUANT_MUL_DMA_ADDR_MASK      BITS(0,31)                                   /*!< NACC REG NACC QUANT MUL DMA ADDR: QUANT_MUL_DMA_ADDR Bit Mask */  
#define NACC_REG_NACC_QUANT_MUL_DMA_ADDR_QUANT_MUL_DMA_ADDR_OFS       0U                                          /*!< NACC REG NACC QUANT MUL DMA ADDR: QUANT_MUL_DMA_ADDR Bit Offset */
#define NACC_REG_NACC_QUANT_MUL_DMA_ADDR_QUANT_MUL_DMA_ADDR(regval)   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC QUANT MUL DMA ADDR: QUANT_MUL_DMA_ADDR Bit Value */  
 
 /* ===== NACC REG NACC_QUANT_SHIFT_DMA_ADDR Register definition ===== */
#define NACC_REG_NACC_QUANT_SHIFT_DMA_ADDR_QUANT_SHIFT_DMA_ADDR_MASK    BITS(0,31)                                   /*!< NACC REG NACC QUANT SHIFT DMA ADDR: QUANT_SHIFT_DMA_ADDR Bit Mask */  
#define NACC_REG_NACC_QUANT_SHIFT_DMA_ADDR_QUANT_SHIFT_DMA_ADDR_OFS     0U                                          /*!< NACC REG NACC QUANT SHIFT DMA ADDR: QUANT_SHIFT_DMA_ADDR Bit Offset */
#define NACC_REG_NACC_QUANT_SHIFT_DMA_ADDR_QUANT_SHIFT_DMA_ADDR(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC QUANT SHIFT DMA ADDR: QUANT_SHIFT_DMA_ADDR Bit Value */  
 
 /* ===== NACC REG NACC_ACT_MAX Register definition ===== */
#define NACC_REG_NACC_ACT_MAX_ACT_MAX_MASK                 BITS(0,31)                                   /*!< NACC REG NACC ACT MAX: ACT_MAX Bit Mask */  
#define NACC_REG_NACC_ACT_MAX_ACT_MAX_OFS                  0U                                          /*!< NACC REG NACC ACT MAX: ACT_MAX Bit Offset */
#define NACC_REG_NACC_ACT_MAX_ACT_MAX(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ACT MAX: ACT_MAX Bit Value */  
 
 /* ===== NACC REG NACC_ACT_MIN Register definition ===== */
#define NACC_REG_NACC_ACT_MIN_ACT_MIN_MASK                 BITS(0,31)                                   /*!< NACC REG NACC ACT MIN: ACT_MIN Bit Mask */  
#define NACC_REG_NACC_ACT_MIN_ACT_MIN_OFS                  0U                                          /*!< NACC REG NACC ACT MIN: ACT_MIN Bit Offset */
#define NACC_REG_NACC_ACT_MIN_ACT_MIN(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ACT MIN: ACT_MIN Bit Value */  
 
 /* ===== NACC REG NACC_MATRIX_A Register definition ===== */
#define NACC_REG_NACC_MATRIX_A_MATRIX_A_XSIZE_MASK          BITS(0,15)                                   /*!< NACC REG NACC MATRIX A: MATRIX_A_XSIZE Bit Mask */  
#define NACC_REG_NACC_MATRIX_A_MATRIX_A_XSIZE_OFS           0U                                          /*!< NACC REG NACC MATRIX A: MATRIX_A_XSIZE Bit Offset */
#define NACC_REG_NACC_MATRIX_A_MATRIX_A_XSIZE(regval)       (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC MATRIX A: MATRIX_A_XSIZE Bit Value */  
#define NACC_REG_NACC_MATRIX_A_MATRIX_A_YSIZE_MASK          BITS(16,31)                                   /*!< NACC REG NACC MATRIX A: MATRIX_A_YSIZE Bit Mask */  
#define NACC_REG_NACC_MATRIX_A_MATRIX_A_YSIZE_OFS           16U                                          /*!< NACC REG NACC MATRIX A: MATRIX_A_YSIZE Bit Offset */
#define NACC_REG_NACC_MATRIX_A_MATRIX_A_YSIZE(regval)       (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC MATRIX A: MATRIX_A_YSIZE Bit Value */  
 
 /* ===== NACC REG NACC_MATRIX_B Register definition ===== */
#define NACC_REG_NACC_MATRIX_B_MATRIX_B_XSIZE_MASK          BITS(0,15)                                   /*!< NACC REG NACC MATRIX B: MATRIX_B_XSIZE Bit Mask */  
#define NACC_REG_NACC_MATRIX_B_MATRIX_B_XSIZE_OFS           0U                                          /*!< NACC REG NACC MATRIX B: MATRIX_B_XSIZE Bit Offset */
#define NACC_REG_NACC_MATRIX_B_MATRIX_B_XSIZE(regval)       (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC MATRIX B: MATRIX_B_XSIZE Bit Value */  
#define NACC_REG_NACC_MATRIX_B_MATRIX_B_YSIZE_MASK          BITS(16,31)                                   /*!< NACC REG NACC MATRIX B: MATRIX_B_YSIZE Bit Mask */  
#define NACC_REG_NACC_MATRIX_B_MATRIX_B_YSIZE_OFS           16U                                          /*!< NACC REG NACC MATRIX B: MATRIX_B_YSIZE Bit Offset */
#define NACC_REG_NACC_MATRIX_B_MATRIX_B_YSIZE(regval)       (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC MATRIX B: MATRIX_B_YSIZE Bit Value */  
 
 /* ===== NACC REG NACC_ACT_PARA Register definition ===== */
#define NACC_REG_NACC_ACT_PARA_ACT_INT_W_MASK               BITS(0,1)                                   /*!< NACC REG NACC ACT PARA: ACT_INT_W Bit Mask */  
#define NACC_REG_NACC_ACT_PARA_ACT_INT_W_OFS                0U                                          /*!< NACC REG NACC ACT PARA: ACT_INT_W Bit Offset */
#define NACC_REG_NACC_ACT_PARA_ACT_INT_W(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ACT PARA: ACT_INT_W Bit Value */  
 
 /* ===== NACC REG NACC_IN_ACT_DMA_ADDR Register definition ===== */
#define NACC_REG_NACC_IN_ACT_DMA_ADDR_IN_ACT_DMA_ADDR_MASK         BITS(0,31)                                   /*!< NACC REG NACC IN ACT DMA ADDR: IN_ACT_DMA_ADDR Bit Mask */  
#define NACC_REG_NACC_IN_ACT_DMA_ADDR_IN_ACT_DMA_ADDR_OFS          0U                                          /*!< NACC REG NACC IN ACT DMA ADDR: IN_ACT_DMA_ADDR Bit Offset */
#define NACC_REG_NACC_IN_ACT_DMA_ADDR_IN_ACT_DMA_ADDR(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN ACT DMA ADDR: IN_ACT_DMA_ADDR Bit Value */  
 
 /* ===== NACC REG NACC_BIAS_DMA_ADDR Register definition ===== */
#define NACC_REG_NACC_BIAS_DMA_ADDR_BIAS_DMA_ADDR_MASK           BITS(0,31)                                   /*!< NACC REG NACC BIAS DMA ADDR: BIAS_DMA_ADDR Bit Mask */  
#define NACC_REG_NACC_BIAS_DMA_ADDR_BIAS_DMA_ADDR_OFS            0U                                          /*!< NACC REG NACC BIAS DMA ADDR: BIAS_DMA_ADDR Bit Offset */
#define NACC_REG_NACC_BIAS_DMA_ADDR_BIAS_DMA_ADDR(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC BIAS DMA ADDR: BIAS_DMA_ADDR Bit Value */  
 
 /* ===== NACC REG NACC_IN_K_DMA_ADDR Register definition ===== */
#define NACC_REG_NACC_IN_K_DMA_ADDR_IN_K_DMA_ADDR_MASK           BITS(0,31)                                   /*!< NACC REG NACC IN K DMA ADDR: IN_K_DMA_ADDR Bit Mask */  
#define NACC_REG_NACC_IN_K_DMA_ADDR_IN_K_DMA_ADDR_OFS            0U                                          /*!< NACC REG NACC IN K DMA ADDR: IN_K_DMA_ADDR Bit Offset */
#define NACC_REG_NACC_IN_K_DMA_ADDR_IN_K_DMA_ADDR(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN K DMA ADDR: IN_K_DMA_ADDR Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM_DMA_ADDR Register definition ===== */
#define NACC_REG_NACC_IN_FM_DMA_ADDR_IN_FM_DMA_ADDR_MASK          BITS(0,31)                                   /*!< NACC REG NACC IN FM DMA ADDR: IN_FM_DMA_ADDR Bit Mask */  
#define NACC_REG_NACC_IN_FM_DMA_ADDR_IN_FM_DMA_ADDR_OFS           0U                                          /*!< NACC REG NACC IN FM DMA ADDR: IN_FM_DMA_ADDR Bit Offset */
#define NACC_REG_NACC_IN_FM_DMA_ADDR_IN_FM_DMA_ADDR(regval)       (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM DMA ADDR: IN_FM_DMA_ADDR Bit Value */  
 
 /* ===== NACC REG NACC_OUT_DMA_ADDR Register definition ===== */
#define NACC_REG_NACC_OUT_DMA_ADDR_OUT_DMA_ADDR_MASK            BITS(0,31)                                   /*!< NACC REG NACC OUT DMA ADDR: OUT_DMA_ADDR Bit Mask */  
#define NACC_REG_NACC_OUT_DMA_ADDR_OUT_DMA_ADDR_OFS             0U                                          /*!< NACC REG NACC OUT DMA ADDR: OUT_DMA_ADDR Bit Offset */
#define NACC_REG_NACC_OUT_DMA_ADDR_OUT_DMA_ADDR(regval)         (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC OUT DMA ADDR: OUT_DMA_ADDR Bit Value */  
 
 /* ===== NACC REG NACC_FM_OFFSET Register definition ===== */
#define NACC_REG_NACC_FM_OFFSET_IN_FM_OFFSET_MASK            BITS(0,8)                                   /*!< NACC REG NACC FM OFFSET: IN_FM_OFFSET Bit Mask */  
#define NACC_REG_NACC_FM_OFFSET_IN_FM_OFFSET_OFS             0U                                          /*!< NACC REG NACC FM OFFSET: IN_FM_OFFSET Bit Offset */
#define NACC_REG_NACC_FM_OFFSET_IN_FM_OFFSET(regval)         (BITS(0,8) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC FM OFFSET: IN_FM_OFFSET Bit Value */  
#define NACC_REG_NACC_FM_OFFSET_OUT_FM_OFFSET_MASK           BITS(9,17)                                   /*!< NACC REG NACC FM OFFSET: OUT_FM_OFFSET Bit Mask */  
#define NACC_REG_NACC_FM_OFFSET_OUT_FM_OFFSET_OFS            9U                                          /*!< NACC REG NACC FM OFFSET: OUT_FM_OFFSET Bit Offset */
#define NACC_REG_NACC_FM_OFFSET_OUT_FM_OFFSET(regval)        (BITS(9,17) & ((uint32_t)(regval) << 9))        /*!< NACC REG NACC FM OFFSET: OUT_FM_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_DMA_OFFSET Register definition ===== */
#define NACC_REG_NACC_DMA_OFFSET_IN_DMA_OFFSET_MASK           BITS(0,31)                                   /*!< NACC REG NACC DMA OFFSET: IN_DMA_OFFSET Bit Mask */  
#define NACC_REG_NACC_DMA_OFFSET_IN_DMA_OFFSET_OFS            0U                                          /*!< NACC REG NACC DMA OFFSET: IN_DMA_OFFSET Bit Offset */
#define NACC_REG_NACC_DMA_OFFSET_IN_DMA_OFFSET(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA OFFSET: IN_DMA_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_CONV_K_TRANS_LEN Register definition ===== */
#define NACC_REG_NACC_CONV_K_TRANS_LEN_K_TRANS_LEN_MASK             BITS(0,19)                                   /*!< NACC REG NACC CONV K TRANS LEN: K_TRANS_LEN Bit Mask */  
#define NACC_REG_NACC_CONV_K_TRANS_LEN_K_TRANS_LEN_OFS              0U                                          /*!< NACC REG NACC CONV K TRANS LEN: K_TRANS_LEN Bit Offset */
#define NACC_REG_NACC_CONV_K_TRANS_LEN_K_TRANS_LEN(regval)          (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC CONV K TRANS LEN: K_TRANS_LEN Bit Value */  
 
 /* ===== NACC REG NACC_CONV_FM_TRANS_LEN Register definition ===== */
#define NACC_REG_NACC_CONV_FM_TRANS_LEN_FM_TRANS_LEN_MASK            BITS(0,15)                                   /*!< NACC REG NACC CONV FM TRANS LEN: FM_TRANS_LEN Bit Mask */  
#define NACC_REG_NACC_CONV_FM_TRANS_LEN_FM_TRANS_LEN_OFS             0U                                          /*!< NACC REG NACC CONV FM TRANS LEN: FM_TRANS_LEN Bit Offset */
#define NACC_REG_NACC_CONV_FM_TRANS_LEN_FM_TRANS_LEN(regval)         (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC CONV FM TRANS LEN: FM_TRANS_LEN Bit Value */  
 
 /* ===== NACC REG NACC_DMA_OUT_TRANS_LEN Register definition ===== */
#define NACC_REG_NACC_DMA_OUT_TRANS_LEN_DMA_OUT_TRANS_LEN_MASK       BITS(0,15)                                   /*!< NACC REG NACC DMA OUT TRANS LEN: DMA_OUT_TRANS_LEN Bit Mask */  
#define NACC_REG_NACC_DMA_OUT_TRANS_LEN_DMA_OUT_TRANS_LEN_OFS        0U                                          /*!< NACC REG NACC DMA OUT TRANS LEN: DMA_OUT_TRANS_LEN Bit Offset */
#define NACC_REG_NACC_DMA_OUT_TRANS_LEN_DMA_OUT_TRANS_LEN(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA OUT TRANS LEN: DMA_OUT_TRANS_LEN Bit Value */  
 
 /* ===== NACC REG NACC_FULL_CONV_PARA Register definition ===== */
#define NACC_REG_NACC_FULL_CONV_PARA_FULL_KER_SIZE_MASK           BITS(0,7)                                   /*!< NACC REG NACC FULL CONV PARA: FULL_KER_SIZE Bit Mask */  
#define NACC_REG_NACC_FULL_CONV_PARA_FULL_KER_SIZE_OFS            0U                                          /*!< NACC REG NACC FULL CONV PARA: FULL_KER_SIZE Bit Offset */
#define NACC_REG_NACC_FULL_CONV_PARA_FULL_KER_SIZE(regval)        (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC FULL CONV PARA: FULL_KER_SIZE Bit Value */  
#define NACC_REG_NACC_FULL_CONV_PARA_BIAS_SHIFT_MASK              BITS(8,15)                                   /*!< NACC REG NACC FULL CONV PARA: BIAS_SHIFT Bit Mask */  
#define NACC_REG_NACC_FULL_CONV_PARA_BIAS_SHIFT_OFS               8U                                          /*!< NACC REG NACC FULL CONV PARA: BIAS_SHIFT Bit Offset */
#define NACC_REG_NACC_FULL_CONV_PARA_BIAS_SHIFT(regval)           (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< NACC REG NACC FULL CONV PARA: BIAS_SHIFT Bit Value */  
#define NACC_REG_NACC_FULL_CONV_PARA_OUT_SHIFT_MASK               BITS(16,23)                                   /*!< NACC REG NACC FULL CONV PARA: OUT_SHIFT Bit Mask */  
#define NACC_REG_NACC_FULL_CONV_PARA_OUT_SHIFT_OFS                16U                                          /*!< NACC REG NACC FULL CONV PARA: OUT_SHIFT Bit Offset */
#define NACC_REG_NACC_FULL_CONV_PARA_OUT_SHIFT(regval)            (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC FULL CONV PARA: OUT_SHIFT Bit Value */  
 
 /* ===== NACC REG NACC_DMA_PARA1 Register definition ===== */
#define NACC_REG_NACC_DMA_PARA1_IFM_TRANS_END_SIZE_MASK      BITS(0,15)                                   /*!< NACC REG NACC DMA PARA1: IFM_TRANS_END_SIZE Bit Mask */  
#define NACC_REG_NACC_DMA_PARA1_IFM_TRANS_END_SIZE_OFS       0U                                          /*!< NACC REG NACC DMA PARA1: IFM_TRANS_END_SIZE Bit Offset */
#define NACC_REG_NACC_DMA_PARA1_IFM_TRANS_END_SIZE(regval)   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA PARA1: IFM_TRANS_END_SIZE Bit Value */  
#define NACC_REG_NACC_DMA_PARA1_K_TRANS_END_SIZE_MASK        BITS(16,31)                                   /*!< NACC REG NACC DMA PARA1: K_TRANS_END_SIZE Bit Mask */  
#define NACC_REG_NACC_DMA_PARA1_K_TRANS_END_SIZE_OFS         16U                                          /*!< NACC REG NACC DMA PARA1: K_TRANS_END_SIZE Bit Offset */
#define NACC_REG_NACC_DMA_PARA1_K_TRANS_END_SIZE(regval)     (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC DMA PARA1: K_TRANS_END_SIZE Bit Value */  
 
 /* ===== NACC REG NACC_DMA_PARA2 Register definition ===== */
#define NACC_REG_NACC_DMA_PARA2_FM_TRANS_OFFSET_MASK         BITS(0,31)                                   /*!< NACC REG NACC DMA PARA2: FM_TRANS_OFFSET Bit Mask */  
#define NACC_REG_NACC_DMA_PARA2_FM_TRANS_OFFSET_OFS          0U                                          /*!< NACC REG NACC DMA PARA2: FM_TRANS_OFFSET Bit Offset */
#define NACC_REG_NACC_DMA_PARA2_FM_TRANS_OFFSET(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA PARA2: FM_TRANS_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_DMA_PARA3 Register definition ===== */
#define NACC_REG_NACC_DMA_PARA3_OFM_TRANS_END_SIZE_MASK      BITS(0,15)                                   /*!< NACC REG NACC DMA PARA3: OFM_TRANS_END_SIZE Bit Mask */  
#define NACC_REG_NACC_DMA_PARA3_OFM_TRANS_END_SIZE_OFS       0U                                          /*!< NACC REG NACC DMA PARA3: OFM_TRANS_END_SIZE Bit Offset */
#define NACC_REG_NACC_DMA_PARA3_OFM_TRANS_END_SIZE(regval)   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA PARA3: OFM_TRANS_END_SIZE Bit Value */  
#define NACC_REG_NACC_DMA_PARA3_DW_CH_MULT_MASK              BITS(16,19)                                   /*!< NACC REG NACC DMA PARA3: DW_CH_MULT Bit Mask */  
#define NACC_REG_NACC_DMA_PARA3_DW_CH_MULT_OFS               16U                                          /*!< NACC REG NACC DMA PARA3: DW_CH_MULT Bit Offset */
#define NACC_REG_NACC_DMA_PARA3_DW_CH_MULT(regval)           (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC DMA PARA3: DW_CH_MULT Bit Value */  
 
 /* ===== NACC REG NACC_DMA_PARA4 Register definition ===== */
#define NACC_REG_NACC_DMA_PARA4_K_TRANS_OFFSET_MASK          BITS(0,31)                                   /*!< NACC REG NACC DMA PARA4: K_TRANS_OFFSET Bit Mask */  
#define NACC_REG_NACC_DMA_PARA4_K_TRANS_OFFSET_OFS           0U                                          /*!< NACC REG NACC DMA PARA4: K_TRANS_OFFSET Bit Offset */
#define NACC_REG_NACC_DMA_PARA4_K_TRANS_OFFSET(regval)       (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA PARA4: K_TRANS_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_BATCH_SIZE Register definition ===== */
#define NACC_REG_NACC_BATCH_SIZE_IN_CH_BATCH_SIZE_MASK        BITS(0,7)                                   /*!< NACC REG NACC BATCH SIZE: IN_CH_BATCH_SIZE Bit Mask */  
#define NACC_REG_NACC_BATCH_SIZE_IN_CH_BATCH_SIZE_OFS         0U                                          /*!< NACC REG NACC BATCH SIZE: IN_CH_BATCH_SIZE Bit Offset */
#define NACC_REG_NACC_BATCH_SIZE_IN_CH_BATCH_SIZE(regval)     (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC BATCH SIZE: IN_CH_BATCH_SIZE Bit Value */  
#define NACC_REG_NACC_BATCH_SIZE_K_ONE_BATCH_SIZE_MASK        BITS(16,25)                                   /*!< NACC REG NACC BATCH SIZE: K_ONE_BATCH_SIZE Bit Mask */  
#define NACC_REG_NACC_BATCH_SIZE_K_ONE_BATCH_SIZE_OFS         16U                                          /*!< NACC REG NACC BATCH SIZE: K_ONE_BATCH_SIZE Bit Offset */
#define NACC_REG_NACC_BATCH_SIZE_K_ONE_BATCH_SIZE(regval)     (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC BATCH SIZE: K_ONE_BATCH_SIZE Bit Value */  
#define NACC_REG_NACC_BATCH_SIZE_TEMP_RES_BATCH_SIZE_MASK     BITS(26,31)                                   /*!< NACC REG NACC BATCH SIZE: TEMP_RES_BATCH_SIZE Bit Mask */  
#define NACC_REG_NACC_BATCH_SIZE_TEMP_RES_BATCH_SIZE_OFS      26U                                          /*!< NACC REG NACC BATCH SIZE: TEMP_RES_BATCH_SIZE Bit Offset */
#define NACC_REG_NACC_BATCH_SIZE_TEMP_RES_BATCH_SIZE(regval)  (BITS(26,31) & ((uint32_t)(regval) << 26))        /*!< NACC REG NACC BATCH SIZE: TEMP_RES_BATCH_SIZE Bit Value */  
 
 /* ===== NACC REG NACC_MEM_RANGE Register definition ===== */
#define NACC_REG_NACC_MEM_RANGE_IFM_MEM_BASE_MASK            BITS(0,1)                                   /*!< NACC REG NACC MEM RANGE: IFM_MEM_BASE Bit Mask */  
#define NACC_REG_NACC_MEM_RANGE_IFM_MEM_BASE_OFS             0U                                          /*!< NACC REG NACC MEM RANGE: IFM_MEM_BASE Bit Offset */
#define NACC_REG_NACC_MEM_RANGE_IFM_MEM_BASE(regval)         (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC MEM RANGE: IFM_MEM_BASE Bit Value */  
#define NACC_REG_NACC_MEM_RANGE_K_MEM_BASE_MASK              BITS(2,11)                                   /*!< NACC REG NACC MEM RANGE: K_MEM_BASE Bit Mask */  
#define NACC_REG_NACC_MEM_RANGE_K_MEM_BASE_OFS               2U                                          /*!< NACC REG NACC MEM RANGE: K_MEM_BASE Bit Offset */
#define NACC_REG_NACC_MEM_RANGE_K_MEM_BASE(regval)           (BITS(2,11) & ((uint32_t)(regval) << 2))        /*!< NACC REG NACC MEM RANGE: K_MEM_BASE Bit Value */  
#define NACC_REG_NACC_MEM_RANGE_CORE_DELAY_CYCLE_MASK        BITS(12,21)                                   /*!< NACC REG NACC MEM RANGE: CORE_DELAY_CYCLE Bit Mask */  
#define NACC_REG_NACC_MEM_RANGE_CORE_DELAY_CYCLE_OFS         12U                                          /*!< NACC REG NACC MEM RANGE: CORE_DELAY_CYCLE Bit Offset */
#define NACC_REG_NACC_MEM_RANGE_CORE_DELAY_CYCLE(regval)     (BITS(12,21) & ((uint32_t)(regval) << 12))        /*!< NACC REG NACC MEM RANGE: CORE_DELAY_CYCLE Bit Value */  
#define NACC_REG_NACC_MEM_RANGE_K_BATCH_SIZE_MASK            BITS(22,31)                                   /*!< NACC REG NACC MEM RANGE: K_BATCH_SIZE Bit Mask */  
#define NACC_REG_NACC_MEM_RANGE_K_BATCH_SIZE_OFS             22U                                          /*!< NACC REG NACC MEM RANGE: K_BATCH_SIZE Bit Offset */
#define NACC_REG_NACC_MEM_RANGE_K_BATCH_SIZE(regval)         (BITS(22,31) & ((uint32_t)(regval) << 22))        /*!< NACC REG NACC MEM RANGE: K_BATCH_SIZE Bit Value */  
 
 /* ===== NACC REG NACC_DMA_OFFSET1 Register definition ===== */
#define NACC_REG_NACC_DMA_OFFSET1_IN_DMA_ROW_OFFSET_MASK       BITS(0,31)                                   /*!< NACC REG NACC DMA OFFSET1: IN_DMA_ROW_OFFSET Bit Mask */  
#define NACC_REG_NACC_DMA_OFFSET1_IN_DMA_ROW_OFFSET_OFS        0U                                          /*!< NACC REG NACC DMA OFFSET1: IN_DMA_ROW_OFFSET Bit Offset */
#define NACC_REG_NACC_DMA_OFFSET1_IN_DMA_ROW_OFFSET(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA OFFSET1: IN_DMA_ROW_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_DMA_OFFSET2 Register definition ===== */
#define NACC_REG_NACC_DMA_OFFSET2_OUT_DMA_OFFSET_MASK          BITS(0,31)                                   /*!< NACC REG NACC DMA OFFSET2: OUT_DMA_OFFSET Bit Mask */  
#define NACC_REG_NACC_DMA_OFFSET2_OUT_DMA_OFFSET_OFS           0U                                          /*!< NACC REG NACC DMA OFFSET2: OUT_DMA_OFFSET Bit Offset */
#define NACC_REG_NACC_DMA_OFFSET2_OUT_DMA_OFFSET(regval)       (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC DMA OFFSET2: OUT_DMA_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_FIX_QUANT_MULT Register definition ===== */
#define NACC_REG_NACC_FIX_QUANT_MULT_FIX_QUANT_MULT_MASK          BITS(0,31)                                   /*!< NACC REG NACC FIX QUANT MULT: FIX_QUANT_MULT Bit Mask */  
#define NACC_REG_NACC_FIX_QUANT_MULT_FIX_QUANT_MULT_OFS           0U                                          /*!< NACC REG NACC FIX QUANT MULT: FIX_QUANT_MULT Bit Offset */
#define NACC_REG_NACC_FIX_QUANT_MULT_FIX_QUANT_MULT(regval)       (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC FIX QUANT MULT: FIX_QUANT_MULT Bit Value */  
 
 /* ===== NACC REG NACC_FIX_QUANT_SHIFT Register definition ===== */
#define NACC_REG_NACC_FIX_QUANT_SHIFT_FIX_QUANT_SHIFT_MASK         BITS(0,31)                                   /*!< NACC REG NACC FIX QUANT SHIFT: FIX_QUANT_SHIFT Bit Mask */  
#define NACC_REG_NACC_FIX_QUANT_SHIFT_FIX_QUANT_SHIFT_OFS          0U                                          /*!< NACC REG NACC FIX QUANT SHIFT: FIX_QUANT_SHIFT Bit Offset */
#define NACC_REG_NACC_FIX_QUANT_SHIFT_FIX_QUANT_SHIFT(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC FIX QUANT SHIFT: FIX_QUANT_SHIFT Bit Value */  
 
 /* ===== NACC REG NACC_FM_CH Register definition ===== */
#define NACC_REG_NACC_FM_CH_IN_FM_CH_MASK                BITS(0,15)                                   /*!< NACC REG NACC FM CH: IN_FM_CH Bit Mask */  
#define NACC_REG_NACC_FM_CH_IN_FM_CH_OFS                 0U                                          /*!< NACC REG NACC FM CH: IN_FM_CH Bit Offset */
#define NACC_REG_NACC_FM_CH_IN_FM_CH(regval)             (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC FM CH: IN_FM_CH Bit Value */  
#define NACC_REG_NACC_FM_CH_OUT_FM_CH_MASK               BITS(16,31)                                   /*!< NACC REG NACC FM CH: OUT_FM_CH Bit Mask */  
#define NACC_REG_NACC_FM_CH_OUT_FM_CH_OFS                16U                                          /*!< NACC REG NACC FM CH: OUT_FM_CH Bit Offset */
#define NACC_REG_NACC_FM_CH_OUT_FM_CH(regval)            (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC FM CH: OUT_FM_CH Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM_SPLIT Register definition ===== */
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_WIDTH_MASK       BITS(0,7)                                   /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_WIDTH Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_WIDTH_OFS        0U                                          /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_WIDTH Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_WIDTH(regval)    (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_WIDTH Bit Value */  
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_WIDTH_MASK    BITS(8,15)                                   /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_LEFT_WIDTH Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_WIDTH_OFS     8U                                          /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_LEFT_WIDTH Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_WIDTH(regval) (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_LEFT_WIDTH Bit Value */  
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_LEN_MASK    BITS(16,31)                                   /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_LEFT_LEN Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_LEN_OFS     16U                                          /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_LEFT_LEN Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_LEN(regval) (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC IN FM SPLIT: IN_FM_SPLIT_LEFT_LEN Bit Value */  
 
 /* ===== NACC REG NACC_OUT_FM_SPLIT Register definition ===== */
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_SIZE_MASK       BITS(0,7)                                   /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_SIZE Bit Mask */  
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_SIZE_OFS        0U                                          /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_SIZE Bit Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_SIZE(regval)    (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_SIZE Bit Value */  
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_WIDTH_MASK      BITS(8,15)                                   /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_WIDTH Bit Mask */  
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_WIDTH_OFS       8U                                          /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_WIDTH Bit Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_WIDTH(regval)   (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_WIDTH Bit Value */  
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_LEFT_WIDTH_MASK    BITS(16,23)                                   /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_LEFT_WIDTH Bit Mask */  
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_LEFT_WIDTH_OFS     16U                                          /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_LEFT_WIDTH Bit Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_LEFT_WIDTH(regval) (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC OUT FM SPLIT: OUT_FM_SPLIT_LEFT_WIDTH Bit Value */  
 
 /* ===== NACC REG NACC_OUT_FM_SPLIT_LEN Register definition ===== */
#define NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEN_MASK        BITS(0,15)                                   /*!< NACC REG NACC OUT FM SPLIT LEN: OUT_FM_SPLIT_LEN Bit Mask */  
#define NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEN_OFS         0U                                          /*!< NACC REG NACC OUT FM SPLIT LEN: OUT_FM_SPLIT_LEN Bit Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEN(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC OUT FM SPLIT LEN: OUT_FM_SPLIT_LEN Bit Value */  
#define NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEFT_LEN_MASK    BITS(16,31)                                   /*!< NACC REG NACC OUT FM SPLIT LEN: OUT_FM_SPLIT_LEFT_LEN Bit Mask */  
#define NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEFT_LEN_OFS     16U                                          /*!< NACC REG NACC OUT FM SPLIT LEN: OUT_FM_SPLIT_LEFT_LEN Bit Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEFT_LEN(regval) (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC OUT FM SPLIT LEN: OUT_FM_SPLIT_LEFT_LEN Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM_SPLIT_W_OFFSET Register definition ===== */
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET_IN_FM_START_SPLIT_W_OFFSET_MASK    BITS(0,31)                                   /*!< NACC REG NACC IN FM SPLIT W OFFSET: IN_FM_START_SPLIT_W_OFFSET Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET_IN_FM_START_SPLIT_W_OFFSET_OFS     0U                                          /*!< NACC REG NACC IN FM SPLIT W OFFSET: IN_FM_START_SPLIT_W_OFFSET Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET_IN_FM_START_SPLIT_W_OFFSET(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM SPLIT W OFFSET: IN_FM_START_SPLIT_W_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM_SPLIT_W_OFFSET1 Register definition ===== */
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET1_IN_FM_MID_SPLIT_W_OFFSET_MASK    BITS(0,31)                                   /*!< NACC REG NACC IN FM SPLIT W OFFSET1: IN_FM_MID_SPLIT_W_OFFSET Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET1_IN_FM_MID_SPLIT_W_OFFSET_OFS     0U                                          /*!< NACC REG NACC IN FM SPLIT W OFFSET1: IN_FM_MID_SPLIT_W_OFFSET Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET1_IN_FM_MID_SPLIT_W_OFFSET(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM SPLIT W OFFSET1: IN_FM_MID_SPLIT_W_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM_SPLIT_H_OFFSET Register definition ===== */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET_IN_FM_START_SPLIT_H_OFFSET_MASK    BITS(0,31)                                   /*!< NACC REG NACC IN FM SPLIT H OFFSET: IN_FM_START_SPLIT_H_OFFSET Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET_IN_FM_START_SPLIT_H_OFFSET_OFS     0U                                          /*!< NACC REG NACC IN FM SPLIT H OFFSET: IN_FM_START_SPLIT_H_OFFSET Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET_IN_FM_START_SPLIT_H_OFFSET(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM SPLIT H OFFSET: IN_FM_START_SPLIT_H_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM_SPLIT_H_OFFSET1 Register definition ===== */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET1_IN_FM_MID_SPLIT_H_OV_OFFSET_MASK    BITS(0,31)                                   /*!< NACC REG NACC IN FM SPLIT H OFFSET1: IN_FM_MID_SPLIT_H_OV_OFFSET Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET1_IN_FM_MID_SPLIT_H_OV_OFFSET_OFS     0U                                          /*!< NACC REG NACC IN FM SPLIT H OFFSET1: IN_FM_MID_SPLIT_H_OV_OFFSET Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET1_IN_FM_MID_SPLIT_H_OV_OFFSET(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM SPLIT H OFFSET1: IN_FM_MID_SPLIT_H_OV_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_IN_FM_SPLIT_H_OFFSET2 Register definition ===== */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET2_IN_FM_MID_SPLIT_H_AVG_OFFSET_MASK    BITS(0,31)                                   /*!< NACC REG NACC IN FM SPLIT H OFFSET2: IN_FM_MID_SPLIT_H_AVG_OFFSET Bit Mask */  
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET2_IN_FM_MID_SPLIT_H_AVG_OFFSET_OFS     0U                                          /*!< NACC REG NACC IN FM SPLIT H OFFSET2: IN_FM_MID_SPLIT_H_AVG_OFFSET Bit Offset */
#define NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET2_IN_FM_MID_SPLIT_H_AVG_OFFSET(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC IN FM SPLIT H OFFSET2: IN_FM_MID_SPLIT_H_AVG_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_OUT_FM_SPLIT_H_OFFSET Register definition ===== */
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET_OUT_FM_START_SPLIT_H_OFFSET_MASK    BITS(0,31)                                   /*!< NACC REG NACC OUT FM SPLIT H OFFSET: OUT_FM_START_SPLIT_H_OFFSET Bit Mask */  
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET_OUT_FM_START_SPLIT_H_OFFSET_OFS     0U                                          /*!< NACC REG NACC OUT FM SPLIT H OFFSET: OUT_FM_START_SPLIT_H_OFFSET Bit Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET_OUT_FM_START_SPLIT_H_OFFSET(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC OUT FM SPLIT H OFFSET: OUT_FM_START_SPLIT_H_OFFSET Bit Value */  

 /* ===== NACC REG NACC_OUT_FM_SPLIT_H_OFFSET1 Register definition ===== */
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET1_OUT_FM_MID_SPLIT_H_OFFSET_MASK    BITS(0,31)                                   /*!< NACC REG NACC OUT FM SPLIT H OFFSET1: OUT_FM_MID_SPLIT_H_OFFSET Bit Mask */  
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET1_OUT_FM_MID_SPLIT_H_OFFSET_OFS     0U                                          /*!< NACC REG NACC OUT FM SPLIT H OFFSET1: OUT_FM_MID_SPLIT_H_OFFSET Bit Offset */
#define NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET1_OUT_FM_MID_SPLIT_H_OFFSET(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC OUT FM SPLIT H OFFSET1: OUT_FM_MID_SPLIT_H_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_BROADCAST_CTRL Register definition ===== */
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_MASK          BITS(0,1)                                   /*!< NACC REG NACC BROADCAST CTRL: BROADCAST_MODE Bit Mask */  
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_OFS           0U                                          /*!< NACC REG NACC BROADCAST CTRL: BROADCAST_MODE Bit Offset */
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE(regval)       (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC BROADCAST CTRL: BROADCAST_MODE Bit Value */  
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_NONE               NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE(0)                                   /*!< NONE */
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_1                  NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE(1)                                   /*!< 1 */
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_2                  NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE(2)                                   /*!< 2 */

/**
  * \brief Check the NACC_REG nacc_broadcast_ctrl broadcast_mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid broadcast_mode bits.
  * \retval 1 This is a valid broadcast_mode bits.
  */
#define IS_NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE(regval)         (\
                                   ((regval) == NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_NONE                ) || \
                                   ((regval) == NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_1                   ) || \
                                   ((regval) == NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE_2                   )  \
                                                 )

#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_NUM_MASK           BITS(2,7)                                   /*!< NACC REG NACC BROADCAST CTRL: BROADCAST_NUM Bit Mask */  
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_NUM_OFS            2U                                          /*!< NACC REG NACC BROADCAST CTRL: BROADCAST_NUM Bit Offset */
#define NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_NUM(regval)        (BITS(2,7) & ((uint32_t)(regval) << 2))        /*!< NACC REG NACC BROADCAST CTRL: BROADCAST_NUM Bit Value */  
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_MASK    BITS(16,19)                                   /*!< NACC REG NACC BROADCAST CTRL: ELEMENT_BROADCAST_MODE Bit Mask */  
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_OFS     16U                                          /*!< NACC REG NACC BROADCAST CTRL: ELEMENT_BROADCAST_MODE Bit Offset */
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(regval) (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC BROADCAST CTRL: ELEMENT_BROADCAST_MODE Bit Value */  
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_W_CH             NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(1)                                   /*!< FM_W_CH */
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_H_CH             NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(2)                                   /*!< FM_H_CH */
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FIX_DATA             NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(3)                                   /*!< FIX_DATA */
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_W             NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(4)                                   /*!< FM_W */
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_H             NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(5)                                   /*!< FM_H */
#define NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_W_H             NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(6)                                   /*!< FM_W_H */

/**
  * \brief Check the NACC_REG nacc_broadcast_ctrl element_broadcast_mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid element_broadcast_mode bits.
  * \retval 1 This is a valid element_broadcast_mode bits.
  */
#define IS_NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(regval)   (\
                             ((regval) == NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_W_CH             ) || \
                             ((regval) == NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_H_CH             ) || \
                             ((regval) == NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FIX_DATA            ) || \
                             ((regval) == NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_W                ) || \
                             ((regval) == NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_H                ) || \
                             ((regval) == NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE_FM_W_H              )  \
                                                 )

 /* ===== NACC REG NACC_BROADCAST_CTRL1 Register definition ===== */
#define NACC_REG_NACC_BROADCAST_CTRL1_BROADCAST_OVER_EN_MASK       BITS(0,31)                                   /*!< NACC REG NACC BROADCAST CTRL1: BROADCAST_OVER_EN Bit Mask */  
#define NACC_REG_NACC_BROADCAST_CTRL1_BROADCAST_OVER_EN_OFS        0U                                          /*!< NACC REG NACC BROADCAST CTRL1: BROADCAST_OVER_EN Bit Offset */
#define NACC_REG_NACC_BROADCAST_CTRL1_BROADCAST_OVER_EN(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC BROADCAST CTRL1: BROADCAST_OVER_EN Bit Value */  
 
 /* ===== NACC REG NACC_BROADCAST_DMA Register definition ===== */
#define NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_OV_OFFSET_MASK    BITS(0,9)                                   /*!< NACC REG NACC BROADCAST DMA: IN_DMA_UNICAST_OV_OFFSET Bit Mask */  
#define NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_OV_OFFSET_OFS     0U                                          /*!< NACC REG NACC BROADCAST DMA: IN_DMA_UNICAST_OV_OFFSET Bit Offset */
#define NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_OV_OFFSET(regval) (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC BROADCAST DMA: IN_DMA_UNICAST_OV_OFFSET Bit Value */  
#define NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_AVG_OFFSET_MASK    BITS(10,19)                                   /*!< NACC REG NACC BROADCAST DMA: IN_DMA_UNICAST_AVG_OFFSET Bit Mask */  
#define NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_AVG_OFFSET_OFS     10U                                          /*!< NACC REG NACC BROADCAST DMA: IN_DMA_UNICAST_AVG_OFFSET Bit Offset */
#define NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_AVG_OFFSET(regval) (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< NACC REG NACC BROADCAST DMA: IN_DMA_UNICAST_AVG_OFFSET Bit Value */  
#define NACC_REG_NACC_BROADCAST_DMA_EU_BIAS_START_OFFSET_MASK    BITS(20,27)                                   /*!< NACC REG NACC BROADCAST DMA: EU_BIAS_START_OFFSET Bit Mask */  
#define NACC_REG_NACC_BROADCAST_DMA_EU_BIAS_START_OFFSET_OFS     20U                                          /*!< NACC REG NACC BROADCAST DMA: EU_BIAS_START_OFFSET Bit Offset */
#define NACC_REG_NACC_BROADCAST_DMA_EU_BIAS_START_OFFSET(regval) (BITS(20,27) & ((uint32_t)(regval) << 20))        /*!< NACC REG NACC BROADCAST DMA: EU_BIAS_START_OFFSET Bit Value */  
 
 /* ===== NACC REG NACC_BROADCAST_SPLIT Register definition ===== */
#define NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_OV_HEIGHT_MASK    BITS(0,15)                                   /*!< NACC REG NACC BROADCAST SPLIT: OUT_FM_SPLIT_OV_HEIGHT Bit Mask */  
#define NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_OV_HEIGHT_OFS     0U                                          /*!< NACC REG NACC BROADCAST SPLIT: OUT_FM_SPLIT_OV_HEIGHT Bit Offset */
#define NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_OV_HEIGHT(regval) (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC BROADCAST SPLIT: OUT_FM_SPLIT_OV_HEIGHT Bit Value */  
#define NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_AVG_HEIGHT_MASK    BITS(16,31)                                   /*!< NACC REG NACC BROADCAST SPLIT: OUT_FM_SPLIT_AVG_HEIGHT Bit Mask */  
#define NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_AVG_HEIGHT_OFS     16U                                          /*!< NACC REG NACC BROADCAST SPLIT: OUT_FM_SPLIT_AVG_HEIGHT Bit Offset */
#define NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_AVG_HEIGHT(regval) (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< NACC REG NACC BROADCAST SPLIT: OUT_FM_SPLIT_AVG_HEIGHT Bit Value */  
 
 /* ===== NACC REG NACC_ELEMENT_QUANT1_MULT Register definition ===== */
#define NACC_REG_NACC_ELEMENT_QUANT1_MULT_IN_ELEMENT_MULT1_MASK        BITS(0,31)                                   /*!< NACC REG NACC ELEMENT QUANT1 MULT: IN_ELEMENT_MULT1 Bit Mask */  
#define NACC_REG_NACC_ELEMENT_QUANT1_MULT_IN_ELEMENT_MULT1_OFS         0U                                          /*!< NACC REG NACC ELEMENT QUANT1 MULT: IN_ELEMENT_MULT1 Bit Offset */
#define NACC_REG_NACC_ELEMENT_QUANT1_MULT_IN_ELEMENT_MULT1(regval)     (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ELEMENT QUANT1 MULT: IN_ELEMENT_MULT1 Bit Value */  
 
 /* ===== NACC REG NACC_ELEMENT_QUANT1_SHIFT Register definition ===== */
#define NACC_REG_NACC_ELEMENT_QUANT1_SHIFT_IN_ELEMENT_SHIFT1_MASK       BITS(0,31)                                   /*!< NACC REG NACC ELEMENT QUANT1 SHIFT: IN_ELEMENT_SHIFT1 Bit Mask */  
#define NACC_REG_NACC_ELEMENT_QUANT1_SHIFT_IN_ELEMENT_SHIFT1_OFS        0U                                          /*!< NACC REG NACC ELEMENT QUANT1 SHIFT: IN_ELEMENT_SHIFT1 Bit Offset */
#define NACC_REG_NACC_ELEMENT_QUANT1_SHIFT_IN_ELEMENT_SHIFT1(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ELEMENT QUANT1 SHIFT: IN_ELEMENT_SHIFT1 Bit Value */  
 
 /* ===== NACC REG NACC_ELEMENT_QUANT2_MULT Register definition ===== */
#define NACC_REG_NACC_ELEMENT_QUANT2_MULT_IN_ELEMENT_MULT2_MASK        BITS(0,31)                                   /*!< NACC REG NACC ELEMENT QUANT2 MULT: IN_ELEMENT_MULT2 Bit Mask */  
#define NACC_REG_NACC_ELEMENT_QUANT2_MULT_IN_ELEMENT_MULT2_OFS         0U                                          /*!< NACC REG NACC ELEMENT QUANT2 MULT: IN_ELEMENT_MULT2 Bit Offset */
#define NACC_REG_NACC_ELEMENT_QUANT2_MULT_IN_ELEMENT_MULT2(regval)     (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ELEMENT QUANT2 MULT: IN_ELEMENT_MULT2 Bit Value */  
 
 /* ===== NACC REG NACC_ELEMENT_QUANT2_SHIFT Register definition ===== */
#define NACC_REG_NACC_ELEMENT_QUANT2_SHIFT_IN_ELEMENT_SHIFT2_MASK       BITS(0,31)                                   /*!< NACC REG NACC ELEMENT QUANT2 SHIFT: IN_ELEMENT_SHIFT2 Bit Mask */  
#define NACC_REG_NACC_ELEMENT_QUANT2_SHIFT_IN_ELEMENT_SHIFT2_OFS        0U                                          /*!< NACC REG NACC ELEMENT QUANT2 SHIFT: IN_ELEMENT_SHIFT2 Bit Offset */
#define NACC_REG_NACC_ELEMENT_QUANT2_SHIFT_IN_ELEMENT_SHIFT2(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC ELEMENT QUANT2 SHIFT: IN_ELEMENT_SHIFT2 Bit Value */  
 
 /* ===== NACC REG NACC_PARA_MEM_RANGE Register definition ===== */
#define NACC_REG_NACC_PARA_MEM_RANGE_QUANT_MULT_MEM_BASE_MASK     BITS(0,9)                                   /*!< NACC REG NACC PARA MEM RANGE: QUANT_MULT_MEM_BASE Bit Mask */  
#define NACC_REG_NACC_PARA_MEM_RANGE_QUANT_MULT_MEM_BASE_OFS      0U                                          /*!< NACC REG NACC PARA MEM RANGE: QUANT_MULT_MEM_BASE Bit Offset */
#define NACC_REG_NACC_PARA_MEM_RANGE_QUANT_MULT_MEM_BASE(regval)  (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< NACC REG NACC PARA MEM RANGE: QUANT_MULT_MEM_BASE Bit Value */  
#define NACC_REG_NACC_PARA_MEM_RANGE_QUANT_SHIFT_MEM_BASE_MASK    BITS(10,19)                                   /*!< NACC REG NACC PARA MEM RANGE: QUANT_SHIFT_MEM_BASE Bit Mask */  
#define NACC_REG_NACC_PARA_MEM_RANGE_QUANT_SHIFT_MEM_BASE_OFS     10U                                          /*!< NACC REG NACC PARA MEM RANGE: QUANT_SHIFT_MEM_BASE Bit Offset */
#define NACC_REG_NACC_PARA_MEM_RANGE_QUANT_SHIFT_MEM_BASE(regval) (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< NACC REG NACC PARA MEM RANGE: QUANT_SHIFT_MEM_BASE Bit Value */  
#define NACC_REG_NACC_PARA_MEM_RANGE_BIAS_MEM_BASE_MASK           BITS(20,29)                                   /*!< NACC REG NACC PARA MEM RANGE: BIAS_MEM_BASE Bit Mask */  
#define NACC_REG_NACC_PARA_MEM_RANGE_BIAS_MEM_BASE_OFS            20U                                          /*!< NACC REG NACC PARA MEM RANGE: BIAS_MEM_BASE Bit Offset */
#define NACC_REG_NACC_PARA_MEM_RANGE_BIAS_MEM_BASE(regval)        (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< NACC REG NACC PARA MEM RANGE: BIAS_MEM_BASE Bit Value */  
 
 /* ===== NACC REG NACC_VERSION Register definition ===== */
#define NACC_REG_NACC_VERSION_VERSION                      BITS(0,31)                

/*
-4¡¯b0000: convolution
-4¡¯b0001: matrix multiply
-4¡¯b0010: RGB  convolution
-4¡¯b0011: depthwise convolution
-4¡¯b0100: full connect
-4¡¯b0101: NONE
*/
#define NACC_CTRL_CONV_MODE_CONV               NACC_REG_NACC_CTRL_CONV_MODE(0)
#define NACC_CTRL_CONV_MODE_MATRIX             NACC_REG_NACC_CTRL_CONV_MODE(1)
#define NACC_CTRL_CONV_MODE_RGB                NACC_REG_NACC_CTRL_CONV_MODE(2)
#define NACC_CTRL_CONV_MODE_DEPWISE_CONV       NACC_REG_NACC_CTRL_CONV_MODE(3)
#define NACC_CTRL_CONV_MODE_FULL_CONNECT       NACC_REG_NACC_CTRL_CONV_MODE(4)
#define NACC_CTRL_CONV_MODE_NONE               NACC_REG_NACC_CTRL_CONV_MODE(5)

/*
-4¡¯b0000: max pooling
-4¡¯b0001: avg pooling
-4¡¯b0010: NONE
*/
#define NACC_CTRL_POOL_MODE_MAX                NACC_REG_NACC_CTRL_POOL_MODE(0)
#define NACC_CTRL_POOL_MODE_AVG                NACC_REG_NACC_CTRL_POOL_MODE(1)
#define NACC_CTRL_POOL_MODE_NONE               NACC_REG_NACC_CTRL_POOL_MODE(2)
/*
-4¡¯b0000: Relu
-4¡¯b0001: Relu6
-4¡¯b0010: tanh
-4¡¯b0011: sigmod
-4¡¯b0100: NONE
*/
#define NACC_CTRL_ACT_MODE_RELU                 NACC_REG_NACC_CTRL_ACT_MODE(0)
#define NACC_CTRL_ACT_MODE_RELU6                NACC_REG_NACC_CTRL_ACT_MODE(1)
#define NACC_CTRL_ACT_MODE_TANH                 NACC_REG_NACC_CTRL_ACT_MODE(2)
#define NACC_CTRL_ACT_MODE_SIGMOD               NACC_REG_NACC_CTRL_ACT_MODE(3)
#define NACC_CTRL_ACT_MODE_NONE                 NACC_REG_NACC_CTRL_ACT_MODE(4)

#define NACC_CTRL_START_ENABLE                  NACC_REG_NACC_CTRL_START_VAL(1)
#define NACC_CTRL_START_DISABLE                 NACC_REG_NACC_CTRL_START_VAL(0)

#define NACC_CTRL_QUANT_ENABLE                  NACC_REG_NACC_CTRL_QUANT_EN_VAL(1)
#define NACC_CTRL_QUANT_DISABLE                 NACC_REG_NACC_CTRL_QUANT_EN_VAL(0)

#define NACC_CTRL_BIAS_ENABLE                   NACC_REG_NACC_CTRL_BIAS_EN_VAL(1)
#define NACC_CTRL_BIAS_DISABLE                  NACC_REG_NACC_CTRL_BIAS_EN_VAL(0)

#define NACC_CTRL_FM_UPD_ENABLE                 NACC_REG_NACC_CTRL_FM_UPD_VAL(1)
#define NACC_CTRL_FM_UPD_DISABLE                NACC_REG_NACC_CTRL_FM_UPD_VAL(0)

#define NACC_CTRL_K_UPD_ENABLE                  NACC_REG_NACC_CTRL_K_UPD_VAL(1)
#define NACC_CTRL_K_UPD_DISABLE                 NACC_REG_NACC_CTRL_K_UPD_VAL(0)

#define NACC_CTRL_IM2COL_EN_ENABLE              NACC_REG_NACC_CTRL_IM2COL_EN_VAL(1)
#define NACC_CTRL_IM2COL_EN_DISABLE             NACC_REG_NACC_CTRL_IM2COL_EN_VAL(0)

#define NACC_CTRL_ELEMENT_EN_ENABLE             NACC_REG_NACC_CTRL_ELEMENT_EN_VAL(1)
#define NACC_CTRL_ELEMENT_EN_DISABLE            NACC_REG_NACC_CTRL_ELEMENT_EN_VAL(0)

#define NACC_CTRL_ELEMENT_INPUT_QUANT_EN_ENABLE             NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_VAL(1)
#define NACC_CTRL_ELEMENT_INPUT_QUANT_EN_DISABLE            NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_VAL(0)

#define NACC_INT_STATUS_BUS_WR_ERR_INTR              NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR_VAL(1)
#define NACC_INT_STATUS_BUS_RD_ERR_INTR              NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR_VAL(1)
#define NACC_INT_STATUS_FULL_TRANS_DONE_INTR         NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR_VAL(1)

#define NACC_INT_EN_FULL_TRANS_DONE_INTR_EN NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN_VAL(1)

#define NACC_ELEMENTWISE_ELEMENTWISE_MODE_ADD        NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE(2)
#define NACC_ELEMENTWISE_ELEMENTWISE_MODE_MUL_S16_S8 NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE(4)
#define NACC_ELEMENTWISE_ELEMENTWISE_MODE_MUL        NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE(8)

#define NACC_MAX(A, B) ((A) > (B) ? (A) : (B))
#define NACC_MIN(A, B) ((A) < (B) ? (A) : (B))

void NACC_Init(NACC_HandleTypeDef *hnacc);
void NACC_FcnStart(NACC_HandleTypeDef *hnacc);
void NACC_FcnStop(NACC_HandleTypeDef *hnacc);
void NACC_SetDefaultConfig(NACC_HandleTypeDef *hnacc);
void NACC_DMAParamsInit(NACC_HandleTypeDef *hnacc);
void NACC_SetBiasStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr);
void NACC_BiasConfig(NACC_HandleTypeDef *hnacc);
void NACC_QuantConfig(NACC_HandleTypeDef *hnacc);
void NACC_MatrixSizeConfig(NACC_HandleTypeDef *hnacc);
void NACC_SetInFeatureImageStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr);
void NACC_SetOutFeatureImageStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr);
void NACC_InOutFeatureImageConfig(NACC_HandleTypeDef *hnacc);
void NACC_SetConvKernelStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr);
void NACC_ConvKernelConfig(NACC_HandleTypeDef *hnacc);
void NACC_SetActFcnLutStartAddr(NACC_HandleTypeDef *hnacc, uint32_t addr);
void NACC_ActiveFcnConfig(NACC_HandleTypeDef *hnacc);
void NACC_ConvParasConfig(NACC_HandleTypeDef *hnacc);
void NACC_FullConnectConfig(NACC_HandleTypeDef *hnacc, uint16_t size, uint16_t bias, uint16_t out);
void NACC_ClearITPendingBit(NACC_HandleTypeDef *hnacc, uint32_t NACC_IT);
void NACC_ITConfig(NACC_HandleTypeDef *hnacc, ControlStatus NewState, uint32_t NACC_IT);
FlagStatus NACC_GetITStatus(NACC_HandleTypeDef *hnacc, uint32_t NACC_IT);

#ifdef __cplusplus
}
#endif

#endif
/* _NS_GMC_H */
