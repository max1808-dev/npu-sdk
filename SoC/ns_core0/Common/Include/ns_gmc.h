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

#ifndef _NS_GMC_H_
#define _NS_GMC_H_
/*!
 * \file     ns_gmc.h
 * \brief    This file contains all the functions prototypes for the GMC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"

/** 
  * @brief  GMC NORSRAM Configuration Structure definition
  */
typedef struct
{
    uint32_t NSBank;                       /*!< Specifies the NORSRAM memory device that will be used. */

    uint32_t DataAddressMux;               /*!< Specifies whether the address and data values are
                                                multiplexed on the data bus or not. */

    uint32_t MemoryType;                   /*!< Specifies the type of external memory attached to
                                                the corresponding memory device. */
    uint32_t MemoryBKEN;                   /*!< Specifies the type of external memory attached to
                                                the corresponding memory device. */

    uint32_t MODEXMC;                      /*!<IF enable Mode_exmc,the bit should be set>*/
    uint32_t MemoryDataWidth;              /*!< Specifies the external memory device width. */
    uint32_t FlashAccess;                   /*!< Flash access enable */       
                                                
    uint32_t BMAP;                          /*!< these bits allow different remap or swap of the GMC */                                                           

    uint32_t BurstAccessMode;              /*!< Enables or disables the burst access mode for Flash memory,
                                                valid only with synchronous burst Flash memories. */
    uint32_t WaitSignalPolarity;           /*!< Specifies the wait signal polarity, valid only when accessing
                                                the Flash memory in burst mode. */
    uint32_t Free;                           /*!<if enable mode_free ,the bit should be set> */
    
    uint32_t WaitSignalActive;             /*!< Specifies if the wait signal is asserted by the memory one
                                                clock cycle before the wait state or during the wait state,
                                                valid only when accessing memories in burst mode. */

    uint32_t WriteOperation;               /*!< Enables or disables the write operation in the selected device by the GMC. */

    uint32_t WaitSignal;                   /*!< Enables or disables the wait state insertion via wait
                                                signal, valid for Flash memory access in burst mode. */

    uint32_t ExtendedMode;                 /*!< Enables or disables the extended mode. */

    uint32_t CPSIZE;                        /*!< CRAM Page Size the bits is defined to avoid cross the address boundaries between pages */

    uint32_t AsynchronousWait;             /*!< Enables or disables wait signal during asynchronous transfers,
                                                valid only with asynchronous Flash memories. */

    uint32_t WriteBurst;                   /*!< Enables or disables the write burst operation. */

    uint32_t ContinuousClock;              /*!< Enables or disables the GMC clock output to external memory devices.
                                                This parameter is only enabled through the GMC_BCR1 register, and don't care 
                                                through GMC_BCR2..4 registers. */

    uint32_t WriteFifo;                    /*!< Enables or disables the write FIFO used by the GMC controller.
                                                This parameter is only enabled through the GMC_BCR1 register, and don't care 
                                                through GMC_BCR2..4 registers. */

    uint32_t PageSize;                     /*!< Specifies the memory page size.  */
	  uint32_t SignalExtend;                 /*!< Specifies the signal value extension function.  */
} GMC_NORSRAM_InitTypeDef;

/** 
  * @brief  GMC NORSRAM Timing parameters structure definition  
  */
typedef struct
{
    uint32_t AddressSetupTime;             /*!< Defines the number of HCLK cycles to configure
                                                the duration of the address setup time. 
                                                This parameter can be a value between Min_Data = 0 and Max_Data = 15.
                                                @note This parameter is not used with synchronous NOR Flash memories.      */

    uint32_t AddressHoldTime;              /*!< Defines the number of HCLK cycles to configure
                                                the duration of the address hold time.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 15. 
                                                @note This parameter is not used with synchronous NOR Flash memories.      */

    uint32_t DataSetupTime;                /*!< Defines the number of HCLK cycles to configure
                                                the duration of the data setup time.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 255.
                                                @note This parameter is used for SRAMs, ROMs and asynchronous multiplexed 
                                                NOR Flash memories.                                                        */

    uint32_t BusTurnAroundDuration;        /*!< Defines the number of HCLK cycles to configure
                                                the duration of the bus turnaround.
                                                This parameter can be a value between Min_Data = 0 and Max_Data = 15.
                                                @note This parameter is only used for multiplexed NOR Flash memories.      */

    uint32_t CLKDivision;                  /*!< Defines the period of CLK clock output signal, expressed in number of 
                                                HCLK cycles. This parameter can be a value between Min_Data = 2 and Max_Data = 16.
                                                @note This parameter is not used for asynchronous NOR Flash, SRAM or ROM 
                                                accesses.                                                                  */

    uint32_t DataLatency;                  /*!< Defines the number of memory clock cycles to issue
                                               to the memory before getting the first data.
                                                The parameter value depends on the memory type as shown below:
                                                - It must be set to 0 in case of a CRAM
                                                - It is don't care in asynchronous NOR, SRAM or ROM accesses
                                                - It may assume a value between Min_Data = 2 and Max_Data = 17 in NOR Flash memories
                                                with synchronous burst mode enable                                         */

    uint32_t AccessMode;                   /*!< Specifies the asynchronous access mode. */
    uint32_t EarlyTime;                    /*!< Specifies the the bus clock cycles between the rising edge of NWE and the rising edge of NE
                                                in asynchronous mode.                                                      */
} GMC_NORSRAM_TimingTypeDef;

/**
  * @brief  GMC SDRAM Configuration Structure definition
  */
typedef struct
{
    uint32_t SDBank;                      /*!< Specifies the SDRAM memory device that will be used. */

    uint32_t ColumnBitsNumber;            /*!< Defines the number of bits of column address. */

    uint32_t RowBitsNumber;               /*!< Defines the number of bits of column address. */

    uint32_t MemoryDataWidth;             /*!< Defines the memory device width. */

    uint32_t InternalBankNumber;          /*!< Defines the number of the device's internal banks. */

    uint32_t CASLatency;                  /*!< Defines the SDRAM CAS latency in number of memory clock cycles. */

    uint32_t WriteAccess;             /*!< Enables the SDRAM device to be accessed in write mode. */

    uint32_t SDClockPeriod;               /*!< Define the SDRAM Clock Period for both SDRAM devices and they allow
                                            to disable the clock before changing frequency. */

} GMC_SDRAM_InitTypeDef;

/** 
  * @brief GMC SDRAM Timing parameters structure definition
  */
typedef struct
{
    uint32_t LoadToActiveDelay;            /*!< Defines the delay between a Load Mode Register command and 
                                                an active or Refresh command in number of memory clock cycles.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16  */

    uint32_t ExitSelfRefreshDelay;         /*!< Defines the delay from releasing the self refresh command to 
                                                issuing the Activate command in number of memory clock cycles.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16  */

    uint32_t SelfRefreshTime;              /*!< Defines the minimum Self Refresh period in number of memory clock 
                                                cycles.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16  */

    uint32_t RowCycleDelay;                /*!< Defines the delay between the Refresh command and the Activate command
                                                and the delay between two consecutive Refresh commands in number of 
                                                memory clock cycles.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16  */

    uint32_t WriteRecoveryTime;            /*!< Defines the Write recovery Time in number of memory clock cycles.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16  */

    uint32_t RowPrechargeDelay;            /*!< Defines the delay between a Precharge Command and an other command 
                                                in number of memory clock cycles.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16  */

    uint32_t RCDDelay;                     /*!< Defines the delay between the Activate Command and a Read/Write 
                                                command in number of memory clock cycles.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16  */ 

    uint32_t CKEAssertAfterTime;           /*!< Defines the delay after CKE assert */
} GMC_SDRAM_TimingTypeDef;

/**
  * @brief SDRAM command parameters structure definition
  */
typedef struct
{
    uint32_t CommandMode;                  /*!< Defines the command issued to the SDRAM device. */

    uint32_t CommandTarget;                /*!< Defines which device (1 or 2) the command will be issued to.  */

    uint32_t AutoRefreshNumber;            /*!< Defines the number of consecutive auto refresh command issued
                                                in auto refresh mode.
                                                This parameter can be a value between Min_Data = 1 and Max_Data = 16   */
    uint32_t ModeRegisterDefinition;       /*!< Defines the SDRAM Mode register content                                */
} GMC_SDRAM_CommandTypeDef;

/**
  * @brief SDRAM MISC structure definition
  */
typedef struct
{
    uint32_t MapMode;                      /*!< Defines the SDRAM address mapper mode.                                 */

    uint32_t PowerDownTime;                /*!< Defines the clocks of the command channel being idle, the
                                                sdram controller automatically puts the SDRAM into power-down.         */

    uint32_t AutoRefreshBeforeTime;        /*!< Defines the clocks of the internal auto-refresh request assert, 
                                                the request for sdram bus need to be transmitted to flash controller   */
} GMC_SDRAM_MISCTypeDef;

/* BASE ADDR */
#define GMC_SDRAM1_BASE                      ((uint32_t)(GMC0_MEM_BASE))                /*!< Defines the SDRAM BANK0 base address */
#define GMC_NOR_SRAM_BANK1_BASE              ((uint32_t)(GMC0_MEM_BASE + 0x00000000))  /*!< Defines the NOR/SRAM BANK1 base address */
#define GMC_NOR_SRAM_BANK2_BASE              ((uint32_t)(GMC0_MEM_BASE + 0x04000000))  /*!< Defines the NOR/SRAM BANK2 base address */
#define GMC_NOR_SRAM_BANK3_BASE              ((uint32_t)(GMC0_MEM_BASE + 0x08000000))  /*!< Defines the NOR/SRAM BANK3 base address */
#define GMC_NOR_SRAM_BANK4_BASE              ((uint32_t)(GMC0_MEM_BASE + 0x0c000000))  /*!< Defines the NOR/SRAM BANK4 base address */

/* GMC NOR/SRAM BANK */
#define GMC_NORSRAM_BANK1                       ((uint32_t)0x00000001U)    /*!< Select NOR/SRAM BANK1 */
#define GMC_NORSRAM_BANK2                       ((uint32_t)0x00000002U)    /*!< Select NOR/SRAM BANK2 */
#define GMC_NORSRAM_BANK3                       ((uint32_t)0x00000003U)    /*!< Select NOR/SRAM BANK3 */
#define GMC_NORSRAM_BANK4                       ((uint32_t)0x00000004U)    /*!< Select NOR/SRAM BANK4 */

#define GMC_BCR0_OFFSET                                               0x0 /*!< SRAM/NOR-Flash Chip-select Control Registers For Bank 0 (GMC_BCR0) */
#define GMC_BCR1_OFFSET                                               0x8 /*!< SRAM/NOR-Flash Chip-select Control Registers For Bank 1 (GMC_BCR1) */
#define GMC_BCR2_OFFSET                                               0x10 /*!< SRAM/NOR-Flash Chip-select Control Registers For Bank 2 (GMC_BCR2) */
#define GMC_BCR3_OFFSET                                               0x18 /*!< SRAM/NOR-Flash Chip-select Control Registers For Bank 3 (GMC_BCR3) */
#define GMC_BTR0_OFFSET                                               0x4 /*!< SRAM/NOR-Flash Chip-select Timing Registers For Bank 0 (GMC_BTR0) */
#define GMC_BTRPRE0_OFFSET                                            0x20 /*!< SRAM/NOR-Flash Data Setup Time Preset Register For bank 0 (GMC_BTRPRE0) */
#define GMC_BTR1_OFFSET                                               0xc /*!< SRAM/NOR-Flash Chip-select Timing Registers For Bank 1 (GMC_BTR1) */
#define GMC_BTRPRE1_OFFSET                                            0x28 /*!< SRAM/NOR-Flash Data Setup Time Preset Register For bank 1 (GMC_BTRPRE1) */
#define GMC_BTR2_OFFSET                                               0x14 /*!< SRAM/NOR-Flash Chip-select Timing Registers For Bank 2 (GMC_BTR2) */
#define GMC_BTRPRE2_OFFSET                                            0x30 /*!< SRAM/NOR-Flash Data Setup Time Preset Register For bank 2 (GMC_BTRPRE2) */
#define GMC_BTR3_OFFSET                                               0x1c /*!< SRAM/NOR-Flash Chip-select Timing Registers For Bank 3 (GMC_BTR3) */
#define GMC_BTRPRE3_OFFSET                                            0x38 /*!< SRAM/NOR-Flash Data Setup Time Preset Register For bank 3 (GMC_BTRPRE3) */
#define GMC_BWTR0_OFFSET                                              0x24 /*!< SRAM/NOR-Flash Write Timing Registers For Bank 0 (GMC_BWTR0) */
#define GMC_BWTR1_OFFSET                                              0x2c /*!< SRAM/NOR-Flash Write Timing Registers For Bank 1 (GMC_BWTR1) */
#define GMC_BWTR2_OFFSET                                              0x34 /*!< SRAM/NOR-Flash Write Timing Registers For Bank 2 (GMC_BWTR2) */
#define GMC_BWTR3_OFFSET                                              0x3c /*!< SRAM/NOR-Flash Write Timing Registers For Bank 3 (GMC_BWTR3) */
#define GMC_BTO_OFFSET                                                0x50 /*!< SRAM/NOR-Flash Time Out For bank0~3 (GMC_BTO) */
#define GMC_SDCR0_OFFSET                                              0x60 /*!< SDRAM Control Register(GMC_SDCR0) */
#define GMC_SDTR0_OFFSET                                              0x68 /*!< SDRAM Timing Register(GMC_SDTR0) */
#define GMC_SDCMR_OFFSET                                              0x70 /*!< SDRAM Command Mode Register(GMC_SDCMR) */
#define GMC_SDEN_OFFSET                                               0x74 /*!< SDRAM Enable Register(GMC_SDEN) */
#define GMC_SDRTR_OFFSET                                              0x78 /*!< SDRAM Refresh Timer Control Register(GMC_SDRTR) */
#define GMC_SDSR_OFFSET                                               0x7c /*!< SDRAM Status Register(GMC_SDSR) */
#define GMC_MISC_OFFSET                                               0x80 /*!< SDRAM Misc Register(GMC_MISC) */
#define GMC_VER_OFFSET                                                0x84 /*!< GMC Version Register(GMCVER) */

 /* ===== GMC BCR0 Register definition ===== */
#define GMC_BCR0_MBKEN                        BIT(0)                                      /*!< Memory bank enable bit - 1'b0: disable: Corresponding memory bank is disabled - 1'b1: enable: Corresponding memory bank is enabled */
#define GMC_BCR0_MBKEN_OFS                    0U                                          /*!< GMC BCR0: MBKEN Bit Offset */
#define GMC_BCR0_MBKEN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< GMC BCR0: MBKEN Bit Value */  
#define GMC_BCR0_MBKEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_MBKEN_ENABLE                      BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 mbken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mbken bit.
  * \retval 1 This is a valid mbken bit.
  */
#define IS_GMC_BCR0_MBKEN(regval)                  (\
                                            ((regval) == GMC_BCR0_MBKEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR0_MBKEN_ENABLE              )  \
                                                 )

#define GMC_BCR0_MUXEN                        BIT(1)                                      /*!< Address/data multiplexing enable bit - 1'b0: disable: Address/Data non-multiplexed - 1'b1: enable: Address/Data multiplexed */
#define GMC_BCR0_MUXEN_OFS                    1U                                          /*!< GMC BCR0: MUXEN Bit Offset */
#define GMC_BCR0_MUXEN_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< GMC BCR0: MUXEN Bit Value */  
#define GMC_BCR0_MUXEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_MUXEN_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 muxen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid muxen bit.
  * \retval 1 This is a valid muxen bit.
  */
#define IS_GMC_BCR0_MUXEN(regval)                  (\
                                            ((regval) == GMC_BCR0_MUXEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR0_MUXEN_ENABLE              )  \
                                                 )

#define GMC_BCR0_MTYP_MASK                    BITS(2,3)                                   /*!< GMC BCR0: MTYP Bit Mask */  
#define GMC_BCR0_MTYP_OFS                     2U                                          /*!< GMC BCR0: MTYP Bit Offset */
#define GMC_BCR0_MTYP(regval)                 (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< GMC BCR0: MTYP Bit Value */  
#define GMC_BCR0_MTYP_SRAM                         GMC_BCR0_MTYP(0)                                                  /*!< SRAM */
#define GMC_BCR0_MTYP_PSRAM                        GMC_BCR0_MTYP(1)                                                  /*!< PSRAM */
#define GMC_BCR0_MTYP_NOR_FLASH                    GMC_BCR0_MTYP(2)                                                  /*!< NOR_FLASH */

/**
  * \brief Check the GMC bcr0 mtyp bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mtyp bits.
  * \retval 1 This is a valid mtyp bits.
  */
#define IS_GMC_BCR0_MTYP(regval)                   (\
                                             ((regval) == GMC_BCR0_MTYP_SRAM                ) || \
                                             ((regval) == GMC_BCR0_MTYP_PSRAM               ) || \
                                             ((regval) == GMC_BCR0_MTYP_NOR_FLASH           )  \
                                                 )

#define GMC_BCR0_MWID_MASK                    BITS(4,5)                                   /*!< GMC BCR0: MWID Bit Mask */  
#define GMC_BCR0_MWID_OFS                     4U                                          /*!< GMC BCR0: MWID Bit Offset */
#define GMC_BCR0_MWID(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< GMC BCR0: MWID Bit Value */  
#define GMC_BCR0_MWID_8BITS                        GMC_BCR0_MWID(0)                                                  /*!< 8BITS */
#define GMC_BCR0_MWID_16BITS                       GMC_BCR0_MWID(1)                                                  /*!< 16BITS */
#define GMC_BCR0_MWID_32BITS                       GMC_BCR0_MWID(2)                                                  /*!< 32BITS */

