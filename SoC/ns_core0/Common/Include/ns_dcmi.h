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

#ifndef _NS_DCMI_H_
#define _NS_DCMI_H_
/*!
 * \file     ns_dcmi.h
 * \brief    This file contains all the functions prototypes for the DCMI firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"

/**
  * \brief  DCMI Output Channel Enable Structure definition
  */
typedef struct
{
    uint32_t HistEN;            /*!< Specifies the histogram channnels address A output enable */
    uint32_t GrayscaEN;         /*!< Specifies the grayscale channnel address A output enable */         
    uint32_t RGB565EN;          /*!< Specifies the RGB565 channnel address A output enable */ 
    uint32_t RGB888EN;          /*!< Specifies the RGB888 channnel address A output enable */
    uint32_t BchEN;             /*!< Specifies the B channnel address A output enable */
    uint32_t GchEN;             /*!< Specifies the G channnel address A output enable */
    uint32_t RchEN;             /*!< Specifies the R channnel address A output enable */
    uint32_t JpgEN;             /*!< Specifies the JPEG channnel address A output enable */
    uint32_t RawEN;             /*!< Specifies the RAW channnel address A output enable */
    uint32_t HistABEN;          /*!< Specifies the histogram channnels address A/B output enable */
    uint32_t GrayscaABEN;       /*!< Specifies the grayscale channnel address A/B output enable */
    uint32_t RGB565ABEN;        /*!< Specifies the RGB565 channnel address A/B output enable */ 
    uint32_t RGB888ABEN;        /*!< Specifies the RGB888 channnel address A/B output enable */
    uint32_t BchABEN;           /*!< Specifies the B channnel address A/B output enable */
    uint32_t GchABEN;           /*!< Specifies the G channnel address A/B output enable */
    uint32_t RchABEN;           /*!< Specifies the R channnel address A/B output enable */
    uint32_t JpgABEN;           /*!< Specifies the JPEG channnel address A/B output enable */
    uint32_t RawABEN;           /*!< Specifies the RAW channnel address A/B output enable */
} DCMI_OutControlTypeDef;

/**
  * \brief  DCMI Output Channel Address Structure definition
  */
typedef struct
{
    uint32_t HistRLowAAddr;     /*!< Specifies the histogram R channnel address A Low 32-bit */
    uint32_t HistRLowBAddr;     /*!< Specifies the histogram R channnel address B Low 32-bit */
    uint32_t HistGLowAAddr;     /*!< Specifies the histogram G channnel address A Low 32-bit */
    uint32_t HistGLowBAddr;     /*!< Specifies the histogram G channnel address B Low 32-bit */ 
    uint32_t HistBLowAAddr;     /*!< Specifies the histogram B channnel address A Low 32-bit */
    uint32_t HistBLowBAddr;     /*!< Specifies the histogram B channnel address B Low 32-bit */
    uint32_t RawLowAAddr;       /*!< Specifies the RAW channnel address A Low 32-bit */
    uint32_t RawLowBAddr;       /*!< Specifies the RAW channnel address B Low 32-bit */
    uint32_t JpgLowAAddr;       /*!< Specifies the JPEG channnel address A Low 32-bit */
    uint32_t JpgLowBAddr;       /*!< Specifies the JPEG channnel address B Low 32-bit */
    uint32_t RChannelLowAAddr;  /*!< Specifies the R channnel address A Low 32-bit */
    uint32_t RChannelLowBAddr;  /*!< Specifies the R channnel address B Low 32-bit */
    uint32_t GChannelLowAAddr;  /*!< Specifies the G channnel address A Low 32-bit */
    uint32_t GChannelLowBAddr;  /*!< Specifies the G channnel address B Low 32-bit */
    uint32_t BChannelLowAAddr;  /*!< Specifies the B channnel address A Low 32-bit */
    uint32_t BChannelLowBAddr;  /*!< Specifies the B channnel address B Low 32-bit */
    uint32_t ARGBLowAAddr;      /*!< Specifies the ARGB8888 channnel address A Low 32-bit */
    uint32_t ARGBLowBAddr;      /*!< Specifies the ARGB8888 channnel address B Low 32-bit */
    uint32_t RGB565LowAAddr;    /*!< Specifies the RGB565 channnel address A Low 32-bit */
    uint32_t RGB565LowBAddr;    /*!< Specifies the RGB565 channnel address B Low 32-bit */ 
    uint32_t GrayLowAAddr;      /*!< Specifies the grayscale channnel address A Low 32-bit */
    uint32_t GrayLowBAddr;      /*!< Specifies the grayscale channnel address B Low 32-bit */   
} DCMI_OutLowAddrTypeDef;

/**
  * @brief   DCMIEx Embedded Synchronisation CODE Init structure definition
  */
typedef struct
{
    uint8_t FrameStartCode; /*!< Specifies the code of the frame start delimiter. */
    uint8_t LineStartCode;  /*!< Specifies the code of the line start delimiter. */
    uint8_t LineEndCode;    /*!< Specifies the code of the line end delimiter. */
    uint8_t FrameEndCode;   /*!< Specifies the code of the frame end delimiter. */
} DCMI_CodesInitTypeDef;

/**
  * @brief   DCMI Init structure definition
  */
typedef struct
{
    uint32_t  SynchroMode;                /*!< Specifies the Synchronization Mode: Hardware or Embedded. */

    uint32_t  PCKPolarity;                /*!< Specifies the Pixel clock polarity: Falling or Rising. */

    uint32_t  VSPolarity;                 /*!< Specifies the Vertical synchronization polarity: High or Low. */

    uint32_t  HSPolarity;                 /*!< Specifies the Horizontal synchronization polarity: High or Low. */

    uint32_t  CaptureRate;                /*!< Specifies the frequency of frame capture: All, 1/2 or 1/4. */

    uint32_t  ExtendedDataMode;           /*!< Specifies the data width: 8-bit, 10-bit, 12-bit or 14-bit or 16-bit. */

    DCMI_CodesInitTypeDef SyncroCode;     /*!< Specifies the code of the line/frame start delimiter and the line/frame end delimiter. */

    uint32_t InputMode;                   /*!< Specifies the input mode: TO422888, TO565855 ,RAWM , JM. */

    uint32_t InputFmt;                    /*!< Specifies the input frame: FMT422 ,FMT565. */

    uint32_t OutputFmt;                   /*!< Specifies the output RGB format: BGR ,RGB. */
} DCMI_InitTypeDef;

/**
  * @brief  DCMI handle Structure definition
  */
typedef struct __DCMI_HandleTypeDef
{
    DCMI_TypeDef                  *Instance;           /*!< DCMI Register base address   */
    DCMI_InitTypeDef              Init;                /*!< DCMI Init parameters         */
    DCMI_OutControlTypeDef        OutCrl;              /*!< DCMI Out Control parameters  */
    DCMI_OutLowAddrTypeDef        OutLowAddr;          /*!< DCMI Out Low Addr            */
#if (USE_HAL_DCMI_REGISTER_CALLBACKS == 1)
    void    (* FrameEventCallback) ( struct __DCMI_HandleTypeDef *hdcmi);  /*!< DCMI Frame Event Callback */
    void    (* VsyncEventCallback) ( struct __DCMI_HandleTypeDef *hdcmi);  /*!< DCMI Vsync Event Callback */
    void    (* LineEventCallback ) ( struct __DCMI_HandleTypeDef *hdcmi);  /*!< DCMI Line Event Callback  */
    void    (* ErrorCallback)      ( struct __DCMI_HandleTypeDef *hdcmi);  /*!< DCMI Error Callback       */
    void    (* MspInitCallback)    ( struct __DCMI_HandleTypeDef *hdcmi);  /*!< DCMI Msp Init callback    */
    void    (* MspDeInitCallback)  ( struct __DCMI_HandleTypeDef *hdcmi);  /*!< DCMI Msp DeInit callback  */
#endif  /* USE_HAL_DCMI_REGISTER_CALLBACKS */
} DCMI_HandleTypeDef;

#define DCMI_OUT_CTL_ALL                         BITS(0,17)    /*!< DCMI OUT_CTL: Avaliable Bits Mask */
#define DCMI_OUT_CTL_NUM                         (18UL)        /*!< DCMI OUT_CTL: The number of Output Channel */

#define DCMI_CTL_OFFSET                                                0x8 /*!< DCMI control register */
#define DCMI_STAT_OFFSET                                               0xc /*!< DCMI state register */
#define DCMI_INTEN_OFFSET                                              0x10 /*!< DCMI interrupt enable register */
#define DCMI_INTF_OFFSET                                               0x14 /*!< DCMI interrupt flag register */
#define DCMI_INTC_OFFSET                                               0x18 /*!< DCMI interrupt clear register */
#define DCMI_SC_OFFSET                                                 0x1c /*!< DCMI embedded synchronization code register */
#define DCMI_SCUMSK_OFFSET                                             0x20 /*!< DCMI embedded synchronization unmask register */
#define DCMI_CWSPOS_OFFSET                                             0x24 /*!< DCMI crop window start position register */
#define DCMI_CWSZ_OFFSET                                               0x28 /*!< DCMI crop window size register */
#define DCMI_DATA_OFFSET                                               0x2c /*!< DCMI ARGB data register */
#define DCMI_OUT_CTL_OFFSET                                            0x30 /*!< DCMI output control register */
#define DCMI_ADDR_HISTRLA_OFFSET                                       0x34 /*!< Histogram R channle address A register */
#define DCMI_ADDR_HISTRLB_OFFSET                                       0x38 /*!< Histogram R channle address B register */
#define DCMI_ADDR_HISTGLA_OFFSET                                       0x3c /*!< Histogram G channle address A register */
#define DCMI_ADDR_HISTGLB_OFFSET                                       0x40 /*!< Histogram G channle address B register */
#define DCMI_ADDR_HISTBLA_OFFSET                                       0x44 /*!< Histogram B channle address A register */
#define DCMI_ADDR_HISTBLB_OFFSET                                       0x48 /*!< Histogram B channle address B register */
#define DCMI_ADDR_RAWLA_OFFSET                                         0x4c /*!< RAW data address A register */
#define DCMI_ADDR_RAWLB_OFFSET                                         0x50 /*!< RAW data address B register */
#define DCMI_ADDR_JPGLA_OFFSET                                         0x54 /*!< JPEG data address A register */
#define DCMI_ADDR_JPGLB_OFFSET                                         0x58 /*!< JPEG data address B register */
#define DCMI_ADDR_RCHLA_OFFSET                                         0x5c /*!< R channel address A register */
#define DCMI_ADDR_RCHLB_OFFSET                                         0x60 /*!< R channel address B register */
#define DCMI_ADDR_GCHLA_OFFSET                                         0x64 /*!< G channel address A register */
#define DCMI_ADDR_GCHLB_OFFSET                                         0x68 /*!< G channel address B register */
#define DCMI_ADDR_BCHLA_OFFSET                                         0x6c /*!< B channel address A register */
#define DCMI_ADDR_BCHLB_OFFSET                                         0x70 /*!< B channel address B register */
#define DCMI_ADDR_ARGBLA_OFFSET                                        0x74 /*!< ARGB address A register */
#define DCMI_ADDR_ARGBLB_OFFSET                                        0x78 /*!< ARGB address B register */
#define DCMI_ADDR_RGB565LA_OFFSET                                      0x7c /*!< RGB565 address A register */
#define DCMI_ADDR_RGB565LB_OFFSET                                      0x80 /*!< RGB565 address B register */
#define DCMI_ADDR_GRAYLA_OFFSET                                        0x84 /*!< Gray scale address A register */
#define DCMI_ADDR_GRAYLB_OFFSET                                        0x88 /*!< Gray scale address B register */
#define DCMI_LENTH_OFFSET                                              0x8c /*!< Byte number of a frame register */
#define DCMI_PIXNUM_OFFSET                                             0x90 /*!< Pixel number of a frame register */
#define DCMI_LINENUM_OFFSET                                            0x94 /*!< Line number of a frame register */
#define DCMI_CAMDIV_OFFSET                                             0x98 /*!< Camera clock divide ratio register */
#define DCMI_VERSION_OFFSET                                            0x9c /*!< RTL version register */

 /* ===== DCMI CTL Register definition ===== */
#define DCMI_CTL_CAP                          BIT(0)                                      /*!< Capture enable - 1'b0: disable: Disable capture - 1'b1: enable: Enable capture */
#define DCMI_CTL_CAP_OFS                      0U                                          /*!< DCMI CTL: CAP Bit Offset */
#define DCMI_CTL_CAP_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DCMI CTL: CAP Bit Value */  
#define DCMI_CTL_CAP_DISABLE                       0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_CAP_ENABLE                        BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI ctl cap bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cap bit.
  * \retval 1 This is a valid cap bit.
  */
