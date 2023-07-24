/*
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

#ifndef _NS_DISP_H_
#define _NS_DISP_H_
/*!
 * \file     ns_disp.h
 * \brief    This file contains all the functions prototypes for the DISP firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"

#define MAX_LAYER  2      /*!< layer 0 & 1 */

/**
  * @brief  DISP color structure definition
  */
typedef struct
{
    uint8_t Blue;                    /*!< Configures the blue value.
                                          This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
    uint8_t Green;                   /*!< Configures the green value.
                                          This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
    uint8_t Red;                     /*!< Configures the red value.
                                          This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
    uint8_t Reserved;                /*!< Reserved 0xFF */
} DISP_ColorTypeDef;

/**
  * @brief  DISP Init structure definition
  */
typedef struct
{
    uint32_t            HSPolarity;                /*!< configures the horizontal synchronization polarity.
                                                        This parameter can be one value of @ref DISP_GCR_HSPOL_VAL */
    uint32_t            VSPolarity;                /*!< configures the vertical synchronization polarity.
                                                        This parameter can be one value of @ref DISP_GCR_VSPOL_VAL */
    uint32_t            DEPolarity;                /*!< configures the data enable polarity.
                                                        This parameter can be one of value of @ref DISP_GCR_DEPOL_VAL */
    uint32_t            PCPolarity;                /*!< configures the pixel clock polarity.
                                                        This parameter can be one of value of @ref DISP_GCR_PCPOL_VAL */
    uint32_t            HorizontalSync;            /*!< configures the number of Horizontal synchronization width.
                                                        This parameter must be a number between Min_Data = 0x000 and Max_Data = 0xFFF. */
    uint32_t            VerticalSync;              /*!< configures the number of Vertical synchronization height.
                                                        This parameter must be a number between Min_Data = 0x000 and Max_Data = 0x7FF. */
    uint32_t            AccumulatedHBP;            /*!< configures the accumulated horizontal back porch width.
                                                        This parameter must be a number between Min_Data = HorizontalSync and Max_Data = 0xFFF. */
    uint32_t            AccumulatedVBP;            /*!< configures the accumulated vertical back porch height.
                                                        This parameter must be a number between Min_Data = VerticalSync and Max_Data = 0x7FF. */
    uint32_t            AccumulatedActiveW;        /*!< configures the accumulated active width.
                                                        This parameter must be a number between Min_Data = AccumulatedHBP and Max_Data = 0xFFF. */
    uint32_t            AccumulatedActiveH;        /*!< configures the accumulated active height.
                                                        This parameter must be a number between Min_Data = AccumulatedVBP and Max_Data = 0x7FF. */
    uint32_t            TotalWidth;                /*!< configures the total width.
                                                        This parameter must be a number between Min_Data = AccumulatedActiveW and Max_Data = 0xFFF. */
    uint32_t            TotalHeigh;                /*!< configures the total height.
                                                        This parameter must be a number between Min_Data = AccumulatedActiveH and Max_Data = 0x7FF. */
    DISP_ColorTypeDef   Backcolor;                 /*!< Configures the background color. */
} DISP_InitTypeDef;

/**
  * @brief  DISP Layer structure definition
  */
typedef struct
{
    uint32_t WindowX0;                   /*!< Configures the Window Horizontal Start Position.
                                              This parameter must be a number between Min_Data = 0x000 and Max_Data = 0xFFF. */
    uint32_t WindowX1;                   /*!< Configures the Window Horizontal Stop Position.
                                              This parameter must be a number between Min_Data = 0x000 and Max_Data = 0xFFF. */
    uint32_t WindowY0;                   /*!< Configures the Window vertical Start Position.
                                              This parameter must be a number between Min_Data = 0x000 and Max_Data = 0xFFF. */
    uint32_t WindowY1;                   /*!< Configures the Window vertical Stop Position.
                                              This parameter must be a number between Min_Data = 0x0000 and Max_Data = 0xFFFF. */
    uint32_t PixelFormat;                /*!< Specifies the pixel format. */
    uint32_t Alpha;                      /*!< Specifies the constant alpha used for blending.
                                              This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
    uint32_t Alpha0;                     /*!< Configures the default alpha value.
                                              This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
    uint32_t AlphaConfig;
    uint32_t BlendingFactor1;            /*!< Select the blending factor 1.
                                              This parameter can be one of value of: DISP_L0BFCR_BF1_CA, DISP_L0BFCR_BF1_PAXCA */
    uint32_t BlendingFactor2;            /*!< Select the blending factor 2.
                                              This parameter can be one of value of: DISP_L0BFCR_BF2_1_MINUS_CA, DISP_L0BFCR_BF2_1_MINUS_PAXCA */
    uint32_t FBStartAddress;             /*!< Configures the color frame buffer address */

    uint32_t ImageWidth;                 /*!< Configures the color frame buffer line length.
                                              This parameter must be a number between Min_Data = 0x0000 and Max_Data = 0x1FFF. */
    uint32_t ImageHeight;                /*!< Specifies the number of line in frame buffer.
                                              This parameter must be a number between Min_Data = 0x000 and Max_Data = 0x7FF. */
    DISP_ColorTypeDef   Backcolor;       /*!< Configures the layer background color. */
} DISP_LayerCfgTypeDef;

/**
  * @brief  DISP handle Structure definition
  */
typedef struct
{
    DISP_TypeDef                *Instance;                /*!< DISP Register base address */
    DISP_InitTypeDef            Init;                     /*!< DISP initial parameters */
    DISP_LayerCfgTypeDef        LayerCfg[MAX_LAYER];      /*!< DISP Layers parameters */
} DISP_HandleTypeDef;

#define DISP_VERSION_OFFSET                                            0x4 /*!< DISP Version Register */
#define DISP_SSCR_OFFSET                                               0x8 /*!< Synchronization Size Configuration Register */
#define DISP_BPCR_OFFSET                                               0xc /*!< Back Porch Configuration Register */
#define DISP_AWCR_OFFSET                                               0x10 /*!< Active Width Configuration Register */
#define DISP_TWCR_OFFSET                                               0x14 /*!< Total Width Configuration Register */
#define DISP_GCR_OFFSET                                                0x18 /*!< Global Control Register */
#define DISP_SRCR_OFFSET                                               0x24 /*!< Shadow Reload Configuration Register */
#define DISP_BCCR_OFFSET                                               0x2c /*!< Background Color Configuration Register */
#define DISP_IER_OFFSET                                                0x34 /*!< Interrupt Enable Register */
#define DISP_ISR_OFFSET                                                0x38 /*!< Interrupt Status Register */
#define DISP_ICR_OFFSET                                                0x3c /*!< Interrupt Clear Register */
#define DISP_LIPCR_OFFSET                                              0x40 /*!< Line Interrupt Position Configuration Register */
#define DISP_CPSR_OFFSET                                               0x44 /*!< Current Position Status Register */
#define DISP_CDSR_OFFSET                                               0x48 /*!< Current Display Status Register */
#define DISP_EAV_OFFSET                                                0x4c /*!< End of active video in line blanking area */
#define DISP_SAV_OFFSET                                                0x50 /*!< Start of active video in line blanking area */
#define DISP_L0CR_OFFSET                                               0x84 /*!< Layer 0 Control Register */
#define DISP_L1CR_OFFSET                                               0x104 /*!< Layer 1 Control Register */
#define DISP_L0WHPCR_OFFSET                                            0x88 /*!< Layer 0 Window Horizontal Position Configuration Register */
#define DISP_L1WHPCR_OFFSET                                            0x108 /*!< Layer 1 Window Horizontal Position Configuration Register */
#define DISP_L0WVPCR_OFFSET                                            0x8c /*!< Layer 0 Window Vertical Position Configuration Register */
#define DISP_L1WVPCR_OFFSET                                            0x10c /*!< Layer 1 Window Vertical Position Configuration Register */
#define DISP_L0CKCR_OFFSET                                             0x90 /*!< Layer 0 Color Keying Configuration Register */
#define DISP_L1CKCR_OFFSET                                             0x110 /*!< Layer 1 Color Keying Configuration Register */
#define DISP_L0PFCR_OFFSET                                             0x94 /*!< Layer 0 Pixel Format Configuration Register */
#define DISP_L1PFCR_OFFSET                                             0x114 /*!< Layer 1 Pixel Format Configuration Register */
#define DISP_L0CACR_OFFSET                                             0x98 /*!< Layer 0 Constant Alpha Configuration Register */
#define DISP_L1CACR_OFFSET                                             0x118 /*!< Layer 1 Constant Alpha Configuration Register */
#define DISP_L0DCCR_OFFSET                                             0x9c /*!< Layer 0 Default Color Configuration Register */
#define DISP_L1DCCR_OFFSET                                             0x11c /*!< Layer 1 Default Color Configuration Register */
#define DISP_L0BFCR_OFFSET                                             0xa0 /*!< Layer 0 Blending Factors Configuration Register */
#define DISP_L1BFCR_OFFSET                                             0x120 /*!< Layer 1 Blending Factors Configuration Register */
#define DISP_L0MIR_OFFSET                                              0xa4 /*!< The register decides whether to turn on Layer 0 horizontal mirroring or vertical mirroring */
#define DISP_L1MIR_OFFSET                                              0x124 /*!< The register decides whether to turn on Layer 1 horizontal mirroring or vertical mirroring */
#define DISP_L0PIX_ALPHA_OFFSET                                        0xa8 /*!< If the layer 0 input pixel format has not alpha, the register can configure alpha value */
#define DISP_L1PIX_ALPHA_OFFSET                                        0x128 /*!< If the layer 1 input pixel format has not alpha, the register can configure alpha value */
#define DISP_L0CFBAR_OFFSET                                            0xac /*!< Layer 0 Color Frame Buffer Address Register */
#define DISP_L1CFBAR_OFFSET                                            0x12c /*!< Layer 1 Color Frame Buffer Address Register */
#define DISP_L0CFBLR_OFFSET                                            0xb0 /*!< Layer 0 Color Frame Buffer Length Register */
#define DISP_L1CFBLR_OFFSET                                            0x130 /*!< Layer 1 Color Frame Buffer Length Register */
#define DISP_L0CFBLNR_OFFSET                                           0xb4 /*!< Layer 0 Color Frame Buffer Line Number Register */
#define DISP_L1CFBLNR_OFFSET                                           0x134 /*!< Layer 1 Color Frame Buffer Line Number Register */
#define DISP_L0CR_ACTIVE_OFFSET                                        0x254 /*!< Layer 0 Control Register Active */
#define DISP_L1CR_ACTIVE_OFFSET                                        0x2d4 /*!< Layer 1 Control Register Active */
#define DISP_L0WHPCR_ACTIVE_OFFSET                                     0x258 /*!< Layer 0 Window Horizontal Position Configuration Register Active */
#define DISP_L1WHPCR_ACTIVE_OFFSET                                     0x2d8 /*!< Layer 1 Window Horizontal Position Configuration Register Active */
#define DISP_L0WVPCR_ACTIVE_OFFSET                                     0x25c /*!< Layer 0 Window Vertical Position Configuration Register Active */
#define DISP_L1WVPCR_ACTIVE_OFFSET                                     0x2dc /*!< Layer 1 Window Vertical Position Configuration Register Active */
#define DISP_L0CKCR_ACTIVE_OFFSET                                      0x260 /*!< Layer 0 Color Keying Configuration Register Active */
#define DISP_L1CKCR_ACTIVE_OFFSET                                      0x2e0 /*!< Layer 1 Color Keying Configuration Register Active */
#define DISP_L0PFCR_ACTIVE_OFFSET                                      0x264 /*!< Layer 0 Pixel Format Configuration Register Active */
#define DISP_L1PFCR_ACTIVE_OFFSET                                      0x2e4 /*!< Layer 1 Pixel Format Configuration Register Active */
#define DISP_L0CACR_ACTIVE_OFFSET                                      0x268 /*!< Layer 0 Constant Alpha Configuration Register Active */
#define DISP_L1CACR_ACTIVE_OFFSET                                      0x2e8 /*!< Layer 1 Constant Alpha Configuration Register Active */
#define DISP_L0DCCR_ACTIVE_OFFSET                                      0x26c /*!< Layer 0 Default Color Configuration Register Active */
#define DISP_L1DCCR_ACTIVE_OFFSET                                      0x2ec /*!< Layer 1 Default Color Configuration Register Active */
#define DISP_L0BFCR_ACTIVE_OFFSET                                      0x270 /*!< Layer 0 Blending Factors Configuration Register Active */
#define DISP_L1BFCR_ACTIVE_OFFSET                                      0x2f0 /*!< Layer 1 Blending Factors Configuration Register Active */
#define DISP_L0MIR_ACTIVE_OFFSET                                       0x274 /*!< Layer 0 Mirroring Register Active */
#define DISP_L1MIR_ACTIVE_OFFSET                                       0x2f4 /*!< Layer 1 Mirroring Register Active */
#define DISP_L0PIX_ALPHA_ACTIVE_OFFSET                                 0x278 /*!< Layer 0 Alpha Data Register Active */
#define DISP_L1PIX_ALPHA_ACTIVE_OFFSET                                 0x2f8 /*!< Layer 1 Alpha Data Register Active */
#define DISP_L0CFBAR_ACTIVE_OFFSET                                     0x27c /*!< Layer 0 Color Frame Buffer Address Register Active */
#define DISP_L1CFBAR_ACTIVE_OFFSET                                     0x2fc /*!< Layer 1 Color Frame Buffer Address Register Active */
#define DISP_L0CFBLR_ACTIVE_OFFSET                                     0x3d0 /*!< Layer 0 Color Frame Buffer Length Register Active */
#define DISP_L1CFBLR_ACTIVE_OFFSET                                     0x450 /*!< Layer 1 Color Frame Buffer Length Register Active */
#define DISP_L0CFBLNR_ACTIVE_OFFSET                                    0x3d4 /*!< Layer 0 Color Frame Buffer Line Number Register Active */
#define DISP_L1CFBLNR_ACTIVE_OFFSET                                    0x454 /*!< Layer 1 Color Frame Buffer Line Number Register Active */

 /* ===== DISP VERSION Register definition ===== */