/**
  * \brief Check the GMC bcr0 mwid bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mwid bits.
  * \retval 1 This is a valid mwid bits.
  */
#define IS_GMC_BCR0_MWID(regval)                   (\
                                             ((regval) == GMC_BCR0_MWID_8BITS               ) || \
                                             ((regval) == GMC_BCR0_MWID_16BITS              ) || \
                                             ((regval) == GMC_BCR0_MWID_32BITS              )  \
                                                 )

#define GMC_BCR0_FACCEN                       BIT(6)                                      /*!< Flash access enable - 1'b0: disable: Corresponding NOR Flash memory access is disabled - 1'b1: enable: Corresponding NOR Flash memory access is enabled */
#define GMC_BCR0_FACCEN_OFS                   6U                                          /*!< GMC BCR0: FACCEN Bit Offset */
#define GMC_BCR0_FACCEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< GMC BCR0: FACCEN Bit Value */  
#define GMC_BCR0_FACCEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_FACCEN_ENABLE                     BIT(6)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 faccen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid faccen bit.
  * \retval 1 This is a valid faccen bit.
  */
#define IS_GMC_BCR0_FACCEN(regval)                 (\
                                           ((regval) == GMC_BCR0_FACCEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR0_FACCEN_ENABLE              )  \
                                                 )

#define GMC_BCR0_MODEXMC                      BIT(7)                                      /*!< If enable Mode_exmc, the bit should be set. - 1'b0: disable: EXMC mode is disabled - 1'b1: enable: EXMC mode is enabled */
#define GMC_BCR0_MODEXMC_OFS                  7U                                          /*!< GMC BCR0: MODEXMC Bit Offset */
#define GMC_BCR0_MODEXMC_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< GMC BCR0: MODEXMC Bit Value */  
#define GMC_BCR0_MODEXMC_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_MODEXMC_ENABLE                    BIT(7)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 modexmc bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid modexmc bit.
  * \retval 1 This is a valid modexmc bit.
  */
#define IS_GMC_BCR0_MODEXMC(regval)                (\
                                          ((regval) == GMC_BCR0_MODEXMC_DISABLE             ) || \
                                          ((regval) == GMC_BCR0_MODEXMC_ENABLE              )  \
                                                 )

#define GMC_BCR0_BURSTEN                      BIT(8)                                      /*!< Burst enable bit - 1'b0: disable: Burst mode disabled - 1'b1: enable: Burst mode enabled */
#define GMC_BCR0_BURSTEN_OFS                  8U                                          /*!< GMC BCR0: BURSTEN Bit Offset */
#define GMC_BCR0_BURSTEN_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< GMC BCR0: BURSTEN Bit Value */  
#define GMC_BCR0_BURSTEN_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_BURSTEN_ENABLE                    BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 bursten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bursten bit.
  * \retval 1 This is a valid bursten bit.
  */
#define IS_GMC_BCR0_BURSTEN(regval)                (\
                                          ((regval) == GMC_BCR0_BURSTEN_DISABLE             ) || \
                                          ((regval) == GMC_BCR0_BURSTEN_ENABLE              )  \
                                                 )

#define GMC_BCR0_WAITPOL                      BIT(9)                                      /*!< Wait signal polarity bit - 1'b0: active-low:  NWAIT active low - 1'b1: active-high: NWAIT active low */
#define GMC_BCR0_WAITPOL_OFS                  9U                                          /*!< GMC BCR0: WAITPOL Bit Offset */
#define GMC_BCR0_WAITPOL_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< GMC BCR0: WAITPOL Bit Value */  
#define GMC_BCR0_WAITPOL_ACTIVE_LOW                0x0UL                                                /*!< ACTIVE_LOW */
#define GMC_BCR0_WAITPOL_ACTIVE_HIGH               BIT(9)                                                   /*!< ACTIVE_HIGH */

/**
  * \brief Check the GMC bcr0 waitpol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitpol bit.
  * \retval 1 This is a valid waitpol bit.
  */
#define IS_GMC_BCR0_WAITPOL(regval)                (\
                                          ((regval) == GMC_BCR0_WAITPOL_ACTIVE_LOW          ) || \
                                          ((regval) == GMC_BCR0_WAITPOL_ACTIVE_HIGH         )  \
                                                 )

#define GMC_BCR0_FREE                         BIT(10)                                      /*!< If enable Mode_free, the bit should be set. - 1'b0: disable: FREE mode is disabled - 1'b1: enable: FREE mode is enabled */
#define GMC_BCR0_FREE_OFS                     10U                                          /*!< GMC BCR0: FREE Bit Offset */
#define GMC_BCR0_FREE_VAL(regval)                 (BIT(10) & ((uint32_t)(regval) << 10))        /*!< GMC BCR0: FREE Bit Value */  
#define GMC_BCR0_FREE_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_FREE_ENABLE                       BIT(10)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 free bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid free bit.
  * \retval 1 This is a valid free bit.
  */
#define IS_GMC_BCR0_FREE(regval)                   (\
                                             ((regval) == GMC_BCR0_FREE_DISABLE             ) || \
                                             ((regval) == GMC_BCR0_FREE_ENABLE              )  \
                                                 )

#define GMC_BCR0_WAITCFG                      BIT(11)                                      /*!< Wait timing configuration - 1'b0: before-ws: NWAIT signal is active one data cycle before wait state - 1'b1: during-ws: NWAIT signal is active during wait state */
#define GMC_BCR0_WAITCFG_OFS                  11U                                          /*!< GMC BCR0: WAITCFG Bit Offset */
#define GMC_BCR0_WAITCFG_VAL(regval)              (BIT(11) & ((uint32_t)(regval) << 11))        /*!< GMC BCR0: WAITCFG Bit Value */  
#define GMC_BCR0_WAITCFG_BEFORE_WS                 0x0UL                                                /*!< BEFORE_WS */
#define GMC_BCR0_WAITCFG_DURING_WS                 BIT(11)                                                  /*!< DURING_WS */

/**
  * \brief Check the GMC bcr0 waitcfg bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitcfg bit.
  * \retval 1 This is a valid waitcfg bit.
  */
#define IS_GMC_BCR0_WAITCFG(regval)                (\
                                          ((regval) == GMC_BCR0_WAITCFG_BEFORE_WS           ) || \
                                          ((regval) == GMC_BCR0_WAITCFG_DURING_WS           )  \
                                                 )

#define GMC_BCR0_WREN                         BIT(12)                                      /*!< Write enable bit - 1'b0: disable: Write operations are disabled in the bank by the GMC - 1'b1: enable: Write operations are enabled in the bank by the GMC */
#define GMC_BCR0_WREN_OFS                     12U                                          /*!< GMC BCR0: WREN Bit Offset */
#define GMC_BCR0_WREN_VAL(regval)                 (BIT(12) & ((uint32_t)(regval) << 12))        /*!< GMC BCR0: WREN Bit Value */  
#define GMC_BCR0_WREN_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_WREN_ENABLE                       BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 wren bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wren bit.
  * \retval 1 This is a valid wren bit.
  */
#define IS_GMC_BCR0_WREN(regval)                   (\
                                             ((regval) == GMC_BCR0_WREN_DISABLE             ) || \
                                             ((regval) == GMC_BCR0_WREN_ENABLE              )  \
                                                 )

#define GMC_BCR0_WAITEN                       BIT(13)                                      /*!< Wait enable bit - 1'b0: disable: NWAIT signal is disabled - 1'b1: enable: NWAIT signal is enabled */
#define GMC_BCR0_WAITEN_OFS                   13U                                          /*!< GMC BCR0: WAITEN Bit Offset */
#define GMC_BCR0_WAITEN_VAL(regval)               (BIT(13) & ((uint32_t)(regval) << 13))        /*!< GMC BCR0: WAITEN Bit Value */  
#define GMC_BCR0_WAITEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_WAITEN_ENABLE                     BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 waiten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waiten bit.
  * \retval 1 This is a valid waiten bit.
  */
#define IS_GMC_BCR0_WAITEN(regval)                 (\
                                           ((regval) == GMC_BCR0_WAITEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR0_WAITEN_ENABLE              )  \
                                                 )

#define GMC_BCR0_EXTMOD                       BIT(14)                                      /*!< Extended mode enable - 1'b0: disable: values inside GMC_BWTR register are not taken into account - 1'b1: enable: values inside GMC_BWTR register are taken into account */
#define GMC_BCR0_EXTMOD_OFS                   14U                                          /*!< GMC BCR0: EXTMOD Bit Offset */
#define GMC_BCR0_EXTMOD_VAL(regval)               (BIT(14) & ((uint32_t)(regval) << 14))        /*!< GMC BCR0: EXTMOD Bit Value */  
#define GMC_BCR0_EXTMOD_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_EXTMOD_ENABLE                     BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 extmod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid extmod bit.
  * \retval 1 This is a valid extmod bit.
  */
#define IS_GMC_BCR0_EXTMOD(regval)                 (\
                                           ((regval) == GMC_BCR0_EXTMOD_DISABLE             ) || \
                                           ((regval) == GMC_BCR0_EXTMOD_ENABLE              )  \
                                                 )

#define GMC_BCR0_ASYNCWAIT                    BIT(15)                                      /*!< Wait signal during asynchronous transfers - 1'b0: disable: NWAIT signal is not taken in to account when running an asynchronous protocol - 1'b1: enable: NWAIT signal is taken in to account when running an asynchronous protocol */
#define GMC_BCR0_ASYNCWAIT_OFS                15U                                          /*!< GMC BCR0: ASYNCWAIT Bit Offset */
#define GMC_BCR0_ASYNCWAIT_VAL(regval)            (BIT(15) & ((uint32_t)(regval) << 15))        /*!< GMC BCR0: ASYNCWAIT Bit Value */  
#define GMC_BCR0_ASYNCWAIT_DISABLE                 0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_ASYNCWAIT_ENABLE                  BIT(15)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 asyncwait bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid asyncwait bit.
  * \retval 1 This is a valid asyncwait bit.
  */
#define IS_GMC_BCR0_ASYNCWAIT(regval)              (\
                                        ((regval) == GMC_BCR0_ASYNCWAIT_DISABLE             ) || \
                                        ((regval) == GMC_BCR0_ASYNCWAIT_ENABLE              )  \
                                                 )

#define GMC_BCR0_CPSIZE_MASK                  BITS(16,18)                                   /*!< GMC BCR0: CPSIZE Bit Mask */  
#define GMC_BCR0_CPSIZE_OFS                   16U                                          /*!< GMC BCR0: CPSIZE Bit Offset */
#define GMC_BCR0_CPSIZE(regval)               (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< GMC BCR0: CPSIZE Bit Value */  
#define GMC_BCR0_CPSIZE_NO_SPLIT                   GMC_BCR0_CPSIZE(0)                                                  /*!< NO_SPLIT */
#define GMC_BCR0_CPSIZE_128BYTES                   GMC_BCR0_CPSIZE(1)                                                  /*!< 128BYTES */
#define GMC_BCR0_CPSIZE_256BYTES                   GMC_BCR0_CPSIZE(2)                                                  /*!< 256BYTES */
#define GMC_BCR0_CPSIZE_1024BYTES                  GMC_BCR0_CPSIZE(4)                                                  /*!< 1024BYTES */

/**
  * \brief Check the GMC bcr0 cpsize bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid cpsize bits.
  * \retval 1 This is a valid cpsize bits.
  */
#define IS_GMC_BCR0_CPSIZE(regval)                 (\
                                           ((regval) == GMC_BCR0_CPSIZE_NO_SPLIT            ) || \
                                           ((regval) == GMC_BCR0_CPSIZE_128BYTES            ) || \
                                           ((regval) == GMC_BCR0_CPSIZE_256BYTES            ) || \
                                           ((regval) == GMC_BCR0_CPSIZE_1024BYTES           )  \
                                                 )

#define GMC_BCR0_CBURSTRW                     BIT(19)                                      /*!< Write burst enable - 1'b0: disable: Write operations are always performed in Asynchronous mode - 1'b1: enable: Write operations are performed in Synchronous mode. */
#define GMC_BCR0_CBURSTRW_OFS                 19U                                          /*!< GMC BCR0: CBURSTRW Bit Offset */
#define GMC_BCR0_CBURSTRW_VAL(regval)             (BIT(19) & ((uint32_t)(regval) << 19))        /*!< GMC BCR0: CBURSTRW Bit Value */  
#define GMC_BCR0_CBURSTRW_DISABLE                  0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_CBURSTRW_ENABLE                   BIT(19)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 cburstrw bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cburstrw bit.
  * \retval 1 This is a valid cburstrw bit.
  */
#define IS_GMC_BCR0_CBURSTRW(regval)               (\
                                         ((regval) == GMC_BCR0_CBURSTRW_DISABLE             ) || \
                                         ((regval) == GMC_BCR0_CBURSTRW_ENABLE              )  \
                                                 )

#define GMC_BCR0_CCLKEN                       BIT(20)                                      /*!< Continuous Clock Enable - 1'b0: disable: The GMC_CLK is only generated during the synchronous memory access - 1'b1: enable: The GMC_CLK is generated continuously during asynchronous and synchronous access. */
#define GMC_BCR0_CCLKEN_OFS                   20U                                          /*!< GMC BCR0: CCLKEN Bit Offset */
#define GMC_BCR0_CCLKEN_VAL(regval)               (BIT(20) & ((uint32_t)(regval) << 20))        /*!< GMC BCR0: CCLKEN Bit Value */  
#define GMC_BCR0_CCLKEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_CCLKEN_ENABLE                     BIT(20)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 cclken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cclken bit.
  * \retval 1 This is a valid cclken bit.
  */
#define IS_GMC_BCR0_CCLKEN(regval)                 (\
                                           ((regval) == GMC_BCR0_CCLKEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR0_CCLKEN_ENABLE              )  \
                                                 )

#define GMC_BCR0_WFDIS                        BIT(21)                                      /*!< Write FIFO Disable - 1'b0: false: Write FIFO enabled - 1'b1: true: Write FIFO disabled */
#define GMC_BCR0_WFDIS_OFS                    21U                                          /*!< GMC BCR0: WFDIS Bit Offset */
#define GMC_BCR0_WFDIS_VAL(regval)                (BIT(21) & ((uint32_t)(regval) << 21))        /*!< GMC BCR0: WFDIS Bit Value */  
#define GMC_BCR0_WFDIS_FALSE                       0x0UL                                                /*!< FALSE */
#define GMC_BCR0_WFDIS_TRUE                        BIT(21)                                                  /*!< TRUE */

/**
  * \brief Check the GMC bcr0 wfdis bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wfdis bit.
  * \retval 1 This is a valid wfdis bit.
  */
#define IS_GMC_BCR0_WFDIS(regval)                  (\
                                            ((regval) == GMC_BCR0_WFDIS_FALSE               ) || \
                                            ((regval) == GMC_BCR0_WFDIS_TRUE                )  \
                                                 )

#define GMC_BCR0_BMAP_MASK                    BITS(22,23)                                   /*!< GMC BCR0: BMAP Bit Mask */  
#define GMC_BCR0_BMAP_OFS                     22U                                          /*!< GMC BCR0: BMAP Bit Offset */
#define GMC_BCR0_BMAP(regval)                 (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< GMC BCR0: BMAP Bit Value */  
#define GMC_BCR0_BMAP_DEFAULT                      GMC_BCR0_BMAP(0)                                                  /*!< DEFAULT */
#define GMC_BCR0_BMAP_SWAPPED                      GMC_BCR0_BMAP(1)                                                  /*!< SWAPPED */
#define GMC_BCR0_BMAP_REMAPPED                     GMC_BCR0_BMAP(2)                                                  /*!< REMAPPED */

/**
  * \brief Check the GMC bcr0 bmap bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid bmap bits.
  * \retval 1 This is a valid bmap bits.
  */
#define IS_GMC_BCR0_BMAP(regval)                   (\
                                             ((regval) == GMC_BCR0_BMAP_DEFAULT             ) || \
                                             ((regval) == GMC_BCR0_BMAP_SWAPPED             ) || \
                                             ((regval) == GMC_BCR0_BMAP_REMAPPED            )  \
                                                 )

#define GMC_BCR0_EXTEND_MASK                  BITS(24,29)                                   /*!< GMC BCR0: EXTEND Bit Mask */  
#define GMC_BCR0_EXTEND_OFS                   24U                                          /*!< GMC BCR0: EXTEND Bit Offset */
#define GMC_BCR0_EXTEND(regval)               (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< GMC BCR0: EXTEND Bit Value */  
#define GMC_BCR0_EXTEND_DISABLE                    GMC_BCR0_EXTEND(0)                                                  /*!< DISABLE */
#define GMC_BCR0_EXTEND_ENABLE                     GMC_BCR0_EXTEND(1)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 extend bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid extend bits.
  * \retval 1 This is a valid extend bits.
  */
#define IS_GMC_BCR0_EXTEND(regval)                 (\
                                           ((regval) == GMC_BCR0_EXTEND_DISABLE             ) || \
                                           ((regval) == GMC_BCR0_EXTEND_ENABLE              )  \
                                                 )

