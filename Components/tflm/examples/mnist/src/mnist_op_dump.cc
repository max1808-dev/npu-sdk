/* SPDX-License-Identifier: Apache-2.0 */
#ifdef MNIST_NXNN_DUMP
#include "mnist_op_dump.h"

#include <cstring>

#include "tensorflow/lite/micro/memory_helpers.h"

namespace {

constexpr uint32_t kCapacity = 128 * 1024;

struct Header {
  uint32_t magic, version, used, records, dropped;
};

struct Record {
  uint32_t size, subgraph, op, builtin, phase, status, tensors;
};

struct Tensor {
  uint32_t index, type, rank, bytes;
};

static_assert(sizeof(Header) == 20 && sizeof(Record) == 28 &&
              sizeof(Tensor) == 16);

struct Area {
  Header header;
  uint8_t data[kCapacity - sizeof(Header)];
};

static Area dump __attribute__((section(".mnist_op_dump"), used));

}  // namespace

void ResetMnistOpDump() {
  dump.header = {0x504f4e4d, 1, sizeof(Header), 0, 0};
}

void DumpMnistOpTensors(uint32_t subgraph, uint32_t op, uint32_t builtin,
                        uint32_t phase, TfLiteStatus status,
                        const TfLiteIntArray* indices,
                        const TfLiteEvalTensor* tensors) {
  const uint32_t count = indices ? indices->size : 0;
  uint8_t* const begin = dump.data + dump.header.used - sizeof(Header);
  const uint32_t remaining = kCapacity - dump.header.used;
  uint32_t used = sizeof(Record);
  if (remaining < used) {
    ++dump.header.dropped;
    return;
  }

  for (uint32_t slot = 0; slot < count; ++slot) {
    const int index = indices->data[slot];
    // Preserve the slot of an optional, absent input.
    Tensor info{static_cast<uint32_t>(index), 0, 0, 0};
    const TfLiteEvalTensor* tensor = index >= 0 ? &tensors[index] : nullptr;
    if (tensor) {
      size_t bytes = 0;
      if (tflite::TfLiteEvalTensorByteLength(tensor, &bytes) != kTfLiteOk ||
          (bytes && !tensor->data.raw)) {
        ++dump.header.dropped;
        return;
      }
      info.type = tensor->type;
      info.rank = tensor->dims->size;
      info.bytes = bytes;
    }
    const uint64_t size = sizeof(Tensor) + uint64_t(info.rank) * 4 +
                          ((uint64_t(info.bytes) + 3) & ~uint64_t(3));
    if (size > remaining - used) {
      ++dump.header.dropped;
      return;
    }
    uint8_t* dst = begin + used;
    std::memcpy(dst, &info, sizeof(info));
    dst += sizeof(info);
    if (info.rank) {
      std::memcpy(dst, tensor->dims->data, info.rank * sizeof(int32_t));
      dst += info.rank * sizeof(int32_t);
    }
    if (info.bytes) {
      std::memcpy(dst, tensor->data.raw, info.bytes);
      std::memset(dst + info.bytes, 0, (4 - info.bytes % 4) % 4);
    }
    used += size;
  }
  const Record record{used, subgraph, op, builtin, phase,
                      static_cast<uint32_t>(status), count};
  std::memcpy(begin, &record, sizeof(record));
  dump.header.used += used;
  ++dump.header.records;
}
#endif