#define DISP_VERSION_VER                          BITS(0,31)                
 
 /* ===== DISP SSCR Register definition ===== */
#define DISP_SSCR_VSH_MASK                     BITS(0,10)                                   /*!< DISP SSCR: VSH Bit Mask */  
#define DISP_SSCR_VSH_OFS                      0U                                          /*!< DISP SSCR: VSH Bit Offset */
#define DISP_SSCR_VSH(regval)                  (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP SSCR: VSH Bit Value */  
#define DISP_SSCR_HSW_MASK                     BITS(16,27)                                   /*!< DISP SSCR: HSW Bit Mask */  
#define DISP_SSCR_HSW_OFS                      16U                                          /*!< DISP SSCR: HSW Bit Offset */
#define DISP_SSCR_HSW(regval)                  (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< DISP SSCR: HSW Bit Value */  
 
 /* ===== DISP BPCR Register definition ===== */
#define DISP_BPCR_AVBP_MASK                    BITS(0,10)                                   /*!< DISP BPCR: AVBP Bit Mask */  
#define DISP_BPCR_AVBP_OFS                     0U                                          /*!< DISP BPCR: AVBP Bit Offset */
#define DISP_BPCR_AVBP(regval)                 (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP BPCR: AVBP Bit Value */  
#define DISP_BPCR_AHBP_MASK                    BITS(16,27)                                   /*!< DISP BPCR: AHBP Bit Mask */  
#define DISP_BPCR_AHBP_OFS                     16U                                          /*!< DISP BPCR: AHBP Bit Offset */
#define DISP_BPCR_AHBP(regval)                 (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< DISP BPCR: AHBP Bit Value */  
 
 /* ===== DISP AWCR Register definition ===== */
#define DISP_AWCR_AAH_MASK                     BITS(0,10)                                   /*!< DISP AWCR: AAH Bit Mask */  
#define DISP_AWCR_AAH_OFS                      0U                                          /*!< DISP AWCR: AAH Bit Offset */
#define DISP_AWCR_AAH(regval)                  (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP AWCR: AAH Bit Value */  
#define DISP_AWCR_AAW_MASK                     BITS(16,27)                                   /*!< DISP AWCR: AAW Bit Mask */  
#define DISP_AWCR_AAW_OFS                      16U                                          /*!< DISP AWCR: AAW Bit Offset */
#define DISP_AWCR_AAW(regval)                  (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< DISP AWCR: AAW Bit Value */  
 
 /* ===== DISP TWCR Register definition ===== */
#define DISP_TWCR_TOTALH_MASK                  BITS(0,10)                                   /*!< DISP TWCR: TOTALH Bit Mask */  
#define DISP_TWCR_TOTALH_OFS                   0U                                          /*!< DISP TWCR: TOTALH Bit Offset */
#define DISP_TWCR_TOTALH(regval)               (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP TWCR: TOTALH Bit Value */  
#define DISP_TWCR_TOTALW_MASK                  BITS(16,27)                                   /*!< DISP TWCR: TOTALW Bit Mask */  
#define DISP_TWCR_TOTALW_OFS                   16U                                          /*!< DISP TWCR: TOTALW Bit Offset */
#define DISP_TWCR_TOTALW(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< DISP TWCR: TOTALW Bit Value */  
 
 /* ===== DISP GCR Register definition ===== */
#define DISP_GCR_LTDCEN                       BIT(0)                                      /*!< The controller enable This bit is set and cleared by software - 1'b0: disable: controller disable - 1'b1: enable: controller enable */
#define DISP_GCR_LTDCEN_OFS                   0U                                          /*!< DISP GCR: LTDCEN Bit Offset */
#define DISP_GCR_LTDCEN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP GCR: LTDCEN Bit Value */  
#define DISP_GCR_LTDCEN_DISABLE                    0x0UL                                                 /*!< DISABLE */
#define DISP_GCR_LTDCEN_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP gcr ltdcen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ltdcen bit.
  * \retval 1 This is a valid ltdcen bit.
  */
#define IS_DISP_GCR_LTDCEN(regval)                 (\
                                           ((regval) == DISP_GCR_LTDCEN_DISABLE             ) || \
                                           ((regval) == DISP_GCR_LTDCEN_ENABLE              )  \
                                                 )

#define DISP_GCR_BUSY                         BIT(1)                                      /*!< DISP busy flag,  If the bit has been set,  LTDCEN can not be set */
#define DISP_GCR_BT1120EN                     BIT(2)                                      /*!< BT1120 output format enable - 1'b0: disable: The output color formats is RGB - 1'b1: enable: The output color formats is BT1120 */
#define DISP_GCR_BT1120EN_OFS                 2U                                          /*!< DISP GCR: BT1120EN Bit Offset */
#define DISP_GCR_BT1120EN_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DISP GCR: BT1120EN Bit Value */  
#define DISP_GCR_BT1120EN_DISABLE                  0x0UL                                                 /*!< DISABLE */
#define DISP_GCR_BT1120EN_ENABLE                   BIT(2)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP gcr bt1120en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bt1120en bit.
  * \retval 1 This is a valid bt1120en bit.
  */
#define IS_DISP_GCR_BT1120EN(regval)               (\
                                         ((regval) == DISP_GCR_BT1120EN_DISABLE             ) || \
                                         ((regval) == DISP_GCR_BT1120EN_ENABLE              )  \
                                                 )

#define DISP_GCR_BGREN                        BIT(3)                                      /*!< input sequence is BGR enable - 1'b0: disable: The input color formats is RGB - 1'b1: enable: The input color formats is BGR */
#define DISP_GCR_BGREN_OFS                    3U                                          /*!< DISP GCR: BGREN Bit Offset */
#define DISP_GCR_BGREN_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DISP GCR: BGREN Bit Value */  
#define DISP_GCR_BGREN_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define DISP_GCR_BGREN_ENABLE                      BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP gcr bgren bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bgren bit.
  * \retval 1 This is a valid bgren bit.
  */
#define IS_DISP_GCR_BGREN(regval)                  (\
                                            ((regval) == DISP_GCR_BGREN_DISABLE             ) || \
                                            ((regval) == DISP_GCR_BGREN_ENABLE              )  \
                                                 )

#define DISP_GCR_DBW                          BITS(4,6)                
#define DISP_GCR_DGW                          BITS(8,10)                
#define DISP_GCR_DRW                          BITS(12,14)                
#define DISP_GCR_DEN_MASK                     BITS(16,17)                                   /*!< DISP GCR: DEN Bit Mask */  
#define DISP_GCR_DEN_OFS                      16U                                          /*!< DISP GCR: DEN Bit Offset */
#define DISP_GCR_DEN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< DISP GCR: DEN Bit Value */  
#define DISP_GCR_DEN_DISABLE                       DISP_GCR_DEN(0)                                                   /*!< DISABLE */
#define DISP_GCR_DEN_ENABLE                        DISP_GCR_DEN(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP gcr den bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid den bits.
  * \retval 1 This is a valid den bits.
  */
#define IS_DISP_GCR_DEN(regval)                    (\
                                              ((regval) == DISP_GCR_DEN_DISABLE             ) || \
                                              ((regval) == DISP_GCR_DEN_ENABLE              )  \
                                                 )