#define GMC_BCR0_EN                           BIT(31)                                      /*!< GMC controller Enable - 1'b0: disable: Disable the GMC controller - 1'b1: enable: Enable the GMC controller */
#define GMC_BCR0_EN_OFS                       31U                                          /*!< GMC BCR0: EN Bit Offset */
#define GMC_BCR0_EN_VAL(regval)                   (BIT(31) & ((uint32_t)(regval) << 31))        /*!< GMC BCR0: EN Bit Value */  
#define GMC_BCR0_EN_DISABLE                        0x0UL                                                /*!< DISABLE */
#define GMC_BCR0_EN_ENABLE                         BIT(31)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr0 en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid en bit.
  * \retval 1 This is a valid en bit.
  */
#define IS_GMC_BCR0_EN(regval)                     (\
                                               ((regval) == GMC_BCR0_EN_DISABLE             ) || \
                                               ((regval) == GMC_BCR0_EN_ENABLE              )  \
                                                 )

 /* ===== GMC BCR1 Register definition ===== */
#define GMC_BCR1_MBKEN                        BIT(0)                                      /*!< Memory bank enable bit - 1'b0: disable: Corresponding memory bank is disabled - 1'b1: enable: Corresponding memory bank is enabled */
#define GMC_BCR1_MBKEN_OFS                    0U                                          /*!< GMC BCR1: MBKEN Bit Offset */
#define GMC_BCR1_MBKEN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< GMC BCR1: MBKEN Bit Value */  
#define GMC_BCR1_MBKEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_MBKEN_ENABLE                      BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 mbken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mbken bit.
  * \retval 1 This is a valid mbken bit.
  */
#define IS_GMC_BCR1_MBKEN(regval)                  (\
                                            ((regval) == GMC_BCR1_MBKEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR1_MBKEN_ENABLE              )  \
                                                 )

#define GMC_BCR1_MUXEN                        BIT(1)                                      /*!< Address/data multiplexing enable bit - 1'b0: disable: Address/Data non-multiplexed - 1'b1: enable: Address/Data multiplexed on databus */
#define GMC_BCR1_MUXEN_OFS                    1U                                          /*!< GMC BCR1: MUXEN Bit Offset */
#define GMC_BCR1_MUXEN_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< GMC BCR1: MUXEN Bit Value */  
#define GMC_BCR1_MUXEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_MUXEN_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 muxen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid muxen bit.
  * \retval 1 This is a valid muxen bit.
  */
#define IS_GMC_BCR1_MUXEN(regval)                  (\
                                            ((regval) == GMC_BCR1_MUXEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR1_MUXEN_ENABLE              )  \
                                                 )

#define GMC_BCR1_MTYP_MASK                    BITS(2,3)                                   /*!< GMC BCR1: MTYP Bit Mask */  
#define GMC_BCR1_MTYP_OFS                     2U                                          /*!< GMC BCR1: MTYP Bit Offset */
#define GMC_BCR1_MTYP(regval)                 (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< GMC BCR1: MTYP Bit Value */  
#define GMC_BCR1_MTYP_SRAM                         GMC_BCR1_MTYP(0)                                                  /*!< SRAM */
#define GMC_BCR1_MTYP_PSRAM                        GMC_BCR1_MTYP(1)                                                  /*!< PSRAM */
#define GMC_BCR1_MTYP_NOR_FLASH                    GMC_BCR1_MTYP(2)                                                  /*!< NOR_FLASH */

/**
  * \brief Check the GMC bcr1 mtyp bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mtyp bits.
  * \retval 1 This is a valid mtyp bits.
  */
#define IS_GMC_BCR1_MTYP(regval)                   (\
                                             ((regval) == GMC_BCR1_MTYP_SRAM                ) || \
                                             ((regval) == GMC_BCR1_MTYP_PSRAM               ) || \
                                             ((regval) == GMC_BCR1_MTYP_NOR_FLASH           )  \
                                                 )

#define GMC_BCR1_MWID_MASK                    BITS(4,5)                                   /*!< GMC BCR1: MWID Bit Mask */  
#define GMC_BCR1_MWID_OFS                     4U                                          /*!< GMC BCR1: MWID Bit Offset */
#define GMC_BCR1_MWID(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< GMC BCR1: MWID Bit Value */  
#define GMC_BCR1_MWID_8BITS                        GMC_BCR1_MWID(0)                                                  /*!< 8BITS */
#define GMC_BCR1_MWID_16BITS                       GMC_BCR1_MWID(1)                                                  /*!< 16BITS */
#define GMC_BCR1_MWID_32BITS                       GMC_BCR1_MWID(2)                                                  /*!< 32BITS */

/**
  * \brief Check the GMC bcr1 mwid bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mwid bits.
  * \retval 1 This is a valid mwid bits.
  */
#define IS_GMC_BCR1_MWID(regval)                   (\
                                             ((regval) == GMC_BCR1_MWID_8BITS               ) || \
                                             ((regval) == GMC_BCR1_MWID_16BITS              ) || \
                                             ((regval) == GMC_BCR1_MWID_32BITS              )  \
                                                 )

#define GMC_BCR1_FACCEN                       BIT(6)                                      /*!< Flash access enable - 1'b0: disable: Corresponding NOR Flash memory access is disabled - 1'b1: enable: Corresponding NOR Flash memory access is enabled */
#define GMC_BCR1_FACCEN_OFS                   6U                                          /*!< GMC BCR1: FACCEN Bit Offset */
#define GMC_BCR1_FACCEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< GMC BCR1: FACCEN Bit Value */  
#define GMC_BCR1_FACCEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_FACCEN_ENABLE                     BIT(6)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 faccen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid faccen bit.
  * \retval 1 This is a valid faccen bit.
  */
#define IS_GMC_BCR1_FACCEN(regval)                 (\
                                           ((regval) == GMC_BCR1_FACCEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR1_FACCEN_ENABLE              )  \
                                                 )

#define GMC_BCR1_MODEXMC                      BIT(7)                                      /*!< If enable Mode_exmc, the bit should be set. - 1'b0: disable: EXMC mode is disabled - 1'b1: enable: EXMC mode is enabled */
#define GMC_BCR1_MODEXMC_OFS                  7U                                          /*!< GMC BCR1: MODEXMC Bit Offset */
#define GMC_BCR1_MODEXMC_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< GMC BCR1: MODEXMC Bit Value */  
#define GMC_BCR1_MODEXMC_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_MODEXMC_ENABLE                    BIT(7)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 modexmc bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid modexmc bit.
  * \retval 1 This is a valid modexmc bit.
  */
#define IS_GMC_BCR1_MODEXMC(regval)                (\
                                          ((regval) == GMC_BCR1_MODEXMC_DISABLE             ) || \
                                          ((regval) == GMC_BCR1_MODEXMC_ENABLE              )  \
                                                 )

#define GMC_BCR1_BURSTEN                      BIT(8)                                      /*!< Burst enable bit - 1'b0: disable: Burst mode disabled - 1'b1: enable: Burst mode enabled */
#define GMC_BCR1_BURSTEN_OFS                  8U                                          /*!< GMC BCR1: BURSTEN Bit Offset */
#define GMC_BCR1_BURSTEN_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< GMC BCR1: BURSTEN Bit Value */  
#define GMC_BCR1_BURSTEN_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_BURSTEN_ENABLE                    BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 bursten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bursten bit.
  * \retval 1 This is a valid bursten bit.
  */
#define IS_GMC_BCR1_BURSTEN(regval)                (\
                                          ((regval) == GMC_BCR1_BURSTEN_DISABLE             ) || \
                                          ((regval) == GMC_BCR1_BURSTEN_ENABLE              )  \
                                                 )

#define GMC_BCR1_WAITPOL                      BIT(9)                                      /*!< Wait signal polarity bit - 1'b0: active-low:  NWAIT active low - 1'b1: active-high: NWAIT active high */
#define GMC_BCR1_WAITPOL_OFS                  9U                                          /*!< GMC BCR1: WAITPOL Bit Offset */
#define GMC_BCR1_WAITPOL_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< GMC BCR1: WAITPOL Bit Value */  
#define GMC_BCR1_WAITPOL_ACTIVE_LOW                0x0UL                                                /*!< ACTIVE_LOW */
#define GMC_BCR1_WAITPOL_ACTIVE_HIGH               BIT(9)                                                   /*!< ACTIVE_HIGH */

/**
  * \brief Check the GMC bcr1 waitpol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitpol bit.
  * \retval 1 This is a valid waitpol bit.
  */
#define IS_GMC_BCR1_WAITPOL(regval)                (\
                                          ((regval) == GMC_BCR1_WAITPOL_ACTIVE_LOW          ) || \
                                          ((regval) == GMC_BCR1_WAITPOL_ACTIVE_HIGH         )  \
                                                 )

#define GMC_BCR1_FREE                         BIT(10)                                      /*!< If enable Mode_free, the bit should be set. - 1'b0: disable: FREE mode is disable - 1'b1: enable: FREE mode is enable */
#define GMC_BCR1_FREE_OFS                     10U                                          /*!< GMC BCR1: FREE Bit Offset */
#define GMC_BCR1_FREE_VAL(regval)                 (BIT(10) & ((uint32_t)(regval) << 10))        /*!< GMC BCR1: FREE Bit Value */  
#define GMC_BCR1_FREE_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_FREE_ENABLE                       BIT(10)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 free bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid free bit.
  * \retval 1 This is a valid free bit.
  */
#define IS_GMC_BCR1_FREE(regval)                   (\
                                             ((regval) == GMC_BCR1_FREE_DISABLE             ) || \
                                             ((regval) == GMC_BCR1_FREE_ENABLE              )  \
                                                 )

#define GMC_BCR1_WAITCFG                      BIT(11)                                      /*!< Wait timing configuration - 1'b0: before-ws: NWAIT signal is active one data cycle before wait state - 1'b1: during-ws: NWAIT signal is active during wait state */
#define GMC_BCR1_WAITCFG_OFS                  11U                                          /*!< GMC BCR1: WAITCFG Bit Offset */
#define GMC_BCR1_WAITCFG_VAL(regval)              (BIT(11) & ((uint32_t)(regval) << 11))        /*!< GMC BCR1: WAITCFG Bit Value */  
#define GMC_BCR1_WAITCFG_BEFORE_WS                 0x0UL                                                /*!< BEFORE_WS */
#define GMC_BCR1_WAITCFG_DURING_WS                 BIT(11)                                                  /*!< DURING_WS */

/**
  * \brief Check the GMC bcr1 waitcfg bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitcfg bit.
  * \retval 1 This is a valid waitcfg bit.
  */
#define IS_GMC_BCR1_WAITCFG(regval)                (\
                                          ((regval) == GMC_BCR1_WAITCFG_BEFORE_WS           ) || \
                                          ((regval) == GMC_BCR1_WAITCFG_DURING_WS           )  \
                                                 )

#define GMC_BCR1_WREN                         BIT(12)                                      /*!< Write enable bit - 1'b0: disable: Write operations are disabled - 1'b1: enable: Write operations are enabled */
#define GMC_BCR1_WREN_OFS                     12U                                          /*!< GMC BCR1: WREN Bit Offset */
#define GMC_BCR1_WREN_VAL(regval)                 (BIT(12) & ((uint32_t)(regval) << 12))        /*!< GMC BCR1: WREN Bit Value */  
#define GMC_BCR1_WREN_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_WREN_ENABLE                       BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 wren bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wren bit.
  * \retval 1 This is a valid wren bit.
  */
#define IS_GMC_BCR1_WREN(regval)                   (\
                                             ((regval) == GMC_BCR1_WREN_DISABLE             ) || \
                                             ((regval) == GMC_BCR1_WREN_ENABLE              )  \
                                                 )

#define GMC_BCR1_WAITEN                       BIT(13)                                      /*!< Wait enable bit - 1'b0: disable: NWAIT signal is disabled - 1'b1: enable: NWAIT signal is enabled */
#define GMC_BCR1_WAITEN_OFS                   13U                                          /*!< GMC BCR1: WAITEN Bit Offset */
#define GMC_BCR1_WAITEN_VAL(regval)               (BIT(13) & ((uint32_t)(regval) << 13))        /*!< GMC BCR1: WAITEN Bit Value */  
#define GMC_BCR1_WAITEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_WAITEN_ENABLE                     BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 waiten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waiten bit.
  * \retval 1 This is a valid waiten bit.
  */
#define IS_GMC_BCR1_WAITEN(regval)                 (\
                                           ((regval) == GMC_BCR1_WAITEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR1_WAITEN_ENABLE              )  \
                                                 )

#define GMC_BCR1_EXTMOD                       BIT(14)                                      /*!< Extended mode enable - 1'b0: disable: Values inside GMC_BWTR register are not taken into account - 1'b1: enable: Values inside GMC_BWTR register are taken into account */
#define GMC_BCR1_EXTMOD_OFS                   14U                                          /*!< GMC BCR1: EXTMOD Bit Offset */
#define GMC_BCR1_EXTMOD_VAL(regval)               (BIT(14) & ((uint32_t)(regval) << 14))        /*!< GMC BCR1: EXTMOD Bit Value */  
#define GMC_BCR1_EXTMOD_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_EXTMOD_ENABLE                     BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 extmod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid extmod bit.
  * \retval 1 This is a valid extmod bit.
  */
#define IS_GMC_BCR1_EXTMOD(regval)                 (\
                                           ((regval) == GMC_BCR1_EXTMOD_DISABLE             ) || \
                                           ((regval) == GMC_BCR1_EXTMOD_ENABLE              )  \
                                                 )

#define GMC_BCR1_ASYNCWAIT                    BIT(15)                                      /*!< Wait signal during asynchronous transfers - 1'b0: disable: NWAIT signal is not taken in to account when running an asynchronous protocol - 1'b1: enable: NWAIT signal is taken in to account when running an asynchronous protocol */
#define GMC_BCR1_ASYNCWAIT_OFS                15U                                          /*!< GMC BCR1: ASYNCWAIT Bit Offset */
#define GMC_BCR1_ASYNCWAIT_VAL(regval)            (BIT(15) & ((uint32_t)(regval) << 15))        /*!< GMC BCR1: ASYNCWAIT Bit Value */  
#define GMC_BCR1_ASYNCWAIT_DISABLE                 0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_ASYNCWAIT_ENABLE                  BIT(15)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 asyncwait bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid asyncwait bit.
  * \retval 1 This is a valid asyncwait bit.
  */
#define IS_GMC_BCR1_ASYNCWAIT(regval)              (\
                                        ((regval) == GMC_BCR1_ASYNCWAIT_DISABLE             ) || \
                                        ((regval) == GMC_BCR1_ASYNCWAIT_ENABLE              )  \
                                                 )

#define GMC_BCR1_CPSIZE_MASK                  BITS(16,18)                                   /*!< GMC BCR1: CPSIZE Bit Mask */  
#define GMC_BCR1_CPSIZE_OFS                   16U                                          /*!< GMC BCR1: CPSIZE Bit Offset */
#define GMC_BCR1_CPSIZE(regval)               (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< GMC BCR1: CPSIZE Bit Value */  
#define GMC_BCR1_CPSIZE_NO_SPLIT                   GMC_BCR1_CPSIZE(0)                                                  /*!< NO_SPLIT */
#define GMC_BCR1_CPSIZE_128BYTES                   GMC_BCR1_CPSIZE(1)                                                  /*!< 128BYTES */
#define GMC_BCR1_CPSIZE_256BYTES                   GMC_BCR1_CPSIZE(2)                                                  /*!< 256BYTES */
#define GMC_BCR1_CPSIZE_1024BYTES                  GMC_BCR1_CPSIZE(4)                                                  /*!< 1024BYTES */

/**
  * \brief Check the GMC bcr1 cpsize bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid cpsize bits.
  * \retval 1 This is a valid cpsize bits.
  */
#define IS_GMC_BCR1_CPSIZE(regval)                 (\
                                           ((regval) == GMC_BCR1_CPSIZE_NO_SPLIT            ) || \
                                           ((regval) == GMC_BCR1_CPSIZE_128BYTES            ) || \
                                           ((regval) == GMC_BCR1_CPSIZE_256BYTES            ) || \
                                           ((regval) == GMC_BCR1_CPSIZE_1024BYTES           )  \
                                                 )

#define GMC_BCR1_CBURSTRW                     BIT(19)                                      /*!< Write burst enable - 1'b0: disable: Write operations are always performed in Asynchronous mode - 1'b1: enable: Write operations are performed in Synchronous mode. */
#define GMC_BCR1_CBURSTRW_OFS                 19U                                          /*!< GMC BCR1: CBURSTRW Bit Offset */
#define GMC_BCR1_CBURSTRW_VAL(regval)             (BIT(19) & ((uint32_t)(regval) << 19))        /*!< GMC BCR1: CBURSTRW Bit Value */  
#define GMC_BCR1_CBURSTRW_DISABLE                  0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_CBURSTRW_ENABLE                   BIT(19)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 cburstrw bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cburstrw bit.
  * \retval 1 This is a valid cburstrw bit.
  */
#define IS_GMC_BCR1_CBURSTRW(regval)               (\
                                         ((regval) == GMC_BCR1_CBURSTRW_DISABLE             ) || \
                                         ((regval) == GMC_BCR1_CBURSTRW_ENABLE              )  \
                                                 )

#define GMC_BCR1_CCLKEN                       BIT(20)                                      /*!< Continuous Clock Enable - 1'b0: disable: The GMC_CLK is only generated during the synchronous memory access - 1'b1: enable: The GMC_CLK is generated continuously during asynchronous and synchronous access. */
#define GMC_BCR1_CCLKEN_OFS                   20U                                          /*!< GMC BCR1: CCLKEN Bit Offset */
#define GMC_BCR1_CCLKEN_VAL(regval)               (BIT(20) & ((uint32_t)(regval) << 20))        /*!< GMC BCR1: CCLKEN Bit Value */  
#define GMC_BCR1_CCLKEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR1_CCLKEN_ENABLE                     BIT(20)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr1 cclken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cclken bit.
  * \retval 1 This is a valid cclken bit.
  */
