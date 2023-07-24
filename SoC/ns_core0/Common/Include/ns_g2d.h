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

#ifndef _NS_G2D_H_
#define _NS_G2D_H_
/*!
 * \file     ns_g2d.h
 * \brief    This file contains all the functions prototypes for the G2D firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"

#define G2D_FORE            0
#define G2D_BACK            1
#define MAX_G2D_LAYER       2

/**
  * @brief G2D color Structure definition
  */
typedef struct
{
  uint32_t Blue;               /*!< Configures the blue value.
                                    This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
  uint32_t Green;              /*!< Configures the green value.
                                    This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
  uint32_t Red;                /*!< Configures the red value.
                                    This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
} G2D_ColorTypeDef;

/**
  * @brief G2D CLUT Structure definition
  */
typedef struct
{
  uint32_t *pCLUT;                  /*!< Configures the G2D CLUT memory address. */
  uint32_t CLUTColorMode;           /*!< Configures the G2D CLUT color mode.
                                         This parameter can be a value of FLPF/BLPF field of Pixel Format Conversion Control Register. */
  uint32_t Size;                    /*!< Configures the G2D CLUT size.
                                         This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF. */
} G2D_CLUTCfgTypeDef;

/**
  * @brief G2D Init structure definition
  */
typedef struct
{
    uint32_t             Mode;               /*!< configures the G2D transfer mode. */
    uint32_t             ColorMode;          /*!< configures the color format of the output image. */
    uint32_t             OutputOffset;       /*!< Specifies the Offset value.
                                                This parameter must be a number between Min_Data = 0x0000 and Max_Data = 0x3FFF. */
    uint32_t             in_rgb;             /*!< configures the input pixel order. */          
    uint32_t             out_rgb;            /*!< configures the output pixel order. */ 
} G2D_InitTypeDef;

/**
  * @brief G2D Layer structure definition
  */
typedef struct
{
  uint32_t             InputOffset;       /*!< configures the G2D foreground offset.
                                               This parameter must be a number between Min_Data = 0x0000 and Max_Data = 0x3FFF. */

  uint32_t             InputColorMode;    /*!< configures the G2D foreground color mode .
                                               This parameter can be a value of BPF/FPF field of Pixel Format Conversion Control Register */

  uint32_t             AlphaMode;         /*!< configures the G2D foreground alpha mode.
                                               This parameter can be a value of BAVCA/FAVCA field of Pixel Format Conversion Control Register */

  uint32_t             InputAlpha;        /*!< Specifies the G2D foreground alpha value and color value in case of A8 or A4 color mode.
                                               This parameter must be a number between Min_Data = 0x00000000 and Max_Data = 0xFFFFFFFF
                                               in case of A8 or A4 color mode (ARGB).
                                               Otherwise, This parameter must be a number between Min_Data = 0x00 and Max_Data = 0xFF.*/
} G2D_LayerCfgTypeDef;

/**
  * @brief  G2D handle Structure definition
  */
typedef struct __G2D_HandleTypeDef
{
  G2D_TypeDef               *Instance;                                                  /*!< G2D Register base address       */
  G2D_InitTypeDef           Init;                                                       /*!< G2D communication parameters    */
  void                        (* XferCpltCallback)(struct __G2D_HandleTypeDef * hg2d);  /*!< G2D transfer complete callback  */
  void                        (* XferErrorCallback)(struct __G2D_HandleTypeDef * hg2d); /*!< G2D transfer error callback     */
  G2D_LayerCfgTypeDef       LayerCfg[MAX_G2D_LAYER];                                    /*!< G2D Layers parameters           */
} G2D_HandleTypeDef;

/*!<Mode_ARGB8888/RGB888 */
#define G2D_COLOR_BLUE_1                ((uint32_t)0x000000FF)               /*!< BLUE Value */
#define G2D_COLOR_GREEN_1               ((uint32_t)0x0000FF00)               /*!< GREEN Value  */
#define G2D_COLOR_RED_1                 ((uint32_t)0x00FF0000)               /*!< Red Value */
#define G2D_COLOR_ALPHA_1               ((uint32_t)0xFF000000)               /*!< Alpha Channel Value */

/*!<Mode_RGB565 */
#define G2D_COLOR_BLUE_2                ((uint32_t)0x0000001F)               /*!< BLUE Value */
#define G2D_COLOR_GREEN_2               ((uint32_t)0x000007E0)               /*!< GREEN Value  */
#define G2D_COLOR_RED_2                 ((uint32_t)0x0000F800)               /*!< Red Value */

/*!<Mode_ARGB1555 */
#define G2D_COLOR_BLUE_3                ((uint32_t)0x0000001F)               /*!< BLUE Value */
#define G2D_COLOR_GREEN_3               ((uint32_t)0x000003E0)               /*!< GREEN Value  */
#define G2D_COLOR_RED_3                 ((uint32_t)0x00007C00)               /*!< Red Value */
#define G2D_COLOR_ALPHA_3               ((uint32_t)0x00008000)               /*!< Alpha Channel Value */

/*!<Mode_ARGB4444 */
#define G2D_COLOR_BLUE_4                ((uint32_t)0x0000000F)               /*!< BLUE Value */
#define G2D_COLOR_GREEN_4               ((uint32_t)0x000000F0)               /*!< GREEN Value  */
#define G2D_COLOR_RED_4                 ((uint32_t)0x00000F00)               /*!< Red Value */
#define G2D_COLOR_ALPHA_4               ((uint32_t)0x0000F000)               /*!< Alpha Channel Value */

#define G2D_CTL_OFFSET                                                0x0 /*!< G2D Control Register */
#define G2D_INTF_OFFSET                                               0x4 /*!< G2D Interrupt Status Register */
#define G2D_INTC_OFFSET                                               0x8 /*!< G2D Interrupt Flag Clear Register */
#define G2D_FMADDR_OFFSET                                             0xc /*!< G2D Foreground Memory Address Register */
#define G2D_FLOFF_OFFSET                                              0x14 /*!< G2D Foreground Offset Register */
#define G2D_BMADDR_OFFSET                                             0x18 /*!< G2D Background Memory Address Register */
#define G2D_BLOFF_OFFSET                                              0x20 /*!< G2D Background Offset Register */
#define G2D_FPCTL_OFFSET                                              0x24 /*!< G2D Foreground Pixel Format Conversion Control Register */
#define G2D_FPV_OFFSET                                                0x28 /*!< G2D Foreground Color Register */
#define G2D_BPCTL_OFFSET                                              0x2c /*!< G2D Background Pixel Format Conversion Control Register */
#define G2D_BPV_OFFSET                                                0x30 /*!< G2D Background Color Register */
#define G2D_FLMADDR_OFFSET                                            0x34 /*!< G2D Foreground CLUT Memory Address Register */
#define G2D_BLMADDR_OFFSET                                            0x3c /*!< G2D Background CLUT Memory Address Register */
#define G2D_DPCTL_OFFSET                                              0x44 /*!< G2D Output Pixel Format Conversion Control Register */
#define G2D_DPV_OFFSET                                                0x48 /*!< G2D Output Color Register */
#define G2D_DMADDR_OFFSET                                             0x4c /*!< G2D Output Memory Address Register */
#define G2D_DLOFF_OFFSET                                              0x54 /*!< G2D Output Offset Register */
#define G2D_IMS_OFFSET                                                0x58 /*!< G2D Image Size Register */
#define G2D_LM_OFFSET                                                 0x5c /*!< G2D Line Watermark Register */
#define G2D_MIRMOD_OFFSET                                             0x64 /*!< G2D Mirroring Control Register */
#define G2D_CWCTL0_OFFSET                                             0x68 /*!< G2D Cut Window Control Register */
#define G2D_CWCTL1_OFFSET                                             0x6c /*!< G2D Cut Window Control Register */
#define G2D_SAMCTL_OFFSET                                             0x70 /*!< G2D Sample Control Register */
#define G2D_RGB_OFFSET                                                0x74 /*!< G2D pixel format order */
#define G2D_VER_OFFSET                                                0x80 /*!< G2D Version Register */

 /* ===== G2D CTL Register definition ===== */
#define G2D_CTL_TEN                          BIT(0)                                      /*!< Start enable This bit can be used to launch the G2D according to the parameters loaded in the Various configuration registers. This bit is automatically reset by the following events: - At the end of the transfer. - When the data transfer is aborted by the user application by setting the TST bit in G2D_CTL. - When a data transfer error occurs. - When the data transfer has not started due to a configuration error or another transfer operation already ongoing (automatic CLUT loading). - 1'b0: Disable:  - 1'b1: Enable: */
#define G2D_CTL_TEN_OFS                      0U                                          /*!< G2D CTL: TEN Bit Offset */
#define G2D_CTL_TEN_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< G2D CTL: TEN Bit Value */  
#define G2D_CTL_TEN_DISABLE                       0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_TEN_ENABLE                        BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the G2D ctl ten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ten bit.
  * \retval 1 This is a valid ten bit.
  */
#define IS_G2D_CTL_TEN(regval)                    (\
                                              ((regval) == G2D_CTL_TEN_DISABLE             ) || \
                                              ((regval) == G2D_CTL_TEN_ENABLE              )  \
                                                 )

