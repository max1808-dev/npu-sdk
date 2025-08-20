/******************************************************************************
 * @file     ns.h
 * @brief    NMSIS Core Peripheral Access Layer Header File for
 *           ns SoC
 * @version  V1.00
 * @date     22. Nov 2019
 ******************************************************************************/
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
#ifndef __NS_H__
#define __NS_H__

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup Nuclei
  * @{
  */

/** @addtogroup NS
  * @{
  */

/** @addtogroup Configuration_of_NMSIS
  * @{
  */

/** \brief SoC Download mode definition */
typedef enum {
    DOWNLOAD_MODE_FLASHXIP = 0,         /*!< Flashxip download mode */
    DOWNLOAD_MODE_FLASH = 1,            /*!< Flash download mode */
    DOWNLOAD_MODE_ILM = 2,              /*!< ilm download mode */
    DOWNLOAD_MODE_DDR = 3,              /*!< ddr download mode */
    DOWNLOAD_MODE_MAX,
} DownloadMode_Type;

/** \brief CPU Hart ID Information */
typedef union  HartID_Info {
  struct {
    volatile  uint32_t  core_id : 1;                  /*!< core ids */
    volatile  uint32_t  processor_id : 9;             /*!< processor id */
    volatile  uint32_t  RECV : 22;                     /*!< reserved */ 
  }b;
  volatile uint32_t d;
} HartID_Info_Typedef;

/** @addtogroup Peripheral_interrupt_number_definition
  * @{
  */
/* =========================================================================================================================== */
/* ================                                Interrupt Number Definition                                ================ */
/* =========================================================================================================================== */

typedef enum IRQn
{
/* =======================================  Nuclei Core Specific Interrupt Numbers  ======================================== */

    Reserved0_IRQn            =   0,              /*!<  Internal reserved */
    Reserved1_IRQn            =   1,              /*!<  Internal reserved */
    Reserved2_IRQn            =   2,              /*!<  Internal reserved */
    SysTimerSW_IRQn           =   3,              /*!<  System Timer SW interrupt */
    Reserved3_IRQn            =   4,              /*!<  Internal reserved */
    Reserved4_IRQn            =   5,              /*!<  Internal reserved */
    Reserved5_IRQn            =   6,              /*!<  Internal reserved */
    SysTimer_IRQn             =   7,              /*!<  System Timer Interrupt */
    Reserved6_IRQn            =   8,              /*!<  Internal reserved */
    Reserved7_IRQn            =   9,              /*!<  Internal reserved */
    Reserved8_IRQn            =  10,              /*!<  Internal reserved */
    Reserved9_IRQn            =  11,              /*!<  Internal reserved */
    Reserved10_IRQn           =  12,              /*!<  Internal reserved */
    Reserved11_IRQn           =  13,              /*!<  Internal reserved */
    Reserved12_IRQn           =  14,              /*!<  Internal reserved */
    Reserved13_IRQn           =  15,              /*!<  Internal reserved */
    Reserved14_IRQn           =  16,              /*!<  Internal reserved */
    Reserved15_IRQn           =  17,              /*!<  Internal reserved */
    Reserved16_IRQn           =  18,              /*!<  Internal reserved */

/* ===========================================  NS Specific Interrupt Numbers  ========================================= */
/* ToDo: add here your device specific external interrupt numbers. 19~1023 is reserved number for user. Maxmum interrupt supported
         could get from clicinfo.NUM_INTERRUPT. According the interrupt handlers defined in startup_Device.s
         eg.: Interrupt for Timer#1       eclic_tim1_handler   ->   TIM1_IRQn */
    
    INTER_CORE_IRQn                   = 19,
    USART0_IRQn                   = 20,
    RTC0_IRQn                   = 21,
    NACC0_IRQn                   = 22,
    Reserved17_IRQn  =  23,           /*!<  Internal reserved */
    Reserved18_IRQn  =  24,           /*!<  Internal reserved */
    Reserved19_IRQn  =  25,           /*!<  Internal reserved */
    Reserved20_IRQn  =  26,           /*!<  Internal reserved */
    Reserved21_IRQn  =  27,           /*!<  Internal reserved */
    Reserved22_IRQn  =  28,           /*!<  Internal reserved */
    Reserved23_IRQn  =  29,           /*!<  Internal reserved */
    Reserved24_IRQn  =  30,           /*!<  Internal reserved */
    Reserved25_IRQn  =  31,           /*!<  Internal reserved */
    Reserved26_IRQn  =  32,           /*!<  Internal reserved */
    Reserved27_IRQn  =  33,           /*!<  Internal reserved */
    Reserved28_IRQn  =  34,           /*!<  Internal reserved */
    Reserved29_IRQn  =  35,           /*!<  Internal reserved */
    Reserved30_IRQn  =  36,           /*!<  Internal reserved */
    Reserved31_IRQn  =  37,           /*!<  Internal reserved */
    Reserved32_IRQn  =  38,           /*!<  Internal reserved */
    Reserved33_IRQn  =  39,           /*!<  Internal reserved */
    Reserved34_IRQn  =  40,           /*!<  Internal reserved */
    Reserved35_IRQn  =  41,           /*!<  Internal reserved */
    Reserved36_IRQn  =  42,           /*!<  Internal reserved */
    Reserved37_IRQn  =  43,           /*!<  Internal reserved */
    Reserved38_IRQn  =  44,           /*!<  Internal reserved */
    Reserved39_IRQn  =  45,           /*!<  Internal reserved */
    Reserved40_IRQn  =  46,           /*!<  Internal reserved */
    Reserved41_IRQn  =  47,           /*!<  Internal reserved */
    Reserved42_IRQn  =  48,           /*!<  Internal reserved */
    Reserved43_IRQn  =  49,           /*!<  Internal reserved */
    Reserved44_IRQn  =  50,           /*!<  Internal reserved */
    Reserved45_IRQn  =  51,           /*!<  Internal reserved */
    Reserved46_IRQn  =  52,           /*!<  Internal reserved */
    Reserved47_IRQn  =  53,           /*!<  Internal reserved */
    Reserved48_IRQn  =  54,           /*!<  Internal reserved */
    Reserved49_IRQn  =  55,           /*!<  Internal reserved */
    Reserved50_IRQn  =  56,           /*!<  Internal reserved */
    Reserved51_IRQn  =  57,           /*!<  Internal reserved */
    Reserved52_IRQn  =  58,           /*!<  Internal reserved */
    Reserved53_IRQn  =  59,           /*!<  Internal reserved */
    Reserved54_IRQn  =  60,           /*!<  Internal reserved */
    Reserved55_IRQn  =  61,           /*!<  Internal reserved */
    Reserved56_IRQn  =  62,           /*!<  Internal reserved */
    Reserved57_IRQn  =  63,           /*!<  Internal reserved */
    Reserved58_IRQn  =  64,           /*!<  Internal reserved */
    Reserved59_IRQn  =  65,           /*!<  Internal reserved */
    Reserved60_IRQn  =  66,           /*!<  Internal reserved */
    Reserved61_IRQn  =  67,           /*!<  Internal reserved */
    Reserved62_IRQn  =  68,           /*!<  Internal reserved */
    Reserved63_IRQn  =  69,           /*!<  Internal reserved */
    Reserved64_IRQn  =  70,           /*!<  Internal reserved */
    Reserved65_IRQn  =  71,           /*!<  Internal reserved */
    Reserved66_IRQn  =  72,           /*!<  Internal reserved */
    Reserved67_IRQn  =  73,           /*!<  Internal reserved */
    Reserved68_IRQn  =  74,           /*!<  Internal reserved */
    Reserved69_IRQn  =  75,           /*!<  Internal reserved */
    Reserved70_IRQn  =  76,           /*!<  Internal reserved */
    Reserved71_IRQn  =  77,           /*!<  Internal reserved */
    Reserved72_IRQn  =  78,           /*!<  Internal reserved */
    Reserved73_IRQn  =  79,           /*!<  Internal reserved */
    Reserved74_IRQn  =  80,           /*!<  Internal reserved */
    Reserved75_IRQn  =  81,           /*!<  Internal reserved */

    SOC_INT_MAX,
} IRQn_Type;
/**
  * @}
  */

/** @addtogroup Exception_Code_Definition
  * @{
  */
/* =========================================================================================================================== */
/* ================                                  Exception Code Definition                                ================ */
/* =========================================================================================================================== */

typedef enum EXCn {
/* =======================================  Nuclei N/NX Specific Exception Code  ======================================== */
    InsUnalign_EXCn          =   0,              /*!<  Instruction address misaligned */
    InsAccFault_EXCn         =   1,              /*!<  Instruction access fault */
    IlleIns_EXCn             =   2,              /*!<  Illegal instruction */
    Break_EXCn               =   3,              /*!<  Beakpoint */
    LdAddrUnalign_EXCn       =   4,              /*!<  Load address misaligned */
    LdFault_EXCn             =   5,              /*!<  Load access fault */
    StAddrUnalign_EXCn       =   6,              /*!<  Store or AMO address misaligned */
    StAccessFault_EXCn       =   7,              /*!<  Store or AMO access fault */
    UmodeEcall_EXCn          =   8,              /*!<  Environment call from User mode */
    MmodeEcall_EXCn          =  11,              /*!<  Environment call from Machine mode */
    NMI_EXCn                 = 0xfff,            /*!<  NMI interrupt */
} EXCn_Type;

/* =========================================================================================================================== */
/* ================                           Processor and Core Peripheral Section                           ================ */
/* =========================================================================================================================== */

/* ToDo: set the defines according your Device */
/* ToDo: define the correct core revision */
#if __riscv_xlen == 32

#ifndef __NUCLEI_CORE_REV
#define __NUCLEI_N_REV            0x0104    /*!< Core Revision r1p4 */
#else
#define __NUCLEI_N_REV            __NUCLEI_CORE_REV
#endif
typedef uint32_t addr_xlen   ;

#elif __riscv_xlen == 64

#ifndef __NUCLEI_CORE_REV
#define __NUCLEI_NX_REV           0x0100    /*!< Core Revision r1p0 */
#else
#define __NUCLEI_NX_REV           __NUCLEI_CORE_REV
#endif
typedef uint64_t addr_xlen   ;
#endif /* __riscv_xlen == 64 */

extern volatile HartID_Info_Typedef hart_id;
/* ToDo: define the correct core features for the  */
#define __ECLIC_PRESENT           1                     /*!< Set to 1 if ECLIC is present */
#define __ECLIC_BASEADDR          0xc020000UL  /*!< Set to ECLIC baseaddr of your device */
#define __ECLIC_INTNUM            64        /*!< Set to 1 - 1024, total interrupt number of ECLIC Unit */

#define __PLIC_PRESENT            0                     /*!< Set to 1 if PLIC is present */

#define __SYSTIMER_PRESENT        1                     /*!< Set to 1 if System Timer is present */
#define __SYSTIMER_BASEADDR       0xc030000UL  /*!< Set to SysTimer baseaddr of your device */
#define __CLUSTER_IDU_PRESENT     1                       /*!< Set to 1 if cluster idu Unit is present */
#define __CLUSTER_IDU_BASEADDR    0xc050000UL /*!< Set to cluster idu baseaddr of your device */
#define __PPI_BASE_ADDR       0x10000000
/*!< Set to 0, 1, or 2, 0 not present, 1 single floating point unit present, 2 double floating point unit present */
#if !defined(__riscv_flen)
#define __FPU_PRESENT             0
#elif __riscv_flen == 32
#define __FPU_PRESENT             1
#else
#define __FPU_PRESENT             2
#endif

/* __riscv_bitmanip/__riscv_dsp/__riscv_vector is introduced
 * in nuclei gcc 10.2 when b/p/v extension compiler option is selected.
 * For example:
 * -march=rv32imacb -mabi=ilp32 : __riscv_bitmanip macro will be defined
 * -march=rv32imacp -mabi=ilp32 : __riscv_dsp macro will be defined
 * -march=rv64imacv -mabi=lp64 : __riscv_vector macro will be defined
 */
#if defined(__riscv_bitmanip)
#define __BITMANIP_PRESENT        1                     /*!< Set to 1 if Bitmainpulation extension is present */
#else
#define __BITMANIP_PRESENT        0                     /*!< Set to 1 if Bitmainpulation extension is present */
#endif
#if defined(__riscv_dsp)
#define __DSP_PRESENT             1                     /*!< Set to 1 if Partial SIMD(DSP) extension is present */
#else
#define __DSP_PRESENT             0                     /*!< Set to 1 if Partial SIMD(DSP) extension is present */
#endif
#if defined(__riscv_vector)
#define __VECTOR_PRESENT          1                     /*!< Set to 1 if Vector extension is present */
#else
#define __VECTOR_PRESENT          0                     /*!< Set to 1 if Vector extension is present */
#endif

#define __PMP_PRESENT             1                     /*!< Set to 1 if PMP is present */
#define __PMP_ENTRY_NUM           8               /*!< Set to 8 or 16, the number of PMP entries */

#define __ICACHE_PRESENT          1                  /*!< Set to 1 if I-Cache is present */

#define __DCACHE_PRESENT          1                  /*!< Set to 1 if D-Cache is present */
#define __CCM_PRESENT           1                       /*!< Set to 1 if Cache Control and Mantainence Unit is present */
#define __Vendor_SysTickConfig    0                            /*!< Set to 1 if different SysTick Config is used */
#define __Vendor_EXCEPTION        0                            /*!< Set to 1 if vendor exception hander is present */

#ifndef __HARTID_OFFSET
/**
 * If your hart index is different to your hartid, you must define this __HARTID_OFFSET macro.
 * For example, if your cpu has 4 harts, and hartid start from 3, so the __HARTID_OFFSET should set to 3.
 * Which means hartid 3-6 means hart index 0-3, this is useful for the timer software interrupt and timer interrupt trigger register location
 */
#define __HARTID_OFFSET             hart_id.b.processor_id
#endif

/* Define boot hart id */
#ifndef BOOT_HARTID
/**
 * Choosen boot hart id in current cluster when in soc system, need to align with the value defined in startup_<Device>.S,
 * should start from 0, taken the mhartid bit 0-7 value
 */
#define BOOT_HARTID                 hart_id.b.core_id
#endif

/** @} */ /* End of group Configuration_of_NMSIS */

#include <nmsis_core.h>                            /*!< Nuclei N/NX class processor and core peripherals */
/* ToDo: include your system_ns.h file
         replace 'Device' with your device name */
#include "system_ns.h"                    /*!< ns System */

/* ========================================  Start of section using anonymous unions  ======================================== */
#if   defined (__GNUC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

#define RTC_FREQ 32768

#define SOC_TIMER_FREQ RTC_FREQ
/* =========================================================================================================================== */
/* ================                            Device Specific Peripheral Section                             ================ */
/* =========================================================================================================================== */

/** @addtogroup Device_Peripheral_peripherals
  * @
  */

/****************************************************************************
 * TODO: Platform definitions
 *****************************************************************************/

#define SOC_ECLIC_NUM_INTERRUPTS    64

#define SOC_MTIMER_HANDLER          eclic_mtip_handler
#define SOC_SOFTINT_HANDLER         eclic_msip_handler

#define GPIO_BIT_ALL_ZERO           (0x0)
#define GPIO_BIT_ALL_ONE            (0xFFFFFFFF)

/* enum definitions */
typedef enum {
    DISABLE = 0,
    ENABLE = !DISABLE
} EventStatus, ControlStatus, FunctionalState;

typedef enum {
    FALSE = 0,
    TRUE = !FALSE
} BOOL;

typedef enum {
    RESET = 0,
    SET = 1,
    MAX = 0X7FFFFFFF
} FlagStatus;

typedef enum {
    ERROR = 0,
    SUCCESS = !ERROR
} ErrStatus;

/**
  * \brief  usart Register Structure definition
  */
typedef struct {
  __IOM uint32_t  TXDATA;                                   /*!< Offset: 0x0 RW TXDATA Register */
  __IOM uint32_t  RXDATA;                                   /*!< Offset: 0x4 RW RXDATA Register */
  __IOM uint32_t  TXCTRL;                                   /*!< Offset: 0x8 RW TXCTRL Register */
  __IOM uint32_t  RXCTRL;                                   /*!< Offset: 0xc RW RXCTRL Register */
  __IOM uint32_t  INT_EN;                                   /*!< Offset: 0x10 RW INT EN Register */
  __IOM uint32_t  STATUS;                                   /*!< Offset: 0x14 RW STATUS Register */
  __IOM uint32_t  DIV;                                      /*!< Offset: 0x18 RW DIV Register */
  __IOM uint32_t  SETUP;                                    /*!< Offset: 0x1c RW SETUP Register */
  __IM  uint32_t  RESERVECD8[1];                            /*!< Offset: 0x20 RO RESERVECD8[1] Register */
  __IOM uint32_t  RX_SIZE;                                  /*!< Offset: 0x24 RW RX SIZE Register */
  __IM  uint32_t  RESERVECD10[2];                           /*!< Offset: 0x28 RO RESERVECD10[2] Register */
  __IOM uint32_t  TX_SIZE;                                  /*!< Offset: 0x30 RW TX SIZE Register */
  __IM  uint32_t  RESERVECD13[4];                           /*!< Offset: 0x34 RO RESERVECD13[4] Register */
  __IOM uint32_t  RX_IDLE;                                  /*!< Offset: 0x44 RW RX IDLE Register */
  __IOM uint32_t  RX_WM;                                    /*!< Offset: 0x48 RW RX WM Register */
  __IOM uint32_t  RX_FIFO_LEFT_ENTRY;                       /*!< Offset: 0x4c RW RX FIFO LEFT ENTRY Register */
  __IOM uint32_t  TX_FIFO_LEFT_ENTRY;                       /*!< Offset: 0x50 RW TX FIFO LEFT ENTRY Register */
  __IOM uint32_t  TX_DATASIZE;                              /*!< Offset: 0x54 RW TX DATASIZE Register */
  __IOM uint32_t  RX_DATASIZE;                              /*!< Offset: 0x58 RW RX DATASIZE Register */
  __IOM uint32_t  RX_LOW_LEVEL_CNT;                         /*!< Offset: 0x5c RW RX LOW LEVEL CNT Register */
  __IM  uint32_t  RESERVECD24[8];                           /*!< Offset: 0x60 RO RESERVECD24[8] Register */
  __IOM uint32_t  IP_VERSION;                               /*!< Offset: 0x80 RW IP VERSION Register */
}USART_TypeDef;

typedef struct {
    __IOM uint32_t SYSRESET;
    __IOM uint32_t NMI;
    __IOM uint32_t DCLS;
} MISC_CTL_TypeDef;

typedef struct {
    __IOM uint32_t CRH;                           /*!< Offset: 0x000 (R/W) RTC Control register high */
    __IOM uint32_t CRL;                           /*!< Offset: 0x004 (R/W) RTC Control register low */
    __IOM uint32_t PRL;                           /*!< Offset: 0x008 (R/W) RTC Prescaler register */
    __IOM uint32_t DIV;                           /*!< Offset: 0x00C (R/W) RTC Prescaler counter register */
    __IOM uint32_t CNTH;                          /*!< Offset: 0x010 (R/W) RTC Counter register high */
    __IOM uint32_t CNTL;                          /*!< Offset: 0x014 (R/W) RTC Counter register low */
    __IOM uint32_t ALRH;                          /*!< Offset: 0x018 (R/W) RTC Alarm register high */
    __IOM uint32_t ALRL;                          /*!< Offset: 0x01C (R/W) RTC Alarm register low */
    __IOM uint32_t CALR;                          /*!< Offset: 0x020 (R/W) RTC Calibration register low */
    __IOM uint32_t VER;                           /*!< Offset: 0x024 (R/W) RTC IP version register */

} RTC_TypeDef;

typedef struct {
    __IOM uint32_t CR1;                          /*!< Offset: 0x000 (R/W) ADV-TIMER Control register 1 */
    __IOM uint32_t CR2;                          /*!< Offset: 0x004 (R/W) ADV-TIMER Control register 2 */
    __IOM uint32_t SMCR;                         /*!< Offset: 0x008 (R/W) ADV-TIMER Slave mode contorl register */
    __IOM uint32_t DIER;                         /*!< Offset: 0x00C (R/W) ADV-TIMER DMA/interrupt enable register */
    __IOM uint32_t SR;                           /*!< Offset: 0x010 (R/W) ADV-TIMER Status register */
    __IOM uint32_t EGR;                          /*!< Offset: 0x014 (R/W) ADV-TIMER Event generation register */
    __IOM uint32_t CCMR1;                        /*!< Offset: 0x018 (R/W) ADV-TIMER Capture/compare mode register 1 */
    __IOM uint32_t CCMR2;                        /*!< Offset: 0x01C (R/W) ADV-TIMER Capture/compare mode register 2 */
    __IOM uint32_t CCER;                         /*!< Offset: 0x020 (R/W) ADV-TIMER Capture/compare enable register */
    __IOM uint32_t CNT;                          /*!< Offset: 0x024 (R/W) ADV-TIMER Counter register */
    __IOM uint32_t PSC;                          /*!< Offset: 0x028 (R/W) ADV-TIMER Perscaler register */
    __IOM uint32_t ARR;                          /*!< Offset: 0x02C (R/W) ADV-TIMER Auto-reload register */
    __IOM uint32_t RCR;                          /*!< Offset: 0x030 (R/W) ADV-TIMER Repetition counter register */
    __IOM uint32_t CCR1;                         /*!< Offset: 0x034 (R/W) ADV-TIMER Capture/compare register 1 */
    __IOM uint32_t CCR2;                         /*!< Offset: 0x038 (R/W) ADV-TIMER Capture/compare register 2 */
    __IOM uint32_t CCR3;                         /*!< Offset: 0x03C (R/W) ADV-TIMER Capture/compare register 3 */
    __IOM uint32_t CCR4;                         /*!< Offset: 0x040 (R/W) ADV-TIMER Capture/compare register 4 */
    __IOM uint32_t BDTR;                         /*!< Offset: 0x044 (R/W) ADV-TIMER Break and dead-time register */
    __IOM uint32_t DCR;                          /*!< Offset: 0x048 (R/W) ADV-TIMER DMA control register */
    __IOM uint32_t DMAR;                         /*!< Offset: 0x04C (R/W) ADV-TIMER DMA address for full transfer */
    __IOM uint32_t VER;                          /*!< Offset: 0x050 (R/W) ADV-TIMER IP version register */
} ADVANCED_TIMER_TypeDef;

/**
  * \brief  nacc Register Structure definition
  */
typedef struct {
  __IOM uint32_t  NACC_CTRL;                                /*!< Offset: 0x0 RW NACC CTRL Register */
  __IOM uint32_t  NACC_KERNEL;                              /*!< Offset: 0x4 RW NACC KERNEL Register */
  __IOM uint32_t  NACC_IN_FM;                               /*!< Offset: 0x8 RW NACC IN FM Register */
  __IOM uint32_t  NACC_OUT_FM;                              /*!< Offset: 0xc RW NACC OUT FM Register */
  __IOM uint32_t  NACC_PADDING;                             /*!< Offset: 0x10 RW NACC PADDING Register */
  __IOM uint32_t  NACC_INT_EN;                              /*!< Offset: 0x14 RW NACC INT EN Register */
  __IOM uint32_t  NACC_INT_STATUS;                          /*!< Offset: 0x18 RW NACC INT STATUS Register */
  __IOM uint32_t  NACC_ELEMENTWISE;                         /*!< Offset: 0x1c RW NACC ELEMENTWISE Register */
  __IOM uint32_t  NACC_QUANT_MUL_DMA_ADDR;                  /*!< Offset: 0x20 RW NACC QUANT MUL DMA ADDR Register */
  __IOM uint32_t  NACC_QUANT_SHIFT_DMA_ADDR;                /*!< Offset: 0x24 RW NACC QUANT SHIFT DMA ADDR Register */
  __IOM uint32_t  NACC_ACT_MAX;                             /*!< Offset: 0x28 RW NACC ACT MAX Register */
  __IOM uint32_t  NACC_ACT_MIN;                             /*!< Offset: 0x2c RW NACC ACT MIN Register */
  __IOM uint32_t  NACC_MATRIX_A;                            /*!< Offset: 0x30 RW NACC MATRIX A Register */
  __IOM uint32_t  NACC_MATRIX_B;                            /*!< Offset: 0x34 RW NACC MATRIX B Register */
  __IOM uint32_t  NACC_ACT_PARA;                            /*!< Offset: 0x38 RW NACC ACT PARA Register */
  __IOM uint32_t  NACC_IN_ACT_DMA_ADDR;                     /*!< Offset: 0x3c RW NACC IN ACT DMA ADDR Register */
  __IOM uint32_t  NACC_BIAS_DMA_ADDR;                       /*!< Offset: 0x40 RW NACC BIAS DMA ADDR Register */
  __IOM uint32_t  NACC_IN_K_DMA_ADDR;                       /*!< Offset: 0x44 RW NACC IN K DMA ADDR Register */
  __IOM uint32_t  NACC_IN_FM_DMA_ADDR;                      /*!< Offset: 0x48 RW NACC IN FM DMA ADDR Register */
  __IOM uint32_t  NACC_OUT_DMA_ADDR;                        /*!< Offset: 0x4c RW NACC OUT DMA ADDR Register */
  __IM  uint32_t  RESERVECD20[5];                           /*!< Offset: 0x50 RO RESERVECD20[5] Register */
  __IOM uint32_t  NACC_FM_OFFSET;                           /*!< Offset: 0x64 RW NACC FM OFFSET Register */
  __IOM uint32_t  NACC_DMA_OFFSET;                          /*!< Offset: 0x68 RW NACC DMA OFFSET Register */
  __IOM uint32_t  NACC_CONV_K_TRANS_LEN;                    /*!< Offset: 0x6c RW NACC CONV K TRANS LEN Register */
  __IOM uint32_t  NACC_CONV_FM_TRANS_LEN;                   /*!< Offset: 0x70 RW NACC CONV FM TRANS LEN Register */
  __IOM uint32_t  NACC_DMA_OUT_TRANS_LEN;                   /*!< Offset: 0x74 RW NACC DMA OUT TRANS LEN Register */
  __IOM uint32_t  NACC_FULL_CONV_PARA;                      /*!< Offset: 0x78 RW NACC FULL CONV PARA Register */
  __IOM uint32_t  NACC_DMA_PARA1;                           /*!< Offset: 0x7c RW NACC DMA PARA1 Register */
  __IOM uint32_t  NACC_DMA_PARA2;                           /*!< Offset: 0x80 RW NACC DMA PARA2 Register */
  __IOM uint32_t  NACC_DMA_PARA3;                           /*!< Offset: 0x84 RW NACC DMA PARA3 Register */
  __IOM uint32_t  NACC_DMA_PARA4;                           /*!< Offset: 0x88 RW NACC DMA PARA4 Register */
  __IOM uint32_t  NACC_BATCH_SIZE;                          /*!< Offset: 0x8c RW NACC BATCH SIZE Register */
  __IOM uint32_t  NACC_MEM_RANGE;                           /*!< Offset: 0x90 RW NACC MEM RANGE Register */
  __IOM uint32_t  NACC_DMA_OFFSET1;                         /*!< Offset: 0x94 RW NACC DMA OFFSET1 Register */
  __IOM uint32_t  NACC_DMA_OFFSET2;                         /*!< Offset: 0x98 RW NACC DMA OFFSET2 Register */
  __IM  uint32_t  RESERVECD39[2];                           /*!< Offset: 0x9c RO RESERVECD39[2] Register */
  __IOM uint32_t  NACC_FIX_QUANT_MULT;                      /*!< Offset: 0xa4 RW NACC FIX QUANT MULT Register */
  __IOM uint32_t  NACC_FIX_QUANT_SHIFT;                     /*!< Offset: 0xa8 RW NACC FIX QUANT SHIFT Register */
  __IOM uint32_t  NACC_FM_CH;                               /*!< Offset: 0xac RW NACC FM CH Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT;                         /*!< Offset: 0xb0 RW NACC IN FM SPLIT Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT;                        /*!< Offset: 0xb4 RW NACC OUT FM SPLIT Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT_LEN;                    /*!< Offset: 0xb8 RW NACC OUT FM SPLIT LEN Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_W_OFFSET;                /*!< Offset: 0xbc RW NACC IN FM SPLIT W OFFSET Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_W_OFFSET1;               /*!< Offset: 0xc0 RW NACC IN FM SPLIT W OFFSET1 Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_H_OFFSET;                /*!< Offset: 0xc4 RW NACC IN FM SPLIT H OFFSET Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_H_OFFSET1;               /*!< Offset: 0xc8 RW NACC IN FM SPLIT H OFFSET1 Register */
  __IOM uint32_t  NACC_IN_FM_SPLIT_H_OFFSET2;               /*!< Offset: 0xcc RW NACC IN FM SPLIT H OFFSET2 Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT_H_OFFSET;               /*!< Offset: 0xd0 RW NACC OUT FM SPLIT H OFFSET Register */
  __IOM uint32_t  NACC_OUT_FM_SPLIT_H_OFFSET1;              /*!< Offset: 0xd4 RW NACC OUT FM SPLIT H OFFSET1 Register */
  __IOM uint32_t  NACC_BROADCAST_CTRL;                      /*!< Offset: 0xd8 RW NACC BROADCAST CTRL Register */
  __IOM uint32_t  NACC_BROADCAST_CTRL1;                     /*!< Offset: 0xdc RW NACC BROADCAST CTRL1 Register */
  __IOM uint32_t  NACC_BROADCAST_DMA;                       /*!< Offset: 0xe0 RW NACC BROADCAST DMA Register */
  __IOM uint32_t  NACC_BROADCAST_SPLIT;                     /*!< Offset: 0xe4 RW NACC BROADCAST SPLIT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT1_MULT;                 /*!< Offset: 0xe8 RW NACC ELEMENT QUANT1 MULT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT1_SHIFT;                /*!< Offset: 0xec RW NACC ELEMENT QUANT1 SHIFT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT2_MULT;                 /*!< Offset: 0xf0 RW NACC ELEMENT QUANT2 MULT Register */
  __IOM uint32_t  NACC_ELEMENT_QUANT2_SHIFT;                /*!< Offset: 0xf4 RW NACC ELEMENT QUANT2 SHIFT Register */
  __IOM uint32_t  NACC_PARA_MEM_RANGE;                      /*!< Offset: 0xf8 RW NACC PARA MEM RANGE Register */
  __IOM uint32_t  NACC_VERSION;                             /*!< Offset: 0xfc RW NACC VERSION Register */
}NACC_TypeDef;

/* =========================================  End of section using anonymous unions  ========================================= */
#if defined (__GNUC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

/* =========================================================================================================================== */
/* ================                          Device Specific Peripheral Address Map                           ================ */
/* =========================================================================================================================== */

/* ToDo: add here your device peripherals base addresses
         following is an example for timer */
/** @addtogroup Device_Peripheral_peripheralAddr
  * @{
  */
/* Peripheral and SRAM base address */
#define ONCHIP_ILM_BASE                       (0x08000000UL)          /*!< (ILM       ) Base Address */
#define ONCHIP_ILM_SIZE                       (0x100000)
#define ONCHIP_DLM_BASE                       (0x08100000UL)          /*!< (DLM       ) Base Address */
#define ONCHIP_DLM_SIZE                       (0x100000)

/* Peripheral memory map */

#define MISC_CTL_BASE                             (0x18100000UL)

#define CORE0_SLV_LM_BASE                         (0x8000000UL)

#define USART0_BASE                               (0x10120000UL)

#define RTC0_BASE                                 (0x100d0000UL)

#define XIL_DDR4_AXI_RW_BASE                      (0x80000000UL)

#define NACC0_BASE                                (0x150a0000UL)

#define NACC0_RAM_BASE                            (0x4f000000UL)

#define NACC0_RAM_SIZE                            (0x40000UL)
#define NACC0_RAM_MASK                            (BITS(31,18))

#define SRAM0_MEM_BASE                            (0x30000000UL)

#define SRAM0_MEM_SIZE                            (0x100000UL)
#define SRAM0_MEM_MASK                            (BITS(31,20))

#define SOC_GLUE_BASE                             (0x10000000UL)

#define IDU_BASE                                  (0x10010000UL)

#define IOMUX_BASE                                (0x18000000UL)

/** @} */ /* End of group Device_Peripheral_peripheralAddr */

/* =========================================================================================================================== */
/* ================                                  Peripheral declaration                                   ================ */
/* =========================================================================================================================== */

/* ToDo: add here your device peripherals pointer definitions
         following is an example for timer */
/** @addtogroup Device_Peripheral_declaration
  * @{
  */

#define MISC_CTL                                  ((MISC_CTL_TypeDef *) MISC_CTL_BASE)

#define CORE0_SLV_LM                              ((N600_SLV_LM_TypeDef *) CORE0_SLV_LM_BASE)

#define USART0                                    ((USART_TypeDef *) USART0_BASE)

#define RTC0                                      ((RTC_TypeDef *) RTC0_BASE)

#define XIL_DDR4_AXI_RW                           ((XIL_DDR4_AXI_RW_TypeDef *) XIL_DDR4_AXI_RW_BASE)

#define NACC0                                     ((NACC_TypeDef *) NACC0_BASE)

#define NACC0_RAM                                 ((NACC_RAM_TypeDef *) NACC0_RAM_BASE)

#define SRAM0_MEM                                 ((ICB_SRAM_MEM_TypeDef *) SRAM0_MEM_BASE)

#define SOC_GLUE                                  ((SOC_GLUE_TypeDef *) SOC_GLUE_BASE)

#define IDU                                       ((IDU_TypeDef *) IDU_BASE)

/**
  * @}
  */

/** @addtogroup UDMA_Information
  * @{
  */

/**
  * @}
  */

#define ILM_LOCAL_BASE (0x08000000U)
#define ILM_SIZE_IN_BYTE (0x100000U)
#define DLM_LOCAL_BASE (0x08100000U)
#define DLM_SIZE_IN_BYTE (0x100000U)

#define ILM_SYSTEM_BASE (0x8000000U)
#define DLM_SYSTEM_BASE (0x8000000U+0x100000U)

#define ADDRESS_IN_ILM(address)     ((ILM_LOCAL_BASE) <= (address)) &&     ((ILM_LOCAL_BASE + ILM_SIZE_IN_BYTE) > (address))
#define ADDRESS_IN_DLM(address)     ((DLM_LOCAL_BASE) <= (address)) &&     ((DLM_LOCAL_BASE + DLM_SIZE_IN_BYTE) > (address))
#define ADDRESS_IN_DLM_SYSTEM(address)     ((DLM_SYSTEM_BASE) <= (address)) &&     ((DLM_SYSTEM_BASE + DLM_SIZE_IN_BYTE) > (address))

#define ADDRESS_IN_ILM_SYSTEM(address)     ((ILM_SYSTEM_BASE) <= (address)) &&     ((ILM_SYSTEM_BASE + ILM_SIZE_IN_BYTE) > (address))
#define ADDRESS_IN_DLM_SYSTEM(address)     ((DLM_SYSTEM_BASE) <= (address)) &&     ((DLM_SYSTEM_BASE + DLM_SIZE_IN_BYTE) > (address))

#define SMP_DLM_TO_SYSTEM(core_id,address)     (DLM_SYSTEM_BASE + (address) - (DLM_LOCAL_BASE)+ (core_id*__SMP_DMA_ADDR_OFFSET))
#define SMP_ILM_TO_SYSTEM(core_id,address)     (ILM_SYSTEM_BASE + (address) - (ILM_LOCAL_BASE)+ (core_id*__SMP_DMA_ADDR_OFFSET))

#define DLM_TO_SYSTEM(address)     (DLM_SYSTEM_BASE + (address) - (DLM_LOCAL_BASE))
#define ILM_TO_SYSTEM(address)     (ILM_SYSTEM_BASE + (address) - (ILM_LOCAL_BASE))
#define SYSTEM_TO_DLM(address)     ((address) - DLM_SYSTEM_BASE + (DLM_LOCAL_BASE))
#define SYSTEM_TO_ILM(address)     ((address) - ILM_SYSTEM_BASE + (ILM_LOCAL_BASE))

#define ADDR_CHECK(addr,uplimit,lowlimit)   ((uint32_t)(addr)<=(uint32_t)(uplimit))&&((uint32_t)(addr)>=(uint32_t)(lowlimit))
#define DLM_ADDR_CHECK(addr)                 ADDR_CHECK(addr,ONCHIP_DLM_BASE+ONCHIP_DLM_SIZE,ONCHIP_DLM_BASE)   
#if defined(__SMP_DMA_ADDR_OFFSET) && __SMP_DMA_ADDR_OFFSET>0
#define CAL_ADDR(addr)    ( ADDRESS_IN_ILM(addr) ? SMP_ILM_TO_SYSTEM(hart_id.b.core_id,addr) : ADDRESS_IN_DLM(addr) ? SMP_ILM_TO_SYSTEM(hart_id.b.core_id,addr) : addr )                                                                                   
#define CAL_ADDR_LO(addr)   (ADDR32((CAL_ADDR(ADDR64(addr))&0xFFFFFFFF)))
#define CAL_ADDR_HI(addr)   (ADDR32(((CAL_ADDR(ADDR64(addr)))>>32)&0xFFFFFFFF))
#else  
#define CAL_ADDR(addr)    ( ADDRESS_IN_ILM(addr) ? ILM_TO_SYSTEM(addr) : ADDRESS_IN_DLM(addr) ? DLM_TO_SYSTEM(addr):addr)    
#define CAL_ADDR_LO(addr)   (CAL_ADDR((ADDR32(addr))&0xFFFFFFFF))
#define CAL_ADDR_HI(addr)   (((CAL_ADDR(ADDR32(addr)))>>32)&0xFFFFFFFF)
#endif

#define UNUSED(x)                           ((void)(x))
/* Macros for Bit Operations */
#define _REG8P(p, i)                        ((volatile uint8_t *) ((uintptr_t)((p) + (i))))
#define _REG16P(p, i)                       ((volatile uint16_t *) ((uintptr_t)((p) + (i))))
#define _REG32P(p, i)                       ((volatile uint32_t *) ((uintptr_t)((p) + (i))))
#define _REG64P(p, i)                       ((volatile uint64_t *) ((uintptr_t)((p) + (i))))
#define _REG8(p, i)                         (*(_REG8P(p, i)))
#define _REG16(p, i)                        (*(_REG16P(p, i)))
#define _REG32(p, i)                        (*(_REG32P(p, i)))
#define _REG64(p, i)                        (*(_REG64P(p, i)))
#define REG8(addr)                          _REG8((addr), 0)
#define REG16(addr)                         _REG16((addr), 0)
#define REG32(addr)                         _REG32((addr), 0)
#define REG64(addr)                         _REG64((addr), 0)

/* Macros for Bit Operations */
#if __riscv_xlen == 32
#define BITMASK_MAX                         0xFFFFFFFFUL
#define BITOFS_MAX                          31
#else
#define BITMASK_MAX                         0xFFFFFFFFFFFFFFFFULL
#define BITOFS_MAX                          63
#endif

#define BIT(ofs)                            (0x1UL << (ofs))
#define BITS(start, end)                    ((BITMASK_MAX) << (start) & (BITMASK_MAX) >> (BITOFS_MAX - (end)))

#define SET_VAL(regval, start, end,val)     ((regval) |= (val<<start)&(BITS((start), (end))))
#define GET_BIT(regval, bitofs)             (((regval) >> (bitofs)) & 0x1)
#define SET_BIT(regval, bitofs)             ((regval) |= BIT(bitofs))
#define CLR_BIT(regval, bitofs)             ((regval) &= (~BIT(bitofs)))
#define FLIP_BIT(regval, bitofs)            ((regval) ^= BIT(bitofs))
#define WRITE_BIT(regval, bitofs, val)      CLR_BIT(regval, bitofs); ((regval) |= ((val) << bitofs) & BIT(bitofs))
#define CHECK_BIT(regval, bitofs)           (!!((regval) & (0x1UL<<(bitofs))))
#define GET_BITS(regval, start, end)        (((regval) & BITS((start), (end))) >> (start))
#define SET_BITS(regval, start, end)        ((regval) |= BITS((start), (end)))
#define CLR_BITS(regval, start, end)        ((regval) &= (~BITS((start), (end))))
#define FLIP_BITS(regval, start, end)       ((regval) ^= BITS((start), (end)))
#define CHECK_BITS_ALL(regval, start, end)  (!((~(regval)) & BITS((start), (end))))
#define CHECK_BITS_ANY(regval, start, end)  ((regval) & BITS((start), (end)))
#define WRITE_BITS(regval, start, end, val) CLR_BITS(regval, start, end); ((regval) |= ((val) << start) & BITS((start), (end)))
#define BITMASK_SET(regval, mask)           ((regval) |= (mask))
#define BITMASK_CLR(regval, mask)           ((regval) &= (~(mask)))
#define BITMASK_FLIP(regval, mask)          ((regval) ^= (mask))
#define BITMASK_CHECK_ALL(regval, mask)     (!((~(regval)) & (mask)))
#define BITMASK_CHECK_ANY(regval, mask)     ((regval) & (mask))

#define ADDR8(addr)                         ((uint8_t)(uintptr_t)(addr))
#define ADDR16(addr)                        ((uint16_t)(uintptr_t)(addr))
#define ADDR32(addr)                        ((uint32_t)(uintptr_t)(addr))
#define ADDR64(addr)                        ((uint64_t)(uintptr_t)(addr))
#define ADDR8P(addr)                        ((uint8_t *)(uintptr_t)(addr))
#define ADDR16P(addr)                       ((uint16_t *)(uintptr_t)(addr))
#define ADDR32P(addr)                       ((uint32_t *)(uintptr_t)(addr))
#define ADDR64P(addr)                       ((uint64_t *)(uintptr_t)(addr))

extern uint32_t get_cpu_freq(void);
extern void delay_1ms(uint32_t count);
extern void simulation_pass(void);
extern void simulation_fail(void);
extern void simulation_check(void);
extern void do_check(void);
/** @} */ /* End of group Nuclei */

#ifdef __cplusplus
}
#endif

#endif  /* __NSH__ */