#define IS_GMC_BCR1_CCLKEN(regval)                 (\
                                           ((regval) == GMC_BCR1_CCLKEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR1_CCLKEN_ENABLE              )  \
                                                 )

#define GMC_BCR1_WFDIS                        BIT(21)                                      /*!< Write FIFO Disable - 1'b0: false: Write FIFO enabled - 1'b1: true: Write FIFO disabled */
#define GMC_BCR1_WFDIS_OFS                    21U                                          /*!< GMC BCR1: WFDIS Bit Offset */
#define GMC_BCR1_WFDIS_VAL(regval)                (BIT(21) & ((uint32_t)(regval) << 21))        /*!< GMC BCR1: WFDIS Bit Value */  
#define GMC_BCR1_WFDIS_FALSE                       0x0UL                                                /*!< FALSE */
#define GMC_BCR1_WFDIS_TRUE                        BIT(21)                                                  /*!< TRUE */

/**
  * \brief Check the GMC bcr1 wfdis bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wfdis bit.
  * \retval 1 This is a valid wfdis bit.
  */
#define IS_GMC_BCR1_WFDIS(regval)                  (\
                                            ((regval) == GMC_BCR1_WFDIS_FALSE               ) || \
                                            ((regval) == GMC_BCR1_WFDIS_TRUE                )  \
                                                 )

 /* ===== GMC BCR2 Register definition ===== */
#define GMC_BCR2_MBKEN                        BIT(0)                                      /*!< Memory bank enable bit - 1'b0: disable: Corresponding memory bank is disabled - 1'b1: enable: Corresponding memory bank is enabled */
#define GMC_BCR2_MBKEN_OFS                    0U                                          /*!< GMC BCR2: MBKEN Bit Offset */
#define GMC_BCR2_MBKEN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< GMC BCR2: MBKEN Bit Value */  
#define GMC_BCR2_MBKEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_MBKEN_ENABLE                      BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 mbken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mbken bit.
  * \retval 1 This is a valid mbken bit.
  */
#define IS_GMC_BCR2_MBKEN(regval)                  (\
                                            ((regval) == GMC_BCR2_MBKEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR2_MBKEN_ENABLE              )  \
                                                 )

#define GMC_BCR2_MUXEN                        BIT(1)                                      /*!< Address/data multiplexing enable bit - 1'b0: disable: Address/Data non-multiplexed - 1'b1: enable: Address/Data multiplexed on databus */
#define GMC_BCR2_MUXEN_OFS                    1U                                          /*!< GMC BCR2: MUXEN Bit Offset */
#define GMC_BCR2_MUXEN_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< GMC BCR2: MUXEN Bit Value */  
#define GMC_BCR2_MUXEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_MUXEN_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 muxen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid muxen bit.
  * \retval 1 This is a valid muxen bit.
  */
#define IS_GMC_BCR2_MUXEN(regval)                  (\
                                            ((regval) == GMC_BCR2_MUXEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR2_MUXEN_ENABLE              )  \
                                                 )

#define GMC_BCR2_MTYP_MASK                    BITS(2,3)                                   /*!< GMC BCR2: MTYP Bit Mask */  
#define GMC_BCR2_MTYP_OFS                     2U                                          /*!< GMC BCR2: MTYP Bit Offset */
#define GMC_BCR2_MTYP(regval)                 (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< GMC BCR2: MTYP Bit Value */  
#define GMC_BCR2_MTYP_SRAM                         GMC_BCR2_MTYP(0)                                                  /*!< SRAM */
#define GMC_BCR2_MTYP_PSRAM                        GMC_BCR2_MTYP(1)                                                  /*!< PSRAM */
#define GMC_BCR2_MTYP_NOR_FLASH                    GMC_BCR2_MTYP(2)                                                  /*!< NOR_FLASH */

/**
  * \brief Check the GMC bcr2 mtyp bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mtyp bits.
  * \retval 1 This is a valid mtyp bits.
  */
#define IS_GMC_BCR2_MTYP(regval)                   (\
                                             ((regval) == GMC_BCR2_MTYP_SRAM                ) || \
                                             ((regval) == GMC_BCR2_MTYP_PSRAM               ) || \
                                             ((regval) == GMC_BCR2_MTYP_NOR_FLASH           )  \
                                                 )

#define GMC_BCR2_MWID_MASK                    BITS(4,5)                                   /*!< GMC BCR2: MWID Bit Mask */  
#define GMC_BCR2_MWID_OFS                     4U                                          /*!< GMC BCR2: MWID Bit Offset */
#define GMC_BCR2_MWID(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< GMC BCR2: MWID Bit Value */  
#define GMC_BCR2_MWID_8BITS                        GMC_BCR2_MWID(0)                                                  /*!< 8BITS */
#define GMC_BCR2_MWID_16BITS                       GMC_BCR2_MWID(1)                                                  /*!< 16BITS */
#define GMC_BCR2_MWID_32BITS                       GMC_BCR2_MWID(2)                                                  /*!< 32BITS */

/**
  * \brief Check the GMC bcr2 mwid bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mwid bits.
  * \retval 1 This is a valid mwid bits.
  */
#define IS_GMC_BCR2_MWID(regval)                   (\
                                             ((regval) == GMC_BCR2_MWID_8BITS               ) || \
                                             ((regval) == GMC_BCR2_MWID_16BITS              ) || \
                                             ((regval) == GMC_BCR2_MWID_32BITS              )  \
                                                 )

#define GMC_BCR2_FACCEN                       BIT(6)                                      /*!< Flash access enable - 1'b0: disable: Corresponding NOR Flash memory access is disabled - 1'b1: enable: Corresponding NOR Flash memory access is enabled */
#define GMC_BCR2_FACCEN_OFS                   6U                                          /*!< GMC BCR2: FACCEN Bit Offset */
#define GMC_BCR2_FACCEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< GMC BCR2: FACCEN Bit Value */  
#define GMC_BCR2_FACCEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_FACCEN_ENABLE                     BIT(6)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 faccen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid faccen bit.
  * \retval 1 This is a valid faccen bit.
  */
#define IS_GMC_BCR2_FACCEN(regval)                 (\
                                           ((regval) == GMC_BCR2_FACCEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR2_FACCEN_ENABLE              )  \
                                                 )

#define GMC_BCR2_MODEXMC                      BIT(7)                                      /*!< If enable Mode_exmc, the bit should be set. - 1'b0: disable: EXMC mode is disabled - 1'b1: enable: EXMC mode is enabled */
#define GMC_BCR2_MODEXMC_OFS                  7U                                          /*!< GMC BCR2: MODEXMC Bit Offset */
#define GMC_BCR2_MODEXMC_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< GMC BCR2: MODEXMC Bit Value */  
#define GMC_BCR2_MODEXMC_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_MODEXMC_ENABLE                    BIT(7)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 modexmc bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid modexmc bit.
  * \retval 1 This is a valid modexmc bit.
  */
#define IS_GMC_BCR2_MODEXMC(regval)                (\
                                          ((regval) == GMC_BCR2_MODEXMC_DISABLE             ) || \
                                          ((regval) == GMC_BCR2_MODEXMC_ENABLE              )  \
                                                 )

#define GMC_BCR2_BURSTEN                      BIT(8)                                      /*!< Burst enable bit - 1'b0: disable: Burst mode disabled - 1'b1: enable: Burst mode enabled */
#define GMC_BCR2_BURSTEN_OFS                  8U                                          /*!< GMC BCR2: BURSTEN Bit Offset */
#define GMC_BCR2_BURSTEN_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< GMC BCR2: BURSTEN Bit Value */  
#define GMC_BCR2_BURSTEN_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_BURSTEN_ENABLE                    BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 bursten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bursten bit.
  * \retval 1 This is a valid bursten bit.
  */
#define IS_GMC_BCR2_BURSTEN(regval)                (\
                                          ((regval) == GMC_BCR2_BURSTEN_DISABLE             ) || \
                                          ((regval) == GMC_BCR2_BURSTEN_ENABLE              )  \
                                                 )

#define GMC_BCR2_WAITPOL                      BIT(9)                                      /*!< Wait signal polarity bit - 1'b0: active-low:  NWAIT active low - 1'b1: active-high: NWAIT active high */
#define GMC_BCR2_WAITPOL_OFS                  9U                                          /*!< GMC BCR2: WAITPOL Bit Offset */
#define GMC_BCR2_WAITPOL_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< GMC BCR2: WAITPOL Bit Value */  
#define GMC_BCR2_WAITPOL_ACTIVE_LOW                0x0UL                                                /*!< ACTIVE_LOW */
#define GMC_BCR2_WAITPOL_ACTIVE_HIGH               BIT(9)                                                   /*!< ACTIVE_HIGH */

/**
  * \brief Check the GMC bcr2 waitpol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitpol bit.
  * \retval 1 This is a valid waitpol bit.
  */
#define IS_GMC_BCR2_WAITPOL(regval)                (\
                                          ((regval) == GMC_BCR2_WAITPOL_ACTIVE_LOW          ) || \
                                          ((regval) == GMC_BCR2_WAITPOL_ACTIVE_HIGH         )  \
                                                 )

#define GMC_BCR2_FREE                         BIT(10)                                      /*!< If enable Mode_free, the bit should be set. - 1'b0: disable: FREE mode is disable - 1'b1: enable: FREE mode is enable */
#define GMC_BCR2_FREE_OFS                     10U                                          /*!< GMC BCR2: FREE Bit Offset */
#define GMC_BCR2_FREE_VAL(regval)                 (BIT(10) & ((uint32_t)(regval) << 10))        /*!< GMC BCR2: FREE Bit Value */  
#define GMC_BCR2_FREE_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_FREE_ENABLE                       BIT(10)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 free bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid free bit.
  * \retval 1 This is a valid free bit.
  */
#define IS_GMC_BCR2_FREE(regval)                   (\
                                             ((regval) == GMC_BCR2_FREE_DISABLE             ) || \
                                             ((regval) == GMC_BCR2_FREE_ENABLE              )  \
                                                 )

#define GMC_BCR2_WAITCFG                      BIT(11)                                      /*!< Wait timing configuration - 1'b0: before-ws: NWAIT signal is active one data cycle before wait state - 1'b1: during-ws: NWAIT signal is active during wait state */
#define GMC_BCR2_WAITCFG_OFS                  11U                                          /*!< GMC BCR2: WAITCFG Bit Offset */
#define GMC_BCR2_WAITCFG_VAL(regval)              (BIT(11) & ((uint32_t)(regval) << 11))        /*!< GMC BCR2: WAITCFG Bit Value */  
#define GMC_BCR2_WAITCFG_BEFORE_WS                 0x0UL                                                /*!< BEFORE_WS */
#define GMC_BCR2_WAITCFG_DURING_WS                 BIT(11)                                                  /*!< DURING_WS */

/**
  * \brief Check the GMC bcr2 waitcfg bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitcfg bit.
  * \retval 1 This is a valid waitcfg bit.
  */
#define IS_GMC_BCR2_WAITCFG(regval)                (\
                                          ((regval) == GMC_BCR2_WAITCFG_BEFORE_WS           ) || \
                                          ((regval) == GMC_BCR2_WAITCFG_DURING_WS           )  \
                                                 )

#define GMC_BCR2_WREN                         BIT(12)                                      /*!< Write enable bit - 1'b0: disable: Write operations are disabled - 1'b1: enable: Write operations are enabled */
#define GMC_BCR2_WREN_OFS                     12U                                          /*!< GMC BCR2: WREN Bit Offset */
#define GMC_BCR2_WREN_VAL(regval)                 (BIT(12) & ((uint32_t)(regval) << 12))        /*!< GMC BCR2: WREN Bit Value */  
#define GMC_BCR2_WREN_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_WREN_ENABLE                       BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 wren bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wren bit.
  * \retval 1 This is a valid wren bit.
  */
#define IS_GMC_BCR2_WREN(regval)                   (\
                                             ((regval) == GMC_BCR2_WREN_DISABLE             ) || \
                                             ((regval) == GMC_BCR2_WREN_ENABLE              )  \
                                                 )

#define GMC_BCR2_WAITEN                       BIT(13)                                      /*!< Wait enable bit - 1'b0: disable: NWAIT signal is disabled - 1'b1: enable: NWAIT signal is enabled */
#define GMC_BCR2_WAITEN_OFS                   13U                                          /*!< GMC BCR2: WAITEN Bit Offset */
#define GMC_BCR2_WAITEN_VAL(regval)               (BIT(13) & ((uint32_t)(regval) << 13))        /*!< GMC BCR2: WAITEN Bit Value */  
#define GMC_BCR2_WAITEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_WAITEN_ENABLE                     BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 waiten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waiten bit.
  * \retval 1 This is a valid waiten bit.
  */
#define IS_GMC_BCR2_WAITEN(regval)                 (\
                                           ((regval) == GMC_BCR2_WAITEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR2_WAITEN_ENABLE              )  \
                                                 )

#define GMC_BCR2_EXTMOD                       BIT(14)                                      /*!< Extended mode enable - 1'b0: disable: Values inside GMC_BWTR register are not taken into account - 1'b1: enable: Values inside GMC_BWTR register are taken into account */
#define GMC_BCR2_EXTMOD_OFS                   14U                                          /*!< GMC BCR2: EXTMOD Bit Offset */
#define GMC_BCR2_EXTMOD_VAL(regval)               (BIT(14) & ((uint32_t)(regval) << 14))        /*!< GMC BCR2: EXTMOD Bit Value */  
#define GMC_BCR2_EXTMOD_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_EXTMOD_ENABLE                     BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 extmod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid extmod bit.
  * \retval 1 This is a valid extmod bit.
  */
#define IS_GMC_BCR2_EXTMOD(regval)                 (\
                                           ((regval) == GMC_BCR2_EXTMOD_DISABLE             ) || \
                                           ((regval) == GMC_BCR2_EXTMOD_ENABLE              )  \
                                                 )

#define GMC_BCR2_ASYNCWAIT                    BIT(15)                                      /*!< Wait signal during asynchronous transfers - 1'b0: disable: NWAIT signal is not taken in to account when running an asynchronous protocol - 1'b1: enable: NWAIT signal is taken in to account when running an asynchronous protocol */
#define GMC_BCR2_ASYNCWAIT_OFS                15U                                          /*!< GMC BCR2: ASYNCWAIT Bit Offset */
#define GMC_BCR2_ASYNCWAIT_VAL(regval)            (BIT(15) & ((uint32_t)(regval) << 15))        /*!< GMC BCR2: ASYNCWAIT Bit Value */  
#define GMC_BCR2_ASYNCWAIT_DISABLE                 0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_ASYNCWAIT_ENABLE                  BIT(15)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 asyncwait bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid asyncwait bit.
  * \retval 1 This is a valid asyncwait bit.
  */
#define IS_GMC_BCR2_ASYNCWAIT(regval)              (\
                                        ((regval) == GMC_BCR2_ASYNCWAIT_DISABLE             ) || \
                                        ((regval) == GMC_BCR2_ASYNCWAIT_ENABLE              )  \
                                                 )

#define GMC_BCR2_CPSIZE_MASK                  BITS(16,18)                                   /*!< GMC BCR2: CPSIZE Bit Mask */  
#define GMC_BCR2_CPSIZE_OFS                   16U                                          /*!< GMC BCR2: CPSIZE Bit Offset */
#define GMC_BCR2_CPSIZE(regval)               (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< GMC BCR2: CPSIZE Bit Value */  
#define GMC_BCR2_CPSIZE_NO_SPLIT                   GMC_BCR2_CPSIZE(0)                                                  /*!< NO_SPLIT */
#define GMC_BCR2_CPSIZE_128BYTES                   GMC_BCR2_CPSIZE(1)                                                  /*!< 128BYTES */
#define GMC_BCR2_CPSIZE_256BYTES                   GMC_BCR2_CPSIZE(2)                                                  /*!< 256BYTES */
#define GMC_BCR2_CPSIZE_1024BYTES                  GMC_BCR2_CPSIZE(4)                                                  /*!< 1024BYTES */

/**
  * \brief Check the GMC bcr2 cpsize bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid cpsize bits.
  * \retval 1 This is a valid cpsize bits.
  */
#define IS_GMC_BCR2_CPSIZE(regval)                 (\
                                           ((regval) == GMC_BCR2_CPSIZE_NO_SPLIT            ) || \
                                           ((regval) == GMC_BCR2_CPSIZE_128BYTES            ) || \
                                           ((regval) == GMC_BCR2_CPSIZE_256BYTES            ) || \
                                           ((regval) == GMC_BCR2_CPSIZE_1024BYTES           )  \
                                                 )

#define GMC_BCR2_CBURSTRW                     BIT(19)                                      /*!< Write burst enable - 1'b0: disable: Write operations are always performed in Asynchronous mode - 1'b1: enable: Write operations are performed in Synchronous mode. */
#define GMC_BCR2_CBURSTRW_OFS                 19U                                          /*!< GMC BCR2: CBURSTRW Bit Offset */
#define GMC_BCR2_CBURSTRW_VAL(regval)             (BIT(19) & ((uint32_t)(regval) << 19))        /*!< GMC BCR2: CBURSTRW Bit Value */  
#define GMC_BCR2_CBURSTRW_DISABLE                  0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_CBURSTRW_ENABLE                   BIT(19)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 cburstrw bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cburstrw bit.
  * \retval 1 This is a valid cburstrw bit.
  */
