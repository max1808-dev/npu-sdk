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

#ifndef _NS_SAI_H_
#define _NS_SAI_H_
/*!
 * \file     ns_sai.h
 * \brief    This file contains all the functions prototypes for the SAI firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"

typedef struct
{
    uint32_t AudioMode;             /*!< Specifies the SAI Block audio Mode */
    uint32_t Synchro;               /*!< Specifies SAI Block synchronization */
    uint32_t MonoStereoMode;        /*!< Specifies if the mono or stereo mode is selected */
    uint32_t CompandingMode;        /*!< Specifies the companding mode type */
    uint32_t ClockPolarity;         /*!< Specifies the Serial audio clock polarity */
    uint32_t SAIProtocol;           /*!< Specifies the SAI protocol */
    uint32_t PortNum;               /*!< Specifies the SD Port number to use */
    uint32_t FirstBit;              /*!< Specifies the data transfer with MSB or LSB */
    uint32_t ClockStrobingEdge;     /*!< Specifies the Signals generated/received by the SAI change on rising edge or falling edge */
    uint32_t TriState;              /*!< Specifies the Tristate management on data line */
    uint32_t Syncin;                /*!< Specifies the Syncin */
    uint32_t Syncout;               /*!< Specifies the Syncout */
    uint32_t Mutecnt;               /*!< Specifies the mute cnt */
    uint32_t MuteEn;                /*!< Specifies the mute en */
    uint32_t RestOfFrl;             /*!< Specifies the the rest of frl = (frl+1) - nbslot * slotsz */
    uint32_t PdmData;               /*!< Specifies the PdmcfgData */
} SAI_InitTypeDef;

typedef struct
{
    uint32_t OverSamplingRatio;     /*!< Specifies the Oversampling ratio for master clock */
    uint32_t NoDivider;             /*!< Specifies whether master clock will be divided or not */
    uint32_t Mckdiv;                /*!< Specifies the master clock divider */
} SAI_ClockInitTypeDef;

typedef struct
{
    uint32_t FrameLength;           /*!< Specifies the Frame length, the number of SCK clocks for each audio frame */
    uint32_t ActiveFrameLength;     /*!< Specifies the Frame synchronization active level length */
    uint32_t FSDefinition;          /*!< Specifies the Frame synchronization definition */
    uint32_t FSPolarity;            /*!< Specifies the Frame synchronization Polarity */
    uint32_t FSOffset;              /*!< Specifies the Frame synchronization Offset */
} SAI_FrameInitTypeDef;

typedef struct
{
    uint32_t FirstBitOffset;        /*!< Specifies the position of first data transfer bit in the slot */
    uint32_t SlotSize;              /*!< Specifies the Slot Size */
    uint32_t SlotNumber;            /*!< Specifies the number of slot in the audio frame */
    uint32_t SlotActive;            /*!< Specifies the slots in audio frame that will be activated */
    uint32_t DataSize;              /*!< Specifies the Data Size */
    uint32_t RestoreSize;           /*!< Specifies the Restore Size */
    uint32_t DmaState;              /*!< Specifies the SAI DMA state */
    uint32_t Frl_Gt;                /*!< Specifies the FRL_GT */
} SAI_SlotInitTypeDef;

#define SAI_GEN_CFG0_OFFSET                                           0x0 /*!< generate configuration 0 */
#define SAI_GEN_CFG1_OFFSET                                           0x4 /*!< generate configuration 1 */
#define SAI_PDMCFG_OFFSET                                             0x8 /*!< pdm protocol configuration */
#define SAI_AUDIOCTRL_OFFSET                                          0xc /*!< audio control */
#define SAI_FIFOCTRL_OFFSET                                           0x10 /*!< fifo control */
#define SAI_FIFO_RDAT_OFFSET                                          0x14 /*!< fifo register data */
#define SAI_INT_STATUS_OFFSET                                         0x18 /*!< interrupt status */
#define SAI_INTR_ENB_OFFSET                                           0x1c /*!< interrupt enable */
#define SAI_INT_CLR_OFFSET                                            0x20 /*!< interrupt clear */
#define SAI_CKCFG_OFFSET                                              0x24 /*!< clock configuration */
#define SAI_MSK_OFFSET                                                0x28 /*!< mask register */
#define SAI_IP_VER_OFFSET                                             0x2c /*!< ip version */
#define SAI_GIT_VER_OFFSET                                            0x30 /*!< git version */
#define SAI_VPP_CFG_OFFSET                                            0x34 /*!< vpp configuration */

 /* ===== SAI GEN_CFG0 Register definition ===== */
#define SAI_GEN_CFG0_LSBFIRST                     BIT(0)                                      /*!< transferred with MSB or LSB first -1'b0:  disable: Data are transferred with MSB first  -1'b1:  enable:  Data are transferred with LSB first */
#define SAI_GEN_CFG0_LSBFIRST_OFS                 0U                                          /*!< SAI GEN CFG0: LSBFIRST Bit Offset */
#define SAI_GEN_CFG0_LSBFIRST_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< SAI GEN CFG0: LSBFIRST Bit Value */  
#define SAI_GEN_CFG0_LSBFIRST_DISABLE                  0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_LSBFIRST_ENABLE                   BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 lsbfirst bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid lsbfirst bit.
  * \retval 1 This is a valid lsbfirst bit.
  */