#define DISP_GCR_PCPOL                        BIT(28)                                      /*!< pixel clock polarity - 1'b0: active-low: pixel clock polarity is active low. - 1'b1: active-high: pixel clock is active high. */
#define DISP_GCR_PCPOL_OFS                    28U                                          /*!< DISP GCR: PCPOL Bit Offset */
#define DISP_GCR_PCPOL_VAL(regval)                (BIT(28) & ((uint32_t)(regval) << 28))        /*!< DISP GCR: PCPOL Bit Value */  
#define DISP_GCR_PCPOL_ACTIVE_LOW                  0x0UL                                                 /*!< ACTIVE_LOW */
#define DISP_GCR_PCPOL_ACTIVE_HIGH                 BIT(28)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP gcr pcpol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid pcpol bit.
  * \retval 1 This is a valid pcpol bit.
  */
#define IS_DISP_GCR_PCPOL(regval)                  (\
                                            ((regval) == DISP_GCR_PCPOL_ACTIVE_LOW          ) || \
                                            ((regval) == DISP_GCR_PCPOL_ACTIVE_HIGH         )  \
                                                 )

#define DISP_GCR_DEPOL                        BIT(29)                                      /*!< not data enable polarity - 1'b0: active-low: not data enable polarity is active low. - 1'b1: active-high: not data enable polarity is active high. */
#define DISP_GCR_DEPOL_OFS                    29U                                          /*!< DISP GCR: DEPOL Bit Offset */
#define DISP_GCR_DEPOL_VAL(regval)                (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DISP GCR: DEPOL Bit Value */  
#define DISP_GCR_DEPOL_ACTIVE_LOW                  0x0UL                                                 /*!< ACTIVE_LOW */
#define DISP_GCR_DEPOL_ACTIVE_HIGH                 BIT(29)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP gcr depol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid depol bit.
  * \retval 1 This is a valid depol bit.
  */
#define IS_DISP_GCR_DEPOL(regval)                  (\
                                            ((regval) == DISP_GCR_DEPOL_ACTIVE_LOW          ) || \
                                            ((regval) == DISP_GCR_DEPOL_ACTIVE_HIGH         )  \
                                                 )

#define DISP_GCR_VSPOL                        BIT(30)                                      /*!<  vertical synchronization polarity  - 1'b0: active-low: vertical synchronization is active low.  - 1'b1: active-high: vertical synchronization is active high. */
#define DISP_GCR_VSPOL_OFS                    30U                                          /*!< DISP GCR: VSPOL Bit Offset */
#define DISP_GCR_VSPOL_VAL(regval)                (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DISP GCR: VSPOL Bit Value */  
#define DISP_GCR_VSPOL_ACTIVE_LOW                  0x0UL                                                 /*!< ACTIVE_LOW */
#define DISP_GCR_VSPOL_ACTIVE_HIGH                 BIT(30)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP gcr vspol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid vspol bit.
  * \retval 1 This is a valid vspol bit.
  */
#define IS_DISP_GCR_VSPOL(regval)                  (\
                                            ((regval) == DISP_GCR_VSPOL_ACTIVE_LOW          ) || \
                                            ((regval) == DISP_GCR_VSPOL_ACTIVE_HIGH         )  \
                                                 )

#define DISP_GCR_HSPOL                        BIT(31)                                      /*!< horizontal synchronization polarity This bit is set and cleared by software. - 1'b0: active-low: horizontal synchronization polarity is active low. - 1'b1: active-high: horizontal synchronization polarity is active high. */
#define DISP_GCR_HSPOL_OFS                    31U                                          /*!< DISP GCR: HSPOL Bit Offset */
#define DISP_GCR_HSPOL_VAL(regval)                (BIT(31) & ((uint32_t)(regval) << 31))        /*!< DISP GCR: HSPOL Bit Value */  
#define DISP_GCR_HSPOL_ACTIVE_LOW                  0x0UL                                                 /*!< ACTIVE_LOW */
#define DISP_GCR_HSPOL_ACTIVE_HIGH                 BIT(31)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP gcr hspol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid hspol bit.
  * \retval 1 This is a valid hspol bit.
  */
#define IS_DISP_GCR_HSPOL(regval)                  (\
                                            ((regval) == DISP_GCR_HSPOL_ACTIVE_LOW          ) || \
                                            ((regval) == DISP_GCR_HSPOL_ACTIVE_HIGH         )  \
                                                 )

 /* ===== DISP SRCR Register definition ===== */
#define DISP_SRCR_IMR                          BIT(0)                                      /*!< immediate reload - 1'b0: invalid: no effect - 1'b1: im_reload: The shadow registers are reloaded immediately. */
#define DISP_SRCR_IMR_OFS                      0U                                          /*!< DISP SRCR: IMR Bit Offset */
#define DISP_SRCR_IMR_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP SRCR: IMR Bit Value */  
#define DISP_SRCR_IMR_INVALID                       0x0UL                                                /*!< INVALID */
#define DISP_SRCR_IMR_IM_RELOAD                     BIT(0)                                                   /*!< IM_RELOAD */

/**
  * \brief Check the DISP srcr imr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid imr bit.
  * \retval 1 This is a valid imr bit.
  */
#define IS_DISP_SRCR_IMR(regval)                    (\
                                              ((regval) == DISP_SRCR_IMR_INVALID             ) || \
                                              ((regval) == DISP_SRCR_IMR_IM_RELOAD           )  \
                                                 )

#define DISP_SRCR_VBR                          BIT(1)                                      /*!< vertical blanking reload - 1'b0: invalid: no effect - 1'b1: vb_reload: The shadow registers are reloaded during      The vertical blanking period */
#define DISP_SRCR_VBR_OFS                      1U                                          /*!< DISP SRCR: VBR Bit Offset */
#define DISP_SRCR_VBR_VAL(regval)                  (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DISP SRCR: VBR Bit Value */  
#define DISP_SRCR_VBR_INVALID                       0x0UL                                                /*!< INVALID */
#define DISP_SRCR_VBR_VB_RELOAD                     BIT(1)                                                   /*!< VB_RELOAD */

/**
  * \brief Check the DISP srcr vbr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid vbr bit.
  * \retval 1 This is a valid vbr bit.
  */
#define IS_DISP_SRCR_VBR(regval)                    (\
                                              ((regval) == DISP_SRCR_VBR_INVALID             ) || \
                                              ((regval) == DISP_SRCR_VBR_VB_RELOAD           )  \
                                                 )

 /* ===== DISP BCCR Register definition ===== */
#define DISP_BCCR_BCBLUE_MASK                  BITS(0,7)                                   /*!< DISP BCCR: BCBLUE Bit Mask */  
#define DISP_BCCR_BCBLUE_OFS                   0U                                          /*!< DISP BCCR: BCBLUE Bit Offset */
#define DISP_BCCR_BCBLUE(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP BCCR: BCBLUE Bit Value */  
#define DISP_BCCR_BCGREEN_MASK                 BITS(8,15)                                   /*!< DISP BCCR: BCGREEN Bit Mask */  
#define DISP_BCCR_BCGREEN_OFS                  8U                                          /*!< DISP BCCR: BCGREEN Bit Offset */
#define DISP_BCCR_BCGREEN(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DISP BCCR: BCGREEN Bit Value */  
#define DISP_BCCR_BCRED_MASK                   BITS(16,23)                                   /*!< DISP BCCR: BCRED Bit Mask */  
#define DISP_BCCR_BCRED_OFS                    16U                                          /*!< DISP BCCR: BCRED Bit Offset */
#define DISP_BCCR_BCRED(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DISP BCCR: BCRED Bit Value */  
 
 /* ===== DISP IER Register definition ===== */
#define DISP_IER_LIE                          BIT(0)                                      /*!< line interrupt enable - 1'b0: disable: line interrupt disable - 1'b1: enable: line interrupt enable */
#define DISP_IER_LIE_OFS                      0U                                          /*!< DISP IER: LIE Bit Offset */
#define DISP_IER_LIE_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP IER: LIE Bit Value */  
#define DISP_IER_LIE_DISABLE                       0x0UL                                                 /*!< DISABLE */
#define DISP_IER_LIE_ENABLE                        BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP ier lie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid lie bit.
  * \retval 1 This is a valid lie bit.
  */
#define IS_DISP_IER_LIE(regval)                    (\
                                              ((regval) == DISP_IER_LIE_DISABLE             ) || \
                                              ((regval) == DISP_IER_LIE_ENABLE              )  \
                                                 )

#define DISP_IER_FUIE                         BIT(1)                                      /*!< FIFO underrun interrupt enable - 1'b0: disable: FIFO underrun interrupt disable - 1'b1: enable: FIFO underrun Interrupt enable */
#define DISP_IER_FUIE_OFS                     1U                                          /*!< DISP IER: FUIE Bit Offset */
#define DISP_IER_FUIE_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DISP IER: FUIE Bit Value */  
#define DISP_IER_FUIE_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define DISP_IER_FUIE_ENABLE                       BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP ier fuie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fuie bit.
  * \retval 1 This is a valid fuie bit.
  */
#define IS_DISP_IER_FUIE(regval)                   (\
                                             ((regval) == DISP_IER_FUIE_DISABLE             ) || \
                                             ((regval) == DISP_IER_FUIE_ENABLE              )  \
                                                 )

#define DISP_IER_TERRIE                       BIT(2)                                      /*!< transfer error interrupt enable - 1'b0: disable: transfer error interrupt disable - 1'b1: enable: transfer error interrupt enable */
#define DISP_IER_TERRIE_OFS                   2U                                          /*!< DISP IER: TERRIE Bit Offset */
#define DISP_IER_TERRIE_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DISP IER: TERRIE Bit Value */  
#define DISP_IER_TERRIE_DISABLE                    0x0UL                                                 /*!< DISABLE */
#define DISP_IER_TERRIE_ENABLE                     BIT(2)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP ier terrie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid terrie bit.
  * \retval 1 This is a valid terrie bit.
  */
#define IS_DISP_IER_TERRIE(regval)                 (\
                                           ((regval) == DISP_IER_TERRIE_DISABLE             ) || \
                                           ((regval) == DISP_IER_TERRIE_ENABLE              )  \
                                                 )

#define DISP_IER_RRIE                         BIT(3)                                      /*!< register reload interrupt enable - 1'b0: disable: register reload interrupt disable - 1'b1: enable: register reload interrupt enable */
#define DISP_IER_RRIE_OFS                     3U                                          /*!< DISP IER: RRIE Bit Offset */
#define DISP_IER_RRIE_VAL(regval)                 (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DISP IER: RRIE Bit Value */  
#define DISP_IER_RRIE_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define DISP_IER_RRIE_ENABLE                       BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP ier rrie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rrie bit.
  * \retval 1 This is a valid rrie bit.
  */
#define IS_DISP_IER_RRIE(regval)                   (\
                                             ((regval) == DISP_IER_RRIE_DISABLE             ) || \
                                             ((regval) == DISP_IER_RRIE_ENABLE              )  \
                                                 )

 /* ===== DISP ISR Register definition ===== */