#define G2D_CTL_THU                          BIT(1)                                      /*!< Suspend enable This bit can be used to suspend the current transfer. This bit is set and reset by software. It is automatically reset by hardware when the TEN bit is reset. - 1'b0: Disable: Transfer not suspended. - 1'b1: Enable: Transfer suspended. */
#define G2D_CTL_THU_OFS                      1U                                          /*!< G2D CTL: THU Bit Offset */
#define G2D_CTL_THU_VAL(regval)                  (BIT(1) & ((uint32_t)(regval) << 1))        /*!< G2D CTL: THU Bit Value */  
#define G2D_CTL_THU_DISABLE                       0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_THU_ENABLE                        BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the G2D ctl thu bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid thu bit.
  * \retval 1 This is a valid thu bit.
  */
#define IS_G2D_CTL_THU(regval)                    (\
                                              ((regval) == G2D_CTL_THU_DISABLE             ) || \
                                              ((regval) == G2D_CTL_THU_ENABLE              )  \
                                                 )

#define G2D_CTL_TST                          BIT(2)                                      /*!< Abort enable This bit can be used to abort the current transfer. This bit is set by software and is automatically reset by hardware when the START bit is reset. - 1'b0: Disable: No transfer abort requested. - 1'b1: Enable: Transfer abort requested. */
#define G2D_CTL_TST_OFS                      2U                                          /*!< G2D CTL: TST Bit Offset */
#define G2D_CTL_TST_VAL(regval)                  (BIT(2) & ((uint32_t)(regval) << 2))        /*!< G2D CTL: TST Bit Value */  
#define G2D_CTL_TST_DISABLE                       0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_TST_ENABLE                        BIT(2)                                                   /*!< ENABLE */

/**
  * \brief Check the G2D ctl tst bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid tst bit.
  * \retval 1 This is a valid tst bit.
  */
#define IS_G2D_CTL_TST(regval)                    (\
                                              ((regval) == G2D_CTL_TST_DISABLE             ) || \
                                              ((regval) == G2D_CTL_TST_ENABLE              )  \
                                                 )

#define G2D_CTL_TAEIE                        BIT(8)                                      /*!< Transfer error interrupt enable. This bit is set and cleared by software. It cannot be modified while a transfer is ongoing. - 1'b0: Disable: interrupt disable. - 1'b1: Enable: interrupt enable. */
#define G2D_CTL_TAEIE_OFS                    8U                                          /*!< G2D CTL: TAEIE Bit Offset */
#define G2D_CTL_TAEIE_VAL(regval)                (BIT(8) & ((uint32_t)(regval) << 8))        /*!< G2D CTL: TAEIE Bit Value */  
#define G2D_CTL_TAEIE_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_TAEIE_ENABLE                      BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the G2D ctl taeie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid taeie bit.
  * \retval 1 This is a valid taeie bit.
  */
#define IS_G2D_CTL_TAEIE(regval)                  (\
                                            ((regval) == G2D_CTL_TAEIE_DISABLE             ) || \
                                            ((regval) == G2D_CTL_TAEIE_ENABLE              )  \
                                                 )

#define G2D_CTL_FTFIE                        BIT(9)                                      /*!< Transfer complete interrupt enable. This bit is set and cleared by software. It cannot be modified while a transfer is ongoing. - 1'b0: Disable: interrupt disable. - 1'b1: Enable: interrupt enable. */
#define G2D_CTL_FTFIE_OFS                    9U                                          /*!< G2D CTL: FTFIE Bit Offset */
#define G2D_CTL_FTFIE_VAL(regval)                (BIT(9) & ((uint32_t)(regval) << 9))        /*!< G2D CTL: FTFIE Bit Value */  
#define G2D_CTL_FTFIE_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_FTFIE_ENABLE                      BIT(9)                                                   /*!< ENABLE */

/**
  * \brief Check the G2D ctl ftfie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ftfie bit.
  * \retval 1 This is a valid ftfie bit.
  */
#define IS_G2D_CTL_FTFIE(regval)                  (\
                                            ((regval) == G2D_CTL_FTFIE_DISABLE             ) || \
                                            ((regval) == G2D_CTL_FTFIE_ENABLE              )  \
                                                 )

#define G2D_CTL_TLMIE                        BIT(10)                                      /*!< Transfer watermark interrupt enable. This bit is set and cleared by software. It cannot be modified while a transfer is ongoing. - 1'b0: Disable: interrupt disable. - 1'b1: Enable: interrupt enable. */
#define G2D_CTL_TLMIE_OFS                    10U                                          /*!< G2D CTL: TLMIE Bit Offset */
#define G2D_CTL_TLMIE_VAL(regval)                (BIT(10) & ((uint32_t)(regval) << 10))        /*!< G2D CTL: TLMIE Bit Value */  
#define G2D_CTL_TLMIE_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_TLMIE_ENABLE                      BIT(10)                                                  /*!< ENABLE */

/**
  * \brief Check the G2D ctl tlmie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid tlmie bit.
  * \retval 1 This is a valid tlmie bit.
  */
#define IS_G2D_CTL_TLMIE(regval)                  (\
                                            ((regval) == G2D_CTL_TLMIE_DISABLE             ) || \
                                            ((regval) == G2D_CTL_TLMIE_ENABLE              )  \
                                                 )

#define G2D_CTL_LACIE                        BIT(11)                                      /*!< CLUT access error interrupt enable. This bit is set and cleared by software. It cannot be modified while a transfer is ongoing. - 1'b0: Disable: interrupt disable. - 1'b1: Enable: interrupt enable. */
#define G2D_CTL_LACIE_OFS                    11U                                          /*!< G2D CTL: LACIE Bit Offset */
#define G2D_CTL_LACIE_VAL(regval)                (BIT(11) & ((uint32_t)(regval) << 11))        /*!< G2D CTL: LACIE Bit Value */  
#define G2D_CTL_LACIE_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_LACIE_ENABLE                      BIT(11)                                                  /*!< ENABLE */

/**
  * \brief Check the G2D ctl lacie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid lacie bit.
  * \retval 1 This is a valid lacie bit.
  */
#define IS_G2D_CTL_LACIE(regval)                  (\
                                            ((regval) == G2D_CTL_LACIE_DISABLE             ) || \
                                            ((regval) == G2D_CTL_LACIE_ENABLE              )  \
                                                 )

#define G2D_CTL_LLFIE                        BIT(12)                                      /*!< CLUT transfer complete interrupt enable. This bit is set and cleared by software. It cannot be modified while a transfer is ongoing. - 1'b0: Disable: interrupt disable. - 1'b1: Enable: interrupt enable. */
#define G2D_CTL_LLFIE_OFS                    12U                                          /*!< G2D CTL: LLFIE Bit Offset */
#define G2D_CTL_LLFIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< G2D CTL: LLFIE Bit Value */  
#define G2D_CTL_LLFIE_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_LLFIE_ENABLE                      BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the G2D ctl llfie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid llfie bit.
  * \retval 1 This is a valid llfie bit.
  */
