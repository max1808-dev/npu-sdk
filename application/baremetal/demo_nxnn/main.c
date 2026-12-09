/* SPDX-License-Identifier: Apache-2.0 */
#include <stdbool.h>
#include <stdio.h>
#include "nxnn.h"

static const int8_t input[] = { 2, -3 };
static const int8_t weights[] = { -4 };
static const int32_t bias = 1;
static int8_t output[2];

static bool configure_tensor(uint16_t base, const void *buffer, uint32_t len)
{
    uintptr_t addr = (uintptr_t)buffer;

    return addr <= UINT32_MAX && nxnn_config(base, addr) == 0 &&
           nxnn_config(base + 1, len) == 0 &&
           nxnn_config(base + 2, NXNN_TENSOR_DMA_EN) == 0;
}

static bool run_conv2d(void)
{
    uint32_t result = nxnn_start(NXNN_OP_CONV2D);

    if (result != 0) {
        printf("NXNN submit rejected: 0x%lx\n", (unsigned long)result);
        return false;
    }
    uint32_t status;

    if (!nxnn_wait_idle(&status)) {
        puts("NXNN completion check failed");
        return false;
    }
    if (status & NXNN_STATUS_ERROR) {
        printf("NXNN execution failed: 0x%lx\n", (unsigned long)status);
        return false;
    }
    return true;
}

int main(void)
{
    uint32_t status;

    if (!nxnn_wait_idle(&status)) {
        puts("NXNN idle check failed before configuration");
        return 1;
    }

    /* NHWC 1x1x2x1 input and OHWI 1x1x1x1 kernel. */
    if (!configure_tensor(NXNN_IFM_BADDR, input, sizeof(input)) ||
        !configure_tensor(NXNN_WGT_BADDR, weights, sizeof(weights)) ||
        !configure_tensor(NXNN_BIA_BADDR, &bias, sizeof(bias)) ||
        !configure_tensor(NXNN_OFM_BADDR, output, sizeof(output)) ||
        nxnn_config(NXNN_IFM_SIZE, 0x00010002) != 0 ||
        nxnn_config(NXNN_OFM_SIZE, 0x00010002) != 0 ||
        nxnn_config(NXNN_IFM_OFM_CHN, 0x00010001) != 0 ||
        nxnn_config(NXNN_WGT_SIZE, 0x0101) != 0 ||
        nxnn_config(NXNN_STRIDE_DIL, 0x1111) != 0 ||
        nxnn_config(NXNN_C_PAD, 0) != 0 ||
        nxnn_config(NXNN_C_ZP, 0) != 0 ||
        nxnn_config(NXNN_QM_SRAM_CTRL, 0) != 0 ||
        nxnn_config(NXNN_QS_SRAM_CTRL, 0) != 0) {
        puts("NXNN configuration failed");
        return 1;
    }

    if (nxnn_set_clamp(INT8_MIN, INT8_MAX) != 0 ||
        !run_conv2d() || output[0] != -7 || output[1] != 13) {
        puts("NXNN Conv2D failed");
        return 1;
    }
    printf("NXNN Conv2D: [%d, %d]\n", output[0], output[1]);

    if (nxnn_set_relu(0) != 0 ||
        !run_conv2d() || output[0] != 0 || output[1] != 13) {
        puts("NXNN Conv2D + ReLU failed");
        return 1;
    }
    printf("NXNN Conv2D + ReLU: [%d, %d]\n", output[0], output[1]);
    return 0;
}