#define DISP_ISR_LIF                          BIT(0)                                      /*!< line interrupt flag 0: no line interrupt generated 1: line interrupt generated when      a programmed line is reached */
#define DISP_ISR_FUIF                         BIT(1)                                      /*!<  FIFO underrun interrupt flag   0: no FIFO underrun interrupt generated.  1: FIFO underrun interrupt generated */
#define DISP_ISR_TERRIF                       BIT(2)                                      /*!< transfer error interrupt flag 0: no transfer error interrupt generated 1: transfer error interrupt generated     when a bus error occurs */
#define DISP_ISR_RRIF                         BIT(3)                                      /*!< register reload interrupt flag 0: no register reload interrupt generated 1: register reload interrupt generated      when a vertical blanking reload occurs */
 
 /* ===== DISP ICR Register definition ===== */
#define DISP_ICR_CLIF                         BIT(0)                                      /*!< clears the line interrupt flag  0: no effect 1: clears the LIF flag in the DISP_ISR register. */
#define DISP_ICR_CLIF_OFS                     0U                                          /*!< DISP ICR: CLIF Bit Offset */
#define DISP_ICR_CLIF_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP ICR: CLIF Bit Value */  
#define DISP_ICR_CFUIF                        BIT(1)                                      /*!< clears the FIFO underrun interrupt flag  0: no effect 1: clears the FUDERRIF flag in the DISP_ISR register. */
#define DISP_ICR_CFUIF_OFS                    1U                                          /*!< DISP ICR: CFUIF Bit Offset */
#define DISP_ICR_CFUIF_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DISP ICR: CFUIF Bit Value */  
#define DISP_ICR_CTERRIF                      BIT(2)                                      /*!< clears the transfer error interrupt flag  0: no effect 1: clears the TERRIF flag in the DISP_ISR register. */
#define DISP_ICR_CTERRIF_OFS                  2U                                          /*!< DISP ICR: CTERRIF Bit Offset */
#define DISP_ICR_CTERRIF_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DISP ICR: CTERRIF Bit Value */  
#define DISP_ICR_CRRIF                        BIT(3)                                      /*!< clears register reload interrupt flag  0: no effect 1: clears the RRIF flag in the DISP_ISR register */
#define DISP_ICR_CRRIF_OFS                    3U                                          /*!< DISP ICR: CRRIF Bit Offset */
#define DISP_ICR_CRRIF_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DISP ICR: CRRIF Bit Value */  
 
 /* ===== DISP LIPCR Register definition ===== */
#define DISP_LIPCR_LIPOS_MASK                   BITS(0,10)                                   /*!< DISP LIPCR: LIPOS Bit Mask */  
#define DISP_LIPCR_LIPOS_OFS                    0U                                          /*!< DISP LIPCR: LIPOS Bit Offset */
#define DISP_LIPCR_LIPOS(regval)                (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP LIPCR: LIPOS Bit Value */  
 
 /* ===== DISP CPSR Register definition ===== */
#define DISP_CPSR_CYPOS                        BITS(0,15)                
#define DISP_CPSR_CXPOS                        BITS(16,31)                
 
 /* ===== DISP CDSR Register definition ===== */
#define DISP_CDSR_VDES                         BIT(0)                                      /*!< vertical data enable display status - 1'b0: active-low: active low  - 1'b1: active-high: active high  */
#define DISP_CDSR_VDES_ACTIVE_LOW                   ((uint32_t)(0) << 0)                                                  /*!< ACTIVE_LOW */
#define DISP_CDSR_VDES_ACTIVE_HIGH                  ((uint32_t)(1) << 0)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP cdsr vdes bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid vdes bit.
  * \retval 1 This is a valid vdes bit.
  */
#define IS_DISP_CDSR_VDES(regval)                   (\
                                             ((regval) == DISP_CDSR_VDES_ACTIVE_LOW          ) || \
                                             ((regval) == DISP_CDSR_VDES_ACTIVE_HIGH         )  \
                                                 )

#define DISP_CDSR_HDES                         BIT(1)                                      /*!< horizontal data enable display status - 1'b0: active-low: active low  - 1'b1: active-high: active high */
#define DISP_CDSR_HDES_ACTIVE_LOW                   ((uint32_t)(0) << 1)                                                  /*!< ACTIVE_LOW */
#define DISP_CDSR_HDES_ACTIVE_HIGH                  ((uint32_t)(1) << 1)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP cdsr hdes bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid hdes bit.
  * \retval 1 This is a valid hdes bit.
  */
#define IS_DISP_CDSR_HDES(regval)                   (\
                                             ((regval) == DISP_CDSR_HDES_ACTIVE_LOW          ) || \
                                             ((regval) == DISP_CDSR_HDES_ACTIVE_HIGH         )  \
                                                 )

#define DISP_CDSR_VSYNCS                       BIT(2)                                      /*!< vertical synchronization display status - 1'b0: active-low: active low - 1'b1: active-high: active high */
#define DISP_CDSR_VSYNCS_ACTIVE_LOW                 ((uint32_t)(0) << 2)                                                  /*!< ACTIVE_LOW */
#define DISP_CDSR_VSYNCS_ACTIVE_HIGH                ((uint32_t)(1) << 2)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP cdsr vsyncs bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid vsyncs bit.
  * \retval 1 This is a valid vsyncs bit.
  */
#define IS_DISP_CDSR_VSYNCS(regval)                 (\
                                           ((regval) == DISP_CDSR_VSYNCS_ACTIVE_LOW          ) || \
                                           ((regval) == DISP_CDSR_VSYNCS_ACTIVE_HIGH         )  \
                                                 )

#define DISP_CDSR_HSYNCS                       BIT(3)                                      /*!< horizontal synchronization display status - 1'b0: active-low: active low - 1'b1: active-high: active high */
#define DISP_CDSR_HSYNCS_ACTIVE_LOW                 ((uint32_t)(0) << 3)                                                  /*!< ACTIVE_LOW */
#define DISP_CDSR_HSYNCS_ACTIVE_HIGH                ((uint32_t)(1) << 3)                                                  /*!< ACTIVE_HIGH */

/**
  * \brief Check the DISP cdsr hsyncs bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid hsyncs bit.
  * \retval 1 This is a valid hsyncs bit.
  */
#define IS_DISP_CDSR_HSYNCS(regval)                 (\
                                           ((regval) == DISP_CDSR_HSYNCS_ACTIVE_LOW          ) || \
                                           ((regval) == DISP_CDSR_HSYNCS_ACTIVE_HIGH         )  \
                                                 )

 /* ===== DISP EAV Register definition ===== */
#define DISP_EAV_VALID_MASK                   BITS(0,15)                                   /*!< DISP EAV: VALID Bit Mask */  
#define DISP_EAV_VALID_OFS                    0U                                          /*!< DISP EAV: VALID Bit Offset */
#define DISP_EAV_VALID(regval)                (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DISP EAV: VALID Bit Value */  
#define DISP_EAV_BLANK_MASK                   BITS(16,31)                                   /*!< DISP EAV: BLANK Bit Mask */  
#define DISP_EAV_BLANK_OFS                    16U                                          /*!< DISP EAV: BLANK Bit Offset */
#define DISP_EAV_BLANK(regval)                (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DISP EAV: BLANK Bit Value */  
 
 /* ===== DISP SAV Register definition ===== */
#define DISP_SAV_VALID_MASK                   BITS(0,15)                                   /*!< DISP SAV: VALID Bit Mask */  
#define DISP_SAV_VALID_OFS                    0U                                          /*!< DISP SAV: VALID Bit Offset */
#define DISP_SAV_VALID(regval)                (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DISP SAV: VALID Bit Value */  
#define DISP_SAV_BLANK_MASK                   BITS(16,31)                                   /*!< DISP SAV: BLANK Bit Mask */  
#define DISP_SAV_BLANK_OFS                    16U                                          /*!< DISP SAV: BLANK Bit Offset */
#define DISP_SAV_BLANK(regval)                (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DISP SAV: BLANK Bit Value */  
 
 /* ===== DISP L0CR Register definition ===== */
#define DISP_L0CR_LEN                          BIT(0)                                      /*!< layer0 enable - 1'b0: disable: layer0 disable - 1'b1: enable: layer0 enable  */
#define DISP_L0CR_LEN_OFS                      0U                                          /*!< DISP L0CR: LEN Bit Offset */
#define DISP_L0CR_LEN_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP L0CR: LEN Bit Value */  
#define DISP_L0CR_LEN_DISABLE                       0x0UL                                                /*!< DISABLE */
#define DISP_L0CR_LEN_ENABLE                        BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l0cr len bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid len bit.
  * \retval 1 This is a valid len bit.
  */
#define IS_DISP_L0CR_LEN(regval)                    (\
                                              ((regval) == DISP_L0CR_LEN_DISABLE             ) || \
                                              ((regval) == DISP_L0CR_LEN_ENABLE              )  \
                                                 )

#define DISP_L0CR_COLKEN                       BIT(1)                                      /*!< color keying enable - 1'b0: disable: color keying disable - 1'b1: enable: color keying enable  */
#define DISP_L0CR_COLKEN_OFS                   1U                                          /*!< DISP L0CR: COLKEN Bit Offset */
#define DISP_L0CR_COLKEN_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DISP L0CR: COLKEN Bit Value */  
#define DISP_L0CR_COLKEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define DISP_L0CR_COLKEN_ENABLE                     BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l0cr colken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid colken bit.
  * \retval 1 This is a valid colken bit.
  */
#define IS_DISP_L0CR_COLKEN(regval)                 (\
                                           ((regval) == DISP_L0CR_COLKEN_DISABLE             ) || \
                                           ((regval) == DISP_L0CR_COLKEN_ENABLE              )  \
                                                 )

#define DISP_L0CR_CLUTEN                       BIT(4)                                      /*!< color look-up table enable - 1'b0: disable: color look-up table disable - 1'b1: enable: color look-up table enable */
#define DISP_L0CR_CLUTEN_OFS                   4U                                          /*!< DISP L0CR: CLUTEN Bit Offset */
#define DISP_L0CR_CLUTEN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DISP L0CR: CLUTEN Bit Value */  
#define DISP_L0CR_CLUTEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define DISP_L0CR_CLUTEN_ENABLE                     BIT(4)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l0cr cluten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cluten bit.
  * \retval 1 This is a valid cluten bit.
  */
#define IS_DISP_L0CR_CLUTEN(regval)                 (\
                                           ((regval) == DISP_L0CR_CLUTEN_DISABLE             ) || \
                                           ((regval) == DISP_L0CR_CLUTEN_ENABLE              )  \
                                                 )

 /* ===== DISP L1CR Register definition ===== */
#define DISP_L1CR_LEN                          BIT(0)                                      /*!< layer1 enable - 1'b0: disable: layer1 disable - 1'b1: enable: layer1 enable  */
#define DISP_L1CR_LEN_OFS                      0U                                          /*!< DISP L1CR: LEN Bit Offset */
#define DISP_L1CR_LEN_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP L1CR: LEN Bit Value */  
#define DISP_L1CR_LEN_DISABLE                       0x0UL                                                /*!< DISABLE */
#define DISP_L1CR_LEN_ENABLE                        BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l1cr len bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid len bit.
  * \retval 1 This is a valid len bit.
  */