#define IS_GMC_BCR2_CBURSTRW(regval)               (\
                                         ((regval) == GMC_BCR2_CBURSTRW_DISABLE             ) || \
                                         ((regval) == GMC_BCR2_CBURSTRW_ENABLE              )  \
                                                 )

#define GMC_BCR2_CCLKEN                       BIT(20)                                      /*!< Continuous Clock Enable - 1'b0: disable: The GMC_CLK is only generated during the synchronous memory access - 1'b1: enable: The GMC_CLK is generated continuously during asynchronous and synchronous access. */
#define GMC_BCR2_CCLKEN_OFS                   20U                                          /*!< GMC BCR2: CCLKEN Bit Offset */
#define GMC_BCR2_CCLKEN_VAL(regval)               (BIT(20) & ((uint32_t)(regval) << 20))        /*!< GMC BCR2: CCLKEN Bit Value */  
#define GMC_BCR2_CCLKEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR2_CCLKEN_ENABLE                     BIT(20)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr2 cclken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cclken bit.
  * \retval 1 This is a valid cclken bit.
  */
#define IS_GMC_BCR2_CCLKEN(regval)                 (\
                                           ((regval) == GMC_BCR2_CCLKEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR2_CCLKEN_ENABLE              )  \
                                                 )

#define GMC_BCR2_WFDIS                        BIT(21)                                      /*!< Write FIFO Disable - 1'b0: false: Write FIFO enabled - 1'b1: true: Write FIFO disabled */
#define GMC_BCR2_WFDIS_OFS                    21U                                          /*!< GMC BCR2: WFDIS Bit Offset */
#define GMC_BCR2_WFDIS_VAL(regval)                (BIT(21) & ((uint32_t)(regval) << 21))        /*!< GMC BCR2: WFDIS Bit Value */  
#define GMC_BCR2_WFDIS_FALSE                       0x0UL                                                /*!< FALSE */
#define GMC_BCR2_WFDIS_TRUE                        BIT(21)                                                  /*!< TRUE */

/**
  * \brief Check the GMC bcr2 wfdis bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wfdis bit.
  * \retval 1 This is a valid wfdis bit.
  */
#define IS_GMC_BCR2_WFDIS(regval)                  (\
                                            ((regval) == GMC_BCR2_WFDIS_FALSE               ) || \
                                            ((regval) == GMC_BCR2_WFDIS_TRUE                )  \
                                                 )

 /* ===== GMC BCR3 Register definition ===== */
#define GMC_BCR3_MBKEN                        BIT(0)                                      /*!< Memory bank enable bit - 1'b0: disable: Corresponding memory bank is disabled - 1'b1: enable: Corresponding memory bank is enabled */
#define GMC_BCR3_MBKEN_OFS                    0U                                          /*!< GMC BCR3: MBKEN Bit Offset */
#define GMC_BCR3_MBKEN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< GMC BCR3: MBKEN Bit Value */  
#define GMC_BCR3_MBKEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_MBKEN_ENABLE                      BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 mbken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid mbken bit.
  * \retval 1 This is a valid mbken bit.
  */
#define IS_GMC_BCR3_MBKEN(regval)                  (\
                                            ((regval) == GMC_BCR3_MBKEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR3_MBKEN_ENABLE              )  \
                                                 )

#define GMC_BCR3_MUXEN                        BIT(1)                                      /*!< Address/data multiplexing enable bit - 1'b0: disable: Address/Data non-multiplexed - 1'b1: enable: Address/Data multiplexed on databus */
#define GMC_BCR3_MUXEN_OFS                    1U                                          /*!< GMC BCR3: MUXEN Bit Offset */
#define GMC_BCR3_MUXEN_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< GMC BCR3: MUXEN Bit Value */  
#define GMC_BCR3_MUXEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_MUXEN_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 muxen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid muxen bit.
  * \retval 1 This is a valid muxen bit.
  */
#define IS_GMC_BCR3_MUXEN(regval)                  (\
                                            ((regval) == GMC_BCR3_MUXEN_DISABLE             ) || \
                                            ((regval) == GMC_BCR3_MUXEN_ENABLE              )  \
                                                 )

#define GMC_BCR3_MTYP_MASK                    BITS(2,3)                                   /*!< GMC BCR3: MTYP Bit Mask */  
#define GMC_BCR3_MTYP_OFS                     2U                                          /*!< GMC BCR3: MTYP Bit Offset */
#define GMC_BCR3_MTYP(regval)                 (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< GMC BCR3: MTYP Bit Value */  
#define GMC_BCR3_MTYP_SRAM                         GMC_BCR3_MTYP(0)                                                  /*!< SRAM */
#define GMC_BCR3_MTYP_PSRAM                        GMC_BCR3_MTYP(1)                                                  /*!< PSRAM */
#define GMC_BCR3_MTYP_NOR_FLASH                    GMC_BCR3_MTYP(2)                                                  /*!< NOR_FLASH */

/**
  * \brief Check the GMC bcr3 mtyp bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mtyp bits.
  * \retval 1 This is a valid mtyp bits.
  */
#define IS_GMC_BCR3_MTYP(regval)                   (\
                                             ((regval) == GMC_BCR3_MTYP_SRAM                ) || \
                                             ((regval) == GMC_BCR3_MTYP_PSRAM               ) || \
                                             ((regval) == GMC_BCR3_MTYP_NOR_FLASH           )  \
                                                 )

#define GMC_BCR3_MWID_MASK                    BITS(4,5)                                   /*!< GMC BCR3: MWID Bit Mask */  
#define GMC_BCR3_MWID_OFS                     4U                                          /*!< GMC BCR3: MWID Bit Offset */
#define GMC_BCR3_MWID(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< GMC BCR3: MWID Bit Value */  
#define GMC_BCR3_MWID_8BITS                        GMC_BCR3_MWID(0)                                                  /*!< 8BITS */
#define GMC_BCR3_MWID_16BITS                       GMC_BCR3_MWID(1)                                                  /*!< 16BITS */
#define GMC_BCR3_MWID_32BITS                       GMC_BCR3_MWID(2)                                                  /*!< 32BITS */

/**
  * \brief Check the GMC bcr3 mwid bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mwid bits.
  * \retval 1 This is a valid mwid bits.
  */
#define IS_GMC_BCR3_MWID(regval)                   (\
                                             ((regval) == GMC_BCR3_MWID_8BITS               ) || \
                                             ((regval) == GMC_BCR3_MWID_16BITS              ) || \
                                             ((regval) == GMC_BCR3_MWID_32BITS              )  \
                                                 )

#define GMC_BCR3_FACCEN                       BIT(6)                                      /*!< Flash access enable - 1'b0: disable: Corresponding NOR Flash memory access is disabled - 1'b1: enable: Corresponding NOR Flash memory access is enabled */
#define GMC_BCR3_FACCEN_OFS                   6U                                          /*!< GMC BCR3: FACCEN Bit Offset */
#define GMC_BCR3_FACCEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< GMC BCR3: FACCEN Bit Value */  
#define GMC_BCR3_FACCEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_FACCEN_ENABLE                     BIT(6)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 faccen bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid faccen bit.
  * \retval 1 This is a valid faccen bit.
  */
#define IS_GMC_BCR3_FACCEN(regval)                 (\
                                           ((regval) == GMC_BCR3_FACCEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR3_FACCEN_ENABLE              )  \
                                                 )

#define GMC_BCR3_MODEXMC                      BIT(7)                                      /*!< If enable Mode_exmc, the bit should be set. - 1'b0: disable: EXMC mode is disabled - 1'b1: enable: EXMC mode is enabled */
#define GMC_BCR3_MODEXMC_OFS                  7U                                          /*!< GMC BCR3: MODEXMC Bit Offset */
#define GMC_BCR3_MODEXMC_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< GMC BCR3: MODEXMC Bit Value */  
#define GMC_BCR3_MODEXMC_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_MODEXMC_ENABLE                    BIT(7)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 modexmc bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid modexmc bit.
  * \retval 1 This is a valid modexmc bit.
  */
#define IS_GMC_BCR3_MODEXMC(regval)                (\
                                          ((regval) == GMC_BCR3_MODEXMC_DISABLE             ) || \
                                          ((regval) == GMC_BCR3_MODEXMC_ENABLE              )  \
                                                 )

#define GMC_BCR3_BURSTEN                      BIT(8)                                      /*!< Burst enable bit - 1'b0: disable: Burst mode disabled - 1'b1: enable: Burst mode enabled */
#define GMC_BCR3_BURSTEN_OFS                  8U                                          /*!< GMC BCR3: BURSTEN Bit Offset */
#define GMC_BCR3_BURSTEN_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< GMC BCR3: BURSTEN Bit Value */  
#define GMC_BCR3_BURSTEN_DISABLE                   0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_BURSTEN_ENABLE                    BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 bursten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid bursten bit.
  * \retval 1 This is a valid bursten bit.
  */
#define IS_GMC_BCR3_BURSTEN(regval)                (\
                                          ((regval) == GMC_BCR3_BURSTEN_DISABLE             ) || \
                                          ((regval) == GMC_BCR3_BURSTEN_ENABLE              )  \
                                                 )

#define GMC_BCR3_WAITPOL                      BIT(9)                                      /*!< Wait signal polarity bit - 1'b0: active-low:  NWAIT active low - 1'b1: active-high: NWAIT active high */
#define GMC_BCR3_WAITPOL_OFS                  9U                                          /*!< GMC BCR3: WAITPOL Bit Offset */
#define GMC_BCR3_WAITPOL_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< GMC BCR3: WAITPOL Bit Value */  
#define GMC_BCR3_WAITPOL_ACTIVE_LOW                0x0UL                                                /*!< ACTIVE_LOW */
#define GMC_BCR3_WAITPOL_ACTIVE_HIGH               BIT(9)                                                   /*!< ACTIVE_HIGH */

/**
  * \brief Check the GMC bcr3 waitpol bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitpol bit.
  * \retval 1 This is a valid waitpol bit.
  */
#define IS_GMC_BCR3_WAITPOL(regval)                (\
                                          ((regval) == GMC_BCR3_WAITPOL_ACTIVE_LOW          ) || \
                                          ((regval) == GMC_BCR3_WAITPOL_ACTIVE_HIGH         )  \
                                                 )

#define GMC_BCR3_FREE                         BIT(10)                                      /*!< If enable Mode_free, the bit should be set. - 1'b0: disable: FREE mode is disable - 1'b1: enable: FREE mode is enable */
#define GMC_BCR3_FREE_OFS                     10U                                          /*!< GMC BCR3: FREE Bit Offset */
#define GMC_BCR3_FREE_VAL(regval)                 (BIT(10) & ((uint32_t)(regval) << 10))        /*!< GMC BCR3: FREE Bit Value */  
#define GMC_BCR3_FREE_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_FREE_ENABLE                       BIT(10)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 free bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid free bit.
  * \retval 1 This is a valid free bit.
  */
#define IS_GMC_BCR3_FREE(regval)                   (\
                                             ((regval) == GMC_BCR3_FREE_DISABLE             ) || \
                                             ((regval) == GMC_BCR3_FREE_ENABLE              )  \
                                                 )

#define GMC_BCR3_WAITCFG                      BIT(11)                                      /*!< Wait timing configuration - 1'b0: before-ws: NWAIT signal is active one data cycle before wait state - 1'b1: during-ws: NWAIT signal is active during wait state */
#define GMC_BCR3_WAITCFG_OFS                  11U                                          /*!< GMC BCR3: WAITCFG Bit Offset */
#define GMC_BCR3_WAITCFG_VAL(regval)              (BIT(11) & ((uint32_t)(regval) << 11))        /*!< GMC BCR3: WAITCFG Bit Value */  
#define GMC_BCR3_WAITCFG_BEFORE_WS                 0x0UL                                                /*!< BEFORE_WS */
#define GMC_BCR3_WAITCFG_DURING_WS                 BIT(11)                                                  /*!< DURING_WS */

/**
  * \brief Check the GMC bcr3 waitcfg bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waitcfg bit.
  * \retval 1 This is a valid waitcfg bit.
  */
#define IS_GMC_BCR3_WAITCFG(regval)                (\
                                          ((regval) == GMC_BCR3_WAITCFG_BEFORE_WS           ) || \
                                          ((regval) == GMC_BCR3_WAITCFG_DURING_WS           )  \
                                                 )

#define GMC_BCR3_WREN                         BIT(12)                                      /*!< Write enable bit - 1'b0: disable: Write operations are disabled - 1'b1: enable: Write operations are enabled */
#define GMC_BCR3_WREN_OFS                     12U                                          /*!< GMC BCR3: WREN Bit Offset */
#define GMC_BCR3_WREN_VAL(regval)                 (BIT(12) & ((uint32_t)(regval) << 12))        /*!< GMC BCR3: WREN Bit Value */  
#define GMC_BCR3_WREN_DISABLE                      0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_WREN_ENABLE                       BIT(12)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 wren bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wren bit.
  * \retval 1 This is a valid wren bit.
  */
#define IS_GMC_BCR3_WREN(regval)                   (\
                                             ((regval) == GMC_BCR3_WREN_DISABLE             ) || \
                                             ((regval) == GMC_BCR3_WREN_ENABLE              )  \
                                                 )

#define GMC_BCR3_WAITEN                       BIT(13)                                      /*!< Wait enable bit - 1'b0: disable: NWAIT signal is disabled - 1'b1: enable: NWAIT signal is enabled */
#define GMC_BCR3_WAITEN_OFS                   13U                                          /*!< GMC BCR3: WAITEN Bit Offset */
#define GMC_BCR3_WAITEN_VAL(regval)               (BIT(13) & ((uint32_t)(regval) << 13))        /*!< GMC BCR3: WAITEN Bit Value */  
#define GMC_BCR3_WAITEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_WAITEN_ENABLE                     BIT(13)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 waiten bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid waiten bit.
  * \retval 1 This is a valid waiten bit.
  */
#define IS_GMC_BCR3_WAITEN(regval)                 (\
                                           ((regval) == GMC_BCR3_WAITEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR3_WAITEN_ENABLE              )  \
                                                 )

#define GMC_BCR3_EXTMOD                       BIT(14)                                      /*!< Extended mode enable - 1'b0: disable: Values inside GMC_BWTR register are not taken into account - 1'b1: enable: Values inside GMC_BWTR register are taken into account */
#define GMC_BCR3_EXTMOD_OFS                   14U                                          /*!< GMC BCR3: EXTMOD Bit Offset */
#define GMC_BCR3_EXTMOD_VAL(regval)               (BIT(14) & ((uint32_t)(regval) << 14))        /*!< GMC BCR3: EXTMOD Bit Value */  
#define GMC_BCR3_EXTMOD_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_EXTMOD_ENABLE                     BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 extmod bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid extmod bit.
  * \retval 1 This is a valid extmod bit.
  */
#define IS_GMC_BCR3_EXTMOD(regval)                 (\
                                           ((regval) == GMC_BCR3_EXTMOD_DISABLE             ) || \
                                           ((regval) == GMC_BCR3_EXTMOD_ENABLE              )  \
                                                 )

#define GMC_BCR3_ASYNCWAIT                    BIT(15)                                      /*!< Wait signal during asynchronous transfers - 1'b0: disable: NWAIT signal is not taken in to account when running an asynchronous protocol - 1'b1: enable: NWAIT signal is taken in to account when running an asynchronous protocol */
#define GMC_BCR3_ASYNCWAIT_OFS                15U                                          /*!< GMC BCR3: ASYNCWAIT Bit Offset */
#define GMC_BCR3_ASYNCWAIT_VAL(regval)            (BIT(15) & ((uint32_t)(regval) << 15))        /*!< GMC BCR3: ASYNCWAIT Bit Value */  
#define GMC_BCR3_ASYNCWAIT_DISABLE                 0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_ASYNCWAIT_ENABLE                  BIT(15)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 asyncwait bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid asyncwait bit.
  * \retval 1 This is a valid asyncwait bit.
  */
#define IS_GMC_BCR3_ASYNCWAIT(regval)              (\
                                        ((regval) == GMC_BCR3_ASYNCWAIT_DISABLE             ) || \
                                        ((regval) == GMC_BCR3_ASYNCWAIT_ENABLE              )  \
                                                 )

#define GMC_BCR3_CPSIZE_MASK                  BITS(16,18)                                   /*!< GMC BCR3: CPSIZE Bit Mask */  
#define GMC_BCR3_CPSIZE_OFS                   16U                                          /*!< GMC BCR3: CPSIZE Bit Offset */
#define GMC_BCR3_CPSIZE(regval)               (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< GMC BCR3: CPSIZE Bit Value */  
#define GMC_BCR3_CPSIZE_NO_SPLIT                   GMC_BCR3_CPSIZE(0)                                                  /*!< NO_SPLIT */
#define GMC_BCR3_CPSIZE_128BYTES                   GMC_BCR3_CPSIZE(1)                                                  /*!< 128BYTES */
#define GMC_BCR3_CPSIZE_256BYTES                   GMC_BCR3_CPSIZE(2)                                                  /*!< 256BYTES */
#define GMC_BCR3_CPSIZE_1024BYTES                  GMC_BCR3_CPSIZE(4)                                                  /*!< 1024BYTES */

/**
  * \brief Check the GMC bcr3 cpsize bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid cpsize bits.
  * \retval 1 This is a valid cpsize bits.
  */
#define IS_GMC_BCR3_CPSIZE(regval)                 (\
                                           ((regval) == GMC_BCR3_CPSIZE_NO_SPLIT            ) || \
                                           ((regval) == GMC_BCR3_CPSIZE_128BYTES            ) || \
                                           ((regval) == GMC_BCR3_CPSIZE_256BYTES            ) || \
                                           ((regval) == GMC_BCR3_CPSIZE_1024BYTES           )  \
                                                 )