#define IS_SAI_GEN_CFG0_LSBFIRST(regval)               (\
                                         ((regval) == SAI_GEN_CFG0_LSBFIRST_DISABLE             ) || \
                                         ((regval) == SAI_GEN_CFG0_LSBFIRST_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_CKSTR                        BIT(1)                                      /*!< Clock strobing edge -1'b0:  disable:  Signals generated by the SAI change on SCK rising edge, while signals received by the SAI are sampled on the SCK falling edge.  -1'b1:  enable: Signals generated by the SAI change on SCK falling edge, while signals received by the SAI are sampled on the SCK rising edge. */
#define SAI_GEN_CFG0_CKSTR_OFS                    1U                                          /*!< SAI GEN CFG0: CKSTR Bit Offset */
#define SAI_GEN_CFG0_CKSTR_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< SAI GEN CFG0: CKSTR Bit Value */  
#define SAI_GEN_CFG0_CKSTR_DISABLE                     0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_CKSTR_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 ckstr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ckstr bit.
  * \retval 1 This is a valid ckstr bit.
  */
#define IS_SAI_GEN_CFG0_CKSTR(regval)                  (\
                                            ((regval) == SAI_GEN_CFG0_CKSTR_DISABLE             ) || \
                                            ((regval) == SAI_GEN_CFG0_CKSTR_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_MUTECNT_MASK                 BITS(2,7)                                   /*!< SAI GEN CFG0: MUTECNT Bit Mask */  
#define SAI_GEN_CFG0_MUTECNT_OFS                  2U                                          /*!< SAI GEN CFG0: MUTECNT Bit Offset */
#define SAI_GEN_CFG0_MUTECNT(regval)              (BITS(2,7) & ((uint32_t)(regval) << 2))        /*!< SAI GEN CFG0: MUTECNT Bit Value */  
#define SAI_GEN_CFG0_MUTEVAL                      BIT(8)                                      /*!< Mute value -1'b0:  disable: Bit value 0 is sent during the mute mode.  -1'b1:  enable:  Last values are sent during the mute mode */
#define SAI_GEN_CFG0_MUTEVAL_OFS                  8U                                          /*!< SAI GEN CFG0: MUTEVAL Bit Offset */
#define SAI_GEN_CFG0_MUTEVAL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< SAI GEN CFG0: MUTEVAL Bit Value */  
#define SAI_GEN_CFG0_MUTEVAL_DISABLE                   0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_MUTEVAL_ENABLE                    BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 muteval bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid muteval bit.
  * \retval 1 This is a valid muteval bit.
  */
#define IS_SAI_GEN_CFG0_MUTEVAL(regval)                (\
                                          ((regval) == SAI_GEN_CFG0_MUTEVAL_DISABLE             ) || \
                                          ((regval) == SAI_GEN_CFG0_MUTEVAL_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_MUTE                         BIT(9)                                      /*!< Mute mode enable -1'b0:  disable: No mute mode.  -1'b1:  enable: 1: Mute mode enabled */
#define SAI_GEN_CFG0_MUTE_OFS                     9U                                          /*!< SAI GEN CFG0: MUTE Bit Offset */
#define SAI_GEN_CFG0_MUTE_VAL(regval)                 (BIT(9) & ((uint32_t)(regval) << 9))        /*!< SAI GEN CFG0: MUTE Bit Value */  
#define SAI_GEN_CFG0_MUTE_DISABLE                      0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_MUTE_ENABLE                       BIT(9)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 mute bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mute bit.
  * \retval 1 This is a valid mute bit.
  */
#define IS_SAI_GEN_CFG0_MUTE(regval)                   (\
                                             ((regval) == SAI_GEN_CFG0_MUTE_DISABLE             ) || \
                                             ((regval) == SAI_GEN_CFG0_MUTE_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_TRIS                         BIT(10)                                      /*!< Tristate management on data line -1'b0:  disable:  SD output line is still driven by the SAI when a slot is inactive.  -1'b1:  enable:  SD output line is released (HI-Z) at the end of the last data bit of the last active slot if the next one is inactive */
#define SAI_GEN_CFG0_TRIS_OFS                     10U                                          /*!< SAI GEN CFG0: TRIS Bit Offset */
#define SAI_GEN_CFG0_TRIS_VAL(regval)                 (BIT(10) & ((uint32_t)(regval) << 10))        /*!< SAI GEN CFG0: TRIS Bit Value */  
#define SAI_GEN_CFG0_TRIS_DISABLE                      0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_TRIS_ENABLE                       BIT(10)                                                  /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 tris bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid tris bit.
  * \retval 1 This is a valid tris bit.
  */
#define IS_SAI_GEN_CFG0_TRIS(regval)                   (\
                                             ((regval) == SAI_GEN_CFG0_TRIS_DISABLE             ) || \
                                             ((regval) == SAI_GEN_CFG0_TRIS_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_FSOFF                        BIT(11)                                      /*!< Frame synchronization offset -1'b0:  disable:  FS is asserted on the first bit of the slot 0.  -1'b1:  enable:  FS is asserted one bit before the first bit of the slot 0. */
#define SAI_GEN_CFG0_FSOFF_OFS                    11U                                          /*!< SAI GEN CFG0: FSOFF Bit Offset */
#define SAI_GEN_CFG0_FSOFF_VAL(regval)                (BIT(11) & ((uint32_t)(regval) << 11))        /*!< SAI GEN CFG0: FSOFF Bit Value */  
#define SAI_GEN_CFG0_FSOFF_DISABLE                     0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_FSOFF_ENABLE                      BIT(11)                                                  /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 fsoff bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fsoff bit.
  * \retval 1 This is a valid fsoff bit.
  */
#define IS_SAI_GEN_CFG0_FSOFF(regval)                  (\
                                            ((regval) == SAI_GEN_CFG0_FSOFF_DISABLE             ) || \
                                            ((regval) == SAI_GEN_CFG0_FSOFF_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_FSPOL                        BIT(12)                                      /*!< Frame synchronization polarity -1'b0:  disable:  FS is active low (falling edge)  -1'b1:  enable:  FS is active high (rising edge) */
#define SAI_GEN_CFG0_FSPOL_OFS                    12U                                          /*!< SAI GEN CFG0: FSPOL Bit Offset */
#define SAI_GEN_CFG0_FSPOL_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< SAI GEN CFG0: FSPOL Bit Value */  
#define SAI_GEN_CFG0_FSPOL_DISABLE                     0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_FSPOL_ENABLE                      BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 fspol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fspol bit.
  * \retval 1 This is a valid fspol bit.
  */
#define IS_SAI_GEN_CFG0_FSPOL(regval)                  (\
                                            ((regval) == SAI_GEN_CFG0_FSPOL_DISABLE             ) || \
                                            ((regval) == SAI_GEN_CFG0_FSPOL_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_FSDEF                        BIT(13)                                      /*!< Frame synchronization definition -1'b0:  disable: FS signal is a start frame signal  -1'b1:  enable: FS signal is a start of frame signal + channel side identification */
#define SAI_GEN_CFG0_FSDEF_OFS                    13U                                          /*!< SAI GEN CFG0: FSDEF Bit Offset */
#define SAI_GEN_CFG0_FSDEF_VAL(regval)                (BIT(13) & ((uint32_t)(regval) << 13))        /*!< SAI GEN CFG0: FSDEF Bit Value */  
#define SAI_GEN_CFG0_FSDEF_DISABLE                     0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG0_FSDEF_ENABLE                      BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg0 fsdef bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fsdef bit.
  * \retval 1 This is a valid fsdef bit.
  */
#define IS_SAI_GEN_CFG0_FSDEF(regval)                  (\
                                            ((regval) == SAI_GEN_CFG0_FSDEF_DISABLE             ) || \
                                            ((regval) == SAI_GEN_CFG0_FSDEF_ENABLE              )  \
                                                 )

#define SAI_GEN_CFG0_FSALL_MASK                   BITS(14,21)                                   /*!< SAI GEN CFG0: FSALL Bit Mask */  
#define SAI_GEN_CFG0_FSALL_OFS                    14U                                          /*!< SAI GEN CFG0: FSALL Bit Offset */
#define SAI_GEN_CFG0_FSALL(regval)                (BITS(14,21) & ((uint32_t)(regval) << 14))        /*!< SAI GEN CFG0: FSALL Bit Value */  
#define SAI_GEN_CFG0_FRL_MASK                     BITS(22,29)                                   /*!< SAI GEN CFG0: FRL Bit Mask */  
#define SAI_GEN_CFG0_FRL_OFS                      22U                                          /*!< SAI GEN CFG0: FRL Bit Offset */
#define SAI_GEN_CFG0_FRL(regval)                  (BITS(22,29) & ((uint32_t)(regval) << 22))        /*!< SAI GEN CFG0: FRL Bit Value */  
 
 /* ===== SAI GEN_CFG1 Register definition ===== */
#define SAI_GEN_CFG1_SLOTEN_MASK                  BITS(0,15)                                   /*!< SAI GEN CFG1: SLOTEN Bit Mask */  
#define SAI_GEN_CFG1_SLOTEN_OFS                   0U                                          /*!< SAI GEN CFG1: SLOTEN Bit Offset */
#define SAI_GEN_CFG1_SLOTEN(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< SAI GEN CFG1: SLOTEN Bit Value */  
#define SAI_GEN_CFG1_SLOTEN_NOTACTIVE                  SAI_GEN_CFG1_SLOTEN(0)                                              /*!< NOTACTIVE */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_0                   SAI_GEN_CFG1_SLOTEN(1)                                              /*!< ACTIVE_0 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_1                   SAI_GEN_CFG1_SLOTEN(2)                                              /*!< ACTIVE_1 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_2                   SAI_GEN_CFG1_SLOTEN(4)                                              /*!< ACTIVE_2 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_3                   SAI_GEN_CFG1_SLOTEN(8)                                              /*!< ACTIVE_3 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_4                   SAI_GEN_CFG1_SLOTEN(16)                                              /*!< ACTIVE_4 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_5                   SAI_GEN_CFG1_SLOTEN(32)                                              /*!< ACTIVE_5 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_6                   SAI_GEN_CFG1_SLOTEN(64)                                              /*!< ACTIVE_6 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_7                   SAI_GEN_CFG1_SLOTEN(128)                                              /*!< ACTIVE_7 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_8                   SAI_GEN_CFG1_SLOTEN(256)                                              /*!< ACTIVE_8 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_9                   SAI_GEN_CFG1_SLOTEN(512)                                              /*!< ACTIVE_9 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_10                  SAI_GEN_CFG1_SLOTEN(1024)                                              /*!< ACTIVE_10 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_11                  SAI_GEN_CFG1_SLOTEN(2048)                                              /*!< ACTIVE_11 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_12                  SAI_GEN_CFG1_SLOTEN(4096)                                              /*!< ACTIVE_12 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_13                  SAI_GEN_CFG1_SLOTEN(8192)                                              /*!< ACTIVE_13 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_14                  SAI_GEN_CFG1_SLOTEN(16384)                                              /*!< ACTIVE_14 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_15                  SAI_GEN_CFG1_SLOTEN(32768)                                              /*!< ACTIVE_15 */
#define SAI_GEN_CFG1_SLOTEN_ACTIVE_ALL                 SAI_GEN_CFG1_SLOTEN(65535)                                              /*!< ACTIVE_ALL */

/**
  * \brief Check the SAI gen_cfg1 sloten bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid sloten bits.
  * \retval 1 This is a valid sloten bits.
  */
#define IS_SAI_GEN_CFG1_SLOTEN(regval)                 (\
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_NOTACTIVE           ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_0            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_1            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_2            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_3            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_4            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_5            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_6            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_7            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_8            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_9            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_10           ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_11           ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_12           ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_13           ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_14           ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_15           ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTEN_ACTIVE_ALL          )  \
                                                 )

#define SAI_GEN_CFG1_SLOTSZ_MASK                  BITS(16,17)                                   /*!< SAI GEN CFG1: SLOTSZ Bit Mask */  
#define SAI_GEN_CFG1_SLOTSZ_OFS                   16U                                          /*!< SAI GEN CFG1: SLOTSZ Bit Offset */
#define SAI_GEN_CFG1_SLOTSZ(regval)               (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< SAI GEN CFG1: SLOTSZ Bit Value */  
#define SAI_GEN_CFG1_SLOTSZ_DATASIZE                   SAI_GEN_CFG1_SLOTSZ(0)                                              /*!< DATASIZE */
#define SAI_GEN_CFG1_SLOTSZ_16B                        SAI_GEN_CFG1_SLOTSZ(1)                                              /*!< 16B */
#define SAI_GEN_CFG1_SLOTSZ_32B                        SAI_GEN_CFG1_SLOTSZ(2)                                              /*!< 32B */
#define SAI_GEN_CFG1_SLOTSZ_RESERVED                   SAI_GEN_CFG1_SLOTSZ(3)                                              /*!< RESERVED */

/**
  * \brief Check the SAI gen_cfg1 slotsz bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid slotsz bits.
  * \retval 1 This is a valid slotsz bits.
  */
#define IS_SAI_GEN_CFG1_SLOTSZ(regval)                 (\
                                           ((regval) == SAI_GEN_CFG1_SLOTSZ_DATASIZE            ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTSZ_16B                 ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTSZ_32B                 ) || \
                                           ((regval) == SAI_GEN_CFG1_SLOTSZ_RESERVED            )  \
                                                 )

#define SAI_GEN_CFG1_NBSLOT_MASK                  BITS(18,21)                                   /*!< SAI GEN CFG1: NBSLOT Bit Mask */  
#define SAI_GEN_CFG1_NBSLOT_OFS                   18U                                          /*!< SAI GEN CFG1: NBSLOT Bit Offset */
#define SAI_GEN_CFG1_NBSLOT(regval)               (BITS(18,21) & ((uint32_t)(regval) << 18))        /*!< SAI GEN CFG1: NBSLOT Bit Value */  
#define SAI_GEN_CFG1_FBOFF_MASK                   BITS(22,26)                                   /*!< SAI GEN CFG1: FBOFF Bit Mask */  
#define SAI_GEN_CFG1_FBOFF_OFS                    22U                                          /*!< SAI GEN CFG1: FBOFF Bit Offset */
#define SAI_GEN_CFG1_FBOFF(regval)                (BITS(22,26) & ((uint32_t)(regval) << 22))        /*!< SAI GEN CFG1: FBOFF Bit Value */  
#define SAI_GEN_CFG1_DS_MASK                      BITS(27,29)                                   /*!< SAI GEN CFG1: DS Bit Mask */  
#define SAI_GEN_CFG1_DS_OFS                       27U                                          /*!< SAI GEN CFG1: DS Bit Offset */
#define SAI_GEN_CFG1_DS(regval)                   (BITS(27,29) & ((uint32_t)(regval) << 27))        /*!< SAI GEN CFG1: DS Bit Value */  
#define SAI_GEN_CFG1_DS_8                              SAI_GEN_CFG1_DS(2)                                              /*!< 8 */
#define SAI_GEN_CFG1_DS_10                             SAI_GEN_CFG1_DS(3)                                              /*!< 10 */
#define SAI_GEN_CFG1_DS_16                             SAI_GEN_CFG1_DS(4)                                              /*!< 16 */
#define SAI_GEN_CFG1_DS_20                             SAI_GEN_CFG1_DS(5)                                              /*!< 20 */
#define SAI_GEN_CFG1_DS_24                             SAI_GEN_CFG1_DS(6)                                              /*!< 24 */
#define SAI_GEN_CFG1_DS_32                             SAI_GEN_CFG1_DS(7)                                              /*!< 32 */

/**
  * \brief Check the SAI gen_cfg1 ds bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid ds bits.
  * \retval 1 This is a valid ds bits.
  */
#define IS_SAI_GEN_CFG1_DS(regval)                     (\
                                               ((regval) == SAI_GEN_CFG1_DS_8                   ) || \
                                               ((regval) == SAI_GEN_CFG1_DS_10                  ) || \
                                               ((regval) == SAI_GEN_CFG1_DS_16                  ) || \
                                               ((regval) == SAI_GEN_CFG1_DS_20                  ) || \
                                               ((regval) == SAI_GEN_CFG1_DS_24                  ) || \
                                               ((regval) == SAI_GEN_CFG1_DS_32                  )  \
                                                 )

#define SAI_GEN_CFG1_FRL_GT                       BIT(30)                                      /*!< -1'b0:  disable: frame length lease equal (slotsz * nbslot) -1'b1:  enable: Frame length great than slotsz * nbslot note : (frl+1) - slotsz * nbslot < slotsz. */
#define SAI_GEN_CFG1_FRL_GT_OFS                   30U                                          /*!< SAI GEN CFG1: FRL_GT Bit Offset */
#define SAI_GEN_CFG1_FRL_GT_VAL(regval)               (BIT(30) & ((uint32_t)(regval) << 30))        /*!< SAI GEN CFG1: FRL_GT Bit Value */  
#define SAI_GEN_CFG1_FRL_GT_DISABLE                    0x0UL                                            /*!< DISABLE */
#define SAI_GEN_CFG1_FRL_GT_ENABLE                     BIT(30)                                                  /*!< ENABLE */

/**
  * \brief Check the SAI gen_cfg1 frl_gt bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid frl_gt bit.
  * \retval 1 This is a valid frl_gt bit.
  */
#define IS_SAI_GEN_CFG1_FRL_GT(regval)                 (\
                                           ((regval) == SAI_GEN_CFG1_FRL_GT_DISABLE             ) || \
                                           ((regval) == SAI_GEN_CFG1_FRL_GT_ENABLE              )  \
                                                 )

 /* ===== SAI PDMCFG Register definition ===== */
#define SAI_PDMCFG_DLYM4_MASK                   BITS(0,2)                                   /*!< SAI PDMCFG: DLYM4 Bit Mask */  
#define SAI_PDMCFG_DLYM4_OFS                    0U                                          /*!< SAI PDMCFG: DLYM4 Bit Offset */
#define SAI_PDMCFG_DLYM4(regval)                (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< SAI PDMCFG: DLYM4 Bit Value */  
#define SAI_PDMCFG_DLYM4_NO_DELAY                    SAI_PDMCFG_DLYM4(0)                                                /*!< NO_DELAY */
#define SAI_PDMCFG_DLYM4_D_1                         SAI_PDMCFG_DLYM4(1)                                                /*!< D_1 */
#define SAI_PDMCFG_DLYM4_D_2                         SAI_PDMCFG_DLYM4(2)                                                /*!< D_2 */
#define SAI_PDMCFG_DLYM4_D_3                         SAI_PDMCFG_DLYM4(3)                                                /*!< D_3 */
#define SAI_PDMCFG_DLYM4_D_4                         SAI_PDMCFG_DLYM4(4)                                                /*!< D_4 */
#define SAI_PDMCFG_DLYM4_D_5                         SAI_PDMCFG_DLYM4(5)                                                /*!< D_5 */
#define SAI_PDMCFG_DLYM4_D_6                         SAI_PDMCFG_DLYM4(6)                                                /*!< D_6 */
#define SAI_PDMCFG_DLYM4_D_7                         SAI_PDMCFG_DLYM4(7)                                                /*!< D_7 */

/**
  * \brief Check the SAI pdmcfg dlym4 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dlym4 bits.
  * \retval 1 This is a valid dlym4 bits.
  */
#define IS_SAI_PDMCFG_DLYM4(regval)                  (\
                                            ((regval) == SAI_PDMCFG_DLYM4_NO_DELAY            ) || \
                                            ((regval) == SAI_PDMCFG_DLYM4_D_1                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM4_D_2                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM4_D_3                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM4_D_4                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM4_D_5                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM4_D_6                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM4_D_7                 )  \
                                                 )