#define IS_DISP_L1CR_LEN(regval)                    (\
                                              ((regval) == DISP_L1CR_LEN_DISABLE             ) || \
                                              ((regval) == DISP_L1CR_LEN_ENABLE              )  \
                                                 )

#define DISP_L1CR_COLKEN                       BIT(1)                                      /*!< layer1 color keying enable - 1'b0: disable: color keying disable - 1'b1: enable: color keying enable  */
#define DISP_L1CR_COLKEN_OFS                   1U                                          /*!< DISP L1CR: COLKEN Bit Offset */
#define DISP_L1CR_COLKEN_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DISP L1CR: COLKEN Bit Value */  
#define DISP_L1CR_COLKEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define DISP_L1CR_COLKEN_ENABLE                     BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l1cr colken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid colken bit.
  * \retval 1 This is a valid colken bit.
  */
#define IS_DISP_L1CR_COLKEN(regval)                 (\
                                           ((regval) == DISP_L1CR_COLKEN_DISABLE             ) || \
                                           ((regval) == DISP_L1CR_COLKEN_ENABLE              )  \
                                                 )

#define DISP_L1CR_CLUTEN                       BIT(4)                                      /*!< layer1 color look-up table enable - 1'b0: disable: color look-up table disable - 1'b1: enable: color look-up table enable */
#define DISP_L1CR_CLUTEN_OFS                   4U                                          /*!< DISP L1CR: CLUTEN Bit Offset */
#define DISP_L1CR_CLUTEN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DISP L1CR: CLUTEN Bit Value */  
#define DISP_L1CR_CLUTEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define DISP_L1CR_CLUTEN_ENABLE                     BIT(4)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l1cr cluten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cluten bit.
  * \retval 1 This is a valid cluten bit.
  */
#define IS_DISP_L1CR_CLUTEN(regval)                 (\
                                           ((regval) == DISP_L1CR_CLUTEN_DISABLE             ) || \
                                           ((regval) == DISP_L1CR_CLUTEN_ENABLE              )  \
                                                 )

 /* ===== DISP L0WHPCR Register definition ===== */
#define DISP_L0WHPCR_WHSTPOS_MASK                 BITS(0,11)                                   /*!< DISP L0WHPCR: WHSTPOS Bit Mask */  
#define DISP_L0WHPCR_WHSTPOS_OFS                  0U                                          /*!< DISP L0WHPCR: WHSTPOS Bit Offset */
#define DISP_L0WHPCR_WHSTPOS(regval)              (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DISP L0WHPCR: WHSTPOS Bit Value */  
#define DISP_L0WHPCR_WHSPPOS_MASK                 BITS(16,27)                                   /*!< DISP L0WHPCR: WHSPPOS Bit Mask */  
#define DISP_L0WHPCR_WHSPPOS_OFS                  16U                                          /*!< DISP L0WHPCR: WHSPPOS Bit Offset */
#define DISP_L0WHPCR_WHSPPOS(regval)              (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< DISP L0WHPCR: WHSPPOS Bit Value */  
 
 /* ===== DISP L1WHPCR Register definition ===== */
#define DISP_L1WHPCR_WHSTPOS_MASK                 BITS(0,11)                                   /*!< DISP L1WHPCR: WHSTPOS Bit Mask */  
#define DISP_L1WHPCR_WHSTPOS_OFS                  0U                                          /*!< DISP L1WHPCR: WHSTPOS Bit Offset */
#define DISP_L1WHPCR_WHSTPOS(regval)              (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DISP L1WHPCR: WHSTPOS Bit Value */  
#define DISP_L1WHPCR_WHSPPOS_MASK                 BITS(16,27)                                   /*!< DISP L1WHPCR: WHSPPOS Bit Mask */  
#define DISP_L1WHPCR_WHSPPOS_OFS                  16U                                          /*!< DISP L1WHPCR: WHSPPOS Bit Offset */
#define DISP_L1WHPCR_WHSPPOS(regval)              (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< DISP L1WHPCR: WHSPPOS Bit Value */  
 
 /* ===== DISP L0WVPCR Register definition ===== */
#define DISP_L0WVPCR_WVSTPOS_MASK                 BITS(0,10)                                   /*!< DISP L0WVPCR: WVSTPOS Bit Mask */  
#define DISP_L0WVPCR_WVSTPOS_OFS                  0U                                          /*!< DISP L0WVPCR: WVSTPOS Bit Offset */
#define DISP_L0WVPCR_WVSTPOS(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP L0WVPCR: WVSTPOS Bit Value */  
#define DISP_L0WVPCR_WVSPPOS_MASK                 BITS(16,26)                                   /*!< DISP L0WVPCR: WVSPPOS Bit Mask */  
#define DISP_L0WVPCR_WVSPPOS_OFS                  16U                                          /*!< DISP L0WVPCR: WVSPPOS Bit Offset */
#define DISP_L0WVPCR_WVSPPOS(regval)              (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< DISP L0WVPCR: WVSPPOS Bit Value */  
 
 /* ===== DISP L1WVPCR Register definition ===== */
#define DISP_L1WVPCR_WVSTPOS_MASK                 BITS(0,10)                                   /*!< DISP L1WVPCR: WVSTPOS Bit Mask */  
#define DISP_L1WVPCR_WVSTPOS_OFS                  0U                                          /*!< DISP L1WVPCR: WVSTPOS Bit Offset */
#define DISP_L1WVPCR_WVSTPOS(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP L1WVPCR: WVSTPOS Bit Value */  
#define DISP_L1WVPCR_WVSPPOS_MASK                 BITS(16,26)                                   /*!< DISP L1WVPCR: WVSPPOS Bit Mask */  
#define DISP_L1WVPCR_WVSPPOS_OFS                  16U                                          /*!< DISP L1WVPCR: WVSPPOS Bit Offset */
#define DISP_L1WVPCR_WVSPPOS(regval)              (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< DISP L1WVPCR: WVSPPOS Bit Value */  
 
 /* ===== DISP L0CKCR Register definition ===== */
#define DISP_L0CKCR_CKBLUE_MASK                  BITS(0,7)                                   /*!< DISP L0CKCR: CKBLUE Bit Mask */  
#define DISP_L0CKCR_CKBLUE_OFS                   0U                                          /*!< DISP L0CKCR: CKBLUE Bit Offset */
#define DISP_L0CKCR_CKBLUE(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L0CKCR: CKBLUE Bit Value */  
#define DISP_L0CKCR_CKGREEN_MASK                 BITS(8,15)                                   /*!< DISP L0CKCR: CKGREEN Bit Mask */  
#define DISP_L0CKCR_CKGREEN_OFS                  8U                                          /*!< DISP L0CKCR: CKGREEN Bit Offset */
#define DISP_L0CKCR_CKGREEN(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DISP L0CKCR: CKGREEN Bit Value */  
#define DISP_L0CKCR_CKRED_MASK                   BITS(16,23)                                   /*!< DISP L0CKCR: CKRED Bit Mask */  
#define DISP_L0CKCR_CKRED_OFS                    16U                                          /*!< DISP L0CKCR: CKRED Bit Offset */
#define DISP_L0CKCR_CKRED(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DISP L0CKCR: CKRED Bit Value */  
 
 /* ===== DISP L1CKCR Register definition ===== */
#define DISP_L1CKCR_CKBLUE_MASK                  BITS(0,7)                                   /*!< DISP L1CKCR: CKBLUE Bit Mask */  
#define DISP_L1CKCR_CKBLUE_OFS                   0U                                          /*!< DISP L1CKCR: CKBLUE Bit Offset */
#define DISP_L1CKCR_CKBLUE(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L1CKCR: CKBLUE Bit Value */  
#define DISP_L1CKCR_CKGREEN_MASK                 BITS(8,15)                                   /*!< DISP L1CKCR: CKGREEN Bit Mask */  
#define DISP_L1CKCR_CKGREEN_OFS                  8U                                          /*!< DISP L1CKCR: CKGREEN Bit Offset */
#define DISP_L1CKCR_CKGREEN(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DISP L1CKCR: CKGREEN Bit Value */  
#define DISP_L1CKCR_CKRED_MASK                   BITS(16,23)                                   /*!< DISP L1CKCR: CKRED Bit Mask */  
#define DISP_L1CKCR_CKRED_OFS                    16U                                          /*!< DISP L1CKCR: CKRED Bit Offset */
#define DISP_L1CKCR_CKRED(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DISP L1CKCR: CKRED Bit Value */  
 
 /* ===== DISP L0PFCR Register definition ===== */
#define DISP_L0PFCR_PF_MASK                      BITS(0,2)                                   /*!< DISP L0PFCR: PF Bit Mask */  
#define DISP_L0PFCR_PF_OFS                       0U                                          /*!< DISP L0PFCR: PF Bit Offset */
#define DISP_L0PFCR_PF(regval)                   (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DISP L0PFCR: PF Bit Value */  
#define DISP_L0PFCR_PF_ARGB8888                       DISP_L0PFCR_PF(0)                                                /*!< ARGB8888 */
#define DISP_L0PFCR_PF_RGB888                         DISP_L0PFCR_PF(1)                                                /*!< RGB888 */
#define DISP_L0PFCR_PF_RGB565                         DISP_L0PFCR_PF(2)                                                /*!< RGB565 */
#define DISP_L0PFCR_PF_ARGB1555                       DISP_L0PFCR_PF(3)                                                /*!< ARGB1555 */
#define DISP_L0PFCR_PF_ARGB4444                       DISP_L0PFCR_PF(4)                                                /*!< ARGB4444 */
#define DISP_L0PFCR_PF_L8                             DISP_L0PFCR_PF(5)                                                /*!< L8 */
#define DISP_L0PFCR_PF_AL44                           DISP_L0PFCR_PF(6)                                                /*!< AL44 */
#define DISP_L0PFCR_PF_AL88                           DISP_L0PFCR_PF(7)                                                /*!< AL88 */

/**
  * \brief Check the DISP l0pfcr pf bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid pf bits.
  * \retval 1 This is a valid pf bits.
  */
#define IS_DISP_L0PFCR_PF(regval)                     (\
                                               ((regval) == DISP_L0PFCR_PF_ARGB8888            ) || \
                                               ((regval) == DISP_L0PFCR_PF_RGB888              ) || \
                                               ((regval) == DISP_L0PFCR_PF_RGB565              ) || \
                                               ((regval) == DISP_L0PFCR_PF_ARGB1555            ) || \
                                               ((regval) == DISP_L0PFCR_PF_ARGB4444            ) || \
                                               ((regval) == DISP_L0PFCR_PF_L8                  ) || \
                                               ((regval) == DISP_L0PFCR_PF_AL44                ) || \
                                               ((regval) == DISP_L0PFCR_PF_AL88                )  \
                                                 )

 /* ===== DISP L1PFCR Register definition ===== */