#define GMC_BCR3_CBURSTRW                     BIT(19)                                      /*!< Write burst enable - 1'b0: disable: Write operations are always performed in Asynchronous mode - 1'b1: enable: Write operations are performed in Synchronous mode. */
#define GMC_BCR3_CBURSTRW_OFS                 19U                                          /*!< GMC BCR3: CBURSTRW Bit Offset */
#define GMC_BCR3_CBURSTRW_VAL(regval)             (BIT(19) & ((uint32_t)(regval) << 19))        /*!< GMC BCR3: CBURSTRW Bit Value */  
#define GMC_BCR3_CBURSTRW_DISABLE                  0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_CBURSTRW_ENABLE                   BIT(19)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 cburstrw bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cburstrw bit.
  * \retval 1 This is a valid cburstrw bit.
  */
#define IS_GMC_BCR3_CBURSTRW(regval)               (\
                                         ((regval) == GMC_BCR3_CBURSTRW_DISABLE             ) || \
                                         ((regval) == GMC_BCR3_CBURSTRW_ENABLE              )  \
                                                 )

#define GMC_BCR3_CCLKEN                       BIT(20)                                      /*!< Continuous Clock Enable - 1'b0: disable: The GMC_CLK is only generated during the synchronous memory access - 1'b1: enable: The GMC_CLK is generated continuously during asynchronous and synchronous access. */
#define GMC_BCR3_CCLKEN_OFS                   20U                                          /*!< GMC BCR3: CCLKEN Bit Offset */
#define GMC_BCR3_CCLKEN_VAL(regval)               (BIT(20) & ((uint32_t)(regval) << 20))        /*!< GMC BCR3: CCLKEN Bit Value */  
#define GMC_BCR3_CCLKEN_DISABLE                    0x0UL                                                /*!< DISABLE */
#define GMC_BCR3_CCLKEN_ENABLE                     BIT(20)                                                  /*!< ENABLE */

/**
  * \brief Check the GMC bcr3 cclken bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cclken bit.
  * \retval 1 This is a valid cclken bit.
  */
#define IS_GMC_BCR3_CCLKEN(regval)                 (\
                                           ((regval) == GMC_BCR3_CCLKEN_DISABLE             ) || \
                                           ((regval) == GMC_BCR3_CCLKEN_ENABLE              )  \
                                                 )

#define GMC_BCR3_WFDIS                        BIT(21)                                      /*!< Write FIFO Disable - 1'b0: false: Write FIFO enabled - 1'b1: true: Write FIFO disabled */
#define GMC_BCR3_WFDIS_OFS                    21U                                          /*!< GMC BCR3: WFDIS Bit Offset */
#define GMC_BCR3_WFDIS_VAL(regval)                (BIT(21) & ((uint32_t)(regval) << 21))        /*!< GMC BCR3: WFDIS Bit Value */  
#define GMC_BCR3_WFDIS_FALSE                       0x0UL                                                /*!< FALSE */
#define GMC_BCR3_WFDIS_TRUE                        BIT(21)                                                  /*!< TRUE */

/**
  * \brief Check the GMC bcr3 wfdis bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wfdis bit.
  * \retval 1 This is a valid wfdis bit.
  */
#define IS_GMC_BCR3_WFDIS(regval)                  (\
                                            ((regval) == GMC_BCR3_WFDIS_FALSE               ) || \
                                            ((regval) == GMC_BCR3_WFDIS_TRUE                )  \
                                                 )

 /* ===== GMC BTR0 Register definition ===== */
#define GMC_BTR0_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BTR0: ADDSET Bit Mask */  
#define GMC_BTR0_ADDSET_OFS                   0U                                          /*!< GMC BTR0: ADDSET Bit Offset */
#define GMC_BTR0_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BTR0: ADDSET Bit Value */  
#define GMC_BTR0_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BTR0: ADDHLD Bit Mask */  
#define GMC_BTR0_ADDHLD_OFS                   4U                                          /*!< GMC BTR0: ADDHLD Bit Offset */
#define GMC_BTR0_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BTR0: ADDHLD Bit Value */  
#define GMC_BTR0_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BTR0: DATAST Bit Mask */  
#define GMC_BTR0_DATAST_OFS                   8U                                          /*!< GMC BTR0: DATAST Bit Offset */
#define GMC_BTR0_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BTR0: DATAST Bit Value */  
#define GMC_BTR0_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BTR0: BUSTURN Bit Mask */  
#define GMC_BTR0_BUSTURN_OFS                  16U                                          /*!< GMC BTR0: BUSTURN Bit Offset */
#define GMC_BTR0_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BTR0: BUSTURN Bit Value */  
#define GMC_BTR0_CLKDIV_MASK                  BITS(20,23)                                   /*!< GMC BTR0: CLKDIV Bit Mask */  
#define GMC_BTR0_CLKDIV_OFS                   20U                                          /*!< GMC BTR0: CLKDIV Bit Offset */
#define GMC_BTR0_CLKDIV(regval)               (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< GMC BTR0: CLKDIV Bit Value */  
#define GMC_BTR0_DATLAT_MASK                  BITS(24,27)                                   /*!< GMC BTR0: DATLAT Bit Mask */  
#define GMC_BTR0_DATLAT_OFS                   24U                                          /*!< GMC BTR0: DATLAT Bit Offset */
#define GMC_BTR0_DATLAT(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< GMC BTR0: DATLAT Bit Value */  
#define GMC_BTR0_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BTR0: ACCMOD Bit Mask */  
#define GMC_BTR0_ACCMOD_OFS                   28U                                          /*!< GMC BTR0: ACCMOD Bit Offset */
#define GMC_BTR0_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BTR0: ACCMOD Bit Value */  
#define GMC_BTR0_ACCMOD_A                          GMC_BTR0_ACCMOD(0)                                                  /*!< A */
#define GMC_BTR0_ACCMOD_B                          GMC_BTR0_ACCMOD(1)                                                  /*!< B */
#define GMC_BTR0_ACCMOD_C                          GMC_BTR0_ACCMOD(2)                                                  /*!< C */
#define GMC_BTR0_ACCMOD_D                          GMC_BTR0_ACCMOD(3)                                                  /*!< D */

/**
  * \brief Check the GMC btr0 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BTR0_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BTR0_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BTR0_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BTR0_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BTR0_ACCMOD_D                   )  \
                                                 )

#define GMC_BTR0_EARLYTIME_MASK               BITS(30,31)                                   /*!< GMC BTR0: EARLYTIME Bit Mask */  
#define GMC_BTR0_EARLYTIME_OFS                30U                                          /*!< GMC BTR0: EARLYTIME Bit Offset */
#define GMC_BTR0_EARLYTIME(regval)            (BITS(30,31) & ((uint32_t)(regval) << 30))        /*!< GMC BTR0: EARLYTIME Bit Value */  
 
 /* ===== GMC BTRPRE0 Register definition ===== */
#define GMC_BTRPRE0_DATASTPRE_MASK               BITS(0,7)                                   /*!< GMC BTRPRE0: DATASTPRE Bit Mask */  
#define GMC_BTRPRE0_DATASTPRE_OFS                0U                                          /*!< GMC BTRPRE0: DATASTPRE Bit Offset */
#define GMC_BTRPRE0_DATASTPRE(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< GMC BTRPRE0: DATASTPRE Bit Value */  
 
 /* ===== GMC BTR1 Register definition ===== */
#define GMC_BTR1_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BTR1: ADDSET Bit Mask */  
#define GMC_BTR1_ADDSET_OFS                   0U                                          /*!< GMC BTR1: ADDSET Bit Offset */
#define GMC_BTR1_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BTR1: ADDSET Bit Value */  
#define GMC_BTR1_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BTR1: ADDHLD Bit Mask */  
#define GMC_BTR1_ADDHLD_OFS                   4U                                          /*!< GMC BTR1: ADDHLD Bit Offset */
#define GMC_BTR1_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BTR1: ADDHLD Bit Value */  
#define GMC_BTR1_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BTR1: DATAST Bit Mask */  
#define GMC_BTR1_DATAST_OFS                   8U                                          /*!< GMC BTR1: DATAST Bit Offset */
#define GMC_BTR1_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BTR1: DATAST Bit Value */  
#define GMC_BTR1_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BTR1: BUSTURN Bit Mask */  
#define GMC_BTR1_BUSTURN_OFS                  16U                                          /*!< GMC BTR1: BUSTURN Bit Offset */
#define GMC_BTR1_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BTR1: BUSTURN Bit Value */  
#define GMC_BTR1_CLKDIV_MASK                  BITS(20,23)                                   /*!< GMC BTR1: CLKDIV Bit Mask */  
#define GMC_BTR1_CLKDIV_OFS                   20U                                          /*!< GMC BTR1: CLKDIV Bit Offset */
#define GMC_BTR1_CLKDIV(regval)               (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< GMC BTR1: CLKDIV Bit Value */  
#define GMC_BTR1_DATLAT_MASK                  BITS(24,27)                                   /*!< GMC BTR1: DATLAT Bit Mask */  
#define GMC_BTR1_DATLAT_OFS                   24U                                          /*!< GMC BTR1: DATLAT Bit Offset */
#define GMC_BTR1_DATLAT(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< GMC BTR1: DATLAT Bit Value */  
#define GMC_BTR1_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BTR1: ACCMOD Bit Mask */  
#define GMC_BTR1_ACCMOD_OFS                   28U                                          /*!< GMC BTR1: ACCMOD Bit Offset */
#define GMC_BTR1_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BTR1: ACCMOD Bit Value */  
#define GMC_BTR1_ACCMOD_A                          GMC_BTR1_ACCMOD(0)                                                  /*!< A */
#define GMC_BTR1_ACCMOD_B                          GMC_BTR1_ACCMOD(1)                                                  /*!< B */
#define GMC_BTR1_ACCMOD_C                          GMC_BTR1_ACCMOD(2)                                                  /*!< C */
#define GMC_BTR1_ACCMOD_D                          GMC_BTR1_ACCMOD(3)                                                  /*!< D */

/**
  * \brief Check the GMC btr1 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BTR1_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BTR1_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BTR1_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BTR1_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BTR1_ACCMOD_D                   )  \
                                                 )

#define GMC_BTR1_EARLYTIME_MASK               BITS(30,31)                                   /*!< GMC BTR1: EARLYTIME Bit Mask */  
#define GMC_BTR1_EARLYTIME_OFS                30U                                          /*!< GMC BTR1: EARLYTIME Bit Offset */
#define GMC_BTR1_EARLYTIME(regval)            (BITS(30,31) & ((uint32_t)(regval) << 30))        /*!< GMC BTR1: EARLYTIME Bit Value */  
 
 /* ===== GMC BTRPRE1 Register definition ===== */
#define GMC_BTRPRE1_DATASTPRE_MASK               BITS(0,7)                                   /*!< GMC BTRPRE1: DATASTPRE Bit Mask */  
#define GMC_BTRPRE1_DATASTPRE_OFS                0U                                          /*!< GMC BTRPRE1: DATASTPRE Bit Offset */
#define GMC_BTRPRE1_DATASTPRE(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< GMC BTRPRE1: DATASTPRE Bit Value */  
 
 /* ===== GMC BTR2 Register definition ===== */
#define GMC_BTR2_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BTR2: ADDSET Bit Mask */  
#define GMC_BTR2_ADDSET_OFS                   0U                                          /*!< GMC BTR2: ADDSET Bit Offset */
#define GMC_BTR2_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BTR2: ADDSET Bit Value */  
#define GMC_BTR2_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BTR2: ADDHLD Bit Mask */  
#define GMC_BTR2_ADDHLD_OFS                   4U                                          /*!< GMC BTR2: ADDHLD Bit Offset */
#define GMC_BTR2_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BTR2: ADDHLD Bit Value */  
#define GMC_BTR2_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BTR2: DATAST Bit Mask */  
#define GMC_BTR2_DATAST_OFS                   8U                                          /*!< GMC BTR2: DATAST Bit Offset */
#define GMC_BTR2_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BTR2: DATAST Bit Value */  
#define GMC_BTR2_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BTR2: BUSTURN Bit Mask */  
#define GMC_BTR2_BUSTURN_OFS                  16U                                          /*!< GMC BTR2: BUSTURN Bit Offset */
#define GMC_BTR2_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BTR2: BUSTURN Bit Value */  
#define GMC_BTR2_CLKDIV_MASK                  BITS(20,23)                                   /*!< GMC BTR2: CLKDIV Bit Mask */  
#define GMC_BTR2_CLKDIV_OFS                   20U                                          /*!< GMC BTR2: CLKDIV Bit Offset */
#define GMC_BTR2_CLKDIV(regval)               (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< GMC BTR2: CLKDIV Bit Value */  
#define GMC_BTR2_DATLAT_MASK                  BITS(24,27)                                   /*!< GMC BTR2: DATLAT Bit Mask */  
#define GMC_BTR2_DATLAT_OFS                   24U                                          /*!< GMC BTR2: DATLAT Bit Offset */
#define GMC_BTR2_DATLAT(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< GMC BTR2: DATLAT Bit Value */  
#define GMC_BTR2_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BTR2: ACCMOD Bit Mask */  
#define GMC_BTR2_ACCMOD_OFS                   28U                                          /*!< GMC BTR2: ACCMOD Bit Offset */
#define GMC_BTR2_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BTR2: ACCMOD Bit Value */  
#define GMC_BTR2_ACCMOD_A                          GMC_BTR2_ACCMOD(0)                                                  /*!< A */
#define GMC_BTR2_ACCMOD_B                          GMC_BTR2_ACCMOD(1)                                                  /*!< B */
#define GMC_BTR2_ACCMOD_C                          GMC_BTR2_ACCMOD(2)                                                  /*!< C */
#define GMC_BTR2_ACCMOD_D                          GMC_BTR2_ACCMOD(3)                                                  /*!< D */

/**
  * \brief Check the GMC btr2 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BTR2_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BTR2_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BTR2_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BTR2_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BTR2_ACCMOD_D                   )  \
                                                 )

#define GMC_BTR2_EARLYTIME_MASK               BITS(30,31)                                   /*!< GMC BTR2: EARLYTIME Bit Mask */  
#define GMC_BTR2_EARLYTIME_OFS                30U                                          /*!< GMC BTR2: EARLYTIME Bit Offset */
#define GMC_BTR2_EARLYTIME(regval)            (BITS(30,31) & ((uint32_t)(regval) << 30))        /*!< GMC BTR2: EARLYTIME Bit Value */  
 
 /* ===== GMC BTRPRE2 Register definition ===== */
#define GMC_BTRPRE2_DATASTPRE_MASK               BITS(0,7)                                   /*!< GMC BTRPRE2: DATASTPRE Bit Mask */  
#define GMC_BTRPRE2_DATASTPRE_OFS                0U                                          /*!< GMC BTRPRE2: DATASTPRE Bit Offset */
#define GMC_BTRPRE2_DATASTPRE(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< GMC BTRPRE2: DATASTPRE Bit Value */  
 
 /* ===== GMC BTR3 Register definition ===== */
#define GMC_BTR3_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BTR3: ADDSET Bit Mask */  
#define GMC_BTR3_ADDSET_OFS                   0U                                          /*!< GMC BTR3: ADDSET Bit Offset */
#define GMC_BTR3_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BTR3: ADDSET Bit Value */  
#define GMC_BTR3_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BTR3: ADDHLD Bit Mask */  
#define GMC_BTR3_ADDHLD_OFS                   4U                                          /*!< GMC BTR3: ADDHLD Bit Offset */
#define GMC_BTR3_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BTR3: ADDHLD Bit Value */  
#define GMC_BTR3_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BTR3: DATAST Bit Mask */  
#define GMC_BTR3_DATAST_OFS                   8U                                          /*!< GMC BTR3: DATAST Bit Offset */
#define GMC_BTR3_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BTR3: DATAST Bit Value */  
#define GMC_BTR3_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BTR3: BUSTURN Bit Mask */  
#define GMC_BTR3_BUSTURN_OFS                  16U                                          /*!< GMC BTR3: BUSTURN Bit Offset */
#define GMC_BTR3_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BTR3: BUSTURN Bit Value */  
#define GMC_BTR3_CLKDIV_MASK                  BITS(20,23)                                   /*!< GMC BTR3: CLKDIV Bit Mask */  
#define GMC_BTR3_CLKDIV_OFS                   20U                                          /*!< GMC BTR3: CLKDIV Bit Offset */
#define GMC_BTR3_CLKDIV(regval)               (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< GMC BTR3: CLKDIV Bit Value */  
#define GMC_BTR3_DATLAT_MASK                  BITS(24,27)                                   /*!< GMC BTR3: DATLAT Bit Mask */  
#define GMC_BTR3_DATLAT_OFS                   24U                                          /*!< GMC BTR3: DATLAT Bit Offset */
#define GMC_BTR3_DATLAT(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< GMC BTR3: DATLAT Bit Value */  
#define GMC_BTR3_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BTR3: ACCMOD Bit Mask */  
#define GMC_BTR3_ACCMOD_OFS                   28U                                          /*!< GMC BTR3: ACCMOD Bit Offset */
#define GMC_BTR3_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BTR3: ACCMOD Bit Value */  
#define GMC_BTR3_ACCMOD_A                          GMC_BTR3_ACCMOD(0)                                                  /*!< A */
#define GMC_BTR3_ACCMOD_B                          GMC_BTR3_ACCMOD(1)                                                  /*!< B */
#define GMC_BTR3_ACCMOD_C                          GMC_BTR3_ACCMOD(2)                                                  /*!< C */
#define GMC_BTR3_ACCMOD_D                          GMC_BTR3_ACCMOD(3)                                                  /*!< D */