#define SAI_PDMCFG_DLYM3_MASK                   BITS(3,5)                                   /*!< SAI PDMCFG: DLYM3 Bit Mask */  
#define SAI_PDMCFG_DLYM3_OFS                    3U                                          /*!< SAI PDMCFG: DLYM3 Bit Offset */
#define SAI_PDMCFG_DLYM3(regval)                (BITS(3,5) & ((uint32_t)(regval) << 3))        /*!< SAI PDMCFG: DLYM3 Bit Value */  
#define SAI_PDMCFG_DLYM3_NO_DELAY                    SAI_PDMCFG_DLYM3(0)                                                /*!< NO_DELAY */
#define SAI_PDMCFG_DLYM3_D_1                         SAI_PDMCFG_DLYM3(1)                                                /*!< D_1 */
#define SAI_PDMCFG_DLYM3_D_2                         SAI_PDMCFG_DLYM3(2)                                                /*!< D_2 */
#define SAI_PDMCFG_DLYM3_D_3                         SAI_PDMCFG_DLYM3(3)                                                /*!< D_3 */
#define SAI_PDMCFG_DLYM3_D_4                         SAI_PDMCFG_DLYM3(4)                                                /*!< D_4 */
#define SAI_PDMCFG_DLYM3_D_5                         SAI_PDMCFG_DLYM3(5)                                                /*!< D_5 */
#define SAI_PDMCFG_DLYM3_D_6                         SAI_PDMCFG_DLYM3(6)                                                /*!< D_6 */
#define SAI_PDMCFG_DLYM3_D_7                         SAI_PDMCFG_DLYM3(7)                                                /*!< D_7 */

/**
  * \brief Check the SAI pdmcfg dlym3 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dlym3 bits.
  * \retval 1 This is a valid dlym3 bits.
  */
#define IS_SAI_PDMCFG_DLYM3(regval)                  (\
                                            ((regval) == SAI_PDMCFG_DLYM3_NO_DELAY            ) || \
                                            ((regval) == SAI_PDMCFG_DLYM3_D_1                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM3_D_2                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM3_D_3                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM3_D_4                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM3_D_5                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM3_D_6                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM3_D_7                 )  \
                                                 )

#define SAI_PDMCFG_DLYM2_MASK                   BITS(6,8)                                   /*!< SAI PDMCFG: DLYM2 Bit Mask */  
#define SAI_PDMCFG_DLYM2_OFS                    6U                                          /*!< SAI PDMCFG: DLYM2 Bit Offset */
#define SAI_PDMCFG_DLYM2(regval)                (BITS(6,8) & ((uint32_t)(regval) << 6))        /*!< SAI PDMCFG: DLYM2 Bit Value */  
#define SAI_PDMCFG_DLYM2_NO_DELAY                    SAI_PDMCFG_DLYM2(0)                                                /*!< NO_DELAY */
#define SAI_PDMCFG_DLYM2_D_1                         SAI_PDMCFG_DLYM2(1)                                                /*!< D_1 */
#define SAI_PDMCFG_DLYM2_D_2                         SAI_PDMCFG_DLYM2(2)                                                /*!< D_2 */
#define SAI_PDMCFG_DLYM2_D_3                         SAI_PDMCFG_DLYM2(3)                                                /*!< D_3 */
#define SAI_PDMCFG_DLYM2_D_4                         SAI_PDMCFG_DLYM2(4)                                                /*!< D_4 */
#define SAI_PDMCFG_DLYM2_D_5                         SAI_PDMCFG_DLYM2(5)                                                /*!< D_5 */
#define SAI_PDMCFG_DLYM2_D_6                         SAI_PDMCFG_DLYM2(6)                                                /*!< D_6 */
#define SAI_PDMCFG_DLYM2_D_7                         SAI_PDMCFG_DLYM2(7)                                                /*!< D_7 */