#define DISP_L1PFCR_PF_MASK                      BITS(0,2)                                   /*!< DISP L1PFCR: PF Bit Mask */  
#define DISP_L1PFCR_PF_OFS                       0U                                          /*!< DISP L1PFCR: PF Bit Offset */
#define DISP_L1PFCR_PF(regval)                   (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DISP L1PFCR: PF Bit Value */  
#define DISP_L1PFCR_PF_ARGB8888                       DISP_L1PFCR_PF(0)                                                /*!< ARGB8888 */
#define DISP_L1PFCR_PF_RGB888                         DISP_L1PFCR_PF(1)                                                /*!< RGB888 */
#define DISP_L1PFCR_PF_RGB565                         DISP_L1PFCR_PF(2)                                                /*!< RGB565 */
#define DISP_L1PFCR_PF_ARGB1555                       DISP_L1PFCR_PF(3)                                                /*!< ARGB1555 */
#define DISP_L1PFCR_PF_ARGB4444                       DISP_L1PFCR_PF(4)                                                /*!< ARGB4444 */
#define DISP_L1PFCR_PF_L8                             DISP_L1PFCR_PF(5)                                                /*!< L8 */
#define DISP_L1PFCR_PF_AL44                           DISP_L1PFCR_PF(6)                                                /*!< AL44 */
#define DISP_L1PFCR_PF_AL88                           DISP_L1PFCR_PF(7)                                                /*!< AL88 */

/**
  * \brief Check the DISP l1pfcr pf bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid pf bits.
  * \retval 1 This is a valid pf bits.
  */
#define IS_DISP_L1PFCR_PF(regval)                     (\
                                               ((regval) == DISP_L1PFCR_PF_ARGB8888            ) || \
                                               ((regval) == DISP_L1PFCR_PF_RGB888              ) || \
                                               ((regval) == DISP_L1PFCR_PF_RGB565              ) || \
                                               ((regval) == DISP_L1PFCR_PF_ARGB1555            ) || \
                                               ((regval) == DISP_L1PFCR_PF_ARGB4444            ) || \
                                               ((regval) == DISP_L1PFCR_PF_L8                  ) || \
                                               ((regval) == DISP_L1PFCR_PF_AL44                ) || \
                                               ((regval) == DISP_L1PFCR_PF_AL88                )  \
                                                 )

 /* ===== DISP L0CACR Register definition ===== */
#define DISP_L0CACR_CONSTA_MASK                  BITS(0,7)                                   /*!< DISP L0CACR: CONSTA Bit Mask */  
#define DISP_L0CACR_CONSTA_OFS                   0U                                          /*!< DISP L0CACR: CONSTA Bit Offset */
#define DISP_L0CACR_CONSTA(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L0CACR: CONSTA Bit Value */  
 
 /* ===== DISP L1CACR Register definition ===== */
#define DISP_L1CACR_CONSTA_MASK                  BITS(0,7)                                   /*!< DISP L1CACR: CONSTA Bit Mask */  
#define DISP_L1CACR_CONSTA_OFS                   0U                                          /*!< DISP L1CACR: CONSTA Bit Offset */
#define DISP_L1CACR_CONSTA(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L1CACR: CONSTA Bit Value */  
 
 /* ===== DISP L0DCCR Register definition ===== */
#define DISP_L0DCCR_DCBLUE_MASK                  BITS(0,7)                                   /*!< DISP L0DCCR: DCBLUE Bit Mask */  
#define DISP_L0DCCR_DCBLUE_OFS                   0U                                          /*!< DISP L0DCCR: DCBLUE Bit Offset */
#define DISP_L0DCCR_DCBLUE(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L0DCCR: DCBLUE Bit Value */  
#define DISP_L0DCCR_DCGREEN_MASK                 BITS(8,15)                                   /*!< DISP L0DCCR: DCGREEN Bit Mask */  
#define DISP_L0DCCR_DCGREEN_OFS                  8U                                          /*!< DISP L0DCCR: DCGREEN Bit Offset */
#define DISP_L0DCCR_DCGREEN(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DISP L0DCCR: DCGREEN Bit Value */  
#define DISP_L0DCCR_DCRED_MASK                   BITS(16,23)                                   /*!< DISP L0DCCR: DCRED Bit Mask */  
#define DISP_L0DCCR_DCRED_OFS                    16U                                          /*!< DISP L0DCCR: DCRED Bit Offset */
#define DISP_L0DCCR_DCRED(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DISP L0DCCR: DCRED Bit Value */  
#define DISP_L0DCCR_DCALPHA_MASK                 BITS(24,31)                                   /*!< DISP L0DCCR: DCALPHA Bit Mask */  
#define DISP_L0DCCR_DCALPHA_OFS                  24U                                          /*!< DISP L0DCCR: DCALPHA Bit Offset */
#define DISP_L0DCCR_DCALPHA(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DISP L0DCCR: DCALPHA Bit Value */  
 
 /* ===== DISP L1DCCR Register definition ===== */
#define DISP_L1DCCR_DCBLUE_MASK                  BITS(0,7)                                   /*!< DISP L1DCCR: DCBLUE Bit Mask */  
#define DISP_L1DCCR_DCBLUE_OFS                   0U                                          /*!< DISP L1DCCR: DCBLUE Bit Offset */
#define DISP_L1DCCR_DCBLUE(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L1DCCR: DCBLUE Bit Value */  
#define DISP_L1DCCR_DCGREEN_MASK                 BITS(8,15)                                   /*!< DISP L1DCCR: DCGREEN Bit Mask */  
#define DISP_L1DCCR_DCGREEN_OFS                  8U                                          /*!< DISP L1DCCR: DCGREEN Bit Offset */
#define DISP_L1DCCR_DCGREEN(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DISP L1DCCR: DCGREEN Bit Value */  
#define DISP_L1DCCR_DCRED_MASK                   BITS(16,23)                                   /*!< DISP L1DCCR: DCRED Bit Mask */  
#define DISP_L1DCCR_DCRED_OFS                    16U                                          /*!< DISP L1DCCR: DCRED Bit Offset */
#define DISP_L1DCCR_DCRED(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DISP L1DCCR: DCRED Bit Value */  
#define DISP_L1DCCR_DCALPHA_MASK                 BITS(24,31)                                   /*!< DISP L1DCCR: DCALPHA Bit Mask */  
#define DISP_L1DCCR_DCALPHA_OFS                  24U                                          /*!< DISP L1DCCR: DCALPHA Bit Offset */
#define DISP_L1DCCR_DCALPHA(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DISP L1DCCR: DCALPHA Bit Value */  
 
 /* ===== DISP L0BFCR Register definition ===== */
#define DISP_L0BFCR_BF2_MASK                     BITS(0,2)                                   /*!< DISP L0BFCR: BF2 Bit Mask */  
#define DISP_L0BFCR_BF2_OFS                      0U                                          /*!< DISP L0BFCR: BF2 Bit Offset */
#define DISP_L0BFCR_BF2(regval)                  (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DISP L0BFCR: BF2 Bit Value */  
#define DISP_L0BFCR_BF2_1_MINUS_CA                    DISP_L0BFCR_BF2(5)                                                /*!< 1_MINUS_CA */
#define DISP_L0BFCR_BF2_1_MINUS_PAXCA                 DISP_L0BFCR_BF2(7)                                                /*!< 1_MINUS_PAXCA */

/**
  * \brief Check the DISP l0bfcr bf2 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid bf2 bits.
  * \retval 1 This is a valid bf2 bits.
  */
#define IS_DISP_L0BFCR_BF2(regval)                    (\
                                              ((regval) == DISP_L0BFCR_BF2_1_MINUS_CA          ) || \
                                              ((regval) == DISP_L0BFCR_BF2_1_MINUS_PAXCA       )  \
                                                 )

#define DISP_L0BFCR_BF1_MASK                     BITS(8,10)                                   /*!< DISP L0BFCR: BF1 Bit Mask */  
#define DISP_L0BFCR_BF1_OFS                      8U                                          /*!< DISP L0BFCR: BF1 Bit Offset */
#define DISP_L0BFCR_BF1(regval)                  (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< DISP L0BFCR: BF1 Bit Value */  
#define DISP_L0BFCR_BF1_CA                            DISP_L0BFCR_BF1(4)                                                /*!< CA */
#define DISP_L0BFCR_BF1_PAXCA                         DISP_L0BFCR_BF1(6)                                                /*!< PAXCA */

/**
  * \brief Check the DISP l0bfcr bf1 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid bf1 bits.
  * \retval 1 This is a valid bf1 bits.
  */
#define IS_DISP_L0BFCR_BF1(regval)                    (\
                                              ((regval) == DISP_L0BFCR_BF1_CA                  ) || \
                                              ((regval) == DISP_L0BFCR_BF1_PAXCA               )  \
                                                 )

 /* ===== DISP L1BFCR Register definition ===== */
#define DISP_L1BFCR_BF2_MASK                     BITS(0,2)                                   /*!< DISP L1BFCR: BF2 Bit Mask */  
#define DISP_L1BFCR_BF2_OFS                      0U                                          /*!< DISP L1BFCR: BF2 Bit Offset */
#define DISP_L1BFCR_BF2(regval)                  (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DISP L1BFCR: BF2 Bit Value */  
#define DISP_L1BFCR_BF2_1_MINUS_CA                    DISP_L1BFCR_BF2(5)                                                /*!< 1_MINUS_CA */
#define DISP_L1BFCR_BF2_1_MINUS_PAXCA                 DISP_L1BFCR_BF2(7)                                                /*!< 1_MINUS_PAXCA */

/**
  * \brief Check the DISP l1bfcr bf2 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid bf2 bits.
  * \retval 1 This is a valid bf2 bits.
  */
#define IS_DISP_L1BFCR_BF2(regval)                    (\
                                              ((regval) == DISP_L1BFCR_BF2_1_MINUS_CA          ) || \
                                              ((regval) == DISP_L1BFCR_BF2_1_MINUS_PAXCA       )  \
                                                 )

#define DISP_L1BFCR_BF1_MASK                     BITS(8,10)                                   /*!< DISP L1BFCR: BF1 Bit Mask */  
#define DISP_L1BFCR_BF1_OFS                      8U                                          /*!< DISP L1BFCR: BF1 Bit Offset */
#define DISP_L1BFCR_BF1(regval)                  (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< DISP L1BFCR: BF1 Bit Value */  
#define DISP_L1BFCR_BF1_CA                            DISP_L1BFCR_BF1(4)                                                /*!< CA */
#define DISP_L1BFCR_BF1_PAXCA                         DISP_L1BFCR_BF1(6)                                                /*!< PAXCA */

/**
  * \brief Check the DISP l1bfcr bf1 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid bf1 bits.
  * \retval 1 This is a valid bf1 bits.
  */
