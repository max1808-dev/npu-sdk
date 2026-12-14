/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MNIST_OP_DUMP_H_
#define MNIST_OP_DUMP_H_

#include <cstdint>

#include "tensorflow/lite/c/common.h"

void ResetMnistOpDump();
void DumpMnistOpTensors(uint32_t subgraph, uint32_t op, uint32_t builtin,
                        uint32_t phase, TfLiteStatus status,
                        const TfLiteIntArray* indices,
                        const TfLiteEvalTensor* tensors);

#endif