/**
  * \brief Check the SAI pdmcfg dlym2 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dlym2 bits.
  * \retval 1 This is a valid dlym2 bits.
  */
#define IS_SAI_PDMCFG_DLYM2(regval)                  (\
                                            ((regval) == SAI_PDMCFG_DLYM2_NO_DELAY            ) || \
                                            ((regval) == SAI_PDMCFG_DLYM2_D_1                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM2_D_2                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM2_D_3                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM2_D_4                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM2_D_5                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM2_D_6                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM2_D_7                 )  \
                                                 )

#define SAI_PDMCFG_DLYM1_MASK                   BITS(9,11)                                   /*!< SAI PDMCFG: DLYM1 Bit Mask */  
#define SAI_PDMCFG_DLYM1_OFS                    9U                                          /*!< SAI PDMCFG: DLYM1 Bit Offset */
#define SAI_PDMCFG_DLYM1(regval)                (BITS(9,11) & ((uint32_t)(regval) << 9))        /*!< SAI PDMCFG: DLYM1 Bit Value */  
#define SAI_PDMCFG_DLYM1_NO_DELAY                    SAI_PDMCFG_DLYM1(0)                                                /*!< NO_DELAY */
#define SAI_PDMCFG_DLYM1_D_1                         SAI_PDMCFG_DLYM1(1)                                                /*!< D_1 */
#define SAI_PDMCFG_DLYM1_D_2                         SAI_PDMCFG_DLYM1(2)                                                /*!< D_2 */
#define SAI_PDMCFG_DLYM1_D_3                         SAI_PDMCFG_DLYM1(3)                                                /*!< D_3 */
#define SAI_PDMCFG_DLYM1_D_4                         SAI_PDMCFG_DLYM1(4)                                                /*!< D_4 */
#define SAI_PDMCFG_DLYM1_D_5                         SAI_PDMCFG_DLYM1(5)                                                /*!< D_5 */
#define SAI_PDMCFG_DLYM1_D_6                         SAI_PDMCFG_DLYM1(6)                                                /*!< D_6 */
#define SAI_PDMCFG_DLYM1_D_7                         SAI_PDMCFG_DLYM1(7)                                                /*!< D_7 */

/**
  * \brief Check the SAI pdmcfg dlym1 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid dlym1 bits.
  * \retval 1 This is a valid dlym1 bits.
  */
#define IS_SAI_PDMCFG_DLYM1(regval)                  (\
                                            ((regval) == SAI_PDMCFG_DLYM1_NO_DELAY            ) || \
                                            ((regval) == SAI_PDMCFG_DLYM1_D_1                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM1_D_2                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM1_D_3                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM1_D_4                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM1_D_5                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM1_D_6                 ) || \
                                            ((regval) == SAI_PDMCFG_DLYM1_D_7                 )  \
                                                 )

 /* ===== SAI AUDIOCTRL Register definition ===== */
#define SAI_AUDIOCTRL_SAIEN                        BIT(0)                                      /*!< Audio block enable -1'b0:  disable: SAI audio block disabled  -1'b1:  enable:SAI audio block enabled */
#define SAI_AUDIOCTRL_SAIEN_OFS                    0U                                          /*!< SAI AUDIOCTRL: SAIEN Bit Offset */
#define SAI_AUDIOCTRL_SAIEN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< SAI AUDIOCTRL: SAIEN Bit Value */  
#define SAI_AUDIOCTRL_SAIEN_DISABLE                     0x0UL                                           /*!< DISABLE */
#define SAI_AUDIOCTRL_SAIEN_ENABLE                      BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI audioctrl saien bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid saien bit.
  * \retval 1 This is a valid saien bit.
  */
#define IS_SAI_AUDIOCTRL_SAIEN(regval)                  (\
                                            ((regval) == SAI_AUDIOCTRL_SAIEN_DISABLE             ) || \
                                            ((regval) == SAI_AUDIOCTRL_SAIEN_ENABLE              )  \
                                                 )

#define SAI_AUDIOCTRL_MONO                         BIT(1)                                      /*!< Mono mode It is meaningful only when the number of slots is equal to 2. When the mono mode is selected, slot 0 data are duplicated on slot 1 when the audio block operates as a transmitter. In reception mode, the slot1 is discarded and only the data received from slot 0 are stored.  -1'b0:  disable: Stereo mode   -1'b1:  enable: Mono mode */
#define SAI_AUDIOCTRL_MONO_OFS                     1U                                          /*!< SAI AUDIOCTRL: MONO Bit Offset */
#define SAI_AUDIOCTRL_MONO_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< SAI AUDIOCTRL: MONO Bit Value */  
#define SAI_AUDIOCTRL_MONO_DISABLE                      0x0UL                                           /*!< DISABLE */
#define SAI_AUDIOCTRL_MONO_ENABLE                       BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI audioctrl mono bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mono bit.
  * \retval 1 This is a valid mono bit.
  */
#define IS_SAI_AUDIOCTRL_MONO(regval)                   (\
                                             ((regval) == SAI_AUDIOCTRL_MONO_DISABLE             ) || \
                                             ((regval) == SAI_AUDIOCTRL_MONO_ENABLE              )  \
                                                 )

#define SAI_AUDIOCTRL_SYNCEN_MASK                  BITS(2,3)                                   /*!< SAI AUDIOCTRL: SYNCEN Bit Mask */  
#define SAI_AUDIOCTRL_SYNCEN_OFS                   2U                                          /*!< SAI AUDIOCTRL: SYNCEN Bit Offset */
#define SAI_AUDIOCTRL_SYNCEN(regval)               (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< SAI AUDIOCTRL: SYNCEN Bit Value */  
#define SAI_AUDIOCTRL_SYNCEN_ASYNCH                     SAI_AUDIOCTRL_SYNCEN(0)                                             /*!< ASYNCH */
#define SAI_AUDIOCTRL_SYNCEN_INNER_SYNCHRONOUS             SAI_AUDIOCTRL_SYNCEN(1)                                             /*!< INNER_SYNCHRONOUS */
#define SAI_AUDIOCTRL_SYNCEN_EXT_SYNCHRONOUS             SAI_AUDIOCTRL_SYNCEN(2)                                             /*!< EXT_SYNCHRONOUS */
#define SAI_AUDIOCTRL_SYNCEN_RESERVED                   SAI_AUDIOCTRL_SYNCEN(3)                                             /*!< RESERVED */

/**
  * \brief Check the SAI audioctrl syncen bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid syncen bits.
  * \retval 1 This is a valid syncen bits.
  */
#define IS_SAI_AUDIOCTRL_SYNCEN(regval)                 (\
                                           ((regval) == SAI_AUDIOCTRL_SYNCEN_ASYNCH              ) || \
                                           ((regval) == SAI_AUDIOCTRL_SYNCEN_INNER_SYNCHRONOUS   ) || \
                                           ((regval) == SAI_AUDIOCTRL_SYNCEN_EXT_SYNCHRONOUS     ) || \
                                           ((regval) == SAI_AUDIOCTRL_SYNCEN_RESERVED            )  \
                                                 )

#define SAI_AUDIOCTRL_SYNCIN_MASK                  BITS(4,5)                                   /*!< SAI AUDIOCTRL: SYNCIN Bit Mask */  
#define SAI_AUDIOCTRL_SYNCIN_OFS                   4U                                          /*!< SAI AUDIOCTRL: SYNCIN Bit Offset */
#define SAI_AUDIOCTRL_SYNCIN(regval)               (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< SAI AUDIOCTRL: SYNCIN Bit Value */  
#define SAI_AUDIOCTRL_SYNCIN_NOSYNCIN                   SAI_AUDIOCTRL_SYNCIN(0)                                             /*!< NOSYNCIN */
#define SAI_AUDIOCTRL_SYNCIN_1                          SAI_AUDIOCTRL_SYNCIN(1)                                             /*!< 1 */
#define SAI_AUDIOCTRL_SYNCIN_2                          SAI_AUDIOCTRL_SYNCIN(2)                                             /*!< 2 */
#define SAI_AUDIOCTRL_SYNCIN_3                          SAI_AUDIOCTRL_SYNCIN(3)                                             /*!< 3 */

/**
  * \brief Check the SAI audioctrl syncin bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid syncin bits.
  * \retval 1 This is a valid syncin bits.
  */
#define IS_SAI_AUDIOCTRL_SYNCIN(regval)                 (\
                                           ((regval) == SAI_AUDIOCTRL_SYNCIN_NOSYNCIN            ) || \
                                           ((regval) == SAI_AUDIOCTRL_SYNCIN_1                   ) || \
                                           ((regval) == SAI_AUDIOCTRL_SYNCIN_2                   ) || \
                                           ((regval) == SAI_AUDIOCTRL_SYNCIN_3                   )  \
                                                 )

#define SAI_AUDIOCTRL_SYNCOUT                      BIT(6)                                      /*!< synchronization out sel -1'b0:  disable: -1'b1: enable: this subblok used for further synchronization for others SAI */
#define SAI_AUDIOCTRL_SYNCOUT_OFS                  6U                                          /*!< SAI AUDIOCTRL: SYNCOUT Bit Offset */
#define SAI_AUDIOCTRL_SYNCOUT_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< SAI AUDIOCTRL: SYNCOUT Bit Value */  
#define SAI_AUDIOCTRL_SYNCOUT_DISABLE                   0x0UL                                           /*!< DISABLE */
#define SAI_AUDIOCTRL_SYNCOUT_ENABLE                    BIT(6)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI audioctrl syncout bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid syncout bit.
  * \retval 1 This is a valid syncout bit.
  */