#define IS_DISP_L1BFCR_BF1(regval)                    (\
                                              ((regval) == DISP_L1BFCR_BF1_CA                  ) || \
                                              ((regval) == DISP_L1BFCR_BF1_PAXCA               )  \
                                                 )

 /* ===== DISP L0MIR Register definition ===== */
#define DISP_L0MIR_LRMR                         BIT(0)                                      /*!< horizontal mirroring enable - 1'b0: disable: disable horizontal mirroring - 1'b1: enable: enable horizontal mirroring  */
#define DISP_L0MIR_LRMR_OFS                     0U                                          /*!< DISP L0MIR: LRMR Bit Offset */
#define DISP_L0MIR_LRMR_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP L0MIR: LRMR Bit Value */  
#define DISP_L0MIR_LRMR_DISABLE                      0x0UL                                               /*!< DISABLE */
#define DISP_L0MIR_LRMR_ENABLE                       BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l0mir lrmr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid lrmr bit.
  * \retval 1 This is a valid lrmr bit.
  */
#define IS_DISP_L0MIR_LRMR(regval)                   (\
                                             ((regval) == DISP_L0MIR_LRMR_DISABLE             ) || \
                                             ((regval) == DISP_L0MIR_LRMR_ENABLE              )  \
                                                 )

#define DISP_L0MIR_UDMR                         BIT(1)                                      /*!< vertical mirroring enable - 1'b0: disable: disable vertical mirroring - 1'b1: enable: enable vertical mirroring */
#define DISP_L0MIR_UDMR_OFS                     1U                                          /*!< DISP L0MIR: UDMR Bit Offset */
#define DISP_L0MIR_UDMR_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DISP L0MIR: UDMR Bit Value */  
#define DISP_L0MIR_UDMR_DISABLE                      0x0UL                                               /*!< DISABLE */
#define DISP_L0MIR_UDMR_ENABLE                       BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l0mir udmr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid udmr bit.
  * \retval 1 This is a valid udmr bit.
  */
#define IS_DISP_L0MIR_UDMR(regval)                   (\
                                             ((regval) == DISP_L0MIR_UDMR_DISABLE             ) || \
                                             ((regval) == DISP_L0MIR_UDMR_ENABLE              )  \
                                                 )

 /* ===== DISP L1MIR Register definition ===== */
#define DISP_L1MIR_LRMR                         BIT(0)                                      /*!< horizontal mirroring enable - 1'b0: disable: disable horizontal mirroring - 1'b1: enable: enable horizontal mirroring  */
#define DISP_L1MIR_LRMR_OFS                     0U                                          /*!< DISP L1MIR: LRMR Bit Offset */
#define DISP_L1MIR_LRMR_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DISP L1MIR: LRMR Bit Value */  
#define DISP_L1MIR_LRMR_DISABLE                      0x0UL                                               /*!< DISABLE */
#define DISP_L1MIR_LRMR_ENABLE                       BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l1mir lrmr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid lrmr bit.
  * \retval 1 This is a valid lrmr bit.
  */
#define IS_DISP_L1MIR_LRMR(regval)                   (\
                                             ((regval) == DISP_L1MIR_LRMR_DISABLE             ) || \
                                             ((regval) == DISP_L1MIR_LRMR_ENABLE              )  \
                                                 )

#define DISP_L1MIR_UDMR                         BIT(1)                                      /*!< vertical mirroring enable - 1'b0: disable: disable vertical mirroring - 1'b1: enable: enable vertical mirroring */
#define DISP_L1MIR_UDMR_OFS                     1U                                          /*!< DISP L1MIR: UDMR Bit Offset */
#define DISP_L1MIR_UDMR_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DISP L1MIR: UDMR Bit Value */  
#define DISP_L1MIR_UDMR_DISABLE                      0x0UL                                               /*!< DISABLE */
#define DISP_L1MIR_UDMR_ENABLE                       BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DISP l1mir udmr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid udmr bit.
  * \retval 1 This is a valid udmr bit.
  */
#define IS_DISP_L1MIR_UDMR(regval)                   (\
                                             ((regval) == DISP_L1MIR_UDMR_DISABLE             ) || \
                                             ((regval) == DISP_L1MIR_UDMR_ENABLE              )  \
                                                 )

 /* ===== DISP L0PIX_ALPHA Register definition ===== */
#define DISP_L0PIX_ALPHA_ALPHA_MASK                   BITS(0,7)                                   /*!< DISP L0PIX ALPHA: ALPHA Bit Mask */  
#define DISP_L0PIX_ALPHA_ALPHA_OFS                    0U                                          /*!< DISP L0PIX ALPHA: ALPHA Bit Offset */
#define DISP_L0PIX_ALPHA_ALPHA(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L0PIX ALPHA: ALPHA Bit Value */  
 
 /* ===== DISP L1PIX_ALPHA Register definition ===== */
#define DISP_L1PIX_ALPHA_ALPHA_MASK                   BITS(0,7)                                   /*!< DISP L1PIX ALPHA: ALPHA Bit Mask */  
#define DISP_L1PIX_ALPHA_ALPHA_OFS                    0U                                          /*!< DISP L1PIX ALPHA: ALPHA Bit Offset */
#define DISP_L1PIX_ALPHA_ALPHA(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DISP L1PIX ALPHA: ALPHA Bit Value */  
 
 /* ===== DISP L0CFBAR Register definition ===== */
#define DISP_L0CFBAR_CFBADD_MASK                  BITS(0,31)                                   /*!< DISP L0CFBAR: CFBADD Bit Mask */  
#define DISP_L0CFBAR_CFBADD_OFS                   0U                                          /*!< DISP L0CFBAR: CFBADD Bit Offset */
#define DISP_L0CFBAR_CFBADD(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DISP L0CFBAR: CFBADD Bit Value */  
 
 /* ===== DISP L1CFBAR Register definition ===== */
#define DISP_L1CFBAR_CFBADD_MASK                  BITS(0,31)                                   /*!< DISP L1CFBAR: CFBADD Bit Mask */  
#define DISP_L1CFBAR_CFBADD_OFS                   0U                                          /*!< DISP L1CFBAR: CFBADD Bit Offset */
#define DISP_L1CFBAR_CFBADD(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DISP L1CFBAR: CFBADD Bit Value */  
 
 /* ===== DISP L0CFBLR Register definition ===== */
#define DISP_L0CFBLR_CFBLL_MASK                   BITS(0,12)                                   /*!< DISP L0CFBLR: CFBLL Bit Mask */  
#define DISP_L0CFBLR_CFBLL_OFS                    0U                                          /*!< DISP L0CFBLR: CFBLL Bit Offset */
#define DISP_L0CFBLR_CFBLL(regval)                (BITS(0,12) & ((uint32_t)(regval) << 0))        /*!< DISP L0CFBLR: CFBLL Bit Value */  
#define DISP_L0CFBLR_CFBP_MASK                    BITS(16,31)                                   /*!< DISP L0CFBLR: CFBP Bit Mask */  
#define DISP_L0CFBLR_CFBP_OFS                     16U                                          /*!< DISP L0CFBLR: CFBP Bit Offset */
#define DISP_L0CFBLR_CFBP(regval)                 (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DISP L0CFBLR: CFBP Bit Value */  
 
 /* ===== DISP L1CFBLR Register definition ===== */
#define DISP_L1CFBLR_CFBLL_MASK                   BITS(0,12)                                   /*!< DISP L1CFBLR: CFBLL Bit Mask */  
#define DISP_L1CFBLR_CFBLL_OFS                    0U                                          /*!< DISP L1CFBLR: CFBLL Bit Offset */
#define DISP_L1CFBLR_CFBLL(regval)                (BITS(0,12) & ((uint32_t)(regval) << 0))        /*!< DISP L1CFBLR: CFBLL Bit Value */  
#define DISP_L1CFBLR_CFBP_MASK                    BITS(16,31)                                   /*!< DISP L1CFBLR: CFBP Bit Mask */  
#define DISP_L1CFBLR_CFBP_OFS                     16U                                          /*!< DISP L1CFBLR: CFBP Bit Offset */
#define DISP_L1CFBLR_CFBP(regval)                 (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DISP L1CFBLR: CFBP Bit Value */  
 
 /* ===== DISP L0CFBLNR Register definition ===== */
#define DISP_L0CFBLNR_CFBLNBR_MASK                 BITS(0,10)                                   /*!< DISP L0CFBLNR: CFBLNBR Bit Mask */  
#define DISP_L0CFBLNR_CFBLNBR_OFS                  0U                                          /*!< DISP L0CFBLNR: CFBLNBR Bit Offset */
#define DISP_L0CFBLNR_CFBLNBR(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP L0CFBLNR: CFBLNBR Bit Value */  
 
 /* ===== DISP L1CFBLNR Register definition ===== */
#define DISP_L1CFBLNR_CFBLNBR_MASK                 BITS(0,10)                                   /*!< DISP L1CFBLNR: CFBLNBR Bit Mask */  
#define DISP_L1CFBLNR_CFBLNBR_OFS                  0U                                          /*!< DISP L1CFBLNR: CFBLNBR Bit Offset */
#define DISP_L1CFBLNR_CFBLNBR(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< DISP L1CFBLNR: CFBLNBR Bit Value */  
 
 /* ===== DISP L0CR_ACTIVE Register definition ===== */
#define DISP_L0CR_ACTIVE_LEN                          BIT(0)                                      /*!< shadow field of the corresponding register */
#define DISP_L0CR_ACTIVE_COLKEN                       BIT(1)                                      /*!< shadow field of the corresponding register */
#define DISP_L0CR_ACTIVE_CLUTEN                       BIT(4)                                      /*!< shadow field of the corresponding register */
 
 /* ===== DISP L1CR_ACTIVE Register definition ===== */
#define DISP_L1CR_ACTIVE_LEN                          BIT(0)                                      /*!< shadow field of the corresponding register */
#define DISP_L1CR_ACTIVE_COLKEN                       BIT(1)                                      /*!< shadow field of the corresponding register */
#define DISP_L1CR_ACTIVE_CLUTEN                       BIT(4)                                      /*!< shadow field of the corresponding register */
 
 /* ===== DISP L0WHPCR_ACTIVE Register definition ===== */
#define DISP_L0WHPCR_ACTIVE_WHSTPOS                      BITS(0,11)                
#define DISP_L0WHPCR_ACTIVE_WHSPPOS                      BITS(16,27)                
 
 /* ===== DISP L1WHPCR_ACTIVE Register definition ===== */
#define DISP_L1WHPCR_ACTIVE_WHSTPOS                      BITS(0,11)                
#define DISP_L1WHPCR_ACTIVE_WHSPPOS                      BITS(16,27)                
 
 /* ===== DISP L0WVPCR_ACTIVE Register definition ===== */
#define DISP_L0WVPCR_ACTIVE_WVSTPOS                      BITS(0,10)                
#define DISP_L0WVPCR_ACTIVE_WVSPPOS                      BITS(16,26)                
 
 /* ===== DISP L1WVPCR_ACTIVE Register definition ===== */