#define IS_DCMI_CTL_CAP(regval)                    (\
                                              ((regval) == DCMI_CTL_CAP_DISABLE             ) || \
                                              ((regval) == DCMI_CTL_CAP_ENABLE              )  \
                                                 )

#define DCMI_CTL_TO422888                     BIT(1)                                      /*!< Enable of YUV422 transform to RGB888 - 1'b0: disable: Disable - 1'b1: enable: Enable */
#define DCMI_CTL_TO422888_OFS                 1U                                          /*!< DCMI CTL: TO422888 Bit Offset */
#define DCMI_CTL_TO422888_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DCMI CTL: TO422888 Bit Value */  
#define DCMI_CTL_TO422888_DISABLE                  0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_TO422888_ENABLE                   BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI ctl to422888 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid to422888 bit.
  * \retval 1 This is a valid to422888 bit.
  */
#define IS_DCMI_CTL_TO422888(regval)               (\
                                         ((regval) == DCMI_CTL_TO422888_DISABLE             ) || \
                                         ((regval) == DCMI_CTL_TO422888_ENABLE              )  \
                                                 )

#define DCMI_CTL_TO565888                     BIT(2)                                      /*!< Enable of RGB565 transform to RGB888 - 1'b0: disable: Disable - 1'b1: enable: Enable */
#define DCMI_CTL_TO565888_OFS                 2U                                          /*!< DCMI CTL: TO565888 Bit Offset */
#define DCMI_CTL_TO565888_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DCMI CTL: TO565888 Bit Value */  
#define DCMI_CTL_TO565888_DISABLE                  0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_TO565888_ENABLE                   BIT(2)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI ctl to565888 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid to565888 bit.
  * \retval 1 This is a valid to565888 bit.
  */
#define IS_DCMI_CTL_TO565888(regval)               (\
                                         ((regval) == DCMI_CTL_TO565888_DISABLE             ) || \
                                         ((regval) == DCMI_CTL_TO565888_ENABLE              )  \
                                                 )

#define DCMI_CTL_RAWM                         BIT(3)                                      /*!< RAW Mode control - 1'b0: disable: Disable RAW mode - 1'b1: enable: Enable RAW mode */
#define DCMI_CTL_RAWM_OFS                     3U                                          /*!< DCMI CTL: RAWM Bit Offset */
#define DCMI_CTL_RAWM_VAL(regval)                 (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DCMI CTL: RAWM Bit Value */  
#define DCMI_CTL_RAWM_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_RAWM_ENABLE                       BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI ctl rawm bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rawm bit.
  * \retval 1 This is a valid rawm bit.
  */
#define IS_DCMI_CTL_RAWM(regval)                   (\
                                             ((regval) == DCMI_CTL_RAWM_DISABLE             ) || \
                                             ((regval) == DCMI_CTL_RAWM_ENABLE              )  \
                                                 )

#define DCMI_CTL_JM                           BIT(4)                                      /*!< JPEG mode - 1'b0: disable: Disable JPEG mode - 1'b1: enable: Enable JPEG mode */
#define DCMI_CTL_JM_OFS                       4U                                          /*!< DCMI CTL: JM Bit Offset */
#define DCMI_CTL_JM_VAL(regval)                   (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DCMI CTL: JM Bit Value */  
#define DCMI_CTL_JM_DISABLE                        0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_JM_ENABLE                         BIT(4)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI ctl jm bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid jm bit.
  * \retval 1 This is a valid jm bit.
  */
#define IS_DCMI_CTL_JM(regval)                     (\
                                               ((regval) == DCMI_CTL_JM_DISABLE             ) || \
                                               ((regval) == DCMI_CTL_JM_ENABLE              )  \
                                                 )

#define DCMI_CTL_ESM                          BIT(5)                                      /*!< Embedded code enable - 1'b0: disable: disable embed code mode - 1'b1: enable: enable embed code mode */
#define DCMI_CTL_ESM_OFS                      5U                                          /*!< DCMI CTL: ESM Bit Offset */
#define DCMI_CTL_ESM_VAL(regval)                  (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DCMI CTL: ESM Bit Value */  
#define DCMI_CTL_ESM_DISABLE                       0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_ESM_ENABLE                        BIT(5)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI ctl esm bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid esm bit.
  * \retval 1 This is a valid esm bit.
  */
#define IS_DCMI_CTL_ESM(regval)                    (\
                                              ((regval) == DCMI_CTL_ESM_DISABLE             ) || \
                                              ((regval) == DCMI_CTL_ESM_ENABLE              )  \
                                                 )

#define DCMI_CTL_CKS                          BIT(6)                                      /*!< Pixel clock polarity - 1'b0: Falling-edge-active: Falling edge active - 1'b1: Rising-edge-active: Rising edge active */
#define DCMI_CTL_CKS_OFS                      6U                                          /*!< DCMI CTL: CKS Bit Offset */
#define DCMI_CTL_CKS_VAL(regval)                  (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DCMI CTL: CKS Bit Value */  
#define DCMI_CTL_CKS_FALLING_EDGE_ACTIVE             0x0UL                                                 /*!< FALLING_EDGE_ACTIVE */
#define DCMI_CTL_CKS_RISING_EDGE_ACTIVE             BIT(6)                                                   /*!< RISING_EDGE_ACTIVE */

/**
  * \brief Check the DCMI ctl cks bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cks bit.
  * \retval 1 This is a valid cks bit.
  */
#define IS_DCMI_CTL_CKS(regval)                    (\
                                              ((regval) == DCMI_CTL_CKS_FALLING_EDGE_ACTIVE ) || \
                                              ((regval) == DCMI_CTL_CKS_RISING_EDGE_ACTIVE  )  \
                                                 )

#define DCMI_CTL_HPS                          BIT(7)                                      /*!< Horizontal synchronization polarity - 1'b0: active-high: hs active high - 1'b1: active-low: hs active low */
#define DCMI_CTL_HPS_OFS                      7U                                          /*!< DCMI CTL: HPS Bit Offset */
#define DCMI_CTL_HPS_VAL(regval)                  (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DCMI CTL: HPS Bit Value */  
#define DCMI_CTL_HPS_ACTIVE_HIGH                   0x0UL                                                 /*!< ACTIVE_HIGH */
#define DCMI_CTL_HPS_ACTIVE_LOW                    BIT(7)                                                   /*!< ACTIVE_LOW */

/**
  * \brief Check the DCMI ctl hps bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid hps bit.
  * \retval 1 This is a valid hps bit.
  */
#define IS_DCMI_CTL_HPS(regval)                    (\
                                              ((regval) == DCMI_CTL_HPS_ACTIVE_HIGH         ) || \
                                              ((regval) == DCMI_CTL_HPS_ACTIVE_LOW          )  \
                                                 )

#define DCMI_CTL_VPS                          BIT(8)                                      /*!< Vertical synchronization polarity - 1'b0: active-high: vs active high - 1'b1: active-low: vs active low */
#define DCMI_CTL_VPS_OFS                      8U                                          /*!< DCMI CTL: VPS Bit Offset */
#define DCMI_CTL_VPS_VAL(regval)                  (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DCMI CTL: VPS Bit Value */  
#define DCMI_CTL_VPS_ACTIVE_HIGH                   0x0UL                                                 /*!< ACTIVE_HIGH */
#define DCMI_CTL_VPS_ACTIVE_LOW                    BIT(8)                                                   /*!< ACTIVE_LOW */

/**
  * \brief Check the DCMI ctl vps bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid vps bit.
  * \retval 1 This is a valid vps bit.
  */
#define IS_DCMI_CTL_VPS(regval)                    (\
                                              ((regval) == DCMI_CTL_VPS_ACTIVE_HIGH         ) || \
                                              ((regval) == DCMI_CTL_VPS_ACTIVE_LOW          )  \
                                                 )

#define DCMI_CTL_FR_MASK                      BITS(9,10)                                   /*!< DCMI CTL: FR Bit Mask */  
#define DCMI_CTL_FR_OFS                       9U                                          /*!< DCMI CTL: FR Bit Offset */
#define DCMI_CTL_FR(regval)                   (BITS(9,10) & ((uint32_t)(regval) << 9))        /*!< DCMI CTL: FR Bit Value */  
#define DCMI_CTL_FR_ALL_FRAME                      DCMI_CTL_FR(0)                                                   /*!< ALL_FRAME */
#define DCMI_CTL_FR_ALTERNATE_2_FRAME              DCMI_CTL_FR(1)                                                   /*!< ALTERNATE_2_FRAME */
#define DCMI_CTL_FR_ALTERNATE_4_FRAME              DCMI_CTL_FR(2)                                                   /*!< ALTERNATE_4_FRAME */

/**
  * \brief Check the DCMI ctl fr bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid fr bits.
  * \retval 1 This is a valid fr bits.
  */
#define IS_DCMI_CTL_FR(regval)                     (\
                                               ((regval) == DCMI_CTL_FR_ALL_FRAME           ) || \
                                               ((regval) == DCMI_CTL_FR_ALTERNATE_2_FRAME   ) || \
                                               ((regval) == DCMI_CTL_FR_ALTERNATE_4_FRAME   )  \
                                                 )

#define DCMI_CTL_DCMIF_MASK                   BITS(11,13)                                   /*!< DCMI CTL: DCMIF Bit Mask */  
#define DCMI_CTL_DCMIF_OFS                    11U                                          /*!< DCMI CTL: DCMIF Bit Offset */
#define DCMI_CTL_DCMIF(regval)                (BITS(11,13) & ((uint32_t)(regval) << 11))        /*!< DCMI CTL: DCMIF Bit Value */  
#define DCMI_CTL_DCMIF_CAP_8BITS                   DCMI_CTL_DCMIF(0)                                                   /*!< CAP_8BITS */
#define DCMI_CTL_DCMIF_CAP_10BITS                  DCMI_CTL_DCMIF(1)                                                   /*!< CAP_10BITS */
#define DCMI_CTL_DCMIF_CAP_12BITS                  DCMI_CTL_DCMIF(2)                                                   /*!< CAP_12BITS */
#define DCMI_CTL_DCMIF_CAP_14BITS                  DCMI_CTL_DCMIF(3)                                                   /*!< CAP_14BITS */
#define DCMI_CTL_DCMIF_CAP_16BITS                  DCMI_CTL_DCMIF(4)                                                   /*!< CAP_16BITS */

/**
  * \brief Check the DCMI ctl dcmif bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dcmif bits.
  * \retval 1 This is a valid dcmif bits.
  */
#define IS_DCMI_CTL_DCMIF(regval)                  (\
                                            ((regval) == DCMI_CTL_DCMIF_CAP_8BITS           ) || \
                                            ((regval) == DCMI_CTL_DCMIF_CAP_10BITS          ) || \
                                            ((regval) == DCMI_CTL_DCMIF_CAP_12BITS          ) || \
                                            ((regval) == DCMI_CTL_DCMIF_CAP_14BITS          ) || \
                                            ((regval) == DCMI_CTL_DCMIF_CAP_16BITS          )  \
                                                 )

#define DCMI_CTL_DSEN                         BIT(14)                                      /*!< Enable of down sample - 1'b0: disable: Disable down sample - 1'b1: enable: Enable down sample */
#define DCMI_CTL_DSEN_OFS                     14U                                          /*!< DCMI CTL: DSEN Bit Offset */
#define DCMI_CTL_DSEN_VAL(regval)                 (BIT(14) & ((uint32_t)(regval) << 14))        /*!< DCMI CTL: DSEN Bit Value */  
#define DCMI_CTL_DSEN_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_DSEN_ENABLE                       BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI ctl dsen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dsen bit.
  * \retval 1 This is a valid dsen bit.
  */
#define IS_DCMI_CTL_DSEN(regval)                   (\
                                             ((regval) == DCMI_CTL_DSEN_DISABLE             ) || \
                                             ((regval) == DCMI_CTL_DSEN_ENABLE              )  \
                                                 )