#define IS_G2D_CTL_LLFIE(regval)                  (\
                                            ((regval) == G2D_CTL_LLFIE_DISABLE             ) || \
                                            ((regval) == G2D_CTL_LLFIE_ENABLE              )  \
                                                 )

#define G2D_CTL_WCFIE                        BIT(13)                                      /*!< Config error interrupt enable. This bit is set and cleared by software. It cannot be modified while a transfer is ongoing. - 1'b0: Disable: interrupt disable. - 1'b1: Enable: interrupt enable. */
#define G2D_CTL_WCFIE_OFS                    13U                                          /*!< G2D CTL: WCFIE Bit Offset */
#define G2D_CTL_WCFIE_VAL(regval)                (BIT(13) & ((uint32_t)(regval) << 13))        /*!< G2D CTL: WCFIE Bit Value */  
#define G2D_CTL_WCFIE_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define G2D_CTL_WCFIE_ENABLE                      BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the G2D ctl wcfie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wcfie bit.
  * \retval 1 This is a valid wcfie bit.
  */
#define IS_G2D_CTL_WCFIE(regval)                  (\
                                            ((regval) == G2D_CTL_WCFIE_DISABLE             ) || \
                                            ((regval) == G2D_CTL_WCFIE_ENABLE              )  \
                                                 )

#define G2D_CTL_PFCM_MASK                    BITS(16,17)                                   /*!< G2D CTL: PFCM Bit Mask */  
#define G2D_CTL_PFCM_OFS                     16U                                          /*!< G2D CTL: PFCM Bit Offset */
#define G2D_CTL_PFCM(regval)                 (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< G2D CTL: PFCM Bit Value */  
#define G2D_CTL_PFCM_M2M                          G2D_CTL_PFCM(0)                                                   /*!< M2M */
#define G2D_CTL_PFCM_M2M_PFC                      G2D_CTL_PFCM(1)                                                   /*!< M2M_PFC */
#define G2D_CTL_PFCM_M2M_BLEND                    G2D_CTL_PFCM(2)                                                   /*!< M2M_BLEND */
#define G2D_CTL_PFCM_R2M                          G2D_CTL_PFCM(3)                                                   /*!< R2M */

/**
  * \brief Check the G2D ctl pfcm bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid pfcm bits.
  * \retval 1 This is a valid pfcm bits.
  */
#define IS_G2D_CTL_PFCM(regval)                   (\
                                             ((regval) == G2D_CTL_PFCM_M2M                 ) || \
                                             ((regval) == G2D_CTL_PFCM_M2M_PFC             ) || \
                                             ((regval) == G2D_CTL_PFCM_M2M_BLEND           ) || \
                                             ((regval) == G2D_CTL_PFCM_R2M                 )  \
                                                 )

 /* ===== G2D INTF Register definition ===== */
#define G2D_INTF_TAEIF                        BIT(0)                                      /*!< Transfer error interrupt flag. This bit is set when an error occurs during a DMA transfer (data transfer or automatic CLUT loading). */
#define G2D_INTF_FTFIF                        BIT(1)                                      /*!< Transfer complete interrupt flag. This bit is set  when a G2D transfer operation is complete (data transfer only). */
#define G2D_INTF_TLMIF                        BIT(2)                                      /*!< Transfer watermark interrupt flag. This bit is set when the last pixel of the watermarked line has been transferred. */
#define G2D_INTF_LACIF                        BIT(3)                                      /*!< CLUT access error interrupt flag. This bit is set when the CPU accesses the CLUT while the CLUT is being automatically copied from a system memory to the internal G2D. */
#define G2D_INTF_LLFIF                        BIT(4)                                      /*!< CLUT transfer complete interrupt flag. This bit is set when the CLUT copy from a system memory area to the internal G2D memory is complete. */
#define G2D_INTF_WCFIF                        BIT(5)                                      /*!< Configuration error interrupt flag. This bit is set when a wrong configuration has been programmed. */
 
 /* ===== G2D INTC Register definition ===== */
#define G2D_INTC_TAEIFC                       BIT(0)                                      /*!< Clear Transfer error interrupt flag. Programming this bit to 1 clears the TAEIF flag in the G2D_INTF register. */
#define G2D_INTC_TAEIFC_OFS                   0U                                          /*!< G2D INTC: TAEIFC Bit Offset */
#define G2D_INTC_TAEIFC_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< G2D INTC: TAEIFC Bit Value */  
#define G2D_INTC_FTFIFC                       BIT(1)                                      /*!< Clear transfer complete interrupt flag. Programming this bit to 1 clears the FTFIF flag in the G2D_INTF register. */
#define G2D_INTC_FTFIFC_OFS                   1U                                          /*!< G2D INTC: FTFIFC Bit Offset */
#define G2D_INTC_FTFIFC_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< G2D INTC: FTFIFC Bit Value */  
#define G2D_INTC_TLMIFC                       BIT(2)                                      /*!< Clear transfer watermark interrupt flag. Programming this bit to 1 clears the TLMIF flag in the G2D_INTF register. */
#define G2D_INTC_TLMIFC_OFS                   2U                                          /*!< G2D INTC: TLMIFC Bit Offset */
#define G2D_INTC_TLMIFC_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< G2D INTC: TLMIFC Bit Value */  
#define G2D_INTC_LACIFC                       BIT(3)                                      /*!< Clear CLUT access error interrupt flag. Programming this bit to 1 clears the LACIF flag in the G2D_INTF register. */
#define G2D_INTC_LACIFC_OFS                   3U                                          /*!< G2D INTC: LACIFC Bit Offset */
#define G2D_INTC_LACIFC_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< G2D INTC: LACIFC Bit Value */  
#define G2D_INTC_LLFIFC                       BIT(4)                                      /*!< Clear CLUT transfer complete interrupt flag. Programming this bit to 1 clears the LLFIF flag in the G2D_INTF register. */
#define G2D_INTC_LLFIFC_OFS                   4U                                          /*!< G2D INTC: LLFIFC Bit Offset */
#define G2D_INTC_LLFIFC_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< G2D INTC: LLFIFC Bit Value */  
#define G2D_INTC_WCFIFC                       BIT(5)                                      /*!< Clear configuration error interrupt flag. Programming this bit to 1 clears the WCFIF flag in the G2D_INTF register. */
#define G2D_INTC_WCFIFC_OFS                   5U                                          /*!< G2D INTC: WCFIFC Bit Offset */
#define G2D_INTC_WCFIFC_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< G2D INTC: WCFIFC Bit Value */  
 
 /* ===== G2D FMADDR Register definition ===== */
#define G2D_FMADDR_FMADDR_MASK                  BITS(0,31)                                   /*!< G2D FMADDR: FMADDR Bit Mask */  
#define G2D_FMADDR_FMADDR_OFS                   0U                                          /*!< G2D FMADDR: FMADDR Bit Offset */
#define G2D_FMADDR_FMADDR(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< G2D FMADDR: FMADDR Bit Value */  
 
 /* ===== G2D FLOFF Register definition ===== */
#define G2D_FLOFF_FLOFF_MASK                   BITS(0,13)                                   /*!< G2D FLOFF: FLOFF Bit Mask */  
#define G2D_FLOFF_FLOFF_OFS                    0U                                          /*!< G2D FLOFF: FLOFF Bit Offset */
#define G2D_FLOFF_FLOFF(regval)                (BITS(0,13) & ((uint32_t)(regval) << 0))        /*!< G2D FLOFF: FLOFF Bit Value */  
 
 /* ===== G2D BMADDR Register definition ===== */
#define G2D_BMADDR_BMADDR_MASK                  BITS(0,31)                                   /*!< G2D BMADDR: BMADDR Bit Mask */  
#define G2D_BMADDR_BMADDR_OFS                   0U                                          /*!< G2D BMADDR: BMADDR Bit Offset */
#define G2D_BMADDR_BMADDR(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< G2D BMADDR: BMADDR Bit Value */  
 
 /* ===== G2D BLOFF Register definition ===== */