#define DISP_L1WVPCR_ACTIVE_WVSTPOS                      BITS(0,10)                
#define DISP_L1WVPCR_ACTIVE_WVSPPOS                      BITS(16,26)                
 
 /* ===== DISP L0CKCR_ACTIVE Register definition ===== */
#define DISP_L0CKCR_ACTIVE_CKBLUE                       BITS(0,7)                
#define DISP_L0CKCR_ACTIVE_CKGREEN                      BITS(8,15)                
#define DISP_L0CKCR_ACTIVE_CKRED                        BITS(16,23)                
 
 /* ===== DISP L1CKCR_ACTIVE Register definition ===== */
#define DISP_L1CKCR_ACTIVE_CKBLUE                       BITS(0,7)                
#define DISP_L1CKCR_ACTIVE_CKGREEN                      BITS(8,15)                
#define DISP_L1CKCR_ACTIVE_CKRED                        BITS(16,23)                
 
 /* ===== DISP L0PFCR_ACTIVE Register definition ===== */
#define DISP_L0PFCR_ACTIVE_PF                           BITS(0,2)                
 
 /* ===== DISP L1PFCR_ACTIVE Register definition ===== */
#define DISP_L1PFCR_ACTIVE_PF                           BITS(0,2)                
 
 /* ===== DISP L0CACR_ACTIVE Register definition ===== */
#define DISP_L0CACR_ACTIVE_CONSTA                       BITS(0,7)                
 
 /* ===== DISP L1CACR_ACTIVE Register definition ===== */
#define DISP_L1CACR_ACTIVE_CONSTA                       BITS(0,7)                
 
 /* ===== DISP L0DCCR_ACTIVE Register definition ===== */
#define DISP_L0DCCR_ACTIVE_DCBLUE                       BITS(0,7)                
#define DISP_L0DCCR_ACTIVE_DCGREEN                      BITS(8,15)                
#define DISP_L0DCCR_ACTIVE_DCRED                        BITS(16,23)                
#define DISP_L0DCCR_ACTIVE_DCALPHA                      BITS(24,31)                
 
 /* ===== DISP L1DCCR_ACTIVE Register definition ===== */
#define DISP_L1DCCR_ACTIVE_DCBLUE                       BITS(0,7)                
#define DISP_L1DCCR_ACTIVE_DCGREEN                      BITS(8,15)                
#define DISP_L1DCCR_ACTIVE_DCRED                        BITS(16,23)                
#define DISP_L1DCCR_ACTIVE_DCALPHA                      BITS(24,31)                
 
 /* ===== DISP L0BFCR_ACTIVE Register definition ===== */
#define DISP_L0BFCR_ACTIVE_BF2                          BITS(0,2)                
#define DISP_L0BFCR_ACTIVE_BF1                          BITS(8,10)                
 
 /* ===== DISP L1BFCR_ACTIVE Register definition ===== */
#define DISP_L1BFCR_ACTIVE_BF2                          BITS(0,2)                
#define DISP_L1BFCR_ACTIVE_BF1                          BITS(8,10)                
 
 /* ===== DISP L0MIR_ACTIVE Register definition ===== */
#define DISP_L0MIR_ACTIVE_LRMR                         BIT(0)                                      /*!< shadow field of the corresponding register */
#define DISP_L0MIR_ACTIVE_UDMR                         BIT(1)                                      /*!< shadow field of the corresponding register */
 
 /* ===== DISP L1MIR_ACTIVE Register definition ===== */
#define DISP_L1MIR_ACTIVE_LRMR                         BIT(0)                                      /*!< shadow field of the corresponding register */
#define DISP_L1MIR_ACTIVE_UDMR                         BIT(1)                                      /*!< shadow field of the corresponding register */
 
 /* ===== DISP L0PIX_ALPHA_ACTIVE Register definition ===== */
#define DISP_L0PIX_ALPHA_ACTIVE_ALPHA                        BITS(0,7)                
 
 /* ===== DISP L1PIX_ALPHA_ACTIVE Register definition ===== */
#define DISP_L1PIX_ALPHA_ACTIVE_ALPHA                        BITS(0,7)                
 
 /* ===== DISP L0CFBAR_ACTIVE Register definition ===== */
#define DISP_L0CFBAR_ACTIVE_CFBADD                       BITS(0,31)                
 
 /* ===== DISP L1CFBAR_ACTIVE Register definition ===== */
#define DISP_L1CFBAR_ACTIVE_CFBADD                       BITS(0,31)                
 
 /* ===== DISP L0CFBLR_ACTIVE Register definition ===== */
#define DISP_L0CFBLR_ACTIVE_CFBLL                        BITS(0,12)                
#define DISP_L0CFBLR_ACTIVE_CFBP                         BITS(16,31)                
 
 /* ===== DISP L1CFBLR_ACTIVE Register definition ===== */
#define DISP_L1CFBLR_ACTIVE_CFBLL                        BITS(0,12)                
#define DISP_L1CFBLR_ACTIVE_CFBP                         BITS(16,31)                
 
 /* ===== DISP L0CFBLNR_ACTIVE Register definition ===== */
#define DISP_L0CFBLNR_ACTIVE_CFBLNBR                      BITS(0,10)                
 
 /* ===== DISP L1CFBLNR_ACTIVE Register definition ===== */
#define DISP_L1CFBLNR_ACTIVE_CFBLNBR                      BITS(0,10)                

/**
  * @brief  Enables DISP.
  * @param  HANDLE DISP handle
  */
#define __HAL_DISP_ENABLE(HANDLE)                       ((HANDLE)->Instance->GCR |= DISP_GCR_LTDCEN_ENABLE)

/**
  * @brief  Disables DISP.
  * @param  HANDLE DISP handle
  */
#define __HAL_DISP_DISABLE(HANDLE)                      ((HANDLE)->Instance->GCR &= ~(DISP_GCR_LTDCEN_ENABLE))

/**
  * @brief  Reload immediately.
  * @param  HANDLE DISP handle
  */
#define __HAL_DISP_RELOAD_CONFIG(HANDLE)                ((HANDLE)->Instance->SRCR |= DISP_SRCR_IMR_IM_RELOAD)

/**
  * @brief  Enable DISP Interrupt.
  * @param  HANDLE DISP handle
  * @param  INTERRUPT specifies the DISP interrupt sources to be enabled.
  *          This parameter can be any combination of the following values:
  *            @arg DISP_IER_LIE:  Enable line interrupt
  *            @arg DISP_IER_FUIE: Enable FIFO underrun interrupt
  *            @arg DISP_IER_TERRIE: Enable transfer error interrupt
  *            @arg DISP_IER_RRIE:  Enable register reload interrupt
  */
#define __HAL_DISP_ENABLE_IT(HANDLE, INTERRUPT)     ((HANDLE)->Instance->IER |= (INTERRUPT))

/**
  * @brief  Disable DISP Interrupt.
  * @param  HANDLE DISP handle
  * @param  INTERRUPT specifies the DISP interrupt sources to be disabled.
  *          This parameter can be any combination of the following values:
  *            @arg DISP_IER_LIE:  Enable line interrupt
  *            @arg DISP_IER_FUIE: Enable FIFO underrun interrupt
  *            @arg DISP_IER_TERRIE: Enable transfer error interrupt
  *            @arg DISP_IER_RRIE:  Enable register reload interrupt
  */
#define __HAL_DISP_DISABLE_IT(HANDLE, INTERRUPT)    ((HANDLE)->Instance->IER &= ~(INTERRUPT))

/**
  * @brief  Get DISP Interrupt Flag.
  * @param  HANDLE DISP handle
  * @param  INTERRUPT specifies the DISP interrupt flag to get.
  *          This parameter can be any combination of the following values:
  *            @arg DISP_ISR_LIF:  line interrupt state flag
  *            @arg DISP_ISR_FUIF: FIFO underrun interrupt state flag
  *            @arg DISP_ISR_TERRIF: transfer error interrupt state flag
  *            @arg DISP_ISR_RRIF:  register reload interrupt state flag
  * @return the value of INTERRUPT or 0
  */
#define __HAL_DISP_GET_IT_SOURCE(HANDLE, INTERRUPT) ((HANDLE)->Instance->ISR & (INTERRUPT))

/**
  * @brief  Claer DISP Interrupt Flag.
  * @param  HANDLE DISP handle
  * @param  FLAG specifies the DISP interrupt flag to clear.
  *          This parameter can be any combination of the following values:
  *            @arg DISP_ICR_CLIF:  line interrupt state clear
  *            @arg DISP_ICR_CFUIF: FIFO underrun interrupt state clear
  *            @arg DISP_ICR_CTERRIF: transfer error interrupt state clear
  *            @arg DISP_ICR_CRRIF:  register reload interrupt state clear
  */
#define __HAL_DISP_CLEAR_FLAG(HANDLE, FLAG)         ((HANDLE)->Instance->ICR = (FLAG))

void DISP_Init(DISP_HandleTypeDef *hdisp);
void DISP_LayerInit(DISP_HandleTypeDef *hdisp, DISP_LayerCfgTypeDef *pLayerCfg,uint32_t LayerIdx);
void DISP_Layer0WindowConfig(DISP_HandleTypeDef *hdisp, DISP_LayerCfgTypeDef *pLayerCfg);
void DISP_Layer1WindowConfig(DISP_HandleTypeDef *hdisp, DISP_LayerCfgTypeDef *pLayerCfg);

void DISP_ColorKeyingConfig(DISP_HandleTypeDef *hdisp, uint32_t RGBValue, uint32_t LayerIdx);
void DISP_Layer0Config(DISP_HandleTypeDef *hdisp, uint32_t LayerFunction, ControlStatus status);
void DISP_Layer1Config(DISP_HandleTypeDef *hdisp, uint32_t LayerFunction, ControlStatus status);
void DISP_DitherConfig(DISP_HandleTypeDef *hdisp, ControlStatus status);
uint8_t DISP_DitherDataGet(DISP_HandleTypeDef *hdisp, uint32_t dither);
void DISP_BT1120Config(DISP_HandleTypeDef *hdisp, ControlStatus status);
void DISP_Layer0MirrorConfig(DISP_HandleTypeDef *hdisp, uint32_t layerMirrorFunction, ControlStatus status);
void DISP_Layer1MirrorConfig(DISP_HandleTypeDef *hdisp, uint32_t layerMirrorFunction, ControlStatus status);
void DISP_ProgramLineEvent(DISP_HandleTypeDef *hdisp, uint32_t Line);
uint32_t DISP_GetCurPosition(DISP_HandleTypeDef *hdisp);
FlagStatus DISP_GetCurDispStatus(DISP_HandleTypeDef *hdisp, uint32_t flag);
uint32_t DISP_GetVersion(DISP_HandleTypeDef *hdisp);

#ifdef __cplusplus
}
#endif

#endif
/* _NS_DISP_H */
