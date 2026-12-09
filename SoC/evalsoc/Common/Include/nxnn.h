/* SPDX-License-Identifier: Apache-2.0 */
#ifndef EVALSOC_NXNN_H
#define EVALSOC_NXNN_H

#include <stdint.h>

/* Provisional EvalSoC QEMU model definitions. */
#define NXNN_STATUS_DONE  (1u << 0)
#define NXNN_STATUS_ERROR (1u << 1)
#define NXNN_TENSOR_DMA_EN (1u << 24)

enum nxnn_register {
    NXNN_CLK_PWR = 0x0000,
    NXNN_IRQ = 0x0001,
    NXNN_RESET = 0x0002,
    NXNN_STATUS = 0x0100,
    NXNN_IFM_BADDR = 0x1000,
    NXNN_IFM_LEN = 0x1001,
    NXNN_IFM_SRAM_CTRL = 0x1002,
    NXNN_WGT_BADDR = 0x1010,
    NXNN_WGT_LEN = 0x1011,
    NXNN_WGT_SRAM_CTRL = 0x1012,
    NXNN_BIA_BADDR = 0x1020,
    NXNN_BIA_LEN = 0x1021,
    NXNN_BIA_SRAM_CTRL = 0x1022,
    NXNN_QM_BADDR = 0x1030,
    NXNN_QM_LEN = 0x1031,
    NXNN_QM_SRAM_CTRL = 0x1032,
    NXNN_QS_BADDR = 0x1040,
    NXNN_QS_LEN = 0x1041,
    NXNN_QS_SRAM_CTRL = 0x1042,
    NXNN_OFM_BADDR = 0x1050,
    NXNN_OFM_LEN = 0x1051,
    NXNN_OFM_SRAM_CTRL = 0x1052,
    NXNN_IFM_SIZE = 0x2000,
    NXNN_OFM_SIZE = 0x2001,
    NXNN_IFM_OFM_CHN = 0x2002,
    NXNN_WGT_SIZE = 0x2003,
    NXNN_STRIDE_DIL = 0x2010,
    NXNN_C_PAD = 0x2011,
    NXNN_C_ZP = 0x2012,
    NXNN_C_ACT = 0x2013,
};

static inline uint32_t nxnn_config(uint16_t reg, uint32_t value)
{
    unsigned long result;

    __asm__ volatile(".insn r 0x0b, 7, 0, %0, %1, %2"
                     : "=r"(result)
                     : "r"((unsigned long)reg), "r"((unsigned long)value)
                     : "memory");
    return result;
}

static inline uint32_t nxnn_read(uint16_t reg)
{
    unsigned long result;

    __asm__ volatile(".insn r 0x0b, 6, 1, %0, %1, x0"
                     : "=r"(result) : "r"((unsigned long)reg) : "memory");
    return result;
}

static inline uint32_t nxnn_start(uint32_t selector)
{
    unsigned long result;

    __asm__ volatile(".insn r 0x0b, 6, 2, %0, %1, x0"
                     : "=r"(result) : "r"((unsigned long)selector) : "memory");
    return result;
}

static inline uint32_t nxnn_dma_start(void)
{
    unsigned long result;

    __asm__ volatile(".insn r 0x0b, 4, 3, %0, x0, x0"
                     : "=r"(result) : : "memory");
    return result;
}

#endif