#define G2D_BLOFF_BLOFF_MASK                   BITS(0,13)                                   /*!< G2D BLOFF: BLOFF Bit Mask */  
#define G2D_BLOFF_BLOFF_OFS                    0U                                          /*!< G2D BLOFF: BLOFF Bit Offset */
#define G2D_BLOFF_BLOFF(regval)                (BITS(0,13) & ((uint32_t)(regval) << 0))        /*!< G2D BLOFF: BLOFF Bit Value */  
 
 /* ===== G2D FPCTL Register definition ===== */
#define G2D_FPCTL_FPF_MASK                     BITS(0,3)                                   /*!< G2D FPCTL: FPF Bit Mask */  
#define G2D_FPCTL_FPF_OFS                      0U                                          /*!< G2D FPCTL: FPF Bit Offset */
#define G2D_FPCTL_FPF(regval)                  (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< G2D FPCTL: FPF Bit Value */  
#define G2D_FPCTL_FPF_ARGB8888                      G2D_FPCTL_FPF(0)                                                 /*!< ARGB8888 */
#define G2D_FPCTL_FPF_RGB888                        G2D_FPCTL_FPF(1)                                                 /*!< RGB888 */
#define G2D_FPCTL_FPF_RGB565                        G2D_FPCTL_FPF(2)                                                 /*!< RGB565 */
#define G2D_FPCTL_FPF_ARGB1555                      G2D_FPCTL_FPF(3)                                                 /*!< ARGB1555 */
#define G2D_FPCTL_FPF_ARGB4444                      G2D_FPCTL_FPF(4)                                                 /*!< ARGB4444 */
#define G2D_FPCTL_FPF_L8                            G2D_FPCTL_FPF(5)                                                 /*!< L8 */
#define G2D_FPCTL_FPF_AL44                          G2D_FPCTL_FPF(6)                                                 /*!< AL44 */
#define G2D_FPCTL_FPF_AL88                          G2D_FPCTL_FPF(7)                                                 /*!< AL88 */
#define G2D_FPCTL_FPF_L4                            G2D_FPCTL_FPF(8)                                                 /*!< L4 */
#define G2D_FPCTL_FPF_A8                            G2D_FPCTL_FPF(9)                                                 /*!< A8 */
#define G2D_FPCTL_FPF_A4                            G2D_FPCTL_FPF(10)                                                 /*!< A4 */

/**
  * \brief Check the G2D fpctl fpf bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid fpf bits.
  * \retval 1 This is a valid fpf bits.
  */
#define IS_G2D_FPCTL_FPF(regval)                    (\
                                              ((regval) == G2D_FPCTL_FPF_ARGB8888            ) || \
                                              ((regval) == G2D_FPCTL_FPF_RGB888              ) || \
                                              ((regval) == G2D_FPCTL_FPF_RGB565              ) || \
                                              ((regval) == G2D_FPCTL_FPF_ARGB1555            ) || \
                                              ((regval) == G2D_FPCTL_FPF_ARGB4444            ) || \
                                              ((regval) == G2D_FPCTL_FPF_L8                  ) || \
                                              ((regval) == G2D_FPCTL_FPF_AL44                ) || \
                                              ((regval) == G2D_FPCTL_FPF_AL88                ) || \
                                              ((regval) == G2D_FPCTL_FPF_L4                  ) || \
                                              ((regval) == G2D_FPCTL_FPF_A8                  ) || \
                                              ((regval) == G2D_FPCTL_FPF_A4                  )  \
                                                 )

#define G2D_FPCTL_FLPF                         BIT(4)                                      /*!< This bit defines the color format of the CLUT. It can only be written when the transfer is disabled. Once the CLUT transfer has started, this bit is read-only. - 1'b0: ARGB8888: ARGB8888 - 1'b1: RGB888:RGB888 */
#define G2D_FPCTL_FLPF_OFS                     4U                                          /*!< G2D FPCTL: FLPF Bit Offset */
#define G2D_FPCTL_FLPF_VAL(regval)                 (BIT(4) & ((uint32_t)(regval) << 4))        /*!< G2D FPCTL: FLPF Bit Value */  
#define G2D_FPCTL_FLPF_ARGB8888                     0x0UL                                               /*!< ARGB8888 */
#define G2D_FPCTL_FLPF_RGB888                       BIT(4)                                                   /*!< RGB888 */

/**
  * \brief Check the G2D fpctl flpf bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flpf bit.
  * \retval 1 This is a valid flpf bit.
  */
#define IS_G2D_FPCTL_FLPF(regval)                   (\
                                             ((regval) == G2D_FPCTL_FLPF_ARGB8888            ) || \
                                             ((regval) == G2D_FPCTL_FLPF_RGB888              )  \
                                                 )

#define G2D_FPCTL_FLLEN                        BIT(5)                                      /*!< This bit can be set to start the automatic loading of the CLUT. It is automatically reset: - at the end of the transfer - when the transfer is aborted by the user application by setting the ABORT bit in G2D_CTL - when a transfer error occurs - when the transfer has not started due to a configuration error or another transfer operation already ongoing (data transfer or automatic background CLUT transfer). */
#define G2D_FPCTL_FLLEN_OFS                    5U                                          /*!< G2D FPCTL: FLLEN Bit Offset */
#define G2D_FPCTL_FLLEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< G2D FPCTL: FLLEN Bit Value */  
#define G2D_FPCTL_FCNP_MASK                    BITS(8,15)                                   /*!< G2D FPCTL: FCNP Bit Mask */  
#define G2D_FPCTL_FCNP_OFS                     8U                                          /*!< G2D FPCTL: FCNP Bit Offset */
#define G2D_FPCTL_FCNP(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< G2D FPCTL: FCNP Bit Value */  
#define G2D_FPCTL_FAVCA_MASK                   BITS(16,17)                                   /*!< G2D FPCTL: FAVCA Bit Mask */  
#define G2D_FPCTL_FAVCA_OFS                    16U                                          /*!< G2D FPCTL: FAVCA Bit Offset */
#define G2D_FPCTL_FAVCA(regval)                (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< G2D FPCTL: FAVCA Bit Value */  
#define G2D_FPCTL_FAVCA_NO_MODIF_ALPHA              G2D_FPCTL_FAVCA(0)                                                 /*!< NO_MODIF_ALPHA */
#define G2D_FPCTL_FAVCA_REPLACE_ALPHA               G2D_FPCTL_FAVCA(1)                                                 /*!< REPLACE_ALPHA */
#define G2D_FPCTL_FAVCA_COMBINE_ALPHA               G2D_FPCTL_FAVCA(2)                                                 /*!< COMBINE_ALPHA */

/**
  * \brief Check the G2D fpctl favca bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid favca bits.
  * \retval 1 This is a valid favca bits.
  */
#define IS_G2D_FPCTL_FAVCA(regval)                  (\
                                            ((regval) == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA      ) || \
                                            ((regval) == G2D_FPCTL_FAVCA_REPLACE_ALPHA       ) || \
                                            ((regval) == G2D_FPCTL_FAVCA_COMBINE_ALPHA       )  \
                                                 )

#define G2D_FPCTL_FPDAV_MASK                   BITS(24,31)                                   /*!< G2D FPCTL: FPDAV Bit Mask */  
#define G2D_FPCTL_FPDAV_OFS                    24U                                          /*!< G2D FPCTL: FPDAV Bit Offset */
#define G2D_FPCTL_FPDAV(regval)                (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< G2D FPCTL: FPDAV Bit Value */  
 
 /* ===== G2D FPV Register definition ===== */