#define IS_SAI_AUDIOCTRL_SYNCOUT(regval)                (\
                                          ((regval) == SAI_AUDIOCTRL_SYNCOUT_DISABLE             ) || \
                                          ((regval) == SAI_AUDIOCTRL_SYNCOUT_ENABLE              )  \
                                                 )

#define SAI_AUDIOCTRL_MODE_MASK                    BITS(7,8)                                   /*!< SAI AUDIOCTRL: MODE Bit Mask */  
#define SAI_AUDIOCTRL_MODE_OFS                     7U                                          /*!< SAI AUDIOCTRL: MODE Bit Offset */
#define SAI_AUDIOCTRL_MODE(regval)                 (BITS(7,8) & ((uint32_t)(regval) << 7))        /*!< SAI AUDIOCTRL: MODE Bit Value */  
#define SAI_AUDIOCTRL_MODE_MASTER_TX                    SAI_AUDIOCTRL_MODE(0)                                             /*!< MASTER_TX */
#define SAI_AUDIOCTRL_MODE_MASTER_RX                    SAI_AUDIOCTRL_MODE(1)                                             /*!< MASTER_RX */
#define SAI_AUDIOCTRL_MODE_SLAVE_TX                     SAI_AUDIOCTRL_MODE(2)                                             /*!< SLAVE_TX */
#define SAI_AUDIOCTRL_MODE_SLAVE_RX                     SAI_AUDIOCTRL_MODE(3)                                             /*!< SLAVE_RX */

/**
  * \brief Check the SAI audioctrl mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mode bits.
  * \retval 1 This is a valid mode bits.
  */
#define IS_SAI_AUDIOCTRL_MODE(regval)                   (\
                                             ((regval) == SAI_AUDIOCTRL_MODE_MASTER_TX           ) || \
                                             ((regval) == SAI_AUDIOCTRL_MODE_MASTER_RX           ) || \
                                             ((regval) == SAI_AUDIOCTRL_MODE_SLAVE_TX            ) || \
                                             ((regval) == SAI_AUDIOCTRL_MODE_SLAVE_RX            )  \
                                                 )

#define SAI_AUDIOCTRL_PRTCFG_MASK                  BITS(9,10)                                   /*!< SAI AUDIOCTRL: PRTCFG Bit Mask */  
#define SAI_AUDIOCTRL_PRTCFG_OFS                   9U                                          /*!< SAI AUDIOCTRL: PRTCFG Bit Offset */
#define SAI_AUDIOCTRL_PRTCFG(regval)               (BITS(9,10) & ((uint32_t)(regval) << 9))        /*!< SAI AUDIOCTRL: PRTCFG Bit Value */  
#define SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL              SAI_AUDIOCTRL_PRTCFG(0)                                             /*!< FREE_PROTOCOL */
#define SAI_AUDIOCTRL_PRTCFG_PDM_PROTOCOL               SAI_AUDIOCTRL_PRTCFG(1)                                             /*!< PDM_PROTOCOL */
#define SAI_AUDIOCTRL_PRTCFG_SPDIF_PROTOCOL             SAI_AUDIOCTRL_PRTCFG(2)                                             /*!< SPDIF_PROTOCOL */
#define SAI_AUDIOCTRL_PRTCFG_AC97_PROTOCOL              SAI_AUDIOCTRL_PRTCFG(3)                                             /*!< AC97_PROTOCOL */

/**
  * \brief Check the SAI audioctrl prtcfg bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid prtcfg bits.
  * \retval 1 This is a valid prtcfg bits.
  */
#define IS_SAI_AUDIOCTRL_PRTCFG(regval)                 (\
                                           ((regval) == SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL       ) || \
                                           ((regval) == SAI_AUDIOCTRL_PRTCFG_PDM_PROTOCOL        ) || \
                                           ((regval) == SAI_AUDIOCTRL_PRTCFG_SPDIF_PROTOCOL      ) || \
                                           ((regval) == SAI_AUDIOCTRL_PRTCFG_AC97_PROTOCOL       )  \
                                                 )

#define SAI_AUDIOCTRL_REST_OF_FRL_MASK             BITS(11,16)                                   /*!< SAI AUDIOCTRL: REST_OF_FRL Bit Mask */  
#define SAI_AUDIOCTRL_REST_OF_FRL_OFS              11U                                          /*!< SAI AUDIOCTRL: REST_OF_FRL Bit Offset */
#define SAI_AUDIOCTRL_REST_OF_FRL(regval)          (BITS(11,16) & ((uint32_t)(regval) << 11))        /*!< SAI AUDIOCTRL: REST_OF_FRL Bit Value */  
#define SAI_AUDIOCTRL_PORTN_MASK                   BITS(17,20)                                   /*!< SAI AUDIOCTRL: PORTN Bit Mask */  
#define SAI_AUDIOCTRL_PORTN_OFS                    17U                                          /*!< SAI AUDIOCTRL: PORTN Bit Offset */
#define SAI_AUDIOCTRL_PORTN(regval)                (BITS(17,20) & ((uint32_t)(regval) << 17))        /*!< SAI AUDIOCTRL: PORTN Bit Value */  
#define SAI_AUDIOCTRL_PORTN_PORT0_ENABLE                SAI_AUDIOCTRL_PORTN(1)                                             /*!< PORT0_ENABLE */
#define SAI_AUDIOCTRL_PORTN_PORT1_ENABLE                SAI_AUDIOCTRL_PORTN(2)                                             /*!< PORT1_ENABLE */
#define SAI_AUDIOCTRL_PORTN_PORT2_ENABLE                SAI_AUDIOCTRL_PORTN(4)                                             /*!< PORT2_ENABLE */
#define SAI_AUDIOCTRL_PORTN_PORT3_ENABLE                SAI_AUDIOCTRL_PORTN(8)                                             /*!< PORT3_ENABLE */
#define SAI_AUDIOCTRL_PORTN_ALL_PORT_ENABLE             SAI_AUDIOCTRL_PORTN(15)                                             /*!< ALL_PORT_ENABLE */

/**
  * \brief Check the SAI audioctrl portn bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid portn bits.
  * \retval 1 This is a valid portn bits.
  */
#define IS_SAI_AUDIOCTRL_PORTN(regval)                  (\
                                            ((regval) == SAI_AUDIOCTRL_PORTN_PORT0_ENABLE        ) || \
                                            ((regval) == SAI_AUDIOCTRL_PORTN_PORT1_ENABLE        ) || \
                                            ((regval) == SAI_AUDIOCTRL_PORTN_PORT2_ENABLE        ) || \
                                            ((regval) == SAI_AUDIOCTRL_PORTN_PORT3_ENABLE        ) || \
                                            ((regval) == SAI_AUDIOCTRL_PORTN_ALL_PORT_ENABLE     )  \
                                                 )

#define SAI_AUDIOCTRL_CKPOL                        BIT(21)                                      /*!< Clock polarity select to output fs for clk_gen -1'b0:  posedge:posedge output fs   -1'b1:  negedge:negedge output fs */
#define SAI_AUDIOCTRL_CKPOL_OFS                    21U                                          /*!< SAI AUDIOCTRL: CKPOL Bit Offset */
#define SAI_AUDIOCTRL_CKPOL_VAL(regval)                (BIT(21) & ((uint32_t)(regval) << 21))        /*!< SAI AUDIOCTRL: CKPOL Bit Value */  
#define SAI_AUDIOCTRL_CKPOL_POSEDGE                     0x0UL                                           /*!< POSEDGE */
#define SAI_AUDIOCTRL_CKPOL_NEGEDGE                     BIT(21)                                                  /*!< NEGEDGE */

/**
  * \brief Check the SAI audioctrl ckpol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ckpol bit.
  * \retval 1 This is a valid ckpol bit.
  */
#define IS_SAI_AUDIOCTRL_CKPOL(regval)                  (\
                                            ((regval) == SAI_AUDIOCTRL_CKPOL_POSEDGE             ) || \
                                            ((regval) == SAI_AUDIOCTRL_CKPOL_NEGEDGE             )  \
                                                 )

 /* ===== SAI FIFOCTRL Register definition ===== */
#define SAI_FIFOCTRL_FFLUSH                       BIT(0)                                      /*!< FIFO flush -1'b0:  disable:No FIFO flush.  -1'b1:  enable: FIFO flush.  Programming this bit to 1 triggers the FIFO Flush, this bit will be clear by hardware, software can’t write 0 to this bit when this bit is 1. */
#define SAI_FIFOCTRL_FFLUSH_OFS                   0U                                          /*!< SAI FIFOCTRL: FFLUSH Bit Offset */
#define SAI_FIFOCTRL_FFLUSH_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< SAI FIFOCTRL: FFLUSH Bit Value */  
#define SAI_FIFOCTRL_FFLUSH_DISABLE                    0x0UL                                            /*!< DISABLE */
#define SAI_FIFOCTRL_FFLUSH_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI fifoctrl fflush bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid fflush bit.
  * \retval 1 This is a valid fflush bit.
  */
#define IS_SAI_FIFOCTRL_FFLUSH(regval)                 (\
                                           ((regval) == SAI_FIFOCTRL_FFLUSH_DISABLE             ) || \
                                           ((regval) == SAI_FIFOCTRL_FFLUSH_ENABLE              )  \
                                                 )