#define DCMI_CTL_DSR_Y_MASK                   BITS(15,16)                                   /*!< DCMI CTL: DSR_Y Bit Mask */  
#define DCMI_CTL_DSR_Y_OFS                    15U                                          /*!< DCMI CTL: DSR_Y Bit Offset */
#define DCMI_CTL_DSR_Y(regval)                (BITS(15,16) & ((uint32_t)(regval) << 15))        /*!< DCMI CTL: DSR_Y Bit Value */  
#define DCMI_CTL_DSR_Y_EVERY_LINES                 DCMI_CTL_DSR_Y(0)                                                   /*!< EVERY_LINES */
#define DCMI_CTL_DSR_Y_ALTERNATE_2_LINE             DCMI_CTL_DSR_Y(1)                                                   /*!< ALTERNATE_2_LINE */
#define DCMI_CTL_DSR_Y_ALTERNATE_4_LINE             DCMI_CTL_DSR_Y(2)                                                   /*!< ALTERNATE_4_LINE */
#define DCMI_CTL_DSR_Y_ALTERNATE_8_LINE             DCMI_CTL_DSR_Y(3)                                                   /*!< ALTERNATE_8_LINE */

/**
  * \brief Check the DCMI ctl dsr_y bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dsr_y bits.
  * \retval 1 This is a valid dsr_y bits.
  */
#define IS_DCMI_CTL_DSR_Y(regval)                  (\
                                            ((regval) == DCMI_CTL_DSR_Y_EVERY_LINES         ) || \
                                            ((regval) == DCMI_CTL_DSR_Y_ALTERNATE_2_LINE    ) || \
                                            ((regval) == DCMI_CTL_DSR_Y_ALTERNATE_4_LINE    ) || \
                                            ((regval) == DCMI_CTL_DSR_Y_ALTERNATE_8_LINE    )  \
                                                 )

#define DCMI_CTL_DSR_X_MASK                   BITS(17,18)                                   /*!< DCMI CTL: DSR_X Bit Mask */  
#define DCMI_CTL_DSR_X_OFS                    17U                                          /*!< DCMI CTL: DSR_X Bit Offset */
#define DCMI_CTL_DSR_X(regval)                (BITS(17,18) & ((uint32_t)(regval) << 17))        /*!< DCMI CTL: DSR_X Bit Value */  
#define DCMI_CTL_DSR_X_EVERY_PIXELS                DCMI_CTL_DSR_X(0)                                                   /*!< EVERY_PIXELS */
#define DCMI_CTL_DSR_X_ALTERNATE_2_PIXEL             DCMI_CTL_DSR_X(1)                                                   /*!< ALTERNATE_2_PIXEL */
#define DCMI_CTL_DSR_X_ALTERNATE_4_PIXEL             DCMI_CTL_DSR_X(2)                                                   /*!< ALTERNATE_4_PIXEL */
#define DCMI_CTL_DSR_X_ALTERNATE_8_PIXEL             DCMI_CTL_DSR_X(3)                                                   /*!< ALTERNATE_8_PIXEL */

/**
  * \brief Check the DCMI ctl dsr_x bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dsr_x bits.
  * \retval 1 This is a valid dsr_x bits.
  */
#define IS_DCMI_CTL_DSR_X(regval)                  (\
                                            ((regval) == DCMI_CTL_DSR_X_EVERY_PIXELS        ) || \
                                            ((regval) == DCMI_CTL_DSR_X_ALTERNATE_2_PIXEL   ) || \
                                            ((regval) == DCMI_CTL_DSR_X_ALTERNATE_4_PIXEL   ) || \
                                            ((regval) == DCMI_CTL_DSR_X_ALTERNATE_8_PIXEL   )  \
                                                 )

#define DCMI_CTL_SNAP                         BIT(19)                                      /*!< Snap shot function control - 1'b0: disable: Disable snap shot  - 1'b1: enable: Enable snap shot */
#define DCMI_CTL_SNAP_OFS                     19U                                          /*!< DCMI CTL: SNAP Bit Offset */
#define DCMI_CTL_SNAP_VAL(regval)                 (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DCMI CTL: SNAP Bit Value */  
#define DCMI_CTL_SNAP_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_SNAP_ENABLE                       BIT(19)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI ctl snap bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid snap bit.
  * \retval 1 This is a valid snap bit.
  */
#define IS_DCMI_CTL_SNAP(regval)                   (\
                                             ((regval) == DCMI_CTL_SNAP_DISABLE             ) || \
                                             ((regval) == DCMI_CTL_SNAP_ENABLE              )  \
                                                 )

#define DCMI_CTL_WDEN                         BIT(20)                                      /*!< Crop function control  - 1'b0: disable: Disable crop  - 1'b1: enable: Enable crop */
#define DCMI_CTL_WDEN_OFS                     20U                                          /*!< DCMI CTL: WDEN Bit Offset */
#define DCMI_CTL_WDEN_VAL(regval)                 (BIT(20) & ((uint32_t)(regval) << 20))        /*!< DCMI CTL: WDEN Bit Value */  
#define DCMI_CTL_WDEN_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_WDEN_ENABLE                       BIT(20)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI ctl wden bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wden bit.
  * \retval 1 This is a valid wden bit.
  */
#define IS_DCMI_CTL_WDEN(regval)                   (\
                                             ((regval) == DCMI_CTL_WDEN_DISABLE             ) || \
                                             ((regval) == DCMI_CTL_WDEN_ENABLE              )  \
                                                 )

#define DCMI_CTL_HISTEN                       BIT(21)                                      /*!< Histogram generate control - 1'b0: disable: Disable histogram generate - 1'b1: enable: Enable histogram generate */
#define DCMI_CTL_HISTEN_OFS                   21U                                          /*!< DCMI CTL: HISTEN Bit Offset */
#define DCMI_CTL_HISTEN_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< DCMI CTL: HISTEN Bit Value */  
#define DCMI_CTL_HISTEN_DISABLE                    0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_HISTEN_ENABLE                     BIT(21)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI ctl histen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid histen bit.
  * \retval 1 This is a valid histen bit.
  */
#define IS_DCMI_CTL_HISTEN(regval)                 (\
                                           ((regval) == DCMI_CTL_HISTEN_DISABLE             ) || \
                                           ((regval) == DCMI_CTL_HISTEN_ENABLE              )  \
                                                 )

#define DCMI_CTL_CAMCLKEN                     BIT(22)                                      /*!< Camera clock output enable - 1'b0: disable: Disable camera clock output - 1'b1: enable: Enable camera clock output */
#define DCMI_CTL_CAMCLKEN_OFS                 22U                                          /*!< DCMI CTL: CAMCLKEN Bit Offset */
#define DCMI_CTL_CAMCLKEN_VAL(regval)             (BIT(22) & ((uint32_t)(regval) << 22))        /*!< DCMI CTL: CAMCLKEN Bit Value */  
#define DCMI_CTL_CAMCLKEN_DISABLE                  0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_CAMCLKEN_ENABLE                   BIT(22)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI ctl camclken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid camclken bit.
  * \retval 1 This is a valid camclken bit.
  */
#define IS_DCMI_CTL_CAMCLKEN(regval)               (\
                                         ((regval) == DCMI_CTL_CAMCLKEN_DISABLE             ) || \
                                         ((regval) == DCMI_CTL_CAMCLKEN_ENABLE              )  \
                                                 )

#define DCMI_CTL_DCMIEN                       BIT(23)                                      /*!< DCMI enable bitfield - 1'b0: disable: Disable DCMI - 1'b1: enable: Enable DCMI */
#define DCMI_CTL_DCMIEN_OFS                   23U                                          /*!< DCMI CTL: DCMIEN Bit Offset */
#define DCMI_CTL_DCMIEN_VAL(regval)               (BIT(23) & ((uint32_t)(regval) << 23))        /*!< DCMI CTL: DCMIEN Bit Value */  
#define DCMI_CTL_DCMIEN_DISABLE                    0x0UL                                                 /*!< DISABLE */
#define DCMI_CTL_DCMIEN_ENABLE                     BIT(23)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI ctl dcmien bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dcmien bit.
  * \retval 1 This is a valid dcmien bit.
  */
#define IS_DCMI_CTL_DCMIEN(regval)                 (\
                                           ((regval) == DCMI_CTL_DCMIEN_DISABLE             ) || \
                                           ((regval) == DCMI_CTL_DCMIEN_ENABLE              )  \
                                                 )

#define DCMI_CTL_FMT422_MASK                  BITS(24,26)                                   /*!< DCMI CTL: FMT422 Bit Mask */  
#define DCMI_CTL_FMT422_OFS                   24U                                          /*!< DCMI CTL: FMT422 Bit Offset */
#define DCMI_CTL_FMT422(regval)               (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< DCMI CTL: FMT422 Bit Value */  
#define DCMI_CTL_FMT422_YUYV                       DCMI_CTL_FMT422(0)                                                   /*!< YUYV */
#define DCMI_CTL_FMT422_YVYU                       DCMI_CTL_FMT422(1)                                                   /*!< YVYU */
#define DCMI_CTL_FMT422_UYVY                       DCMI_CTL_FMT422(2)                                                   /*!< UYVY */
#define DCMI_CTL_FMT422_VYUY                       DCMI_CTL_FMT422(3)                                                   /*!< VYUY */

/**
  * \brief Check the DCMI ctl fmt422 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid fmt422 bits.
  * \retval 1 This is a valid fmt422 bits.
  */
#define IS_DCMI_CTL_FMT422(regval)                 (\
                                           ((regval) == DCMI_CTL_FMT422_YUYV                ) || \
                                           ((regval) == DCMI_CTL_FMT422_YVYU                ) || \
                                           ((regval) == DCMI_CTL_FMT422_UYVY                ) || \
                                           ((regval) == DCMI_CTL_FMT422_VYUY                )  \
                                                 )

#define DCMI_CTL_FMT565_MASK                  BITS(27,29)                                   /*!< DCMI CTL: FMT565 Bit Mask */  
#define DCMI_CTL_FMT565_OFS                   27U                                          /*!< DCMI CTL: FMT565 Bit Offset */
#define DCMI_CTL_FMT565(regval)               (BITS(27,29) & ((uint32_t)(regval) << 27))        /*!< DCMI CTL: FMT565 Bit Value */  
#define DCMI_CTL_FMT565_BGGR                       DCMI_CTL_FMT565(0)                                                   /*!< BGGR */
#define DCMI_CTL_FMT565_RGGB                       DCMI_CTL_FMT565(1)                                                   /*!< RGGB */
#define DCMI_CTL_FMT565_GBRG                       DCMI_CTL_FMT565(2)                                                   /*!< GBRG */

/**
  * \brief Check the DCMI ctl fmt565 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid fmt565 bits.
  * \retval 1 This is a valid fmt565 bits.
  */
#define IS_DCMI_CTL_FMT565(regval)                 (\
                                           ((regval) == DCMI_CTL_FMT565_BGGR                ) || \
                                           ((regval) == DCMI_CTL_FMT565_RGGB                ) || \
                                           ((regval) == DCMI_CTL_FMT565_GBRG                )  \
                                                 )

#define DCMI_CTL_OFMT                         BIT(30)                                      /*!< Output R/G/B channels format - 1'b1: BGR: BGR - 1'b0: RGB: RGB */
#define DCMI_CTL_OFMT_OFS                     30U                                          /*!< DCMI CTL: OFMT Bit Offset */
#define DCMI_CTL_OFMT_VAL(regval)                 (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DCMI CTL: OFMT Bit Value */  
#define DCMI_CTL_OFMT_BGR                          BIT(30)                                                  /*!< BGR */
#define DCMI_CTL_OFMT_RGB                          0x0UL                                                 /*!< RGB */

/**
  * \brief Check the DCMI ctl ofmt bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ofmt bit.
  * \retval 1 This is a valid ofmt bit.
  */
#define IS_DCMI_CTL_OFMT(regval)                   (\
                                             ((regval) == DCMI_CTL_OFMT_BGR                 ) || \
                                             ((regval) == DCMI_CTL_OFMT_RGB                 )  \
                                                 )

 /* ===== DCMI STAT Register definition ===== */
#define DCMI_STAT_EFF                          BIT(0)                                      /*!< Line interrupt status  0: no line interrupt generated 1: line interrupt generated */
#define DCMI_STAT_ESEF                         BIT(1)                                      /*!< Embedded code error interrupt 0: no embedded code error interrupt generated 1: Embedded code error interrupt generated */
#define DCMI_STAT_VSF                          BIT(2)                                      /*!< Vertical synchronization signall interrupt 0: no vertical synchronization signall interrupt generated 1: Vertical synchronization signall interrupt generated */
#define DCMI_STAT_HISTERR                      BIT(3)                                      /*!< Histogram function has error state  - 1'b0: no_err: histogram has no error  - 1'b1: err: hist  has error */
#define DCMI_STAT_HISTERR_NO_ERR                    ((uint32_t)(0) << 3)                                                  /*!< NO_ERR */
#define DCMI_STAT_HISTERR_ERR                       ((uint32_t)(1) << 3)                                                  /*!< ERR */