/**
  * \brief Check the GMC btr3 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BTR3_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BTR3_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BTR3_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BTR3_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BTR3_ACCMOD_D                   )  \
                                                 )

#define GMC_BTR3_EARLYTIME_MASK               BITS(30,31)                                   /*!< GMC BTR3: EARLYTIME Bit Mask */  
#define GMC_BTR3_EARLYTIME_OFS                30U                                          /*!< GMC BTR3: EARLYTIME Bit Offset */
#define GMC_BTR3_EARLYTIME(regval)            (BITS(30,31) & ((uint32_t)(regval) << 30))        /*!< GMC BTR3: EARLYTIME Bit Value */  
 
 /* ===== GMC BTRPRE3 Register definition ===== */
#define GMC_BTRPRE3_DATASTPRE_MASK               BITS(0,7)                                   /*!< GMC BTRPRE3: DATASTPRE Bit Mask */  
#define GMC_BTRPRE3_DATASTPRE_OFS                0U                                          /*!< GMC BTRPRE3: DATASTPRE Bit Offset */
#define GMC_BTRPRE3_DATASTPRE(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< GMC BTRPRE3: DATASTPRE Bit Value */  
 
 /* ===== GMC BWTR0 Register definition ===== */
#define GMC_BWTR0_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BWTR0: ADDSET Bit Mask */  
#define GMC_BWTR0_ADDSET_OFS                   0U                                          /*!< GMC BWTR0: ADDSET Bit Offset */
#define GMC_BWTR0_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BWTR0: ADDSET Bit Value */  
#define GMC_BWTR0_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BWTR0: ADDHLD Bit Mask */  
#define GMC_BWTR0_ADDHLD_OFS                   4U                                          /*!< GMC BWTR0: ADDHLD Bit Offset */
#define GMC_BWTR0_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BWTR0: ADDHLD Bit Value */  
#define GMC_BWTR0_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BWTR0: DATAST Bit Mask */  
#define GMC_BWTR0_DATAST_OFS                   8U                                          /*!< GMC BWTR0: DATAST Bit Offset */
#define GMC_BWTR0_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BWTR0: DATAST Bit Value */  
#define GMC_BWTR0_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BWTR0: BUSTURN Bit Mask */  
#define GMC_BWTR0_BUSTURN_OFS                  16U                                          /*!< GMC BWTR0: BUSTURN Bit Offset */
#define GMC_BWTR0_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BWTR0: BUSTURN Bit Value */  
#define GMC_BWTR0_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BWTR0: ACCMOD Bit Mask */  
#define GMC_BWTR0_ACCMOD_OFS                   28U                                          /*!< GMC BWTR0: ACCMOD Bit Offset */
#define GMC_BWTR0_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BWTR0: ACCMOD Bit Value */  
#define GMC_BWTR0_ACCMOD_A                          GMC_BWTR0_ACCMOD(0)                                                 /*!< A */
#define GMC_BWTR0_ACCMOD_B                          GMC_BWTR0_ACCMOD(1)                                                 /*!< B */
#define GMC_BWTR0_ACCMOD_C                          GMC_BWTR0_ACCMOD(2)                                                 /*!< C */
#define GMC_BWTR0_ACCMOD_D                          GMC_BWTR0_ACCMOD(3)                                                 /*!< D */

/**
  * \brief Check the GMC bwtr0 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BWTR0_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BWTR0_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BWTR0_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BWTR0_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BWTR0_ACCMOD_D                   )  \
                                                 )

 /* ===== GMC BWTR1 Register definition ===== */
#define GMC_BWTR1_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BWTR1: ADDSET Bit Mask */  
#define GMC_BWTR1_ADDSET_OFS                   0U                                          /*!< GMC BWTR1: ADDSET Bit Offset */
#define GMC_BWTR1_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BWTR1: ADDSET Bit Value */  
#define GMC_BWTR1_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BWTR1: ADDHLD Bit Mask */  
#define GMC_BWTR1_ADDHLD_OFS                   4U                                          /*!< GMC BWTR1: ADDHLD Bit Offset */
#define GMC_BWTR1_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BWTR1: ADDHLD Bit Value */  
#define GMC_BWTR1_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BWTR1: DATAST Bit Mask */  
#define GMC_BWTR1_DATAST_OFS                   8U                                          /*!< GMC BWTR1: DATAST Bit Offset */
#define GMC_BWTR1_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BWTR1: DATAST Bit Value */  
#define GMC_BWTR1_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BWTR1: BUSTURN Bit Mask */  
#define GMC_BWTR1_BUSTURN_OFS                  16U                                          /*!< GMC BWTR1: BUSTURN Bit Offset */
#define GMC_BWTR1_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BWTR1: BUSTURN Bit Value */  
#define GMC_BWTR1_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BWTR1: ACCMOD Bit Mask */  
#define GMC_BWTR1_ACCMOD_OFS                   28U                                          /*!< GMC BWTR1: ACCMOD Bit Offset */
#define GMC_BWTR1_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BWTR1: ACCMOD Bit Value */  
#define GMC_BWTR1_ACCMOD_A                          GMC_BWTR1_ACCMOD(0)                                                 /*!< A */
#define GMC_BWTR1_ACCMOD_B                          GMC_BWTR1_ACCMOD(1)                                                 /*!< B */
#define GMC_BWTR1_ACCMOD_C                          GMC_BWTR1_ACCMOD(2)                                                 /*!< C */
#define GMC_BWTR1_ACCMOD_D                          GMC_BWTR1_ACCMOD(3)                                                 /*!< D */

/**
  * \brief Check the GMC bwtr1 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BWTR1_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BWTR1_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BWTR1_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BWTR1_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BWTR1_ACCMOD_D                   )  \
                                                 )

 /* ===== GMC BWTR2 Register definition ===== */
#define GMC_BWTR2_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BWTR2: ADDSET Bit Mask */  
#define GMC_BWTR2_ADDSET_OFS                   0U                                          /*!< GMC BWTR2: ADDSET Bit Offset */
#define GMC_BWTR2_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BWTR2: ADDSET Bit Value */  
#define GMC_BWTR2_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BWTR2: ADDHLD Bit Mask */  
#define GMC_BWTR2_ADDHLD_OFS                   4U                                          /*!< GMC BWTR2: ADDHLD Bit Offset */
#define GMC_BWTR2_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BWTR2: ADDHLD Bit Value */  
#define GMC_BWTR2_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BWTR2: DATAST Bit Mask */  
#define GMC_BWTR2_DATAST_OFS                   8U                                          /*!< GMC BWTR2: DATAST Bit Offset */
#define GMC_BWTR2_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BWTR2: DATAST Bit Value */  
#define GMC_BWTR2_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BWTR2: BUSTURN Bit Mask */  
#define GMC_BWTR2_BUSTURN_OFS                  16U                                          /*!< GMC BWTR2: BUSTURN Bit Offset */
#define GMC_BWTR2_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BWTR2: BUSTURN Bit Value */  
#define GMC_BWTR2_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BWTR2: ACCMOD Bit Mask */  
#define GMC_BWTR2_ACCMOD_OFS                   28U                                          /*!< GMC BWTR2: ACCMOD Bit Offset */
#define GMC_BWTR2_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BWTR2: ACCMOD Bit Value */  
#define GMC_BWTR2_ACCMOD_A                          GMC_BWTR2_ACCMOD(0)                                                 /*!< A */
#define GMC_BWTR2_ACCMOD_B                          GMC_BWTR2_ACCMOD(1)                                                 /*!< B */
#define GMC_BWTR2_ACCMOD_C                          GMC_BWTR2_ACCMOD(2)                                                 /*!< C */
#define GMC_BWTR2_ACCMOD_D                          GMC_BWTR2_ACCMOD(3)                                                 /*!< D */

/**
  * \brief Check the GMC bwtr2 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BWTR2_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BWTR2_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BWTR2_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BWTR2_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BWTR2_ACCMOD_D                   )  \
                                                 )

 /* ===== GMC BWTR3 Register definition ===== */
#define GMC_BWTR3_ADDSET_MASK                  BITS(0,3)                                   /*!< GMC BWTR3: ADDSET Bit Mask */  
#define GMC_BWTR3_ADDSET_OFS                   0U                                          /*!< GMC BWTR3: ADDSET Bit Offset */
#define GMC_BWTR3_ADDSET(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC BWTR3: ADDSET Bit Value */  
#define GMC_BWTR3_ADDHLD_MASK                  BITS(4,7)                                   /*!< GMC BWTR3: ADDHLD Bit Mask */  
#define GMC_BWTR3_ADDHLD_OFS                   4U                                          /*!< GMC BWTR3: ADDHLD Bit Offset */
#define GMC_BWTR3_ADDHLD(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC BWTR3: ADDHLD Bit Value */  
#define GMC_BWTR3_DATAST_MASK                  BITS(8,15)                                   /*!< GMC BWTR3: DATAST Bit Mask */  
#define GMC_BWTR3_DATAST_OFS                   8U                                          /*!< GMC BWTR3: DATAST Bit Offset */
#define GMC_BWTR3_DATAST(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC BWTR3: DATAST Bit Value */  
#define GMC_BWTR3_BUSTURN_MASK                 BITS(16,19)                                   /*!< GMC BWTR3: BUSTURN Bit Mask */  
#define GMC_BWTR3_BUSTURN_OFS                  16U                                          /*!< GMC BWTR3: BUSTURN Bit Offset */
#define GMC_BWTR3_BUSTURN(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC BWTR3: BUSTURN Bit Value */  
#define GMC_BWTR3_ACCMOD_MASK                  BITS(28,29)                                   /*!< GMC BWTR3: ACCMOD Bit Mask */  
#define GMC_BWTR3_ACCMOD_OFS                   28U                                          /*!< GMC BWTR3: ACCMOD Bit Offset */
#define GMC_BWTR3_ACCMOD(regval)               (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< GMC BWTR3: ACCMOD Bit Value */  
#define GMC_BWTR3_ACCMOD_A                          GMC_BWTR3_ACCMOD(0)                                                 /*!< A */
#define GMC_BWTR3_ACCMOD_B                          GMC_BWTR3_ACCMOD(1)                                                 /*!< B */
#define GMC_BWTR3_ACCMOD_C                          GMC_BWTR3_ACCMOD(2)                                                 /*!< C */
#define GMC_BWTR3_ACCMOD_D                          GMC_BWTR3_ACCMOD(3)                                                 /*!< D */

/**
  * \brief Check the GMC bwtr3 accmod bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid accmod bits.
  * \retval 1 This is a valid accmod bits.
  */
#define IS_GMC_BWTR3_ACCMOD(regval)                 (\
                                           ((regval) == GMC_BWTR3_ACCMOD_A                   ) || \
                                           ((regval) == GMC_BWTR3_ACCMOD_B                   ) || \
                                           ((regval) == GMC_BWTR3_ACCMOD_C                   ) || \
                                           ((regval) == GMC_BWTR3_ACCMOD_D                   )  \
                                                 )

 /* ===== GMC BTO Register definition ===== */
#define GMC_BTO_TIME_MASK                    BITS(0,31)                                   /*!< GMC BTO: TIME Bit Mask */  
#define GMC_BTO_TIME_OFS                     0U                                          /*!< GMC BTO: TIME Bit Offset */
#define GMC_BTO_TIME(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< GMC BTO: TIME Bit Value */  
 
 /* ===== GMC SDCR0 Register definition ===== */
#define GMC_SDCR0_NC_MASK                      BITS(0,1)                                   /*!< GMC SDCR0: NC Bit Mask */  
#define GMC_SDCR0_NC_OFS                       0U                                          /*!< GMC SDCR0: NC Bit Offset */
#define GMC_SDCR0_NC(regval)                   (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< GMC SDCR0: NC Bit Value */  
#define GMC_SDCR0_NC_8BITS                          GMC_SDCR0_NC(0)                                                 /*!< 8BITS */
#define GMC_SDCR0_NC_9BITS                          GMC_SDCR0_NC(1)                                                 /*!< 9BITS */
#define GMC_SDCR0_NC_10BITS                         GMC_SDCR0_NC(2)                                                 /*!< 10BITS */
#define GMC_SDCR0_NC_11BITS                         GMC_SDCR0_NC(3)                                                 /*!< 11BITS */

/**
  * \brief Check the GMC sdcr0 nc bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid nc bits.
  * \retval 1 This is a valid nc bits.
  */
#define IS_GMC_SDCR0_NC(regval)                     (\
                                               ((regval) == GMC_SDCR0_NC_8BITS               ) || \
                                               ((regval) == GMC_SDCR0_NC_9BITS               ) || \
                                               ((regval) == GMC_SDCR0_NC_10BITS              ) || \
                                               ((regval) == GMC_SDCR0_NC_11BITS              )  \
                                                 )

#define GMC_SDCR0_NR_MASK                      BITS(2,3)                                   /*!< GMC SDCR0: NR Bit Mask */  
#define GMC_SDCR0_NR_OFS                       2U                                          /*!< GMC SDCR0: NR Bit Offset */
#define GMC_SDCR0_NR(regval)                   (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< GMC SDCR0: NR Bit Value */  
#define GMC_SDCR0_NR_11BITS                         GMC_SDCR0_NR(0)                                                 /*!< 11BITS */
#define GMC_SDCR0_NR_12BITS                         GMC_SDCR0_NR(1)                                                 /*!< 12BITS */
#define GMC_SDCR0_NR_13BITS                         GMC_SDCR0_NR(2)                                                 /*!< 13BITS */

/**
  * \brief Check the GMC sdcr0 nr bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid nr bits.
  * \retval 1 This is a valid nr bits.
  */
#define IS_GMC_SDCR0_NR(regval)                     (\
                                               ((regval) == GMC_SDCR0_NR_11BITS              ) || \
                                               ((regval) == GMC_SDCR0_NR_12BITS              ) || \
                                               ((regval) == GMC_SDCR0_NR_13BITS              )  \
                                                 )

#define GMC_SDCR0_MWID_MASK                    BITS(4,5)                                   /*!< GMC SDCR0: MWID Bit Mask */  
#define GMC_SDCR0_MWID_OFS                     4U                                          /*!< GMC SDCR0: MWID Bit Offset */
#define GMC_SDCR0_MWID(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< GMC SDCR0: MWID Bit Value */  
#define GMC_SDCR0_MWID_8BITS                        GMC_SDCR0_MWID(0)                                                 /*!< 8BITS */
#define GMC_SDCR0_MWID_16BITS                       GMC_SDCR0_MWID(1)                                                 /*!< 16BITS */
#define GMC_SDCR0_MWID_32BITS                       GMC_SDCR0_MWID(2)                                                 /*!< 32BITS */

/**
  * \brief Check the GMC sdcr0 mwid bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mwid bits.
  * \retval 1 This is a valid mwid bits.
  */
#define IS_GMC_SDCR0_MWID(regval)                   (\
                                             ((regval) == GMC_SDCR0_MWID_8BITS               ) || \
                                             ((regval) == GMC_SDCR0_MWID_16BITS              ) || \
                                             ((regval) == GMC_SDCR0_MWID_32BITS              )  \
                                                 )

#define GMC_SDCR0_NB                           BIT(6)                                      /*!< number of internal banks - 1'b0: 2-internal-banks: 2-internal-banks - 1'b1: 4-internal-banks: 4-internal-banks "High Prio" */
#define GMC_SDCR0_NB_OFS                       6U                                          /*!< GMC SDCR0: NB Bit Offset */
#define GMC_SDCR0_NB_VAL(regval)                   (BIT(6) & ((uint32_t)(regval) << 6))        /*!< GMC SDCR0: NB Bit Value */  
#define GMC_SDCR0_NB_2_INTERNAL_BANKS               0x0UL                                               /*!< 2_INTERNAL_BANKS */
#define GMC_SDCR0_NB_4_INTERNAL_BANKS               BIT(6)                                                   /*!< 4_INTERNAL_BANKS */

/**
  * \brief Check the GMC sdcr0 nb bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid nb bit.
  * \retval 1 This is a valid nb bit.
  */
#define IS_GMC_SDCR0_NB(regval)                     (\
                                               ((regval) == GMC_SDCR0_NB_2_INTERNAL_BANKS    ) || \
                                               ((regval) == GMC_SDCR0_NB_4_INTERNAL_BANKS    )  \
                                                 )

#define GMC_SDCR0_WE                           BIT(7)                                      /*!< Write enable - 1'b0: enabled: write access enabled  - 1'b1: ignored: write access ignored */
#define GMC_SDCR0_WE_OFS                       7U                                          /*!< GMC SDCR0: WE Bit Offset */
#define GMC_SDCR0_WE_VAL(regval)                   (BIT(7) & ((uint32_t)(regval) << 7))        /*!< GMC SDCR0: WE Bit Value */  
#define GMC_SDCR0_WE_ENABLED                        0x0UL                                               /*!< ENABLED */
#define GMC_SDCR0_WE_IGNORED                        BIT(7)                                                   /*!< IGNORED */

/**
  * \brief Check the GMC sdcr0 we bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid we bit.
  * \retval 1 This is a valid we bit.
  */
#define IS_GMC_SDCR0_WE(regval)                     (\
                                               ((regval) == GMC_SDCR0_WE_ENABLED             ) || \
                                               ((regval) == GMC_SDCR0_WE_IGNORED             )  \
                                                 )