#define SAI_FIFOCTRL_DMAEN                        BIT(1)                                      /*!< Dma enable -1'b0:  disable:diable dma interface  -1'b1:  enable:enable dma interface */
#define SAI_FIFOCTRL_DMAEN_OFS                    1U                                          /*!< SAI FIFOCTRL: DMAEN Bit Offset */
#define SAI_FIFOCTRL_DMAEN_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< SAI FIFOCTRL: DMAEN Bit Value */  
#define SAI_FIFOCTRL_DMAEN_DISABLE                     0x0UL                                            /*!< DISABLE */
#define SAI_FIFOCTRL_DMAEN_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI fifoctrl dmaen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dmaen bit.
  * \retval 1 This is a valid dmaen bit.
  */
#define IS_SAI_FIFOCTRL_DMAEN(regval)                  (\
                                            ((regval) == SAI_FIFOCTRL_DMAEN_DISABLE             ) || \
                                            ((regval) == SAI_FIFOCTRL_DMAEN_ENABLE              )  \
                                                 )

#define SAI_FIFOCTRL_FTH_MASK                     BITS(2,4)                                   /*!< SAI FIFOCTRL: FTH Bit Mask */  
#define SAI_FIFOCTRL_FTH_OFS                      2U                                          /*!< SAI FIFOCTRL: FTH Bit Offset */
#define SAI_FIFOCTRL_FTH(regval)                  (BITS(2,4) & ((uint32_t)(regval) << 2))        /*!< SAI FIFOCTRL: FTH Bit Value */  
#define SAI_FIFOCTRL_FTH_SIZE_EMPTY                    SAI_FIFOCTRL_FTH(0)                                              /*!< SIZE_EMPTY */
#define SAI_FIFOCTRL_FTH_SIZE_4                        SAI_FIFOCTRL_FTH(1)                                              /*!< SIZE_4 */
#define SAI_FIFOCTRL_FTH_SIZE_8                        SAI_FIFOCTRL_FTH(2)                                              /*!< SIZE_8 */
#define SAI_FIFOCTRL_FTH_SIZE_12                       SAI_FIFOCTRL_FTH(3)                                              /*!< SIZE_12 */
#define SAI_FIFOCTRL_FTH_SIZE_16                       SAI_FIFOCTRL_FTH(4)                                              /*!< SIZE_16 */

/**
  * \brief Check the SAI fifoctrl fth bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid fth bits.
  * \retval 1 This is a valid fth bits.
  */
#define IS_SAI_FIFOCTRL_FTH(regval)                    (\
                                              ((regval) == SAI_FIFOCTRL_FTH_SIZE_EMPTY          ) || \
                                              ((regval) == SAI_FIFOCTRL_FTH_SIZE_4              ) || \
                                              ((regval) == SAI_FIFOCTRL_FTH_SIZE_8              ) || \
                                              ((regval) == SAI_FIFOCTRL_FTH_SIZE_12             ) || \
                                              ((regval) == SAI_FIFOCTRL_FTH_SIZE_16             )  \
                                                 )

 /* ===== SAI FIFO_RDAT Register definition ===== */
#define SAI_FIFO_RDAT_DATA_MASK                    BITS(0,31)                                   /*!< SAI FIFO RDAT: DATA Bit Mask */  
#define SAI_FIFO_RDAT_DATA_OFS                     0U                                          /*!< SAI FIFO RDAT: DATA Bit Offset */
#define SAI_FIFO_RDAT_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< SAI FIFO RDAT: DATA Bit Value */  
 
 /* ===== SAI INT_STATUS Register definition ===== */
#define SAI_INT_STATUS_OVRUDR                       BITS(0,1)                
#define SAI_INT_STATUS_OVRUDR_NO                         ((uint32_t)(0) << 0)                                            /*!< NO */
#define SAI_INT_STATUS_OVRUDR_OVERRUN                    ((uint32_t)(1) << 0)                                            /*!< OVERRUN */
#define SAI_INT_STATUS_OVRUDR_UNDERRUN                   ((uint32_t)(2) << 0)                                            /*!< UNDERRUN */
#define SAI_INT_STATUS_OVRUDR_RESERVED                   ((uint32_t)(3) << 0)                                            /*!< RESERVED */

/**
  * \brief Check the SAI int_status ovrudr bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid ovrudr bits.
  * \retval 1 This is a valid ovrudr bits.
  */
#define IS_SAI_INT_STATUS_OVRUDR(regval)                 (\
                                           ((regval) == SAI_INT_STATUS_OVRUDR_NO                  ) || \
                                           ((regval) == SAI_INT_STATUS_OVRUDR_OVERRUN             ) || \
                                           ((regval) == SAI_INT_STATUS_OVRUDR_UNDERRUN            ) || \
                                           ((regval) == SAI_INT_STATUS_OVRUDR_RESERVED            )  \
                                                 )

#define SAI_INT_STATUS_MUTEDET                      BIT(2)                                      /*!< Mute detection interrupt  after enable mask -1'b0:  disable: No MUTE detection on the SD input line  -1'b1:  enable: MUTE value detected on the SD input line (0 value) for a specified number of consecutive audio frame */
#define SAI_INT_STATUS_MUTEDET_DISABLE                   ((uint32_t)(0) << 2)                                            /*!< DISABLE */
#define SAI_INT_STATUS_MUTEDET_ENABLE                    ((uint32_t)(1) << 2)                                            /*!< ENABLE */

/**
  * \brief Check the SAI int_status mutedet bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mutedet bit.
  * \retval 1 This is a valid mutedet bit.
  */
#define IS_SAI_INT_STATUS_MUTEDET(regval)                (\
                                          ((regval) == SAI_INT_STATUS_MUTEDET_DISABLE             ) || \
                                          ((regval) == SAI_INT_STATUS_MUTEDET_ENABLE              )  \
                                                 )

#define SAI_INT_STATUS_WCKCFG                       BIT(3)                                      /*!< Wrong clock configuration flag -1'b0:  disable:Clock configuration is correct  -1'b1:  enable:Clock configuration does not respect the rule concerning the frame length */
#define SAI_INT_STATUS_WCKCFG_DISABLE                    ((uint32_t)(0) << 3)                                            /*!< DISABLE */
#define SAI_INT_STATUS_WCKCFG_ENABLE                     ((uint32_t)(1) << 3)                                            /*!< ENABLE */

/**
  * \brief Check the SAI int_status wckcfg bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wckcfg bit.
  * \retval 1 This is a valid wckcfg bit.
  */
#define IS_SAI_INT_STATUS_WCKCFG(regval)                 (\
                                           ((regval) == SAI_INT_STATUS_WCKCFG_DISABLE             ) || \
                                           ((regval) == SAI_INT_STATUS_WCKCFG_ENABLE              )  \
                                                 )

#define SAI_INT_STATUS_CNRDY                        BIT(4)                                      /*!< Codec not ready interrupt  after enable mask (AC¡¯97) -1'b0:  disable: External AC'97 Codec is ready  -1'b1:  enable: External AC'97 Codec is not ready */
#define SAI_INT_STATUS_CNRDY_DISABLE                     ((uint32_t)(0) << 4)                                            /*!< DISABLE */
#define SAI_INT_STATUS_CNRDY_ENABLE                      ((uint32_t)(1) << 4)                                            /*!< ENABLE */

/**
  * \brief Check the SAI int_status cnrdy bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cnrdy bit.
  * \retval 1 This is a valid cnrdy bit.
  */
#define IS_SAI_INT_STATUS_CNRDY(regval)                  (\
                                            ((regval) == SAI_INT_STATUS_CNRDY_DISABLE             ) || \
                                            ((regval) == SAI_INT_STATUS_CNRDY_ENABLE              )  \
                                                 )

#define SAI_INT_STATUS_AFSDET                       BIT(5)                                      /*!< Anticipated frame synchronization detection interrupt  after enable mask -1'b0:  disable: No error.  -1'b1:  enable: Frame synchronization signal is detected earlier than expected */
#define SAI_INT_STATUS_AFSDET_DISABLE                    ((uint32_t)(0) << 5)                                            /*!< DISABLE */
#define SAI_INT_STATUS_AFSDET_ENABLE                     ((uint32_t)(1) << 5)                                            /*!< ENABLE */

/**
  * \brief Check the SAI int_status afsdet bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid afsdet bit.
  * \retval 1 This is a valid afsdet bit.
  */
#define IS_SAI_INT_STATUS_AFSDET(regval)                 (\
                                           ((regval) == SAI_INT_STATUS_AFSDET_DISABLE             ) || \
                                           ((regval) == SAI_INT_STATUS_AFSDET_ENABLE              )  \
                                                 )

#define SAI_INT_STATUS_LFSDET                       BIT(6)                                      /*!< Late frame synchronization detection -1'b0:  disable: No error.  -1'b1:  enable: Frame synchronization signal is not present at the right time */
#define SAI_INT_STATUS_LFSDET_DISABLE                    ((uint32_t)(0) << 6)                                            /*!< DISABLE */
#define SAI_INT_STATUS_LFSDET_ENABLE                     ((uint32_t)(1) << 6)                                            /*!< ENABLE */

/**
  * \brief Check the SAI int_status lfsdet bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid lfsdet bit.
  * \retval 1 This is a valid lfsdet bit.
  */
#define IS_SAI_INT_STATUS_LFSDET(regval)                 (\
                                           ((regval) == SAI_INT_STATUS_LFSDET_DISABLE             ) || \
                                           ((regval) == SAI_INT_STATUS_LFSDET_ENABLE              )  \
                                                 )

#define SAI_INT_STATUS_FREQ                         BIT(7)                                      /*!< FIFO request interrupt after enable mask -1'b0:  disable: No FIFO request.   -1'b1:  enable:  FIFO request to read or to write the SAI_xDR */
#define SAI_INT_STATUS_FREQ_DISABLE                      ((uint32_t)(0) << 7)                                            /*!< DISABLE */
#define SAI_INT_STATUS_FREQ_ENABLE                       ((uint32_t)(1) << 7)                                            /*!< ENABLE */