#define G2D_FPV_FPDBV_MASK                   BITS(0,7)                                   /*!< G2D FPV: FPDBV Bit Mask */  
#define G2D_FPV_FPDBV_OFS                    0U                                          /*!< G2D FPV: FPDBV Bit Offset */
#define G2D_FPV_FPDBV(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< G2D FPV: FPDBV Bit Value */  
#define G2D_FPV_FPDGV_MASK                   BITS(8,15)                                   /*!< G2D FPV: FPDGV Bit Mask */  
#define G2D_FPV_FPDGV_OFS                    8U                                          /*!< G2D FPV: FPDGV Bit Offset */
#define G2D_FPV_FPDGV(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< G2D FPV: FPDGV Bit Value */  
#define G2D_FPV_FPDRV_MASK                   BITS(16,23)                                   /*!< G2D FPV: FPDRV Bit Mask */  
#define G2D_FPV_FPDRV_OFS                    16U                                          /*!< G2D FPV: FPDRV Bit Offset */
#define G2D_FPV_FPDRV(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< G2D FPV: FPDRV Bit Value */  
 
 /* ===== G2D BPCTL Register definition ===== */
#define G2D_BPCTL_BPF_MASK                     BITS(0,3)                                   /*!< G2D BPCTL: BPF Bit Mask */  
#define G2D_BPCTL_BPF_OFS                      0U                                          /*!< G2D BPCTL: BPF Bit Offset */
#define G2D_BPCTL_BPF(regval)                  (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< G2D BPCTL: BPF Bit Value */  
#define G2D_BPCTL_BPF_ARGB8888                      G2D_BPCTL_BPF(0)                                                 /*!< ARGB8888 */
#define G2D_BPCTL_BPF_RGB888                        G2D_BPCTL_BPF(1)                                                 /*!< RGB888 */
#define G2D_BPCTL_BPF_RGB565                        G2D_BPCTL_BPF(2)                                                 /*!< RGB565 */
#define G2D_BPCTL_BPF_ARGB1555                      G2D_BPCTL_BPF(3)                                                 /*!< ARGB1555 */
#define G2D_BPCTL_BPF_ARGB4444                      G2D_BPCTL_BPF(4)                                                 /*!< ARGB4444 */
#define G2D_BPCTL_BPF_L8                            G2D_BPCTL_BPF(5)                                                 /*!< L8 */
#define G2D_BPCTL_BPF_AL44                          G2D_BPCTL_BPF(6)                                                 /*!< AL44 */
#define G2D_BPCTL_BPF_AL88                          G2D_BPCTL_BPF(7)                                                 /*!< AL88 */
#define G2D_BPCTL_BPF_L4                            G2D_BPCTL_BPF(8)                                                 /*!< L4 */
#define G2D_BPCTL_BPF_A8                            G2D_BPCTL_BPF(9)                                                 /*!< A8 */
#define G2D_BPCTL_BPF_A4                            G2D_BPCTL_BPF(10)                                                 /*!< A4 */

/**
  * \brief Check the G2D bpctl bpf bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid bpf bits.
  * \retval 1 This is a valid bpf bits.
  */
#define IS_G2D_BPCTL_BPF(regval)                    (\
                                              ((regval) == G2D_BPCTL_BPF_ARGB8888            ) || \
                                              ((regval) == G2D_BPCTL_BPF_RGB888              ) || \
                                              ((regval) == G2D_BPCTL_BPF_RGB565              ) || \
                                              ((regval) == G2D_BPCTL_BPF_ARGB1555            ) || \
                                              ((regval) == G2D_BPCTL_BPF_ARGB4444            ) || \
                                              ((regval) == G2D_BPCTL_BPF_L8                  ) || \
                                              ((regval) == G2D_BPCTL_BPF_AL44                ) || \
                                              ((regval) == G2D_BPCTL_BPF_AL88                ) || \
                                              ((regval) == G2D_BPCTL_BPF_L4                  ) || \
                                              ((regval) == G2D_BPCTL_BPF_A8                  ) || \
                                              ((regval) == G2D_BPCTL_BPF_A4                  )  \
                                                 )

#define G2D_BPCTL_BLPF                         BIT(4)                                      /*!< This bit defines the color format of the CLUT. It can only be written when the transfer is disabled. Once the CLUT transfer has started, this bit is read-only. - 1'b0: ARGB8888: ARGB8888 - 1'b1: RGB888:RGB888 */
#define G2D_BPCTL_BLPF_OFS                     4U                                          /*!< G2D BPCTL: BLPF Bit Offset */
#define G2D_BPCTL_BLPF_VAL(regval)                 (BIT(4) & ((uint32_t)(regval) << 4))        /*!< G2D BPCTL: BLPF Bit Value */  
#define G2D_BPCTL_BLPF_ARGB8888                     0x0UL                                               /*!< ARGB8888 */
#define G2D_BPCTL_BLPF_RGB888                       BIT(4)                                                   /*!< RGB888 */

/**
  * \brief Check the G2D bpctl blpf bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid blpf bit.
  * \retval 1 This is a valid blpf bit.
  */
#define IS_G2D_BPCTL_BLPF(regval)                   (\
                                             ((regval) == G2D_BPCTL_BLPF_ARGB8888            ) || \
                                             ((regval) == G2D_BPCTL_BLPF_RGB888              )  \
                                                 )

#define G2D_BPCTL_BLLEN                        BIT(5)                                      /*!< This bit can be set to start the automatic loading of the CLUT. It is automatically reset: - At the end of the transfer. - When the transfer is aborted by the user application by setting the ABORT bit in G2D_CTL. - When a transfer error occurs. - When the transfer has not started due to a configuration error or another transfer operation. */
#define G2D_BPCTL_BLLEN_OFS                    5U                                          /*!< G2D BPCTL: BLLEN Bit Offset */
#define G2D_BPCTL_BLLEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< G2D BPCTL: BLLEN Bit Value */  
#define G2D_BPCTL_BCNP_MASK                    BITS(8,15)                                   /*!< G2D BPCTL: BCNP Bit Mask */  
#define G2D_BPCTL_BCNP_OFS                     8U                                          /*!< G2D BPCTL: BCNP Bit Offset */
#define G2D_BPCTL_BCNP(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< G2D BPCTL: BCNP Bit Value */  
#define G2D_BPCTL_BAVCA_MASK                   BITS(16,17)                                   /*!< G2D BPCTL: BAVCA Bit Mask */  
#define G2D_BPCTL_BAVCA_OFS                    16U                                          /*!< G2D BPCTL: BAVCA Bit Offset */
#define G2D_BPCTL_BAVCA(regval)                (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< G2D BPCTL: BAVCA Bit Value */  
#define G2D_BPCTL_BAVCA_NO_MODIF_ALPHA              G2D_BPCTL_BAVCA(0)                                                 /*!< NO_MODIF_ALPHA */
#define G2D_BPCTL_BAVCA_REPLACE_ALPHA               G2D_BPCTL_BAVCA(1)                                                 /*!< REPLACE_ALPHA */
#define G2D_BPCTL_BAVCA_COMBINE_ALPHA               G2D_BPCTL_BAVCA(2)                                                 /*!< COMBINE_ALPHA */

/**
  * \brief Check the G2D bpctl bavca bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid bavca bits.
  * \retval 1 This is a valid bavca bits.
  */
#define IS_G2D_BPCTL_BAVCA(regval)                  (\
                                            ((regval) == G2D_BPCTL_BAVCA_NO_MODIF_ALPHA      ) || \
                                            ((regval) == G2D_BPCTL_BAVCA_REPLACE_ALPHA       ) || \
                                            ((regval) == G2D_BPCTL_BAVCA_COMBINE_ALPHA       )  \
                                                 )

#define G2D_BPCTL_BPDAV_MASK                   BITS(24,31)                                   /*!< G2D BPCTL: BPDAV Bit Mask */  
#define G2D_BPCTL_BPDAV_OFS                    24U                                          /*!< G2D BPCTL: BPDAV Bit Offset */
#define G2D_BPCTL_BPDAV(regval)                (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< G2D BPCTL: BPDAV Bit Value */  
 
 /* ===== G2D BPV Register definition ===== */
