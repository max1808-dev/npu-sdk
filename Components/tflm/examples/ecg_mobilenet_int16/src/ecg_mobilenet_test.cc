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
#include "ecg_mobilenet_int16.h"

#include "nuclei_sdk_hal.h"    
#include "nmsis_bench.h"

BENCH_DECLARE_VAR()

#ifdef DEBUG_CYCLE
extern uint64_t op_cycle[162];
#endif

namespace mobilenet {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 5 * 1024 * 1024;
  static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace

// The name of this function is important for Arduino compatibility.
void setup() {
  tflite::InitializeTarget();
  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  mobilenet::model = tflite::GetModel(___pretrained_models_ecg_mobilenet_int16_tflite);
  if (mobilenet::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        mobilenet::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<7>  op_resolver;
  if (op_resolver.AddConv2D() != kTfLiteOk) {
      printf("Add Conv2D fail!\n");
      return;
  }
  if (op_resolver.AddDepthwiseConv2D() != kTfLiteOk) {
      printf("Add DepthwiseConv2D fail!\n");
      return;
  }
  if (op_resolver.AddPad() != kTfLiteOk) {
      printf("Add Pad fail!\n");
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
  if (op_resolver.AddLogistic() != kTfLiteOk) {
      printf("Add Logistic fail!\n");
      return;
  }
  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      mobilenet::model, op_resolver, mobilenet::tensor_arena, mobilenet::kTensorArenaSize);
  mobilenet::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = mobilenet::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  mobilenet::input = mobilenet::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (mobilenet::input == nullptr) {
    MicroPrintf("Input tensor is null.");
    return;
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
unsigned char class_names[2][20] = {"normal","abnormal"};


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
  setup();
 
  // Get image from provider.
  if (kTfLiteOk != GetImage(224, 224, 3, mobilenet::input->data.i16)) {
    MicroPrintf("Image capture failed.");
  }
  BENCH_START(mobilenet);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != mobilenet::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(mobilenet);
#ifdef DEBUG_CYCLE
  uint64_t total_cyc = 0;
  for (int i = 0; i < 162; i++) {
    total_cyc += op_cycle[i];
    printf("op%3d costs %-10llu cycles\r\n", i, op_cycle[i]);
  }
  printf("Total cyc is %llu cycles\r\n", total_cyc);
#endif

  TfLiteTensor* output = mobilenet::interpreter->output(0);
  // Process the inference results.
  int8_t *outp_u8 = output->data.int8;

  int8_t pred = 1;
  if (outp_u8[0] > 0.5) {
    pred = 1;
  } else {
    pred = 0;
  }
  printf("Predict result is %s\r\n", class_names[pred]);

  return kTfLiteOk;
}