/**
  * \brief Check the SAI int_status freq bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid freq bit.
  * \retval 1 This is a valid freq bit.
  */
#define IS_SAI_INT_STATUS_FREQ(regval)                   (\
                                             ((regval) == SAI_INT_STATUS_FREQ_DISABLE             ) || \
                                             ((regval) == SAI_INT_STATUS_FREQ_ENABLE              )  \
                                                 )

#define SAI_INT_STATUS_FLVL                         BITS(8,10)                
#define SAI_INT_STATUS_FLVL_FIFO_EMPTY                   ((uint32_t)(0) << 8)                                            /*!< FIFO_EMPTY */
#define SAI_INT_STATUS_FLVL_LESS_1_4                     ((uint32_t)(1) << 8)                                            /*!< LESS_1_4 */
#define SAI_INT_STATUS_FLVL_OVER_1_4_AND_LESS_1_2             ((uint32_t)(2) << 8)                                            /*!< OVER_1_4_AND_LESS_1_2 */
#define SAI_INT_STATUS_FLVL_OVER_1_2_AND_LESS_3_4             ((uint32_t)(3) << 8)                                            /*!< OVER_1_2_AND_LESS_3_4 */
#define SAI_INT_STATUS_FLVL_OVER_3_4                     ((uint32_t)(4) << 8)                                            /*!< OVER_3_4 */
#define SAI_INT_STATUS_FLVL_FIFO_FULL                    ((uint32_t)(5) << 8)                                            /*!< FIFO_FULL */

/**
  * \brief Check the SAI int_status flvl bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid flvl bits.
  * \retval 1 This is a valid flvl bits.
  */
#define IS_SAI_INT_STATUS_FLVL(regval)                   (\
                                             ((regval) == SAI_INT_STATUS_FLVL_FIFO_EMPTY          ) || \
                                             ((regval) == SAI_INT_STATUS_FLVL_LESS_1_4            ) || \
                                             ((regval) == SAI_INT_STATUS_FLVL_OVER_1_4_AND_LESS_1_2) || \
                                             ((regval) == SAI_INT_STATUS_FLVL_OVER_1_2_AND_LESS_3_4) || \
                                             ((regval) == SAI_INT_STATUS_FLVL_OVER_3_4            ) || \
                                             ((regval) == SAI_INT_STATUS_FLVL_FIFO_FULL           )  \
                                                 )

 /* ===== SAI INTR_ENB Register definition ===== */
#define SAI_INTR_ENB_OVRUDRIE                     BIT(0)                                      /*!< Overrun/underrun interrupt enable -1'b0:  disable: Interrupt is disabled               -1'b1:  enable: Interrupt is enabled */
#define SAI_INTR_ENB_OVRUDRIE_OFS                 0U                                          /*!< SAI INTR ENB: OVRUDRIE Bit Offset */
#define SAI_INTR_ENB_OVRUDRIE_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< SAI INTR ENB: OVRUDRIE Bit Value */  
#define SAI_INTR_ENB_OVRUDRIE_DISABLE                  0x0UL                                            /*!< DISABLE */
#define SAI_INTR_ENB_OVRUDRIE_ENABLE                   BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI intr_enb ovrudrie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ovrudrie bit.
  * \retval 1 This is a valid ovrudrie bit.
  */
#define IS_SAI_INTR_ENB_OVRUDRIE(regval)               (\
                                         ((regval) == SAI_INTR_ENB_OVRUDRIE_DISABLE             ) || \
                                         ((regval) == SAI_INTR_ENB_OVRUDRIE_ENABLE              )  \
                                                 )

#define SAI_INTR_ENB_MUTEDETIE                    BIT(1)                                      /*!< Mute detection interrupt enable -1'b0:  disable: Interrupt is disabled     -1'b1:  enable: Interrupt is enabled */
#define SAI_INTR_ENB_MUTEDETIE_OFS                1U                                          /*!< SAI INTR ENB: MUTEDETIE Bit Offset */
#define SAI_INTR_ENB_MUTEDETIE_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< SAI INTR ENB: MUTEDETIE Bit Value */  
#define SAI_INTR_ENB_MUTEDETIE_DISABLE                 0x0UL                                            /*!< DISABLE */
#define SAI_INTR_ENB_MUTEDETIE_ENABLE                  BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI intr_enb mutedetie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mutedetie bit.
  * \retval 1 This is a valid mutedetie bit.
  */
#define IS_SAI_INTR_ENB_MUTEDETIE(regval)              (\
                                        ((regval) == SAI_INTR_ENB_MUTEDETIE_DISABLE             ) || \
                                        ((regval) == SAI_INTR_ENB_MUTEDETIE_ENABLE              )  \
                                                 )

#define SAI_INTR_ENB_WCKCFGIE                     BIT(2)                                      /*!< Wrong clock configuration interrupt enable -1'b0:  disable:  Interrupt is disabled    -1'b1:  enable:  Interrupt is enabled */
#define SAI_INTR_ENB_WCKCFGIE_OFS                 2U                                          /*!< SAI INTR ENB: WCKCFGIE Bit Offset */
#define SAI_INTR_ENB_WCKCFGIE_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< SAI INTR ENB: WCKCFGIE Bit Value */  
#define SAI_INTR_ENB_WCKCFGIE_DISABLE                  0x0UL                                            /*!< DISABLE */
#define SAI_INTR_ENB_WCKCFGIE_ENABLE                   BIT(2)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI intr_enb wckcfgie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wckcfgie bit.
  * \retval 1 This is a valid wckcfgie bit.
  */
#define IS_SAI_INTR_ENB_WCKCFGIE(regval)               (\
                                         ((regval) == SAI_INTR_ENB_WCKCFGIE_DISABLE             ) || \
                                         ((regval) == SAI_INTR_ENB_WCKCFGIE_ENABLE              )  \
                                                 )

#define SAI_INTR_ENB_CNRDYIE                      BIT(3)                                      /*!< Codec not ready interrupt enable (AC'97) -1'b0:  disable:  Interrupt is disabled    -1'b1:  enable:  Interrupt is enabled */
#define SAI_INTR_ENB_CNRDYIE_OFS                  3U                                          /*!< SAI INTR ENB: CNRDYIE Bit Offset */
#define SAI_INTR_ENB_CNRDYIE_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< SAI INTR ENB: CNRDYIE Bit Value */  
#define SAI_INTR_ENB_CNRDYIE_DISABLE                   0x0UL                                            /*!< DISABLE */
#define SAI_INTR_ENB_CNRDYIE_ENABLE                    BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI intr_enb cnrdyie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cnrdyie bit.
  * \retval 1 This is a valid cnrdyie bit.
  */
#define IS_SAI_INTR_ENB_CNRDYIE(regval)                (\
                                          ((regval) == SAI_INTR_ENB_CNRDYIE_DISABLE             ) || \
                                          ((regval) == SAI_INTR_ENB_CNRDYIE_ENABLE              )  \
                                                 )

#define SAI_INTR_ENB_AFSDETIE                     BIT(4)                                      /*!< Anticipated frame synchronization detection interrupt enable -1'b0:  disable:  Interrupt is disabled      -1'b1:  enable:  Interrupt is enabled */
#define SAI_INTR_ENB_AFSDETIE_OFS                 4U                                          /*!< SAI INTR ENB: AFSDETIE Bit Offset */
#define SAI_INTR_ENB_AFSDETIE_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< SAI INTR ENB: AFSDETIE Bit Value */  
#define SAI_INTR_ENB_AFSDETIE_DISABLE                  0x0UL                                            /*!< DISABLE */
#define SAI_INTR_ENB_AFSDETIE_ENABLE                   BIT(4)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI intr_enb afsdetie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid afsdetie bit.
  * \retval 1 This is a valid afsdetie bit.
  */
#define IS_SAI_INTR_ENB_AFSDETIE(regval)               (\
                                         ((regval) == SAI_INTR_ENB_AFSDETIE_DISABLE             ) || \
                                         ((regval) == SAI_INTR_ENB_AFSDETIE_ENABLE              )  \
                                                 )

#define SAI_INTR_ENB_LFSDETIE                     BIT(5)                                      /*!< Late frame synchronization detection interrupt enable -1'b0:  disable:  Interrupt is disabled    -1'b1:  enable:  Interrupt is enabled */
#define SAI_INTR_ENB_LFSDETIE_OFS                 5U                                          /*!< SAI INTR ENB: LFSDETIE Bit Offset */
#define SAI_INTR_ENB_LFSDETIE_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< SAI INTR ENB: LFSDETIE Bit Value */  
#define SAI_INTR_ENB_LFSDETIE_DISABLE                  0x0UL                                            /*!< DISABLE */
#define SAI_INTR_ENB_LFSDETIE_ENABLE                   BIT(5)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI intr_enb lfsdetie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid lfsdetie bit.
  * \retval 1 This is a valid lfsdetie bit.
  */
#define IS_SAI_INTR_ENB_LFSDETIE(regval)               (\
                                         ((regval) == SAI_INTR_ENB_LFSDETIE_DISABLE             ) || \
                                         ((regval) == SAI_INTR_ENB_LFSDETIE_ENABLE              )  \
                                                 )

