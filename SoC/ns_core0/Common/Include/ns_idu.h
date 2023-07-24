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

#ifndef _NS__IDU_H
#define _NS__IDU_H
/*!
 * @file     ns_idu.h
 * @brief    This file contains all the functions prototypes for the IDU firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"

#define IDU_END_POINTER_REG_OFS                 0x4000
#define IDU_END_POINTER_MASK_REG_OFS                 0x8000

#define    IDU_INTER_CORE_INT_OFS                  76

#define    IDU_UDMA0_INT_OFS                  80

#define    IDU_USART0_INT_OFS                  84

#define    IDU_I2C0_INT_OFS                  88

#define    IDU_I2C1_INT_OFS                  92

#define    IDU_QSPI_XIP0_INT_OFS                  96

#define    IDU_QSPI1_INT_OFS                  100

#define    IDU_QSPI2_INT_OFS                  104

#define    IDU_ADVANCED_TIMER0_INT_OFS                  108

#define    IDU_RTC0_INT_OFS                  112

#define    IDU_LGPIO0_INT_OFS                  116

#define    IDU_SDIO0_INT_OFS                  120

#define    IDU_SDIO0_DMA_INT_OFS                  124

#define    IDU_SAI0_SAI0_A_INTR_INT_OFS                  128

#define    IDU_SAI0_SAI0_B_INTR_INT_OFS                  132

#define    IDU_DISP0_INT_OFS                  136

#define    IDU_DCMI0_INT_OFS                  140

#define    IDU_G2D0_INT_OFS                  144

#ifdef __cplusplus
}
#endif
#endif /* _NS__H */
