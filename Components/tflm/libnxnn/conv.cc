/* SPDX-License-Identifier: Apache-2.0 */
#include "libnxnn/conv.h"

#include <cstring>

#include "nxnn.h"
#include "tensorflow/lite/kernels/internal/reference/integer_ops/conv.h"
#include "tensorflow/lite/micro/kernels/conv.h"
#include "tensorflow/lite/micro/kernels/kernel_util.h"
#include "tensorflow/lite/micro/micro_log.h"

namespace {

bool ConfigureTensor(uint16_t base, const void* buffer, uint32_t bytes) {
  const uintptr_t address = reinterpret_cast<uintptr_t>(buffer);
  return buffer != nullptr && address <= UINT32_MAX &&
         nxnn_config(base, address) == 0 &&
         nxnn_config(base + 1, bytes) == 0 &&
         nxnn_config(base + 2, 0) == 0;
}

}  // namespace

namespace tflite {

NxnnConvResult TryNxnnConv2D(const TfLiteConvParams& options,
                           const OpDataConv& p,
                           const TfLiteEvalTensor* input,
                           const TfLiteEvalTensor* filter,
                           const TfLiteEvalTensor* bias,
                           TfLiteEvalTensor* output,
                           int8_t* verification_buffer) {
  using micro::GetTensorShape;
  const auto in = GetTensorShape(input);
  const auto wgt = GetTensorShape(filter);
  const auto out = GetTensorShape(output);

  if (!(input->type == kTfLiteInt8 && filter->type == kTfLiteInt8 &&
        output->type == kTfLiteInt8 && (!bias || bias->type == kTfLiteInt32) &&
        p.filter_zero_point == 0 && in.DimensionsCount() == 4 &&
        wgt.DimensionsCount() == 4 && out.DimensionsCount() == 4 &&
        in.Dims(0) == 1 && out.Dims(0) == 1 && in.Dims(3) == wgt.Dims(3) &&
        out.Dims(3) == wgt.Dims(0))) {
    return NxnnConvResult::kFallback;
  }
  for (int d = 1; d <= 3; d++) {
    if (in.Dims(d) <= 0 || in.Dims(d) > UINT16_MAX ||
        out.Dims(d) <= 0 || out.Dims(d) > UINT16_MAX) {
      return NxnnConvResult::kFallback;
    }
  }
  const unsigned top = p.padding.height, left = p.padding.width;
  const unsigned bottom = top + p.padding.height_offset;
  const unsigned right = left + p.padding.width_offset;
  const unsigned sh = options.stride_height, sw = options.stride_width;
  const unsigned dh = options.dilation_height_factor;
  const unsigned dw = options.dilation_width_factor;
  if (!(wgt.Dims(1) > 0 && wgt.Dims(1) <= 255 &&
      wgt.Dims(2) > 0 && wgt.Dims(2) <= 255 &&
      top <= 255 && bottom <= 255 && left <= 255 && right <= 255 &&
      sh > 0 && sh <= 15 && sw > 0 && sw <= 15 &&
      dh > 0 && dh <= 15 && dw > 0 && dw <= 15)) {
    return NxnnConvResult::kFallback;
  }
  const uint64_t in_size = uint64_t(in.Dims(1)) * in.Dims(2) * in.Dims(3);
  const uint64_t out_size = uint64_t(out.Dims(1)) * out.Dims(2) * out.Dims(3);
  const uint64_t wgt_size = uint64_t(wgt.Dims(0)) * wgt.Dims(1) *
                           wgt.Dims(2) * wgt.Dims(3);
  if (in_size > NXNN_TENSOR_LEN_MAX || out_size > NXNN_TENSOR_LEN_MAX ||
      wgt_size > NXNN_TENSOR_LEN_MAX) {
    return NxnnConvResult::kFallback;
  }
  const uint32_t channel_bytes = out.Dims(3) * sizeof(int32_t);
  const uint32_t reload = NXNN_IFM_DMA_EN | NXNN_WGT_DMA_EN |
                          NXNN_QM_DMA_EN | NXNN_QS_DMA_EN | NXNN_OFM_DMA_EN |
                          (bias ? NXNN_BIA_DMA_EN : 0);
  if (!nxnn_wait_idle()) {
    MicroPrintf("NXNN idle check failed before configuration");
    return NxnnConvResult::kError;
  }
  if (!(ConfigureTensor(NXNN_IFM_BADDR, input->data.int8, in_size) &&
      ConfigureTensor(NXNN_WGT_BADDR, filter->data.int8, wgt_size) &&
      (!bias || ConfigureTensor(NXNN_BIA_BADDR, bias->data.i32,
                                channel_bytes)) &&
      ConfigureTensor(NXNN_QM_BADDR, p.per_channel_output_multiplier,
                      channel_bytes) &&
      ConfigureTensor(NXNN_QS_BADDR, p.per_channel_output_shift,
                      channel_bytes) &&
      ConfigureTensor(NXNN_OFM_BADDR, output->data.int8, out_size) &&
      nxnn_config(NXNN_IFM_SIZE, (uint32_t(in.Dims(1)) << 16) | in.Dims(2)) == 0 &&
      nxnn_config(NXNN_OFM_SIZE, (uint32_t(out.Dims(1)) << 16) | out.Dims(2)) == 0 &&
      nxnn_config(NXNN_IFM_OFM_CHN,
                  (uint32_t(in.Dims(3)) << 16) | out.Dims(3)) == 0 &&
      nxnn_config(NXNN_WGT_SIZE, (wgt.Dims(1) << 8) | wgt.Dims(2)) == 0 &&
      nxnn_config(NXNN_STRIDE_DIL, (sh << 12) | (sw << 8) | (dh << 4) | dw) == 0 &&
      nxnn_config(NXNN_C_PAD, (top << 24) | (bottom << 16) | (left << 8) | right) == 0 &&
      nxnn_config(NXNN_C_ZP, (uint32_t(uint8_t(p.input_zero_point)) << 24) |
                            (uint32_t(uint8_t(p.output_zero_point)) << 16)) == 0 &&
      nxnn_set_clamp(p.output_activation_min, p.output_activation_max) == 0 &&
      nxnn_config(NXNN_RELOAD, reload) == 0)) {
    return NxnnConvResult::kFallback;
  }

  const uint32_t result = nxnn_start(NXNN_OP_CONV2D);
  if (result != 0) {
    MicroPrintf("NXNN Conv2D submit rejected: %u", static_cast<unsigned>(result));
    return NxnnConvResult::kFallback;
  }
  if (!nxnn_wait_idle()) {
    MicroPrintf("NXNN Conv2D completion check failed");
    return NxnnConvResult::kError;
  }
#if NXNN_VERIFY
  tflite::reference_integer_ops::ConvPerChannel(
      tflite::ConvParamsQuantized(options, p),
      p.per_channel_output_multiplier, p.per_channel_output_shift,
      in, input->data.int8, wgt, filter->data.int8, GetTensorShape(bias),
      bias ? bias->data.i32 : nullptr, out, verification_buffer);
  if (std::memcmp(output->data.int8, verification_buffer, out_size) != 0) {
    MicroPrintf("NXNN Conv2D differs from TFLM reference");
    return NxnnConvResult::kError;
  }
  MicroPrintf("NXNN Conv2D matches reference (%d bytes)", out.FlatSize());
#endif
  return NxnnConvResult::kExecuted;
}

}  // namespace tflite