/**
  * \brief Check the DCMI stat histerr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid histerr bit.
  * \retval 1 This is a valid histerr bit.
  */
#define IS_DCMI_STAT_HISTERR(regval)                (\
                                          ((regval) == DCMI_STAT_HISTERR_NO_ERR              ) || \
                                          ((regval) == DCMI_STAT_HISTERR_ERR                 )  \
                                                 )

#define DCMI_STAT_HS                           BIT(4)                                      /*!< HS pin state - 1'b0: blank_area: hs is at blanking area - 1'b1: active_area: hs is at active area */
#define DCMI_STAT_HS_BLANK_AREA                     ((uint32_t)(0) << 4)                                                  /*!< BLANK_AREA */
#define DCMI_STAT_HS_ACTIVE_AREA                    ((uint32_t)(1) << 4)                                                  /*!< ACTIVE_AREA */

/**
  * \brief Check the DCMI stat hs bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid hs bit.
  * \retval 1 This is a valid hs bit.
  */
#define IS_DCMI_STAT_HS(regval)                     (\
                                               ((regval) == DCMI_STAT_HS_BLANK_AREA          ) || \
                                               ((regval) == DCMI_STAT_HS_ACTIVE_AREA         )  \
                                                 )

#define DCMI_STAT_VS                           BIT(5)                                      /*!< VS pin state - 1'b0: active_area: vs is at active area - 1'b1: blank_area: vs is at blanking area */
#define DCMI_STAT_VS_ACTIVE_AREA                    ((uint32_t)(0) << 5)                                                  /*!< ACTIVE_AREA */
#define DCMI_STAT_VS_BLANK_AREA                     ((uint32_t)(1) << 5)                                                  /*!< BLANK_AREA */

/**
  * \brief Check the DCMI stat vs bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid vs bit.
  * \retval 1 This is a valid vs bit.
  */
#define IS_DCMI_STAT_VS(regval)                     (\
                                               ((regval) == DCMI_STAT_VS_ACTIVE_AREA         ) || \
                                               ((regval) == DCMI_STAT_VS_BLANK_AREA          )  \
                                                 )

#define DCMI_STAT_ODDEVNFLG                    BIT(6)                                      /*!< In bt656 mode, this flag indicates if the current line is odd line. - 1'b0: even-line: even line - 1'b1: odd-line: odd line */
#define DCMI_STAT_ODDEVNFLG_EVEN_LINE               ((uint32_t)(0) << 6)                                                  /*!< EVEN_LINE */
#define DCMI_STAT_ODDEVNFLG_ODD_LINE                ((uint32_t)(1) << 6)                                                  /*!< ODD_LINE */

/**
  * \brief Check the DCMI stat oddevnflg bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid oddevnflg bit.
  * \retval 1 This is a valid oddevnflg bit.
  */
#define IS_DCMI_STAT_ODDEVNFLG(regval)              (\
                                        ((regval) == DCMI_STAT_ODDEVNFLG_EVEN_LINE           ) || \
                                        ((regval) == DCMI_STAT_ODDEVNFLG_ODD_LINE            )  \
                                                 )

#define DCMI_STAT_HISTABEF                     BIT(7)                                      /*!< Histogram output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_HISTABEF_A_ADDR                   ((uint32_t)(0) << 7)                                                  /*!< A_ADDR */
#define DCMI_STAT_HISTABEF_B_ADDR                   ((uint32_t)(1) << 7)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat histabef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid histabef bit.
  * \retval 1 This is a valid histabef bit.
  */