#define G2D_BPV_BPDBV_MASK                   BITS(0,7)                                   /*!< G2D BPV: BPDBV Bit Mask */  
#define G2D_BPV_BPDBV_OFS                    0U                                          /*!< G2D BPV: BPDBV Bit Offset */
#define G2D_BPV_BPDBV(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< G2D BPV: BPDBV Bit Value */  
#define G2D_BPV_BPDGV_MASK                   BITS(8,15)                                   /*!< G2D BPV: BPDGV Bit Mask */  
#define G2D_BPV_BPDGV_OFS                    8U                                          /*!< G2D BPV: BPDGV Bit Offset */
#define G2D_BPV_BPDGV(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< G2D BPV: BPDGV Bit Value */  
#define G2D_BPV_BPDRV_MASK                   BITS(16,23)                                   /*!< G2D BPV: BPDRV Bit Mask */  
#define G2D_BPV_BPDRV_OFS                    16U                                          /*!< G2D BPV: BPDRV Bit Offset */
#define G2D_BPV_BPDRV(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< G2D BPV: BPDRV Bit Value */  
 
 /* ===== G2D FLMADDR Register definition ===== */
#define G2D_FLMADDR_FLMADDR_MASK                 BITS(0,31)                                   /*!< G2D FLMADDR: FLMADDR Bit Mask */  
#define G2D_FLMADDR_FLMADDR_OFS                  0U                                          /*!< G2D FLMADDR: FLMADDR Bit Offset */
#define G2D_FLMADDR_FLMADDR(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< G2D FLMADDR: FLMADDR Bit Value */  
 
 /* ===== G2D BLMADDR Register definition ===== */
#define G2D_BLMADDR_BLMADDR_MASK                 BITS(0,31)                                   /*!< G2D BLMADDR: BLMADDR Bit Mask */  
#define G2D_BLMADDR_BLMADDR_OFS                  0U                                          /*!< G2D BLMADDR: BLMADDR Bit Offset */
#define G2D_BLMADDR_BLMADDR(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< G2D BLMADDR: BLMADDR Bit Value */  
 
 /* ===== G2D DPCTL Register definition ===== */
#define G2D_DPCTL_DPF_MASK                     BITS(0,2)                                   /*!< G2D DPCTL: DPF Bit Mask */  
#define G2D_DPCTL_DPF_OFS                      0U                                          /*!< G2D DPCTL: DPF Bit Offset */
#define G2D_DPCTL_DPF(regval)                  (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< G2D DPCTL: DPF Bit Value */  
#define G2D_DPCTL_DPF_ARGB8888                      G2D_DPCTL_DPF(0)                                                 /*!< ARGB8888 */
#define G2D_DPCTL_DPF_RGB888                        G2D_DPCTL_DPF(1)                                                 /*!< RGB888 */
#define G2D_DPCTL_DPF_RGB565                        G2D_DPCTL_DPF(2)                                                 /*!< RGB565 */
#define G2D_DPCTL_DPF_ARGB1555                      G2D_DPCTL_DPF(3)                                                 /*!< ARGB1555 */
#define G2D_DPCTL_DPF_ARGB4444                      G2D_DPCTL_DPF(4)                                                 /*!< ARGB4444 */

/**
  * \brief Check the G2D dpctl dpf bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dpf bits.
  * \retval 1 This is a valid dpf bits.
  */
#define IS_G2D_DPCTL_DPF(regval)                    (\
                                              ((regval) == G2D_DPCTL_DPF_ARGB8888            ) || \
                                              ((regval) == G2D_DPCTL_DPF_RGB888              ) || \
                                              ((regval) == G2D_DPCTL_DPF_RGB565              ) || \
                                              ((regval) == G2D_DPCTL_DPF_ARGB1555            ) || \
                                              ((regval) == G2D_DPCTL_DPF_ARGB4444            )  \
                                                 )

 /* ===== G2D DPV Register definition ===== */
#define G2D_DPV_DPDBV_MASK                   BITS(0,7)                                   /*!< G2D DPV: DPDBV Bit Mask */  
#define G2D_DPV_DPDBV_OFS                    0U                                          /*!< G2D DPV: DPDBV Bit Offset */
#define G2D_DPV_DPDBV(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< G2D DPV: DPDBV Bit Value */  
#define G2D_DPV_DPDGV_MASK                   BITS(8,15)                                   /*!< G2D DPV: DPDGV Bit Mask */  
#define G2D_DPV_DPDGV_OFS                    8U                                          /*!< G2D DPV: DPDGV Bit Offset */
#define G2D_DPV_DPDGV(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< G2D DPV: DPDGV Bit Value */  
#define G2D_DPV_DPDRV_MASK                   BITS(16,23)                                   /*!< G2D DPV: DPDRV Bit Mask */  
#define G2D_DPV_DPDRV_OFS                    16U                                          /*!< G2D DPV: DPDRV Bit Offset */
#define G2D_DPV_DPDRV(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< G2D DPV: DPDRV Bit Value */  
#define G2D_DPV_DPDAV_MASK                   BITS(24,31)                                   /*!< G2D DPV: DPDAV Bit Mask */  
#define G2D_DPV_DPDAV_OFS                    24U                                          /*!< G2D DPV: DPDAV Bit Offset */
#define G2D_DPV_DPDAV(regval)                (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< G2D DPV: DPDAV Bit Value */  
 
 /* ===== G2D DMADDR Register definition ===== */
#define G2D_DMADDR_DMADDR_MASK                  BITS(0,31)                                   /*!< G2D DMADDR: DMADDR Bit Mask */  
#define G2D_DMADDR_DMADDR_OFS                   0U                                          /*!< G2D DMADDR: DMADDR Bit Offset */
#define G2D_DMADDR_DMADDR(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< G2D DMADDR: DMADDR Bit Value */  
 
 /* ===== G2D DLOFF Register definition ===== */
#define G2D_DLOFF_DLOFF_MASK                   BITS(0,13)                                   /*!< G2D DLOFF: DLOFF Bit Mask */  
#define G2D_DLOFF_DLOFF_OFS                    0U                                          /*!< G2D DLOFF: DLOFF Bit Offset */
#define G2D_DLOFF_DLOFF(regval)                (BITS(0,13) & ((uint32_t)(regval) << 0))        /*!< G2D DLOFF: DLOFF Bit Value */  
 
 /* ===== G2D IMS Register definition ===== */
#define G2D_IMS_HEIGHT_MASK                  BITS(0,15)                                   /*!< G2D IMS: HEIGHT Bit Mask */  
#define G2D_IMS_HEIGHT_OFS                   0U                                          /*!< G2D IMS: HEIGHT Bit Offset */
#define G2D_IMS_HEIGHT(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< G2D IMS: HEIGHT Bit Value */  
#define G2D_IMS_WIDTH_MASK                   BITS(16,29)                                   /*!< G2D IMS: WIDTH Bit Mask */  
#define G2D_IMS_WIDTH_OFS                    16U                                          /*!< G2D IMS: WIDTH Bit Offset */
#define G2D_IMS_WIDTH(regval)                (BITS(16,29) & ((uint32_t)(regval) << 16))        /*!< G2D IMS: WIDTH Bit Value */  
 
 /* ===== G2D LM Register definition ===== */
#define G2D_LM_LM_MASK                      BITS(0,15)                                   /*!< G2D LM: LM Bit Mask */  
#define G2D_LM_LM_OFS                       0U                                          /*!< G2D LM: LM Bit Offset */
#define G2D_LM_LM(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< G2D LM: LM Bit Value */  
 
 /* ===== G2D MIRMOD Register definition ===== */
#define G2D_MIRMOD_MIRMOD_MASK                  BITS(0,1)                                   /*!< G2D MIRMOD: MIRMOD Bit Mask */  
#define G2D_MIRMOD_MIRMOD_OFS                   0U                                          /*!< G2D MIRMOD: MIRMOD Bit Offset */
#define G2D_MIRMOD_MIRMOD(regval)               (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< G2D MIRMOD: MIRMOD Bit Value */  
#define G2D_MIRMOD_MIRMOD_NO                         G2D_MIRMOD_MIRMOD(0)                                                /*!< NO */
#define G2D_MIRMOD_MIRMOD_X                          G2D_MIRMOD_MIRMOD(1)                                                /*!< X */
#define G2D_MIRMOD_MIRMOD_Y                          G2D_MIRMOD_MIRMOD(2)                                                /*!< Y */
#define G2D_MIRMOD_MIRMOD_XY                         G2D_MIRMOD_MIRMOD(3)                                                /*!< XY */