#define SAI_INTR_ENB_FREQIE                       BIT(6)                                      /*!< FIFO request interrupt enable -1'b0:  disable:  Interrupt is disabled    -1'b1:  enable:  Interrupt is enabled */
#define SAI_INTR_ENB_FREQIE_OFS                   6U                                          /*!< SAI INTR ENB: FREQIE Bit Offset */
#define SAI_INTR_ENB_FREQIE_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< SAI INTR ENB: FREQIE Bit Value */  
#define SAI_INTR_ENB_FREQIE_DISABLE                    0x0UL                                            /*!< DISABLE */
#define SAI_INTR_ENB_FREQIE_ENABLE                     BIT(6)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI intr_enb freqie bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid freqie bit.
  * \retval 1 This is a valid freqie bit.
  */
#define IS_SAI_INTR_ENB_FREQIE(regval)                 (\
                                           ((regval) == SAI_INTR_ENB_FREQIE_DISABLE             ) || \
                                           ((regval) == SAI_INTR_ENB_FREQIE_ENABLE              )  \
                                                 )

 /* ===== SAI INT_CLR Register definition ===== */
#define SAI_INT_CLR_COVRUDR                      BIT(0)                                      /*!< Clear overrun / underrun Programming this bit to 1 clears the OVRUDR flag. Reading this bit always returns the value 0,because of W1C,  if you send write 1 and read this bit without a break , also will read 1. */
#define SAI_INT_CLR_COVRUDR_OFS                  0U                                          /*!< SAI INT CLR: COVRUDR Bit Offset */
#define SAI_INT_CLR_COVRUDR_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< SAI INT CLR: COVRUDR Bit Value */  
#define SAI_INT_CLR_CMUTEDET                     BIT(1)                                      /*!< Clear Mute detection flag Programming this bit to 1 clears the MUTEDET flag. Reading this bit always returns the value 0. because of W1C, if you send write 1 and read  this bit without a break, also will read 1. */
#define SAI_INT_CLR_CMUTEDET_OFS                 1U                                          /*!< SAI INT CLR: CMUTEDET Bit Offset */
#define SAI_INT_CLR_CMUTEDET_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< SAI INT CLR: CMUTEDET Bit Value */  
#define SAI_INT_CLR_CWCKCFG                      BIT(2)                                      /*!< Clear wrong clock configuration flag.  Programming this bit to 1 clears the WCKCFG flag . This bit is used only when the audio block is set as master (MODE[1] = 0) and NOMCK = 0  Reading this bit always returns the value 0. because of W1C, if you send write 1 and read  this bit without a break, also will read 1 */
#define SAI_INT_CLR_CWCKCFG_OFS                  2U                                          /*!< SAI INT CLR: CWCKCFG Bit Offset */
#define SAI_INT_CLR_CWCKCFG_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< SAI INT CLR: CWCKCFG Bit Value */  
#define SAI_INT_CLR_CCNRDY                       BIT(3)                                      /*!< Clear Codec not ready flag Programming this bit to 1 clears the CNRDY flag. This bit is used only when the AC'97 audio protocol is selected. Reading this bit always returns the value 0. because of W1C, if you send write 1 and read  this bit without a break, also will read 1 */
#define SAI_INT_CLR_CCNRDY_OFS                   3U                                          /*!< SAI INT CLR: CCNRDY Bit Offset */
#define SAI_INT_CLR_CCNRDY_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< SAI INT CLR: CCNRDY Bit Value */  
#define SAI_INT_CLR_CAFSDET                      BIT(4)                                      /*!< Clear anticipated frame synchronization detection flag. Programming this bit to 1 clears the AFSDET flag  It is not used in AC¡¯97 or SPDIF mode.  Reading this bit always returns the value 0. because of W1C, if you send write 1 and read  this bit without a break, also will read 1 */
#define SAI_INT_CLR_CAFSDET_OFS                  4U                                          /*!< SAI INT CLR: CAFSDET Bit Offset */
#define SAI_INT_CLR_CAFSDET_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< SAI INT CLR: CAFSDET Bit Value */  
#define SAI_INT_CLR_CLFSDET                      BIT(5)                                      /*!< Clear late frame synchronization detection flag Programming this bit to 1 clears the LFSDET flag.  This bit is not used in AC'97 or SPDIF mode  Reading this bit always returns the value 0. because of W1C, if you send write 1 and read  this bit without a break, also will read 1 */
#define SAI_INT_CLR_CLFSDET_OFS                  5U                                          /*!< SAI INT CLR: CLFSDET Bit Offset */
#define SAI_INT_CLR_CLFSDET_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< SAI INT CLR: CLFSDET Bit Value */  
 
 /* ===== SAI CKCFG Register definition ===== */
#define SAI_CKCFG_OSR                          BIT(0)                                      /*!< Oversampling ratio for master clock -1'b0:  disable:  Master clock frequency = FFS x 256   -1'b1:  enable:  Master clock frequency = FFS x 512 */
#define SAI_CKCFG_OSR_OFS                      0U                                          /*!< SAI CKCFG: OSR Bit Offset */
#define SAI_CKCFG_OSR_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< SAI CKCFG: OSR Bit Value */  
#define SAI_CKCFG_OSR_DISABLE                       0x0UL                                               /*!< DISABLE */
#define SAI_CKCFG_OSR_ENABLE                        BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI ckcfg osr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid osr bit.
  * \retval 1 This is a valid osr bit.
  */
#define IS_SAI_CKCFG_OSR(regval)                    (\
                                              ((regval) == SAI_CKCFG_OSR_DISABLE             ) || \
                                              ((regval) == SAI_CKCFG_OSR_ENABLE              )  \
                                                 )

#define SAI_CKCFG_NOMCK                        BIT(1)                                      /*!< No divider -1'b0:  disable:Master clock generator is enabled  -1'b1:  enable:Master clock generator is disabled.  The clock divider controlled by MCKDIV can still be used to generate the bit clock. */
#define SAI_CKCFG_NOMCK_OFS                    1U                                          /*!< SAI CKCFG: NOMCK Bit Offset */
#define SAI_CKCFG_NOMCK_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< SAI CKCFG: NOMCK Bit Value */  
#define SAI_CKCFG_NOMCK_DISABLE                     0x0UL                                               /*!< DISABLE */
#define SAI_CKCFG_NOMCK_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the SAI ckcfg nomck bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid nomck bit.
  * \retval 1 This is a valid nomck bit.
  */
#define IS_SAI_CKCFG_NOMCK(regval)                  (\
                                            ((regval) == SAI_CKCFG_NOMCK_DISABLE             ) || \
                                            ((regval) == SAI_CKCFG_NOMCK_ENABLE              )  \
                                                 )

#define SAI_CKCFG_MCKDIV_MASK                  BITS(2,7)                                   /*!< SAI CKCFG: MCKDIV Bit Mask */  
#define SAI_CKCFG_MCKDIV_OFS                   2U                                          /*!< SAI CKCFG: MCKDIV Bit Offset */
#define SAI_CKCFG_MCKDIV(regval)               (BITS(2,7) & ((uint32_t)(regval) << 2))        /*!< SAI CKCFG: MCKDIV Bit Value */  
 
 /* ===== SAI MSK Register definition ===== */
#define SAI_MSK_OVRUDRINTMSK                 BITS(0,1)                
#define SAI_MSK_MUTEDETINTMSK                BIT(2)                                      /*!< Mute detection interrupt  after enable mask */
#define SAI_MSK_WCKCFGINTMSK                 BIT(3)                                      /*!< Wrong clock configuration interrupt  after enable mask */
#define SAI_MSK_CNRDYINTMSK                  BIT(4)                                      /*!< Codec not ready interrupt  after enable mask (AC¡¯97) */
#define SAI_MSK_AFSDETINTMSK                 BIT(5)                                      /*!< Anticipated frame synchronization detection interrupt  after enable mask */
#define SAI_MSK_LFSDETINTMSK                 BIT(6)                                      /*!< Late frame synchronization detection interrupt  after enable mask */
#define SAI_MSK_FREQINTMSK                   BIT(7)                                      /*!< FIFO request interrupt after enable mask */
 
 /* ===== SAI IP_VER Register definition ===== */
#define SAI_IP_VER_MICRO                        BITS(0,7)                
#define SAI_IP_VER_MINOR                        BITS(8,15)                
#define SAI_IP_VER_MAJOR                        BITS(16,23)                
 
 /* ===== SAI GIT_VER Register definition ===== */
#define SAI_GIT_VER_GIT_VER                      BITS(0,31)                
 
 /* ===== SAI VPP_CFG Register definition ===== */
#define SAI_VPP_CFG_HAS_IIR                      BIT(0)                                      /*!< For iir support of pdm cfg */

void SAI_Init(SAI_TypeDef *SAIx,SAI_InitTypeDef *SAI_InitStruct,SAI_FrameInitTypeDef *SAI_FrameInitStruct,SAI_SlotInitTypeDef *SAI_SlotInitStruct);
void SAI_ClockInit(SAI_TypeDef *SAIx,SAI_ClockInitTypeDef *SAI_ClockInitStruct);
void SAI_ClockConfig(SAI_TypeDef *SAIx, ControlStatus Status);
void SAI_Config(SAI_TypeDef *SAIx, ControlStatus Status);
void SAI_ITConfig(SAI_TypeDef *SAIx, uint32_t SAI_IE, ControlStatus Status);
FlagStatus SAI_GetITStatus(SAI_TypeDef *SAIx, uint32_t SAI_IT);
FlagStatus SAI_GetFlag(SAI_TypeDef *SAIx, uint32_t SAI_FLAG);
void SAI_ClearITStatus(SAI_TypeDef *SAIx, uint32_t SAI_CLR);
void SAI_SendData(SAI_TypeDef *SAIx, uint32_t Data);
uint32_t SAI_ReceiveData(SAI_TypeDef *SAIx);

#ifdef __cplusplus
}
#endif

#endif
/* _NS_SAI_H */