#define IS_DCMI_STAT_HISTABEF(regval)               (\
                                         ((regval) == DCMI_STAT_HISTABEF_A_ADDR              ) || \
                                         ((regval) == DCMI_STAT_HISTABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_GRAYSCAABEF                  BIT(8)                                      /*!< gray scale output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_GRAYSCAABEF_A_ADDR                ((uint32_t)(0) << 8)                                                  /*!< A_ADDR */
#define DCMI_STAT_GRAYSCAABEF_B_ADDR                ((uint32_t)(1) << 8)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat grayscaabef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid grayscaabef bit.
  * \retval 1 This is a valid grayscaabef bit.
  */
#define IS_DCMI_STAT_GRAYSCAABEF(regval)            (\
                                      ((regval) == DCMI_STAT_GRAYSCAABEF_A_ADDR              ) || \
                                      ((regval) == DCMI_STAT_GRAYSCAABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_RGB565ABEF                   BIT(9)                                      /*!< RGB565 output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_RGB565ABEF_A_ADDR                 ((uint32_t)(0) << 9)                                                  /*!< A_ADDR */
#define DCMI_STAT_RGB565ABEF_B_ADDR                 ((uint32_t)(1) << 9)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat rgb565abef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rgb565abef bit.
  * \retval 1 This is a valid rgb565abef bit.
  */
#define IS_DCMI_STAT_RGB565ABEF(regval)             (\
                                       ((regval) == DCMI_STAT_RGB565ABEF_A_ADDR              ) || \
                                       ((regval) == DCMI_STAT_RGB565ABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_RGB888ABEF                   BIT(10)                                      /*!< ARGB8888 output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_RGB888ABEF_A_ADDR                 ((uint32_t)(0) << 10)                                                  /*!< A_ADDR */
#define DCMI_STAT_RGB888ABEF_B_ADDR                 ((uint32_t)(1) << 10)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat rgb888abef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rgb888abef bit.
  * \retval 1 This is a valid rgb888abef bit.
  */
#define IS_DCMI_STAT_RGB888ABEF(regval)             (\
                                       ((regval) == DCMI_STAT_RGB888ABEF_A_ADDR              ) || \
                                       ((regval) == DCMI_STAT_RGB888ABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_BCHABEF                      BIT(11)                                      /*!< B channel output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_BCHABEF_A_ADDR                    ((uint32_t)(0) << 11)                                                  /*!< A_ADDR */
#define DCMI_STAT_BCHABEF_B_ADDR                    ((uint32_t)(1) << 11)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat bchabef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bchabef bit.
  * \retval 1 This is a valid bchabef bit.
  */
#define IS_DCMI_STAT_BCHABEF(regval)                (\
                                          ((regval) == DCMI_STAT_BCHABEF_A_ADDR              ) || \
                                          ((regval) == DCMI_STAT_BCHABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_GCHABEF                      BIT(12)                                      /*!< G channel output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_GCHABEF_A_ADDR                    ((uint32_t)(0) << 12)                                                  /*!< A_ADDR */
#define DCMI_STAT_GCHABEF_B_ADDR                    ((uint32_t)(1) << 12)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat gchabef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid gchabef bit.
  * \retval 1 This is a valid gchabef bit.
  */
#define IS_DCMI_STAT_GCHABEF(regval)                (\
                                          ((regval) == DCMI_STAT_GCHABEF_A_ADDR              ) || \
                                          ((regval) == DCMI_STAT_GCHABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_RCHABEF                      BIT(13)                                      /*!< R channel output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_RCHABEF_A_ADDR                    ((uint32_t)(0) << 13)                                                  /*!< A_ADDR */
#define DCMI_STAT_RCHABEF_B_ADDR                    ((uint32_t)(1) << 13)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat rchabef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rchabef bit.
  * \retval 1 This is a valid rchabef bit.
  */
#define IS_DCMI_STAT_RCHABEF(regval)                (\
                                          ((regval) == DCMI_STAT_RCHABEF_A_ADDR              ) || \
                                          ((regval) == DCMI_STAT_RCHABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_JEGABEF                      BIT(14)                                      /*!< JPEG output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_JEGABEF_A_ADDR                    ((uint32_t)(0) << 14)                                                  /*!< A_ADDR */
#define DCMI_STAT_JEGABEF_B_ADDR                    ((uint32_t)(1) << 14)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat jegabef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid jegabef bit.
  * \retval 1 This is a valid jegabef bit.
  */
#define IS_DCMI_STAT_JEGABEF(regval)                (\
                                          ((regval) == DCMI_STAT_JEGABEF_A_ADDR              ) || \
                                          ((regval) == DCMI_STAT_JEGABEF_B_ADDR              )  \
                                                 )

#define DCMI_STAT_RAWABEF                      BIT(15)                                      /*!< RAW data output AB address flag - 1'b0: A-addr: current frame writes to A address - 1'b1: B-addr: current frame writes to B address */
#define DCMI_STAT_RAWABEF_A_ADDR                    ((uint32_t)(0) << 15)                                                  /*!< A_ADDR */
#define DCMI_STAT_RAWABEF_B_ADDR                    ((uint32_t)(1) << 15)                                                  /*!< B_ADDR */

/**
  * \brief Check the DCMI stat rawabef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rawabef bit.
  * \retval 1 This is a valid rawabef bit.
  */
#define IS_DCMI_STAT_RAWABEF(regval)                (\
                                          ((regval) == DCMI_STAT_RAWABEF_A_ADDR              ) || \
                                          ((regval) == DCMI_STAT_RAWABEF_B_ADDR              )  \
                                                 )

 /* ===== DCMI INTEN Register definition ===== */
#define DCMI_INTEN_BUSRIE                       BIT(0)                                      /*!< Response bus error interrupt enable  0: no interrupt generated, when receive bus error response  1: an interrupt generated, when receive Bus error response */
#define DCMI_INTEN_BUSRIE_OFS                   0U                                          /*!< DCMI INTEN: BUSRIE Bit Offset */
#define DCMI_INTEN_BUSRIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DCMI INTEN: BUSRIE Bit Value */  
#define DCMI_INTEN_OVRIE                        BIT(1)                                      /*!< Vs synchronization interrupt enable 0: no interrupt generated, when a frame is end 1: an interrupt generated, when a frame is end */
#define DCMI_INTEN_OVRIE_OFS                    1U                                          /*!< DCMI INTEN: OVRIE Bit Offset */
#define DCMI_INTEN_OVRIE_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DCMI INTEN: OVRIE Bit Value */  
#define DCMI_INTEN_EFIE                         BIT(2)                                      /*!< Frame end interrupt enable  0: no interrupt generated, when a frame is end  1: an interrupt generated, when a frame is end */
#define DCMI_INTEN_EFIE_OFS                     2U                                          /*!< DCMI INTEN: EFIE Bit Offset */
#define DCMI_INTEN_EFIE_VAL(regval)                 (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DCMI INTEN: EFIE Bit Value */  
#define DCMI_INTEN_ESEIE                        BIT(3)                                      /*!< Embedded code error interrupt enable  0: no interrupt generated, when embedded code has error  1: an interrupt generated, When embedded code has error */
#define DCMI_INTEN_ESEIE_OFS                    3U                                          /*!< DCMI INTEN: ESEIE Bit Offset */
#define DCMI_INTEN_ESEIE_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DCMI INTEN: ESEIE Bit Value */  
#define DCMI_INTEN_VSIE                         BIT(4)                                      /*!< Vs synchronization interrupt enable  0: no interrupt generated, when a frame is end  1: an interrupt generated, when a frame is end */
#define DCMI_INTEN_VSIE_OFS                     4U                                          /*!< DCMI INTEN: VSIE Bit Offset */
#define DCMI_INTEN_VSIE_VAL(regval)                 (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DCMI INTEN: VSIE Bit Value */  
#define DCMI_INTEN_ELIE                         BIT(5)                                      /*!< Line end interrupt enable  0: no interrupt generated, when a line is end  1: an interrupt generated, when a line is end */
#define DCMI_INTEN_ELIE_OFS                     5U                                          /*!< DCMI INTEN: ELIE Bit Offset */
#define DCMI_INTEN_ELIE_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DCMI INTEN: ELIE Bit Value */  
 
 /* ===== DCMI INTF Register definition ===== */
#define DCMI_INTF_BUSRMF                       BIT(0)                                      /*!< Response bus error interrupt  0: no interrupt generated  1: an interrupt generated */
#define DCMI_INTF_OVRMF                        BIT(1)                                      /*!< FIFO overflow interrupt  0: no overflow interrupt generated  1: an overflow interrupt generated */
#define DCMI_INTF_EFMF                         BIT(2)                                      /*!< Frame end interrupt  0: no interrupt generated  1: an interrupt generated */
#define DCMI_INTF_ESEMF                        BIT(3)                                      /*!< Embedded code error interrupt  0: no interrupt generated  1: an interrupt generated */
#define DCMI_INTF_VSMF                         BIT(4)                                      /*!< Vs synchronization interrupt  0: no interrupt generated,  1: an interrupt generated */
#define DCMI_INTF_ELMF                         BIT(5)                                      /*!< Line end interrupt  0: no interrupt generated  1: an interrupt generated */
 
 /* ===== DCMI INTC Register definition ===== */
#define DCMI_INTC_BUSRFC                       BIT(0)                                      /*!< Line interrupt status clear Writing a 1 into this bit Clears BUSRMF in the DCMI_INTF register */
#define DCMI_INTC_BUSRFC_OFS                   0U                                          /*!< DCMI INTC: BUSRFC Bit Offset */
#define DCMI_INTC_BUSRFC_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DCMI INTC: BUSRFC Bit Value */  
#define DCMI_INTC_OVRFC                        BIT(1)                                      /*!< Line interrupt status clear Writing a 1 into this bit Clears OVRMF in the DCMI_INTF register */
#define DCMI_INTC_OVRFC_OFS                    1U                                          /*!< DCMI INTC: OVRFC Bit Offset */
#define DCMI_INTC_OVRFC_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DCMI INTC: OVRFC Bit Value */  
#define DCMI_INTC_EFFC                         BIT(2)                                      /*!< Line interrupt status clear Writing a 1 into this bit Clears EFMF in the DCMI_INTF register */
#define DCMI_INTC_EFFC_OFS                     2U                                          /*!< DCMI INTC: EFFC Bit Offset */
#define DCMI_INTC_EFFC_VAL(regval)                 (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DCMI INTC: EFFC Bit Value */  
#define DCMI_INTC_ESEFC                        BIT(3)                                      /*!< Line interrupt status clear Writing a 1 into this bit Clears ESEMF in the DCMI_INTF register */
#define DCMI_INTC_ESEFC_OFS                    3U                                          /*!< DCMI INTC: ESEFC Bit Offset */
#define DCMI_INTC_ESEFC_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DCMI INTC: ESEFC Bit Value */  
#define DCMI_INTC_VSFC                         BIT(4)                                      /*!< Line interrupt status clear Writing a 1 into this bit Clears VSMF in the DCMI_INTF register */
#define DCMI_INTC_VSFC_OFS                     4U                                          /*!< DCMI INTC: VSFC Bit Offset */
#define DCMI_INTC_VSFC_VAL(regval)                 (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DCMI INTC: VSFC Bit Value */  
#define DCMI_INTC_ELFC                         BIT(5)                                      /*!< Line interrupt status clear Writing a 1 into this bit Clears ELMF in the DCMI_INTF register */
#define DCMI_INTC_ELFC_OFS                     5U                                          /*!< DCMI INTC: ELFC Bit Offset */
#define DCMI_INTC_ELFC_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DCMI INTC: ELFC Bit Value */  
 
 /* ===== DCMI SC Register definition ===== */
#define DCMI_SC_FS_MASK                      BITS(0,7)                                   /*!< DCMI SC: FS Bit Mask */  
#define DCMI_SC_FS_OFS                       0U                                          /*!< DCMI SC: FS Bit Offset */
#define DCMI_SC_FS(regval)                   (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DCMI SC: FS Bit Value */  
#define DCMI_SC_LS_MASK                      BITS(8,15)                                   /*!< DCMI SC: LS Bit Mask */  
#define DCMI_SC_LS_OFS                       8U                                          /*!< DCMI SC: LS Bit Offset */
#define DCMI_SC_LS(regval)                   (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DCMI SC: LS Bit Value */  
#define DCMI_SC_LE_MASK                      BITS(16,23)                                   /*!< DCMI SC: LE Bit Mask */  
#define DCMI_SC_LE_OFS                       16U                                          /*!< DCMI SC: LE Bit Offset */
#define DCMI_SC_LE(regval)                   (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DCMI SC: LE Bit Value */  
#define DCMI_SC_FE_MASK                      BITS(24,31)                                   /*!< DCMI SC: FE Bit Mask */  
#define DCMI_SC_FE_OFS                       24U                                          /*!< DCMI SC: FE Bit Offset */
#define DCMI_SC_FE(regval)                   (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DCMI SC: FE Bit Value */  
 
 /* ===== DCMI SCUMSK Register definition ===== */
#define DCMI_SCUMSK_FSM_MASK                     BITS(0,7)                                   /*!< DCMI SCUMSK: FSM Bit Mask */  
#define DCMI_SCUMSK_FSM_OFS                      0U                                          /*!< DCMI SCUMSK: FSM Bit Offset */
#define DCMI_SCUMSK_FSM(regval)                  (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DCMI SCUMSK: FSM Bit Value */  
#define DCMI_SCUMSK_LSM_MASK                     BITS(8,15)                                   /*!< DCMI SCUMSK: LSM Bit Mask */  
#define DCMI_SCUMSK_LSM_OFS                      8U                                          /*!< DCMI SCUMSK: LSM Bit Offset */
#define DCMI_SCUMSK_LSM(regval)                  (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DCMI SCUMSK: LSM Bit Value */  
#define DCMI_SCUMSK_LEM_MASK                     BITS(16,23)                                   /*!< DCMI SCUMSK: LEM Bit Mask */  
#define DCMI_SCUMSK_LEM_OFS                      16U                                          /*!< DCMI SCUMSK: LEM Bit Offset */
#define DCMI_SCUMSK_LEM(regval)                  (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DCMI SCUMSK: LEM Bit Value */  
#define DCMI_SCUMSK_FEM_MASK                     BITS(24,31)                                   /*!< DCMI SCUMSK: FEM Bit Mask */  
#define DCMI_SCUMSK_FEM_OFS                      24U                                          /*!< DCMI SCUMSK: FEM Bit Offset */
#define DCMI_SCUMSK_FEM(regval)                  (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DCMI SCUMSK: FEM Bit Value */  
 
 /* ===== DCMI CWSPOS Register definition ===== */
#define DCMI_CWSPOS_WHSP_MASK                    BITS(0,13)                                   /*!< DCMI CWSPOS: WHSP Bit Mask */  
#define DCMI_CWSPOS_WHSP_OFS                     0U                                          /*!< DCMI CWSPOS: WHSP Bit Offset */
#define DCMI_CWSPOS_WHSP(regval)                 (BITS(0,13) & ((uint32_t)(regval) << 0))        /*!< DCMI CWSPOS: WHSP Bit Value */  
#define DCMI_CWSPOS_WVSP_MASK                    BITS(16,29)                                   /*!< DCMI CWSPOS: WVSP Bit Mask */  
#define DCMI_CWSPOS_WVSP_OFS                     16U                                          /*!< DCMI CWSPOS: WVSP Bit Offset */
#define DCMI_CWSPOS_WVSP(regval)                 (BITS(16,29) & ((uint32_t)(regval) << 16))        /*!< DCMI CWSPOS: WVSP Bit Value */  
 
 /* ===== DCMI CWSZ Register definition ===== */
#define DCMI_CWSZ_WHSZ_MASK                    BITS(0,13)                                   /*!< DCMI CWSZ: WHSZ Bit Mask */  
#define DCMI_CWSZ_WHSZ_OFS                     0U                                          /*!< DCMI CWSZ: WHSZ Bit Offset */
#define DCMI_CWSZ_WHSZ(regval)                 (BITS(0,13) & ((uint32_t)(regval) << 0))        /*!< DCMI CWSZ: WHSZ Bit Value */  
#define DCMI_CWSZ_WVSZ_MASK                    BITS(16,29)                                   /*!< DCMI CWSZ: WVSZ Bit Mask */  
#define DCMI_CWSZ_WVSZ_OFS                     16U                                          /*!< DCMI CWSZ: WVSZ Bit Offset */
#define DCMI_CWSZ_WVSZ(regval)                 (BITS(16,29) & ((uint32_t)(regval) << 16))        /*!< DCMI CWSZ: WVSZ Bit Value */  
 
 /* ===== DCMI DATA Register definition ===== */
#define DCMI_DATA_ALPHCH_MASK                  BITS(0,31)                                   /*!< DCMI DATA: ALPHCH Bit Mask */  
#define DCMI_DATA_ALPHCH_OFS                   0U                                          /*!< DCMI DATA: ALPHCH Bit Offset */
#define DCMI_DATA_ALPHCH(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI DATA: ALPHCH Bit Value */  
 
 /* ===== DCMI OUT_CTL Register definition ===== */
#define DCMI_OUT_CTL_HISTEN                       BIT(0)                                      /*!< Histogram output enable - 1'b0: disable: Disable histogram output - 1'b1: enable: Enable histogram output */
#define DCMI_OUT_CTL_HISTEN_OFS                   0U                                          /*!< DCMI OUT CTL: HISTEN Bit Offset */
#define DCMI_OUT_CTL_HISTEN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DCMI OUT CTL: HISTEN Bit Value */  
#define DCMI_OUT_CTL_HISTEN_DISABLE                    0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_HISTEN_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl histen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid histen bit.
  * \retval 1 This is a valid histen bit.
  */
#define IS_DCMI_OUT_CTL_HISTEN(regval)                 (\
                                           ((regval) == DCMI_OUT_CTL_HISTEN_DISABLE             ) || \
                                           ((regval) == DCMI_OUT_CTL_HISTEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_GRAYSCAEN                    BIT(1)                                      /*!< Gray scale output enable - 1'b0: disable: Disable gray scale output - 1'b1: enable: Enable gray scale output */
#define DCMI_OUT_CTL_GRAYSCAEN_OFS                1U                                          /*!< DCMI OUT CTL: GRAYSCAEN Bit Offset */
#define DCMI_OUT_CTL_GRAYSCAEN_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DCMI OUT CTL: GRAYSCAEN Bit Value */  
#define DCMI_OUT_CTL_GRAYSCAEN_DISABLE                 0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_GRAYSCAEN_ENABLE                  BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl grayscaen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid grayscaen bit.
  * \retval 1 This is a valid grayscaen bit.
  */
#define IS_DCMI_OUT_CTL_GRAYSCAEN(regval)              (\
                                        ((regval) == DCMI_OUT_CTL_GRAYSCAEN_DISABLE             ) || \
                                        ((regval) == DCMI_OUT_CTL_GRAYSCAEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RGB565EN                     BIT(2)                                      /*!< RGB565 output enable - 1'b0: disable: Disable rgb565 output - 1'b1: enable: Enable rgb565 output */
#define DCMI_OUT_CTL_RGB565EN_OFS                 2U                                          /*!< DCMI OUT CTL: RGB565EN Bit Offset */
#define DCMI_OUT_CTL_RGB565EN_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DCMI OUT CTL: RGB565EN Bit Value */  
#define DCMI_OUT_CTL_RGB565EN_DISABLE                  0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RGB565EN_ENABLE                   BIT(2)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rgb565en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rgb565en bit.
  * \retval 1 This is a valid rgb565en bit.
  */
#define IS_DCMI_OUT_CTL_RGB565EN(regval)               (\
                                         ((regval) == DCMI_OUT_CTL_RGB565EN_DISABLE             ) || \
                                         ((regval) == DCMI_OUT_CTL_RGB565EN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RGB888EN                     BIT(3)                                      /*!< ARGB8888 output enable - 1'b0: disable: Disable argb8888 output - 1'b1: enable: Enable argb8888 output */
#define DCMI_OUT_CTL_RGB888EN_OFS                 3U                                          /*!< DCMI OUT CTL: RGB888EN Bit Offset */
#define DCMI_OUT_CTL_RGB888EN_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DCMI OUT CTL: RGB888EN Bit Value */  
#define DCMI_OUT_CTL_RGB888EN_DISABLE                  0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RGB888EN_ENABLE                   BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rgb888en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rgb888en bit.
  * \retval 1 This is a valid rgb888en bit.
  */
#define IS_DCMI_OUT_CTL_RGB888EN(regval)               (\
                                         ((regval) == DCMI_OUT_CTL_RGB888EN_DISABLE             ) || \
                                         ((regval) == DCMI_OUT_CTL_RGB888EN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_BCHEN                        BIT(4)                                      /*!< B channel output enable - 1'b0: disable: Disable B channel output - 1'b1: enable: Enable B channel output */
#define DCMI_OUT_CTL_BCHEN_OFS                    4U                                          /*!< DCMI OUT CTL: BCHEN Bit Offset */
#define DCMI_OUT_CTL_BCHEN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DCMI OUT CTL: BCHEN Bit Value */  
#define DCMI_OUT_CTL_BCHEN_DISABLE                     0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_BCHEN_ENABLE                      BIT(4)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl bchen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bchen bit.
  * \retval 1 This is a valid bchen bit.
  */
#define IS_DCMI_OUT_CTL_BCHEN(regval)                  (\
                                            ((regval) == DCMI_OUT_CTL_BCHEN_DISABLE             ) || \
                                            ((regval) == DCMI_OUT_CTL_BCHEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_GCHEN                        BIT(5)                                      /*!< G channel output enable - 1'b0: disable: Disable G channel output - 1'b1: enable: Enable G channel output */
#define DCMI_OUT_CTL_GCHEN_OFS                    5U                                          /*!< DCMI OUT CTL: GCHEN Bit Offset */
#define DCMI_OUT_CTL_GCHEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DCMI OUT CTL: GCHEN Bit Value */  
#define DCMI_OUT_CTL_GCHEN_DISABLE                     0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_GCHEN_ENABLE                      BIT(5)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl gchen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid gchen bit.
  * \retval 1 This is a valid gchen bit.
  */
#define IS_DCMI_OUT_CTL_GCHEN(regval)                  (\
                                            ((regval) == DCMI_OUT_CTL_GCHEN_DISABLE             ) || \
                                            ((regval) == DCMI_OUT_CTL_GCHEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RCHEN                        BIT(6)                                      /*!< R channel output enable - 1'b0: disable: Disable R channel output - 1'b1: enable: Enable R channel output */
#define DCMI_OUT_CTL_RCHEN_OFS                    6U                                          /*!< DCMI OUT CTL: RCHEN Bit Offset */
#define DCMI_OUT_CTL_RCHEN_VAL(regval)                (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DCMI OUT CTL: RCHEN Bit Value */  
#define DCMI_OUT_CTL_RCHEN_DISABLE                     0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RCHEN_ENABLE                      BIT(6)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rchen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rchen bit.
  * \retval 1 This is a valid rchen bit.
  */
#define IS_DCMI_OUT_CTL_RCHEN(regval)                  (\
                                            ((regval) == DCMI_OUT_CTL_RCHEN_DISABLE             ) || \
                                            ((regval) == DCMI_OUT_CTL_RCHEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_JEGEN                        BIT(7)                                      /*!< JPEG output enable - 1'b0: disable: Disable JPEG output - 1'b1: enable: Enable JPEG output */
#define DCMI_OUT_CTL_JEGEN_OFS                    7U                                          /*!< DCMI OUT CTL: JEGEN Bit Offset */
#define DCMI_OUT_CTL_JEGEN_VAL(regval)                (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DCMI OUT CTL: JEGEN Bit Value */  
#define DCMI_OUT_CTL_JEGEN_DISABLE                     0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_JEGEN_ENABLE                      BIT(7)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl jegen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid jegen bit.
  * \retval 1 This is a valid jegen bit.
  */
#define IS_DCMI_OUT_CTL_JEGEN(regval)                  (\
                                            ((regval) == DCMI_OUT_CTL_JEGEN_DISABLE             ) || \
                                            ((regval) == DCMI_OUT_CTL_JEGEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RAWEN                        BIT(8)                                      /*!< RAW data output enable - 1'b0: disable: Disable RAW data output - 1'b1: enable: Enable RAW data output */
#define DCMI_OUT_CTL_RAWEN_OFS                    8U                                          /*!< DCMI OUT CTL: RAWEN Bit Offset */
#define DCMI_OUT_CTL_RAWEN_VAL(regval)                (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DCMI OUT CTL: RAWEN Bit Value */  
#define DCMI_OUT_CTL_RAWEN_DISABLE                     0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RAWEN_ENABLE                      BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rawen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rawen bit.
  * \retval 1 This is a valid rawen bit.
  */
#define IS_DCMI_OUT_CTL_RAWEN(regval)                  (\
                                            ((regval) == DCMI_OUT_CTL_RAWEN_DISABLE             ) || \
                                            ((regval) == DCMI_OUT_CTL_RAWEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_HISTABEN                     BIT(9)                                      /*!< Histogram ping-pong write output enable - 1'b0: disable: Disable histogram ping-pong write output - 1'b1: enable: Enable histogram ping-pong write output */
#define DCMI_OUT_CTL_HISTABEN_OFS                 9U                                          /*!< DCMI OUT CTL: HISTABEN Bit Offset */
#define DCMI_OUT_CTL_HISTABEN_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DCMI OUT CTL: HISTABEN Bit Value */  
#define DCMI_OUT_CTL_HISTABEN_DISABLE                  0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_HISTABEN_ENABLE                   BIT(9)                                                   /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl histaben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid histaben bit.
  * \retval 1 This is a valid histaben bit.
  */
#define IS_DCMI_OUT_CTL_HISTABEN(regval)               (\
                                         ((regval) == DCMI_OUT_CTL_HISTABEN_DISABLE             ) || \
                                         ((regval) == DCMI_OUT_CTL_HISTABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_GRAYSCAABEN                  BIT(10)                                      /*!< Gray scale ping-pong write output enable - 1'b0: disable: Disable gray scale ping-pong write output - 1'b1: enable: Enable gray scale ping-pong write output */
#define DCMI_OUT_CTL_GRAYSCAABEN_OFS              10U                                          /*!< DCMI OUT CTL: GRAYSCAABEN Bit Offset */
#define DCMI_OUT_CTL_GRAYSCAABEN_VAL(regval)          (BIT(10) & ((uint32_t)(regval) << 10))        /*!< DCMI OUT CTL: GRAYSCAABEN Bit Value */  
#define DCMI_OUT_CTL_GRAYSCAABEN_DISABLE               0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_GRAYSCAABEN_ENABLE                BIT(10)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl grayscaaben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid grayscaaben bit.
  * \retval 1 This is a valid grayscaaben bit.
  */
#define IS_DCMI_OUT_CTL_GRAYSCAABEN(regval)            (\
                                      ((regval) == DCMI_OUT_CTL_GRAYSCAABEN_DISABLE             ) || \
                                      ((regval) == DCMI_OUT_CTL_GRAYSCAABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RGB565ABEN                   BIT(11)                                      /*!< RGB565 ping-pong write output enable - 1'b0: disable: Disable rgb565 ping-pong write output - 1'b1: enable: Enable rgb565 ping-pong write output */
#define DCMI_OUT_CTL_RGB565ABEN_OFS               11U                                          /*!< DCMI OUT CTL: RGB565ABEN Bit Offset */
#define DCMI_OUT_CTL_RGB565ABEN_VAL(regval)           (BIT(11) & ((uint32_t)(regval) << 11))        /*!< DCMI OUT CTL: RGB565ABEN Bit Value */  
#define DCMI_OUT_CTL_RGB565ABEN_DISABLE                0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RGB565ABEN_ENABLE                 BIT(11)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rgb565aben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rgb565aben bit.
  * \retval 1 This is a valid rgb565aben bit.
  */
#define IS_DCMI_OUT_CTL_RGB565ABEN(regval)             (\
                                       ((regval) == DCMI_OUT_CTL_RGB565ABEN_DISABLE             ) || \
                                       ((regval) == DCMI_OUT_CTL_RGB565ABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RGB888ABEN                   BIT(12)                                      /*!< ARGB8888 ping-pong write output enable - 1'b0: disable: Disable argb8888 ping-pong write output - 1'b1: enable: Enable argb8888 ping-pong write output */
#define DCMI_OUT_CTL_RGB888ABEN_OFS               12U                                          /*!< DCMI OUT CTL: RGB888ABEN Bit Offset */
#define DCMI_OUT_CTL_RGB888ABEN_VAL(regval)           (BIT(12) & ((uint32_t)(regval) << 12))        /*!< DCMI OUT CTL: RGB888ABEN Bit Value */  
#define DCMI_OUT_CTL_RGB888ABEN_DISABLE                0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RGB888ABEN_ENABLE                 BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rgb888aben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rgb888aben bit.
  * \retval 1 This is a valid rgb888aben bit.
  */
#define IS_DCMI_OUT_CTL_RGB888ABEN(regval)             (\
                                       ((regval) == DCMI_OUT_CTL_RGB888ABEN_DISABLE             ) || \
                                       ((regval) == DCMI_OUT_CTL_RGB888ABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_BCHABEN                      BIT(13)                                      /*!< B channel ping-pong write output enable - 1'b0: disable: Disable B channel ping-pong write output - 1'b1: enable: Enable B channel ping-pong write output */
#define DCMI_OUT_CTL_BCHABEN_OFS                  13U                                          /*!< DCMI OUT CTL: BCHABEN Bit Offset */
#define DCMI_OUT_CTL_BCHABEN_VAL(regval)              (BIT(13) & ((uint32_t)(regval) << 13))        /*!< DCMI OUT CTL: BCHABEN Bit Value */  
#define DCMI_OUT_CTL_BCHABEN_DISABLE                   0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_BCHABEN_ENABLE                    BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl bchaben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bchaben bit.
  * \retval 1 This is a valid bchaben bit.
  */
#define IS_DCMI_OUT_CTL_BCHABEN(regval)                (\
                                          ((regval) == DCMI_OUT_CTL_BCHABEN_DISABLE             ) || \
                                          ((regval) == DCMI_OUT_CTL_BCHABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_GCHABEN                      BIT(14)                                      /*!< G channel ping-pong write output enable - 1'b0: disable: Disable G channel ping-pong write output - 1'b1: enable: Enable G channel ping-pong write output */
#define DCMI_OUT_CTL_GCHABEN_OFS                  14U                                          /*!< DCMI OUT CTL: GCHABEN Bit Offset */
#define DCMI_OUT_CTL_GCHABEN_VAL(regval)              (BIT(14) & ((uint32_t)(regval) << 14))        /*!< DCMI OUT CTL: GCHABEN Bit Value */  
#define DCMI_OUT_CTL_GCHABEN_DISABLE                   0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_GCHABEN_ENABLE                    BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl gchaben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid gchaben bit.
  * \retval 1 This is a valid gchaben bit.
  */
#define IS_DCMI_OUT_CTL_GCHABEN(regval)                (\
                                          ((regval) == DCMI_OUT_CTL_GCHABEN_DISABLE             ) || \
                                          ((regval) == DCMI_OUT_CTL_GCHABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RCHABEN                      BIT(15)                                      /*!< R channel ping-pong write output enable - 1'b0: disable: Disable R channel ping-pong write output - 1'b1: enable: Enable R channel ping-pong write output */
#define DCMI_OUT_CTL_RCHABEN_OFS                  15U                                          /*!< DCMI OUT CTL: RCHABEN Bit Offset */
#define DCMI_OUT_CTL_RCHABEN_VAL(regval)              (BIT(15) & ((uint32_t)(regval) << 15))        /*!< DCMI OUT CTL: RCHABEN Bit Value */  
#define DCMI_OUT_CTL_RCHABEN_DISABLE                   0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RCHABEN_ENABLE                    BIT(15)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rchaben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rchaben bit.
  * \retval 1 This is a valid rchaben bit.
  */
#define IS_DCMI_OUT_CTL_RCHABEN(regval)                (\
                                          ((regval) == DCMI_OUT_CTL_RCHABEN_DISABLE             ) || \
                                          ((regval) == DCMI_OUT_CTL_RCHABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_JEGABEN                      BIT(16)                                      /*!< JPEG ping-pong write output enable - 1'b0: disable: Disable JPEG ping-pong write output - 1'b1: enable: Enable JPEG ping-pong write output */
#define DCMI_OUT_CTL_JEGABEN_OFS                  16U                                          /*!< DCMI OUT CTL: JEGABEN Bit Offset */
#define DCMI_OUT_CTL_JEGABEN_VAL(regval)              (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DCMI OUT CTL: JEGABEN Bit Value */  
#define DCMI_OUT_CTL_JEGABEN_DISABLE                   0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_JEGABEN_ENABLE                    BIT(16)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl jegaben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid jegaben bit.
  * \retval 1 This is a valid jegaben bit.
  */
#define IS_DCMI_OUT_CTL_JEGABEN(regval)                (\
                                          ((regval) == DCMI_OUT_CTL_JEGABEN_DISABLE             ) || \
                                          ((regval) == DCMI_OUT_CTL_JEGABEN_ENABLE              )  \
                                                 )

#define DCMI_OUT_CTL_RAWABEN                      BIT(17)                                      /*!< RAW data ping-pong write output enable - 1'b0: disable: Disable RAW data ping-pong write output - 1'b1: enable: Enable RAW data ping-pong write output */
#define DCMI_OUT_CTL_RAWABEN_OFS                  17U                                          /*!< DCMI OUT CTL: RAWABEN Bit Offset */
#define DCMI_OUT_CTL_RAWABEN_VAL(regval)              (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DCMI OUT CTL: RAWABEN Bit Value */  
#define DCMI_OUT_CTL_RAWABEN_DISABLE                   0x0UL                                             /*!< DISABLE */
#define DCMI_OUT_CTL_RAWABEN_ENABLE                    BIT(17)                                                  /*!< ENABLE */

/**
  * \brief Check the DCMI out_ctl rawaben bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rawaben bit.
  * \retval 1 This is a valid rawaben bit.
  */
#define IS_DCMI_OUT_CTL_RAWABEN(regval)                (\
                                          ((regval) == DCMI_OUT_CTL_RAWABEN_DISABLE             ) || \
                                          ((regval) == DCMI_OUT_CTL_RAWABEN_ENABLE              )  \
                                                 )

 /* ===== DCMI ADDR_HISTRLA Register definition ===== */
#define DCMI_ADDR_HISTRLA_HISTRLA_MASK                 BITS(0,31)                                   /*!< DCMI ADDR HISTRLA: HISTRLA Bit Mask */  
#define DCMI_ADDR_HISTRLA_HISTRLA_OFS                  0U                                          /*!< DCMI ADDR HISTRLA: HISTRLA Bit Offset */
#define DCMI_ADDR_HISTRLA_HISTRLA(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR HISTRLA: HISTRLA Bit Value */  
 
 /* ===== DCMI ADDR_HISTRLB Register definition ===== */
#define DCMI_ADDR_HISTRLB_HISTRLB_MASK                 BITS(0,31)                                   /*!< DCMI ADDR HISTRLB: HISTRLB Bit Mask */  
#define DCMI_ADDR_HISTRLB_HISTRLB_OFS                  0U                                          /*!< DCMI ADDR HISTRLB: HISTRLB Bit Offset */
#define DCMI_ADDR_HISTRLB_HISTRLB(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR HISTRLB: HISTRLB Bit Value */  
 
 /* ===== DCMI ADDR_HISTGLA Register definition ===== */
#define DCMI_ADDR_HISTGLA_HISTGLA_MASK                 BITS(0,31)                                   /*!< DCMI ADDR HISTGLA: HISTGLA Bit Mask */  
#define DCMI_ADDR_HISTGLA_HISTGLA_OFS                  0U                                          /*!< DCMI ADDR HISTGLA: HISTGLA Bit Offset */
#define DCMI_ADDR_HISTGLA_HISTGLA(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR HISTGLA: HISTGLA Bit Value */  
 
 /* ===== DCMI ADDR_HISTGLB Register definition ===== */
#define DCMI_ADDR_HISTGLB_HISTGLB_MASK                 BITS(0,31)                                   /*!< DCMI ADDR HISTGLB: HISTGLB Bit Mask */  
#define DCMI_ADDR_HISTGLB_HISTGLB_OFS                  0U                                          /*!< DCMI ADDR HISTGLB: HISTGLB Bit Offset */
#define DCMI_ADDR_HISTGLB_HISTGLB(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR HISTGLB: HISTGLB Bit Value */  
 
 /* ===== DCMI ADDR_HISTBLA Register definition ===== */
#define DCMI_ADDR_HISTBLA_HISTBLA_MASK                 BITS(0,31)                                   /*!< DCMI ADDR HISTBLA: HISTBLA Bit Mask */  
#define DCMI_ADDR_HISTBLA_HISTBLA_OFS                  0U                                          /*!< DCMI ADDR HISTBLA: HISTBLA Bit Offset */
#define DCMI_ADDR_HISTBLA_HISTBLA(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR HISTBLA: HISTBLA Bit Value */  
 
 /* ===== DCMI ADDR_HISTBLB Register definition ===== */
#define DCMI_ADDR_HISTBLB_HISTBLB_MASK                 BITS(0,31)                                   /*!< DCMI ADDR HISTBLB: HISTBLB Bit Mask */  
#define DCMI_ADDR_HISTBLB_HISTBLB_OFS                  0U                                          /*!< DCMI ADDR HISTBLB: HISTBLB Bit Offset */
#define DCMI_ADDR_HISTBLB_HISTBLB(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR HISTBLB: HISTBLB Bit Value */  
 
 /* ===== DCMI ADDR_RAWLA Register definition ===== */
#define DCMI_ADDR_RAWLA_RAWLA_MASK                   BITS(0,31)                                   /*!< DCMI ADDR RAWLA: RAWLA Bit Mask */  
#define DCMI_ADDR_RAWLA_RAWLA_OFS                    0U                                          /*!< DCMI ADDR RAWLA: RAWLA Bit Offset */
#define DCMI_ADDR_RAWLA_RAWLA(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR RAWLA: RAWLA Bit Value */  
 
 /* ===== DCMI ADDR_RAWLB Register definition ===== */
#define DCMI_ADDR_RAWLB_RAWLB_MASK                   BITS(0,31)                                   /*!< DCMI ADDR RAWLB: RAWLB Bit Mask */  
#define DCMI_ADDR_RAWLB_RAWLB_OFS                    0U                                          /*!< DCMI ADDR RAWLB: RAWLB Bit Offset */
#define DCMI_ADDR_RAWLB_RAWLB(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR RAWLB: RAWLB Bit Value */  
 
 /* ===== DCMI ADDR_JPGLA Register definition ===== */
#define DCMI_ADDR_JPGLA_JPGLA_MASK                   BITS(0,31)                                   /*!< DCMI ADDR JPGLA: JPGLA Bit Mask */  
#define DCMI_ADDR_JPGLA_JPGLA_OFS                    0U                                          /*!< DCMI ADDR JPGLA: JPGLA Bit Offset */
#define DCMI_ADDR_JPGLA_JPGLA(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR JPGLA: JPGLA Bit Value */  
 
 /* ===== DCMI ADDR_JPGLB Register definition ===== */
#define DCMI_ADDR_JPGLB_JPGLB_MASK                   BITS(0,31)                                   /*!< DCMI ADDR JPGLB: JPGLB Bit Mask */  
#define DCMI_ADDR_JPGLB_JPGLB_OFS                    0U                                          /*!< DCMI ADDR JPGLB: JPGLB Bit Offset */
#define DCMI_ADDR_JPGLB_JPGLB(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR JPGLB: JPGLB Bit Value */  
 
 /* ===== DCMI ADDR_RCHLA Register definition ===== */
#define DCMI_ADDR_RCHLA_RCHLA_MASK                   BITS(0,31)                                   /*!< DCMI ADDR RCHLA: RCHLA Bit Mask */  
#define DCMI_ADDR_RCHLA_RCHLA_OFS                    0U                                          /*!< DCMI ADDR RCHLA: RCHLA Bit Offset */
#define DCMI_ADDR_RCHLA_RCHLA(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR RCHLA: RCHLA Bit Value */  
 
 /* ===== DCMI ADDR_RCHLB Register definition ===== */
#define DCMI_ADDR_RCHLB_RCHLB_MASK                   BITS(0,31)                                   /*!< DCMI ADDR RCHLB: RCHLB Bit Mask */  
#define DCMI_ADDR_RCHLB_RCHLB_OFS                    0U                                          /*!< DCMI ADDR RCHLB: RCHLB Bit Offset */
#define DCMI_ADDR_RCHLB_RCHLB(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR RCHLB: RCHLB Bit Value */  
 
 /* ===== DCMI ADDR_GCHLA Register definition ===== */
#define DCMI_ADDR_GCHLA_GCHLA_MASK                   BITS(0,31)                                   /*!< DCMI ADDR GCHLA: GCHLA Bit Mask */  
#define DCMI_ADDR_GCHLA_GCHLA_OFS                    0U                                          /*!< DCMI ADDR GCHLA: GCHLA Bit Offset */
#define DCMI_ADDR_GCHLA_GCHLA(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR GCHLA: GCHLA Bit Value */  
 
 /* ===== DCMI ADDR_GCHLB Register definition ===== */
#define DCMI_ADDR_GCHLB_GCHLB_MASK                   BITS(0,31)                                   /*!< DCMI ADDR GCHLB: GCHLB Bit Mask */  
#define DCMI_ADDR_GCHLB_GCHLB_OFS                    0U                                          /*!< DCMI ADDR GCHLB: GCHLB Bit Offset */
#define DCMI_ADDR_GCHLB_GCHLB(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR GCHLB: GCHLB Bit Value */  
 
 /* ===== DCMI ADDR_BCHLA Register definition ===== */
#define DCMI_ADDR_BCHLA_BCHLA_MASK                   BITS(0,31)                                   /*!< DCMI ADDR BCHLA: BCHLA Bit Mask */  
#define DCMI_ADDR_BCHLA_BCHLA_OFS                    0U                                          /*!< DCMI ADDR BCHLA: BCHLA Bit Offset */
#define DCMI_ADDR_BCHLA_BCHLA(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR BCHLA: BCHLA Bit Value */  
 
 /* ===== DCMI ADDR_BCHLB Register definition ===== */
#define DCMI_ADDR_BCHLB_BCHLB_MASK                   BITS(0,31)                                   /*!< DCMI ADDR BCHLB: BCHLB Bit Mask */  
#define DCMI_ADDR_BCHLB_BCHLB_OFS                    0U                                          /*!< DCMI ADDR BCHLB: BCHLB Bit Offset */
#define DCMI_ADDR_BCHLB_BCHLB(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR BCHLB: BCHLB Bit Value */  
 
 /* ===== DCMI ADDR_ARGBLA Register definition ===== */
#define DCMI_ADDR_ARGBLA_ARGBLA_MASK                  BITS(0,31)                                   /*!< DCMI ADDR ARGBLA: ARGBLA Bit Mask */  
#define DCMI_ADDR_ARGBLA_ARGBLA_OFS                   0U                                          /*!< DCMI ADDR ARGBLA: ARGBLA Bit Offset */
#define DCMI_ADDR_ARGBLA_ARGBLA(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR ARGBLA: ARGBLA Bit Value */  
 
 /* ===== DCMI ADDR_ARGBLB Register definition ===== */
#define DCMI_ADDR_ARGBLB_ARGBLB_MASK                  BITS(0,31)                                   /*!< DCMI ADDR ARGBLB: ARGBLB Bit Mask */  
#define DCMI_ADDR_ARGBLB_ARGBLB_OFS                   0U                                          /*!< DCMI ADDR ARGBLB: ARGBLB Bit Offset */
#define DCMI_ADDR_ARGBLB_ARGBLB(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR ARGBLB: ARGBLB Bit Value */  
 
 /* ===== DCMI ADDR_RGB565LA Register definition ===== */
#define DCMI_ADDR_RGB565LA_RGB565LA_MASK                BITS(0,31)                                   /*!< DCMI ADDR RGB565LA: RGB565LA Bit Mask */  
#define DCMI_ADDR_RGB565LA_RGB565LA_OFS                 0U                                          /*!< DCMI ADDR RGB565LA: RGB565LA Bit Offset */
#define DCMI_ADDR_RGB565LA_RGB565LA(regval)             (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR RGB565LA: RGB565LA Bit Value */  
 
 /* ===== DCMI ADDR_RGB565LB Register definition ===== */
#define DCMI_ADDR_RGB565LB_RGB565LB_MASK                BITS(0,31)                                   /*!< DCMI ADDR RGB565LB: RGB565LB Bit Mask */  
#define DCMI_ADDR_RGB565LB_RGB565LB_OFS                 0U                                          /*!< DCMI ADDR RGB565LB: RGB565LB Bit Offset */
#define DCMI_ADDR_RGB565LB_RGB565LB(regval)             (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR RGB565LB: RGB565LB Bit Value */  
 
 /* ===== DCMI ADDR_GRAYLA Register definition ===== */
#define DCMI_ADDR_GRAYLA_GRAYLA_MASK                  BITS(0,31)                                   /*!< DCMI ADDR GRAYLA: GRAYLA Bit Mask */  
#define DCMI_ADDR_GRAYLA_GRAYLA_OFS                   0U                                          /*!< DCMI ADDR GRAYLA: GRAYLA Bit Offset */
#define DCMI_ADDR_GRAYLA_GRAYLA(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR GRAYLA: GRAYLA Bit Value */  
 
 /* ===== DCMI ADDR_GRAYLB Register definition ===== */
#define DCMI_ADDR_GRAYLB_GRAYLB_MASK                  BITS(0,31)                                   /*!< DCMI ADDR GRAYLB: GRAYLB Bit Mask */  
#define DCMI_ADDR_GRAYLB_GRAYLB_OFS                   0U                                          /*!< DCMI ADDR GRAYLB: GRAYLB Bit Offset */
#define DCMI_ADDR_GRAYLB_GRAYLB(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< DCMI ADDR GRAYLB: GRAYLB Bit Value */  
 
 /* ===== DCMI LENTH Register definition ===== */
#define DCMI_LENTH_LENTH_MASK                   BITS(0,24)                                   /*!< DCMI LENTH: LENTH Bit Mask */  
#define DCMI_LENTH_LENTH_OFS                    0U                                          /*!< DCMI LENTH: LENTH Bit Offset */
#define DCMI_LENTH_LENTH(regval)                (BITS(0,24) & ((uint32_t)(regval) << 0))        /*!< DCMI LENTH: LENTH Bit Value */  
 
 /* ===== DCMI PIXNUM Register definition ===== */
#define DCMI_PIXNUM_PIXNUM                       BITS(0,31)                
 
 /* ===== DCMI LINENUM Register definition ===== */
#define DCMI_LINENUM_LINENUM                      BITS(0,31)                
 
 /* ===== DCMI CAMDIV Register definition ===== */
#define DCMI_CAMDIV_CAMDIV_MASK                  BITS(0,15)                                   /*!< DCMI CAMDIV: CAMDIV Bit Mask */  
#define DCMI_CAMDIV_CAMDIV_OFS                   0U                                          /*!< DCMI CAMDIV: CAMDIV Bit Offset */
#define DCMI_CAMDIV_CAMDIV(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DCMI CAMDIV: CAMDIV Bit Value */  
 
 /* ===== DCMI VERSION Register definition ===== */
#define DCMI_VERSION_VERSION                      BITS(0,31)                

/**
  * @brief  Enables DCMI.
  * @param  HANDLE DCMI handle
  */
#define __HAL_DCMI_ENABLE(HANDLE)    ((HANDLE)->Instance->CTL |= DCMI_CTL_DCMIEN_ENABLE)

/**
  * @brief  Disable DCMI.
  * @param  HANDLE DCMI handle
  */
#define __HAL_DCMI_DISABLE(HANDLE)   ((HANDLE)->Instance->CTL &= ~(DCMI_CTL_DCMIEN_ENABLE))

/**
  * @brief  Enables DCMI Capture.
  * @param  HANDLE DCMI handle
  */
#define __HAL_DCMI_CAPTURE_ON(HANDLE)    ((HANDLE)->Instance->CTL |= DCMI_CTL_CAP_ENABLE)

/**
  * @brief  Disable DCMI Capture.
  * @param  HANDLE DCMI handle
  */
#define __HAL_DCMI_CAPTURE_OFF(HANDLE)   ((HANDLE)->Instance->CTL &= ~(DCMI_CTL_CAP_ENABLE))

/**
  * @brief  Enables DCMI Function.
  * @param  HANDLE DCMI handle
  * @param  FUNCTION specifies the DCMI function to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_CTL_CAP_ENABLE:  DCMI Capture Function
  *            @arg DCMI_CTL_TO422888_ENABLE: DCMI YUV422 to RGB888 Function
  *            @arg DCMI_CTL_TO565888_ENABLE: DCMI RGB565 to RGB888 Function
  *            @arg DCMI_CTL_RAWM_ENABLE: RAW Mode Function
  *            @arg DCMI_CTL_JM_ENABLE: JPEG Mode Function
  *            @arg DCMI_CTL_ESM_ENABLE: Embedded code mode Function
  */
#define __HAL_DCMI_CONTROL_ENABLE(HANDLE, FUNCTION) ((HANDLE)->Instance->CTL |= (FUNCTION))

/**
  * @brief  Disable DCMI Function.
  * @param  HANDLE DCMI handle
  * @param  FUNCTION specifies the DCMI function to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_CTL_CAP_ENABLE:  DCMI Capture Function
  *            @arg DCMI_CTL_TO422888_ENABLE: DCMI YUV422 to RGB888 Function
  *            @arg DCMI_CTL_TO565888_ENABLE: DCMI RGB565 to RGB888 Function
  *            @arg DCMI_CTL_RAWM_ENABLE: RAW Mode Function
  *            @arg DCMI_CTL_JM_ENABLE: JPEG Mode Function
  *            @arg DCMI_CTL_ESM_ENABLE: Embedded code mode Function
  */
#define __HAL_DCMI_CONTROL_DISABLE(HANDLE, FUNCTION) ((HANDLE)->Instance->CTL &= ~(FUNCTION))

/**
  * @brief  Enables DCMI Interrupt.
  * @param  HANDLE DCMI handle
  * @param  INTERRUPT specifies the DCMI interrupt sources to be enabled.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_INTEN_BUSRIE:  Response Bus Error Interrup
  *            @arg DCMI_INTEN_OVRIE: FIFO Overflow Interrupt
  *            @arg DCMI_INTEN_EFIE: Frame End interrupt
  *            @arg DCMI_INTEN_ESEIE:  Embedded Code Error Interrupt
  *            @arg DCMI_INTEN_VSIE:  Vs Synchronization Interrup
  *            @arg DCMI_INTEN_ELIE:  Line end Interrup
  */
#define __HAL_DCMI_ENABLE_IT(HANDLE, INTERRUPT) ((HANDLE)->Instance->INTEN |= (INTERRUPT))

/**
  * @brief  Disable DCMI Interrupt.
  * @param  HANDLE DCMI handle
  * @param  INTERRUPT specifies the DCMI interrupt sources to be enabled.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_INTEN_BUSRIE:  Response Bus Error Interrup
  *            @arg DCMI_INTEN_OVRIE: FIFO Overflow Interrupt
  *            @arg DCMI_INTEN_EFIE: Frame End interrupt
  *            @arg DCMI_INTEN_ESEIE:  Embedded Code Error Interrupt
  *            @arg DCMI_INTEN_VSIE:  Vs Synchronization Interrup
  *            @arg DCMI_INTEN_ELIE:  Line end Interrup
  */
#define __HAL_DCMI_DISABLE_IT(HANDLE, INTERRUPT) ((HANDLE)->Instance->INTEN &= ~(INTERRUPT))

/**
  * @brief  Get DCMI Status.
  * @param  HANDLE DCMI handle
  * @param  FLAG specifies the DCMI status sources to get.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_STAT_HISTERR: Histogram Function Error State 
  *            @arg DCMI_STAT_HS: HS is at Active Area State
  *            @arg DCMI_STAT_VS: VS is at Blanking Area State
  *            @arg DCMI_STAT_HISTABEF:  Histogram Output Writed to B Address State
  *            @arg DCMI_STAT_GRAYSCAABEF:  Grayscale Output Writed to B Address State
  *            @arg DCMI_STAT_RGB565ABEF:  RGB565 Output Writed to B Address State
  *            @arg DCMI_STAT_RGB888ABEF:  RGB888 Output Writed to B Address State
  *            @arg DCMI_STAT_BCHABEF: B Channel Output Writed to B Address State
  *            @arg DCMI_STAT_GCHABEF: G Channel Output Writed to B Address State
  *            @arg DCMI_STAT_RCHABEF:  R Channel Output Writed to B Address State
  *            @arg DCMI_STAT_JEGABEF:  JPEG Output Writed to B Address State
  *            @arg DCMI_STAT_RAWABEF:  RAW Output Writed to B Address State
  * @return the value of FLAG or 0
  */
#define __HAL_DCMI_GET_FLAG(HANDLE, FLAG) ((HANDLE)->Instance->STAT & (FLAG))

/**
  * @brief  Get DCMI Interrupt Flag.
  * @param  HANDLE DCMI handle
  * @param  INTERRUPT specifies the DCMI interrupt flag to get.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_INTF_BUSRMF:  Response Bus Error Interrup Flag
  *            @arg DCMI_INTF_OVRMF: FIFO Overflow Interrupt Flag
  *            @arg DCMI_INTF_EFMF: Frame End interrupt Flag
  *            @arg DCMI_INTF_ESEMF:  Embedded Code Error Interrupt Flag
  *            @arg DCMI_INTF_VSMF:  Vs Synchronization Interrup Flag
  *            @arg DCMI_INTF_ELMF:  Line end Interrup Flag
  * @return the value of INTERRUPT or 0
  */
#define __HAL_DCMI_GET_IT_SOURCE(HANDLE, INTERRUPT) ((HANDLE)->Instance->INTF & (INTERRUPT))

/**
  * @brief  Claer DCMI Interrupt Flag.
  * @param  HANDLE DCMI handle
  * @param  FLAG specifies the DCMI interrupt flag to clear.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_INTC_BUSRFC:  Response Bus Error Interrup Clear Flag
  *            @arg DCMI_INTC_OVRFC: FIFO Overflow Interrupt Clear Flag
  *            @arg DCMI_INTC_EFFC: Frame End interrupt Clear Flag
  *            @arg DCMI_INTC_ESEFC:  Embedded Code Error Interrupt Clear Flag
  *            @arg DCMI_INTC_VSFC:  Vs Synchronization Interrup Clear Flag
  *            @arg DCMI_INTC_ELFC:  Line end Interrup Clear Flag
  */
#define __HAL_DCMI_CLEAR_FLAG(HANDLE, FLAG) ((HANDLE)->Instance->INTC = (FLAG))

/**
  * @brief  DCMI Output Channel Control.
  * @param  HANDLE DCMI handle
  * @param  OUTPUT specifies the DCMI Output Channle to Output.
  *          This parameter can be any combination of the following values:
  *            @arg DCMI_OUT_CTL_HISTEN_ENABLE:  Histogram Output
  *            @arg DCMI_OUT_CTL_GRAYSCAEN_ENABLE: Grayscale Output
  *            @arg DCMI_OUT_CTL_RGB565EN_ENABLE: RGB565 Output
  *            @arg DCMI_OUT_CTL_RGB888EN_ENABLE:  RGB888 Outpu
  *            @arg DCMI_OUT_CTL_BCHEN_ENABLE:  B Channel Output
  *            @arg DCMI_OUT_CTL_GCHEN_ENABLE:  G Channel Output
  *            @arg DCMI_OUT_CTL_RCHEN_ENABLE:  R Channel Output
  *            @arg DCMI_OUT_CTL_JEGEN_ENABLE: JPEG Output
  *            @arg DCMI_OUT_CTL_RAWEN_ENABLE: RAW Output
  *            @arg DCMI_OUT_CTL_HISTABEN_ENABLE:  Histogram Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_GRAYSCAABEN_ENABLE:  Grayscale Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_RGB565ABEN_ENABLE:  RGB565 Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_RGB888ABEN_ENABLE:  RGB888 Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_BCHABEN_ENABLE: B Channel Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_GCHABEN_ENABLE: G Channel Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_RCHABEN_ENABLE:  R Channel Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_JEGABEN_ENABLE:  JPEG Ping-Pong Write Output
  *            @arg DCMI_OUT_CTL_RAWABEN_ENABLE:  RAW Ping-Pong Write Output
  */
#define __HAL_DCMI_ENABLE_OUTCTL(HANDLE, OUTPUT) ((HANDLE)->Instance->OUT_CTL |= (OUTPUT))

void DCMI_Init(DCMI_HandleTypeDef *hdcmi);
void DCMI_XCLK_Config(DCMI_HandleTypeDef *hdcmi, ControlStatus status);
void DCMI_HistConfig(DCMI_HandleTypeDef *hdcmi, ControlStatus status);
void DCMI_CropConfig(DCMI_HandleTypeDef *hdcmi, ControlStatus status, uint32_t x0, uint32_t y0, uint32_t xSize, uint32_t ySize);
void DCMI_DsenConfig(DCMI_HandleTypeDef *hdcmi, ControlStatus status, uint32_t xSampleVal ,uint32_t ySampleVal);
void DCMI_ITConfig(DCMI_HandleTypeDef *hdcmi, uint32_t DCMI_IE, ControlStatus Status);
FlagStatus DCMI_GetITStatus(DCMI_HandleTypeDef *hdcmi, uint32_t DCMI_IT);
void DCMI_ClearITStatus(DCMI_HandleTypeDef *hdcmi, uint32_t DCMI_IT);
void DCMI_SetAlphaChlVal(DCMI_HandleTypeDef *hdcmi, uint32_t val);
void DCMI_SetCamClkDiv(DCMI_HandleTypeDef *hdcmi, uint32_t factor);
void DCMI_ScUmaskConfig(DCMI_HandleTypeDef *hdcmi, uint32_t fsm, uint32_t lsm, uint32_t lem, uint32_t fem);
uint32_t DCMI_GetPixelNums(DCMI_HandleTypeDef *hdcmi);
uint32_t DCMI_GetLineNums(DCMI_HandleTypeDef *hdcmi);
uint32_t DCMI_GetVersion(DCMI_HandleTypeDef *hdcmi);

#ifdef __cplusplus
}
#endif

#endif
/* _NS_DCMI_H */