/**
  * \brief Check the G2D mirmod mirmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mirmod bits.
  * \retval 1 This is a valid mirmod bits.
  */
#define IS_G2D_MIRMOD_MIRMOD(regval)                 (\
                                           ((regval) == G2D_MIRMOD_MIRMOD_NO                  ) || \
                                           ((regval) == G2D_MIRMOD_MIRMOD_X                   ) || \
                                           ((regval) == G2D_MIRMOD_MIRMOD_Y                   ) || \
                                           ((regval) == G2D_MIRMOD_MIRMOD_XY                  )  \
                                                 )

 /* ===== G2D CWCTL0 Register definition ===== */
#define G2D_CWCTL0_CW_Y0_MASK                   BITS(1,16)                                   /*!< G2D CWCTL0: CW_Y0 Bit Mask */  
#define G2D_CWCTL0_CW_Y0_OFS                    1U                                          /*!< G2D CWCTL0: CW_Y0 Bit Offset */
#define G2D_CWCTL0_CW_Y0(regval)                (BITS(1,16) & ((uint32_t)(regval) << 1))        /*!< G2D CWCTL0: CW_Y0 Bit Value */  
#define G2D_CWCTL0_CW_X0_MASK                   BITS(17,30)                                   /*!< G2D CWCTL0: CW_X0 Bit Mask */  
#define G2D_CWCTL0_CW_X0_OFS                    17U                                          /*!< G2D CWCTL0: CW_X0 Bit Offset */
#define G2D_CWCTL0_CW_X0(regval)                (BITS(17,30) & ((uint32_t)(regval) << 17))        /*!< G2D CWCTL0: CW_X0 Bit Value */  
 
 /* ===== G2D CWCTL1 Register definition ===== */
#define G2D_CWCTL1_CWEN                         BIT(0)                                      /*!< The enable signal of cut window - 1'b0: disabled: disabled - 1'b1: enabled: enabled */
#define G2D_CWCTL1_CWEN_OFS                     0U                                          /*!< G2D CWCTL1: CWEN Bit Offset */
#define G2D_CWCTL1_CWEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< G2D CWCTL1: CWEN Bit Value */  
#define G2D_CWCTL1_CWEN_DISABLED                     0x0UL                                              /*!< DISABLED */
#define G2D_CWCTL1_CWEN_ENABLED                      BIT(0)                                                   /*!< ENABLED */

/**
  * \brief Check the G2D cwctl1 cwen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cwen bit.
  * \retval 1 This is a valid cwen bit.
  */
#define IS_G2D_CWCTL1_CWEN(regval)                   (\
                                             ((regval) == G2D_CWCTL1_CWEN_DISABLED            ) || \
                                             ((regval) == G2D_CWCTL1_CWEN_ENABLED             )  \
                                                 )

#define G2D_CWCTL1_CW_Y1_MASK                   BITS(1,16)                                   /*!< G2D CWCTL1: CW_Y1 Bit Mask */  
#define G2D_CWCTL1_CW_Y1_OFS                    1U                                          /*!< G2D CWCTL1: CW_Y1 Bit Offset */
#define G2D_CWCTL1_CW_Y1(regval)                (BITS(1,16) & ((uint32_t)(regval) << 1))        /*!< G2D CWCTL1: CW_Y1 Bit Value */  
#define G2D_CWCTL1_CW_X1_MASK                   BITS(17,30)                                   /*!< G2D CWCTL1: CW_X1 Bit Mask */  
#define G2D_CWCTL1_CW_X1_OFS                    17U                                          /*!< G2D CWCTL1: CW_X1 Bit Offset */
#define G2D_CWCTL1_CW_X1(regval)                (BITS(17,30) & ((uint32_t)(regval) << 17))        /*!< G2D CWCTL1: CW_X1 Bit Value */  
 
 /* ===== G2D SAMCTL Register definition ===== */
#define G2D_SAMCTL_SAMEN                        BIT(0)                                      /*!< The enable signal of sample - 1'b0: disabled: disabled - 1'b1: enabled: enabled */
#define G2D_SAMCTL_SAMEN_OFS                    0U                                          /*!< G2D SAMCTL: SAMEN Bit Offset */
#define G2D_SAMCTL_SAMEN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< G2D SAMCTL: SAMEN Bit Value */  
#define G2D_SAMCTL_SAMEN_DISABLED                    0x0UL                                              /*!< DISABLED */
#define G2D_SAMCTL_SAMEN_ENABLED                     BIT(0)                                                   /*!< ENABLED */

/**
  * \brief Check the G2D samctl samen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid samen bit.
  * \retval 1 This is a valid samen bit.
  */
#define IS_G2D_SAMCTL_SAMEN(regval)                  (\
                                            ((regval) == G2D_SAMCTL_SAMEN_DISABLED            ) || \
                                            ((regval) == G2D_SAMCTL_SAMEN_ENABLED             )  \
                                                 )

#define G2D_SAMCTL_SAMY_MASK                    BITS(1,4)                                   /*!< G2D SAMCTL: SAMY Bit Mask */  
#define G2D_SAMCTL_SAMY_OFS                     1U                                          /*!< G2D SAMCTL: SAMY Bit Offset */
#define G2D_SAMCTL_SAMY(regval)                 (BITS(1,4) & ((uint32_t)(regval) << 1))        /*!< G2D SAMCTL: SAMY Bit Value */  
#define G2D_SAMCTL_SAMX_MASK                    BITS(5,8)                                   /*!< G2D SAMCTL: SAMX Bit Mask */  
#define G2D_SAMCTL_SAMX_OFS                     5U                                          /*!< G2D SAMCTL: SAMX Bit Offset */
#define G2D_SAMCTL_SAMX(regval)                 (BITS(5,8) & ((uint32_t)(regval) << 5))        /*!< G2D SAMCTL: SAMX Bit Value */  
 
 /* ===== G2D RGB Register definition ===== */
#define G2D_RGB_IN_RGB                       BIT(0)                                      /*!< These bits defines the input pixel order. They can only be written when data transfers are disabled. Once the transfer has started, They are read-only. Active when pfcm not equals to 2'b00. - 1'b0: RGB: RGB - 1'b1: BGR: BGR */
#define G2D_RGB_IN_RGB_OFS                   0U                                          /*!< G2D RGB: IN_RGB Bit Offset */
#define G2D_RGB_IN_RGB_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< G2D RGB: IN_RGB Bit Value */  
#define G2D_RGB_IN_RGB_RGB                        0x0UL                                                 /*!< RGB */
#define G2D_RGB_IN_RGB_BGR                        BIT(0)                                                   /*!< BGR */

/**
  * \brief Check the G2D rgb in_rgb bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid in_rgb bit.
  * \retval 1 This is a valid in_rgb bit.
  */
#define IS_G2D_RGB_IN_RGB(regval)                 (\
                                           ((regval) == G2D_RGB_IN_RGB_RGB                 ) || \
                                           ((regval) == G2D_RGB_IN_RGB_BGR                 )  \
                                                 )

#define G2D_RGB_OUT_RGB                      BIT(1)                                      /*!< These bits defines the output pixel order. They can only be written when data transfers are disabled. Once the transfer has started, they are read-only. Active when pfcm not equals to 2'b00. - 1'b0: RGB: RGB - 1'b1: BGR: BGR */
#define G2D_RGB_OUT_RGB_OFS                  1U                                          /*!< G2D RGB: OUT_RGB Bit Offset */
#define G2D_RGB_OUT_RGB_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< G2D RGB: OUT_RGB Bit Value */  
#define G2D_RGB_OUT_RGB_RGB                       0x0UL                                                 /*!< RGB */
#define G2D_RGB_OUT_RGB_BGR                       BIT(1)                                                   /*!< BGR */