#define GMC_SDCR0_SDCLK_MASK                   BITS(8,10)                                   /*!< GMC SDCR0: SDCLK Bit Mask */  
#define GMC_SDCR0_SDCLK_OFS                    8U                                          /*!< GMC SDCR0: SDCLK Bit Offset */
#define GMC_SDCR0_SDCLK(regval)                (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< GMC SDCR0: SDCLK Bit Value */  
#define GMC_SDCR0_SDCLK_GMC_CLK_DIV2                GMC_SDCR0_SDCLK(1)                                                 /*!< GMC_CLK_DIV2 */
#define GMC_SDCR0_SDCLK_GMC_CLK_DIV4                GMC_SDCR0_SDCLK(3)                                                 /*!< GMC_CLK_DIV4 */
#define GMC_SDCR0_SDCLK_GMC_CLK_DIV6                GMC_SDCR0_SDCLK(5)                                                 /*!< GMC_CLK_DIV6 */
#define GMC_SDCR0_SDCLK_GMC_CLK_DIV8                GMC_SDCR0_SDCLK(7)                                                 /*!< GMC_CLK_DIV8 */

/**
  * \brief Check the GMC sdcr0 sdclk bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid sdclk bits.
  * \retval 1 This is a valid sdclk bits.
  */
#define IS_GMC_SDCR0_SDCLK(regval)                  (\
                                            ((regval) == GMC_SDCR0_SDCLK_GMC_CLK_DIV2        ) || \
                                            ((regval) == GMC_SDCR0_SDCLK_GMC_CLK_DIV4        ) || \
                                            ((regval) == GMC_SDCR0_SDCLK_GMC_CLK_DIV6        ) || \
                                            ((regval) == GMC_SDCR0_SDCLK_GMC_CLK_DIV8        )  \
                                                 )

 /* ===== GMC SDTR0 Register definition ===== */
#define GMC_SDTR0_TMRD_MASK                    BITS(0,3)                                   /*!< GMC SDTR0: TMRD Bit Mask */  
#define GMC_SDTR0_TMRD_OFS                     0U                                          /*!< GMC SDTR0: TMRD Bit Offset */
#define GMC_SDTR0_TMRD(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC SDTR0: TMRD Bit Value */  
#define GMC_SDTR0_TXSR_MASK                    BITS(4,7)                                   /*!< GMC SDTR0: TXSR Bit Mask */  
#define GMC_SDTR0_TXSR_OFS                     4U                                          /*!< GMC SDTR0: TXSR Bit Offset */
#define GMC_SDTR0_TXSR(regval)                 (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< GMC SDTR0: TXSR Bit Value */  
#define GMC_SDTR0_TRAS_MASK                    BITS(8,11)                                   /*!< GMC SDTR0: TRAS Bit Mask */  
#define GMC_SDTR0_TRAS_OFS                     8U                                          /*!< GMC SDTR0: TRAS Bit Offset */
#define GMC_SDTR0_TRAS(regval)                 (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< GMC SDTR0: TRAS Bit Value */  
#define GMC_SDTR0_TRC_MASK                     BITS(12,15)                                   /*!< GMC SDTR0: TRC Bit Mask */  
#define GMC_SDTR0_TRC_OFS                      12U                                          /*!< GMC SDTR0: TRC Bit Offset */
#define GMC_SDTR0_TRC(regval)                  (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< GMC SDTR0: TRC Bit Value */  
#define GMC_SDTR0_TWR_MASK                     BITS(16,19)                                   /*!< GMC SDTR0: TWR Bit Mask */  
#define GMC_SDTR0_TWR_OFS                      16U                                          /*!< GMC SDTR0: TWR Bit Offset */
#define GMC_SDTR0_TWR(regval)                  (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< GMC SDTR0: TWR Bit Value */  
#define GMC_SDTR0_TRP_MASK                     BITS(20,23)                                   /*!< GMC SDTR0: TRP Bit Mask */  
#define GMC_SDTR0_TRP_OFS                      20U                                          /*!< GMC SDTR0: TRP Bit Offset */
#define GMC_SDTR0_TRP(regval)                  (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< GMC SDTR0: TRP Bit Value */  
#define GMC_SDTR0_TRCD_MASK                    BITS(24,27)                                   /*!< GMC SDTR0: TRCD Bit Mask */  
#define GMC_SDTR0_TRCD_OFS                     24U                                          /*!< GMC SDTR0: TRCD Bit Offset */
#define GMC_SDTR0_TRCD(regval)                 (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< GMC SDTR0: TRCD Bit Value */  
#define GMC_SDTR0_TPWRUP_MASK                  BITS(28,31)                                   /*!< GMC SDTR0: TPWRUP Bit Mask */  
#define GMC_SDTR0_TPWRUP_OFS                   28U                                          /*!< GMC SDTR0: TPWRUP Bit Offset */
#define GMC_SDTR0_TPWRUP(regval)               (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< GMC SDTR0: TPWRUP Bit Value */  
 
 /* ===== GMC SDCMR Register definition ===== */
#define GMC_SDCMR_MODE_MASK                    BITS(0,3)                                   /*!< GMC SDCMR: MODE Bit Mask */  
#define GMC_SDCMR_MODE_OFS                     0U                                          /*!< GMC SDCMR: MODE Bit Offset */
#define GMC_SDCMR_MODE(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< GMC SDCMR: MODE Bit Value */  
#define GMC_SDCMR_MODE_NORMAL                       GMC_SDCMR_MODE(0)                                                 /*!< NORMAL */
#define GMC_SDCMR_MODE_SELF_REFRESH                 GMC_SDCMR_MODE(1)                                                 /*!< SELF_REFRESH */
#define GMC_SDCMR_MODE_LOW_POWER                    GMC_SDCMR_MODE(2)                                                 /*!< LOW_POWER */

/**
  * \brief Check the GMC sdcmr mode bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid mode bits.
  * \retval 1 This is a valid mode bits.
  */
#define IS_GMC_SDCMR_MODE(regval)                   (\
                                             ((regval) == GMC_SDCMR_MODE_NORMAL              ) || \
                                             ((regval) == GMC_SDCMR_MODE_SELF_REFRESH        ) || \
                                             ((regval) == GMC_SDCMR_MODE_LOW_POWER           )  \
                                                 )

#define GMC_SDCMR_CTB_MASK                     BITS(4,5)                                   /*!< GMC SDCMR: CTB Bit Mask */  
#define GMC_SDCMR_CTB_OFS                      4U                                          /*!< GMC SDCMR: CTB Bit Offset */
#define GMC_SDCMR_CTB(regval)                  (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< GMC SDCMR: CTB Bit Value */  
#define GMC_SDCMR_CTB_TARGET_NO                     GMC_SDCMR_CTB(0)                                                 /*!< TARGET_NO */
#define GMC_SDCMR_CTB_TARGET_BANK0                  GMC_SDCMR_CTB(1)                                                 /*!< TARGET_BANK0 */
#define GMC_SDCMR_CTB_TARGET_BANK1                  GMC_SDCMR_CTB(2)                                                 /*!< TARGET_BANK1 */
#define GMC_SDCMR_CTB_TARGET_BANK0_1                GMC_SDCMR_CTB(3)                                                 /*!< TARGET_BANK0_1 */

/**
  * \brief Check the GMC sdcmr ctb bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid ctb bits.
  * \retval 1 This is a valid ctb bits.
  */
#define IS_GMC_SDCMR_CTB(regval)                    (\
                                              ((regval) == GMC_SDCMR_CTB_TARGET_NO           ) || \
                                              ((regval) == GMC_SDCMR_CTB_TARGET_BANK0        ) || \
                                              ((regval) == GMC_SDCMR_CTB_TARGET_BANK1        ) || \
                                              ((regval) == GMC_SDCMR_CTB_TARGET_BANK0_1      )  \
                                                 )

#define GMC_SDCMR_NRFS_MASK                    BITS(6,9)                                   /*!< GMC SDCMR: NRFS Bit Mask */  
#define GMC_SDCMR_NRFS_OFS                     6U                                          /*!< GMC SDCMR: NRFS Bit Offset */
#define GMC_SDCMR_NRFS(regval)                 (BITS(6,9) & ((uint32_t)(regval) << 6))        /*!< GMC SDCMR: NRFS Bit Value */  
#define GMC_SDCMR_MRD_MASK                     BITS(10,22)                                   /*!< GMC SDCMR: MRD Bit Mask */  
#define GMC_SDCMR_MRD_OFS                      10U                                          /*!< GMC SDCMR: MRD Bit Offset */
#define GMC_SDCMR_MRD(regval)                  (BITS(10,22) & ((uint32_t)(regval) << 10))        /*!< GMC SDCMR: MRD Bit Value */  
 
 /* ===== GMC SDEN Register definition ===== */
#define GMC_SDEN_INIT_EN                      BIT(0)                                      /*!< trigger init process - 2'b00: no-operation: no operation - 2'b01: start-init: start init */
#define GMC_SDEN_INIT_EN_OFS                  0U                                          /*!< GMC SDEN: INIT_EN Bit Offset */
#define GMC_SDEN_INIT_EN_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< GMC SDEN: INIT_EN Bit Value */  
#define GMC_SDEN_INIT_EN_NO_OPERATION              0x0UL                                                /*!< NO_OPERATION */
#define GMC_SDEN_INIT_EN_START_INIT                BIT(0)                                                   /*!< START_INIT */

/**
  * \brief Check the GMC sden init_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid init_en bit.
  * \retval 1 This is a valid init_en bit.
  */
#define IS_GMC_SDEN_INIT_EN(regval)                (\
                                          ((regval) == GMC_SDEN_INIT_EN_NO_OPERATION        ) || \
                                          ((regval) == GMC_SDEN_INIT_EN_START_INIT          )  \
                                                 )

 /* ===== GMC SDRTR Register definition ===== */
#define GMC_SDRTR_CRE                          BIT(0)                                      /*!< clear refresh error flag - 2'b00: no-effect: no effect - 2'b01: clear-flag: clear refresh error flag */
#define GMC_SDRTR_CRE_OFS                      0U                                          /*!< GMC SDRTR: CRE Bit Offset */
#define GMC_SDRTR_CRE_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< GMC SDRTR: CRE Bit Value */  
#define GMC_SDRTR_CRE_NO_EFFECT                     0x0UL                                               /*!< NO_EFFECT */
#define GMC_SDRTR_CRE_CLEAR_FLAG                    BIT(0)                                                   /*!< CLEAR_FLAG */

/**
  * \brief Check the GMC sdrtr cre bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid cre bit.
  * \retval 1 This is a valid cre bit.
  */
#define IS_GMC_SDRTR_CRE(regval)                    (\
                                              ((regval) == GMC_SDRTR_CRE_NO_EFFECT           ) || \
                                              ((regval) == GMC_SDRTR_CRE_CLEAR_FLAG          )  \
                                                 )

#define GMC_SDRTR_TREF_MASK                    BITS(1,13)                                   /*!< GMC SDRTR: TREF Bit Mask */  
#define GMC_SDRTR_TREF_OFS                     1U                                          /*!< GMC SDRTR: TREF Bit Offset */
#define GMC_SDRTR_TREF(regval)                 (BITS(1,13) & ((uint32_t)(regval) << 1))        /*!< GMC SDRTR: TREF Bit Value */  
 
 /* ===== GMC SDSR Register definition ===== */
#define GMC_SDSR_MODES0                       BITS(0,1)                
#define GMC_SDSR_MODES0_NORMAL                     ((uint32_t)(0) << 0)                                                  /*!< NORMAL */
#define GMC_SDSR_MODES0_SELF_REFRESH               ((uint32_t)(1) << 0)                                                  /*!< SELF_REFRESH */
#define GMC_SDSR_MODES0_SOFTWARE_POWER_DOWN             ((uint32_t)(2) << 0)                                                  /*!< SOFTWARE_POWER_DOWN */
#define GMC_SDSR_MODES0_HARDWARE_POWER_DOWN             ((uint32_t)(3) << 0)                                                  /*!< HARDWARE_POWER_DOWN */

/**
  * \brief Check the GMC sdsr modes0 bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid modes0 bits.
  * \retval 1 This is a valid modes0 bits.
  */
#define IS_GMC_SDSR_MODES0(regval)                 (\
                                           ((regval) == GMC_SDSR_MODES0_NORMAL              ) || \
                                           ((regval) == GMC_SDSR_MODES0_SELF_REFRESH        ) || \
                                           ((regval) == GMC_SDSR_MODES0_SOFTWARE_POWER_DOWN ) || \
                                           ((regval) == GMC_SDSR_MODES0_HARDWARE_POWER_DOWN )  \
                                                 )

#define GMC_SDSR_INIT_STAT                    BIT(4)                                      /*!< init status - 1'b0: init_not_done: init not done - 1'b1: init_done: init done  */
#define GMC_SDSR_INIT_STAT_INIT_NOT_DONE             ((uint32_t)(0) << 4)                                                  /*!< INIT_NOT_DONE */
#define GMC_SDSR_INIT_STAT_INIT_DONE               ((uint32_t)(1) << 4)                                                  /*!< INIT_DONE */

/**
  * \brief Check the GMC sdsr init_stat bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid init_stat bit.
  * \retval 1 This is a valid init_stat bit.
  */
#define IS_GMC_SDSR_INIT_STAT(regval)              (\
                                        ((regval) == GMC_SDSR_INIT_STAT_INIT_NOT_DONE       ) || \
                                        ((regval) == GMC_SDSR_INIT_STAT_INIT_DONE           )  \
                                                 )

 /* ===== GMC MISC Register definition ===== */
#define GMC_MISC_AREF_REQ_MASK                BITS(0,7)                                   /*!< GMC MISC: AREF_REQ Bit Mask */  
#define GMC_MISC_AREF_REQ_OFS                 0U                                          /*!< GMC MISC: AREF_REQ Bit Offset */
#define GMC_MISC_AREF_REQ(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< GMC MISC: AREF_REQ Bit Value */  
#define GMC_MISC_PWD_ENT_MASK                 BITS(8,15)                                   /*!< GMC MISC: PWD_ENT Bit Mask */  
#define GMC_MISC_PWD_ENT_OFS                  8U                                          /*!< GMC MISC: PWD_ENT Bit Offset */
#define GMC_MISC_PWD_ENT(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< GMC MISC: PWD_ENT Bit Value */  
#define GMC_MISC_MAP_MODE                     BIT(16)                                      /*!< Address mapper mode - 1'b0: bank_row_column: bank_row_column - 1'b1: row_bank_column: row_bank_column */
#define GMC_MISC_MAP_MODE_OFS                 16U                                          /*!< GMC MISC: MAP_MODE Bit Offset */
#define GMC_MISC_MAP_MODE_VAL(regval)             (BIT(16) & ((uint32_t)(regval) << 16))        /*!< GMC MISC: MAP_MODE Bit Value */  
#define GMC_MISC_MAP_MODE_BANK_ROW_COLUMN             0x0UL                                                /*!< BANK_ROW_COLUMN */
#define GMC_MISC_MAP_MODE_ROW_BANK_COLUMN             BIT(16)                                                  /*!< ROW_BANK_COLUMN */

/**
  * \brief Check the GMC misc map_mode bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid map_mode bit.
  * \retval 1 This is a valid map_mode bit.
  */
#define IS_GMC_MISC_MAP_MODE(regval)               (\
                                         ((regval) == GMC_MISC_MAP_MODE_BANK_ROW_COLUMN     ) || \
                                         ((regval) == GMC_MISC_MAP_MODE_ROW_BANK_COLUMN     )  \
                                                 )

#define GMC_MISC_XOP_STATE                    BITS(17,21)                
#define GMC_MISC_AREF_ERROR                   BIT(22)                                      /*!< Auto refresh error flag, used for debug. */
 
 /* ===== GMC VER Register definition ===== */
#define GMC_VER_IDVAL                        BITS(0,23)                

void GMC_NORSRAMInit(GMC_TypeDef *gmcx, GMC_NORSRAM_InitTypeDef* Init);
void GMC_NORSRAM_TimingInit(GMC_TypeDef *gmcx, GMC_NORSRAM_InitTypeDef* Init, GMC_NORSRAM_TimingTypeDef *Timing);
void GMC_NORSRAM_ExtendedTimingInit(GMC_TypeDef *gmcx, GMC_NORSRAM_InitTypeDef* Init, GMC_NORSRAM_TimingTypeDef *Timing, uint32_t ExtendedMode);

void GMC_SDRAMInit(GMC_TypeDef *gmcx, GMC_SDRAM_InitTypeDef *Init);
void GMC_SDRAM_TimingInit(GMC_TypeDef *gmcx, GMC_SDRAM_InitTypeDef *Init, GMC_SDRAM_TimingTypeDef *Timing);
void GMC_SDRAM_SendCommand(GMC_TypeDef *gmcx, GMC_SDRAM_CommandTypeDef *Command);
void GMC_SDRAM_ProgramRefreshRate(GMC_TypeDef *gmcx, uint32_t RefreshRate);
void GMC_SDRAM_MISCInit(GMC_TypeDef *gmcx,GMC_SDRAM_MISCTypeDef *MiscInit);
void GMC_SDRAM_StartInitConfig(GMC_TypeDef *gmcx,ControlStatus Status);
FlagStatus GMC_SDRAM_GetFlag(GMC_TypeDef *gmcx, uint32_t SDRAM_FLAG);

void GMC_Config(GMC_TypeDef *gmcx, ControlStatus Status);
uint32_t GMC_GetVersion(GMC_TypeDef *gmcx);

#ifdef __cplusplus
}
#endif

#endif
/* _NS_GMC_H_ */
