/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TFLM_LIBNXNN_CONV_H_
#define TFLM_LIBNXNN_CONV_H_

#include "tensorflow/lite/micro/kernels/conv.h"

namespace tflite {

#ifdef MNIST_NXNN_DUMP
void ResetNxnnConvDump();
#endif

enum class NxnnConvResult { kExecuted, kFallback, kError };

// kFallback means NXNN did not accept a task and CPU execution is safe.
NxnnConvResult TryNxnnConv2D(const TfLiteConvParams& options,
                           const OpDataConv& params,
                           const TfLiteEvalTensor* input,
                           const TfLiteEvalTensor* filter,
                           const TfLiteEvalTensor* bias,
                           TfLiteEvalTensor* output,
                           int8_t* verification_buffer);

}  // namespace tflite

#endif  // TFLM_LIBNXNN_CONV_H_
