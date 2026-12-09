/* SPDX-License-Identifier: Apache-2.0 */
#ifndef EVALSOC_NXNN_H
#define EVALSOC_NXNN_H

#include <stdbool.h>
#include <stdint.h>

/* Provisional EvalSoC QEMU model definitions. */
#define NXNN_STATUS_BUSY  (1u << 0)
#define NXNN_OP_CONV2D     0u
#define NXNN_TENSOR_LEN_MAX 0x00ffffffu

/* Tensor DMA enables in NXNN_RELOAD. */
#define NXNN_IFM_DMA_EN (1u << 5)
#define NXNN_WGT_DMA_EN (1u << 4)
#define NXNN_BIA_DMA_EN (1u << 3)
#define NXNN_QM_DMA_EN  (1u << 2)
#define NXNN_QS_DMA_EN  (1u << 1)
#define NXNN_OFM_DMA_EN (1u << 0)

enum nxnn_register {
    NXNN_CLK_PWR = 0x0000,
    NXNN_IRQ = 0x0001,
    NXNN_RESET = 0x0002,
    NXNN_RELOAD = 0x0003,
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

/* Config and submit instructions return zero on success. */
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

/* Poll until BUSY clears or the status read fails. */
static inline bool nxnn_wait_idle(void)
{
    for (;;) {
        uint32_t status = nxnn_read(NXNN_STATUS);

        /* The current QEMU model returns UINT32_MAX on an invalid read. */
        if (status == UINT32_MAX) {
            return false;
        }
        if (!(status & NXNN_STATUS_BUSY)) {
            return true;
        }
    }
}

static inline uint32_t nxnn_start(uint32_t selector)
{
    unsigned long result;

    __asm__ volatile(".insn r 0x0b, 6, 2, %0, %1, x0"
                     : "=r"(result) : "r"((unsigned long)selector) : "memory");
    return result;
}

/* ACT_MIN is in bits 15:8 and ACT_MAX is in bits 7:0. */
static inline uint32_t nxnn_set_clamp(int8_t min, int8_t max)
{
    return nxnn_config(NXNN_C_ACT, ((uint32_t)(uint8_t)min << 8) |
                                  (uint8_t)max);
}

/* Quantized zero is represented by OUT_ZP in the output tensor. */
static inline uint32_t nxnn_set_relu(int8_t out_zero_point)
{
    return nxnn_set_clamp(out_zero_point, INT8_MAX);
}

static inline uint32_t nxnn_dma_start(void)
{
    unsigned long result;

    __asm__ volatile(".insn r 0x0b, 4, 3, %0, x0, x0"
                     : "=r"(result) : : "memory");
    return result;
}

#endif