/**
  * \brief Check the G2D rgb out_rgb bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid out_rgb bit.
  * \retval 1 This is a valid out_rgb bit.
  */
#define IS_G2D_RGB_OUT_RGB(regval)                (\
                                          ((regval) == G2D_RGB_OUT_RGB_RGB                 ) || \
                                          ((regval) == G2D_RGB_OUT_RGB_BGR                 )  \
                                                 )

 /* ===== G2D VER Register definition ===== */
#define G2D_VER_VER                          BITS(0,31)                

/**
  * @brief  Enables G2D.
  * @param  HANDLE G2D handle
  */
#define __HAL_G2D_ENABLE(HANDLE)        ((HANDLE)->Instance->CTL |= G2D_CTL_TEN_ENABLE)

/**
  * @brief  Disable G2D.
  * @param  HANDLE G2D handle
  */
#define __HAL_G2D_DISABLE(HANDLE)       ((HANDLE)->Instance->CTL &= ~G2D_CTL_TEN_ENABLE)

/**
  * @brief  Get G2D Interrupt Flag.
  * @param  HANDLE G2D handle
  * @param  FLAG specifies the G2D interrupt to get status.
  *          This parameter can be any combination of the following values:
  *            @arg G2D_INTF_WCFIF:  configuration error interrupt state flag
  *            @arg G2D_INTF_LLFIF: CLUT transfer complete interrupt state flag
  *            @arg G2D_INTF_LACIF: CLUT access error interrupt state flag
  *            @arg G2D_INTF_TLMIF:  Transfer watermark interrupt state flag
  *            @arg G2D_INTF_FTFIF:  Transfer complete interrupt state flag
  *            @arg G2D_INTF_TAEIF:  transfer error interrupt state flag
  * @return the value of FLAG or 0
  */
#define __HAL_G2D_GET_FLAG(HANDLE, FLAG) ((HANDLE)->Instance->INTF & (FLAG))

/**
  * @brief  Clear DISP Interrupt Flag.
  * @param  HANDLE G2D handle
  * @param  FLAG specifies the G2D interrupt to clear.
  *          This parameter can be any combination of the following values:
  *            @arg G2D_INTC_WCFIFC:  configuration error interrupt state clear
  *            @arg G2D_INTC_LLFIFC: CLUT transfer complete interrupt state clear
  *            @arg G2D_INTC_LACIFC: CLUT access error interrupt state clear
  *            @arg G2D_INTC_TLMIFC:  Transfer watermark interrupt state clear
  *            @arg G2D_INTC_FTFIFC: Transfer complete interrupt state clear
  *            @arg G2D_INTC_TAEIFC:  transfer error interrupt state clear
  */
#define __HAL_G2D_CLEAR_FLAG(HANDLE, FLAG) ((HANDLE)->Instance->INTC = (FLAG))

/**
  * @brief  Enables the specified G2D interrupts.
  * @param  HANDLE G2D handle
  * @param  INTERRUPT specifies the G2D interrupt sources to be enabled.
  *          This parameter can be any combination of the following values:
  *            @arg G2D_CTL_WCFIE_ENABLE:  Configuration error interrupt enable
  *            @arg G2D_CTL_LLFIE_ENABLE: C-LUT transfer complete interrupt enable
  *            @arg G2D_CTL_LACIE_ENABLE: C-LUT access error interrupt enable
  *            @arg G2D_CTL_TLMIE_ENABLE:  Transfer Watermark interrupt enable
  *            @arg G2D_CTL_FTFIE_ENABLE:  Transfer complete interrupt enable
  *            @arg G2D_CTL_TAEIE_ENABLE:  Transfer error interrupt enable
  */
#define __HAL_G2D_ENABLE_IT(HANDLE, INTERRUPT) ((HANDLE)->Instance->CTL |= (INTERRUPT))

/**
  * @brief  Disable the specified G2D interrupts.
  * @param  HANDLE G2D handle
  * @param  INTERRUPT specifies the G2D interrupt sources to be enabled.
  *          This parameter can be any combination of the following values:
  *            @arg G2D_CTL_WCFIE_ENABLE:  Configuration error interrupt enable
  *            @arg G2D_CTL_LLFIE_ENABLE: C-LUT transfer complete interrupt enable
  *            @arg G2D_CTL_LACIE_ENABLE: C-LUT access error interrupt enable
  *            @arg G2D_CTL_TLMIE_ENABLE:  Transfer Watermark interrupt enable
  *            @arg G2D_CTL_FTFIE_ENABLE:  Transfer complete interrupt enable
  *            @arg G2D_CTL_TAEIE_ENABLE:  Transfer error interrupt enable
  */
#define __HAL_G2D_DISABLE_IT(HANDLE, INTERRUPT) ((HANDLE)->Instance->CTL &= ~(INTERRUPT))

/**
  * @brief  Get G2D CTL register bits status.
  * @param  HANDLE G2D handle
  * @param  INTERRUPT specifies the G2D CTL register bit(s) mask to get value.
  *          This parameter can be any combination of the following values:
  *            @arg G2D_CTL_PFCM_MASK:  the mode of pixel format conversion mask
  *            @arg G2D_CTL_WCFIE_ENABLE: Configuration error interrupt mask
  *            @arg G2D_CTL_LLFIE_ENABLE: C-LUT transfer complete interrupt mask
  *            @arg G2D_CTL_LACIE_ENABLE:  C-LUT access error interrupt mask
  *            @arg G2D_CTL_TLMIE_ENABLE:  Transfer Watermark interrupt mask
  *            @arg G2D_CTL_FTFIE_ENABLE:  Transfer complete interrupt mask
  *            @arg G2D_CTL_TAEIE_ENABLE: Transfer error interrupt mask
  *            @arg G2D_CTL_TST_ENABLE: transfer abort requested mask
  *            @arg G2D_CTL_THU_ENABLE:  transfer suspended mask
  *            @arg G2D_CTL_TEN_ENABLE:  launch the G2D mask
  * @return the value of INTERRUPT or 0
  */
#define __HAL_G2D_GET_IT_SOURCE(HANDLE, INTERRUPT) ((HANDLE)->Instance->CTL & (INTERRUPT))

void G2D_Init(G2D_HandleTypeDef *hg2d);
void G2D_CLUTLoad(G2D_HandleTypeDef *hg2d, G2D_CLUTCfgTypeDef CLUTCfg, uint32_t LayerIdx);
int32_t G2D_SetLineMark(G2D_HandleTypeDef *hg2d, uint32_t LineNum);
void G2D_Start(G2D_HandleTypeDef *hg2d, uint32_t pdata, uint32_t DstAddress,uint32_t Width, uint32_t Height);
void G2D_BlendingStart(G2D_HandleTypeDef *hg2d, uint32_t SrcAddress1, uint32_t SrcAddress2, uint32_t DstAddress, uint32_t Width, uint32_t Height);
void G2D_Resume(G2D_HandleTypeDef *hg2d);
void G2D_Suspend(G2D_HandleTypeDef *hg2d);
void G2D_Abort(G2D_HandleTypeDef *hg2d);
void G2D_MirrorConfig(G2D_HandleTypeDef *hg2d, uint32_t MirrorMode);
void G2D_SetCutWindow(G2D_HandleTypeDef *hg2d, ControlStatus status, uint32_t cw_x0, uint32_t cw_y0, uint32_t cw_x1, uint32_t cw_y1);
void G2D_ConfigLayer(G2D_HandleTypeDef *hg2d, uint32_t LayerIdx);
FlagStatus G2D_GetITStatus(G2D_HandleTypeDef *hg2d, uint32_t G2D_IT);
void G2D_ClearITStatus(G2D_HandleTypeDef *hg2d, uint32_t G2D_IT);
void G2D_SetSampleRate(G2D_HandleTypeDef *hg2d, ControlStatus status, uint32_t per_num_lines, uint32_t per_num_pixels);
uint32_t G2D_GetVersion(G2D_HandleTypeDef *hg2d);

#ifdef __cplusplus
}
#endif

#endif
/* _NS_G2D_H */
