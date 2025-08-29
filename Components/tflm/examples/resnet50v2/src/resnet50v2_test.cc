/* Copyright 2023 The TensorFlow Authors. All Rights Reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/
#include <math.h>

#include "tensorflow/lite/core/c/common.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/schema/schema_generated.h"

#include "image_provider.h"
#include "resnet50_v2_224_int8.h"

#include "nuclei_sdk_hal.h"
#include "nmsis_bench.h"

BENCH_DECLARE_VAR()

#ifdef DEBUG_CYCLE
extern uint64_t op_cycle[162];
#endif

namespace resnet50 {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 30 * 1024 * 1024;
  static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace

// The name of this function is important for Arduino compatibility.
void setup() {
  tflite::InitializeTarget();
  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  resnet50::model = tflite::GetModel(___pretrained_models_resnet50_v2_224_int8_tflite);
  if (resnet50::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        resnet50::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<10>  op_resolver;
  if (op_resolver.AddQuantize() != kTfLiteOk) {
      printf("Add Quantize fail!\n");
      return;
  }
  if (op_resolver.AddPad() != kTfLiteOk) {
      printf("Add Pad fail!\n");
      return;
  }
  if (op_resolver.AddConv2D() != kTfLiteOk) {
      printf("Add Conv2D fail!\n");
      return;
  }
  if (op_resolver.AddMaxPool2D() != kTfLiteOk) {
      printf("Add MaxPool2D fail!\n");
      return;
  }
  if (op_resolver.AddMul() != kTfLiteOk) {
      printf("Add Mul fail!\n");
      return;
  }
  if (op_resolver.AddAdd() != kTfLiteOk) {
      printf("Add Add fail!\n");
      return;
  }
  if (op_resolver.AddMean() != kTfLiteOk) {
      printf("Add Mean fail!\n");
      return;
  }
  if (op_resolver.AddFullyConnected() != kTfLiteOk) {
      printf("Add FullyConnected fail!\n");
      return;
  }
  if (op_resolver.AddSoftmax() != kTfLiteOk) {
      printf("Add Softmax fail!\n");
      return;
  }
  if (op_resolver.AddDequantize() != kTfLiteOk) {
      printf("Add Dequantize fail!\n");
      return;
  }

  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      resnet50::model, op_resolver, resnet50::tensor_arena, resnet50::kTensorArenaSize);
  resnet50::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = resnet50::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  resnet50::input = resnet50::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (resnet50::input == nullptr) {
    MicroPrintf("Input tensor is null.");
    return;
  }
}

extern const char *class_names[1000];

// 定义一个结构体来存储数组元素及其原始索引
typedef struct {
    float precision; // 数组元素的值
    int index; // 原始索引
} Element;

// 比较函数，用于qsort，注意这里是针对浮点数的比较
int compare(const void *a, const void *b) {
    float diff = ((Element *)b)->precision - ((Element *)a)->precision;
    if (diff > 0) return 1;
    else if (diff < 0) return -1;
    else return 0;
}

void findTopK(float array[], int n, int k, Element topk[]) {
    // 创建并初始化结构体数组
    Element elements[n];
    for (int i = 0; i < n; ++i) {
        elements[i].precision = array[i];
        elements[i].index = i;
    }

    // 使用qsort对结构体数组按value字段降序排序
    qsort(elements, n, sizeof(Element), compare);

    // 复制前k个元素到topk数组
    for (int i = 0; i < k; ++i) {
        topk[i].precision = elements[i].precision;
        topk[i].index = elements[i].index;
    }
}

#ifdef USE_NACC
NACC_HandleTypeDef nacc_hdl;
volatile uint8_t full_trans_done_flg = 0;
void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    // printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}
#endif

int main(int argc, char* argv[]) {
  BENCH_INIT();
#ifdef MISC_HAS_NACC0_HAS_CLK
  nacc0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_NACC0_RST
  nacc0_set_rst(DISABLE);
  nacc0_set_rst(ENABLE);
#endif

#ifdef USE_NACC
  /* enable global interrupt */
  __enable_irq();
  /* register interrupt NACC_IRQn */
  ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                       ECLIC_LEVEL_TRIGGER, 1, 1,
                                       NACC0_IRQHandler);
#endif
#ifdef DEBUG_CYCLE
  for (int i = 0; i < 162; i++) {
    op_cycle[i] = 0;
  }
#endif
  setup();
 
  // Get image from provider.
  if (kTfLiteOk != GetImage(224, 224, 3, resnet50::input->data.uint8)) {
    MicroPrintf("Image capture failed.");
  }
  BENCH_START(resnet50v2);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != resnet50::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(resnet50v2);

#ifdef DEBUG_CYCLE
  uint64_t total_cyc = 0;
  for (int i = 0; i < 162; i++) {
    total_cyc += op_cycle[i];
    printf("op%3d costs %-10llu cycles\r\n", i, op_cycle[i]);
  }
  printf("Total cyc is %llu cycles\r\n", total_cyc);
#endif

  TfLiteTensor* output = resnet50::interpreter->output(0);

  // Process the inference results.
  float *output_array = output->data.f;
  int output_array_len = 1000;
  int k = 3; // Top-K的K值

  Element topk[k];
  findTopK(output_array, output_array_len, k, topk);

  // 输出Top-K的值和它们的原始索引
  for (int i = 0; i < k; ++i) {
      printf("Top%d is %s, precision: %f\n", i, class_names[topk[i].index], topk[i].precision);
  }

  /* Check Result, Only check Top0 */
  if (strcmp(class_names[topk[0].index], "burrito") != 0 || fabs(topk[0].precision - 0.83) > 0.01) {
    printf("Result Error!\r\n");
  }

  return kTfLiteOk;
}
