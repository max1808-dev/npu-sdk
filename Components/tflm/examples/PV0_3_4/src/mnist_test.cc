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
#include "mnist_v1_28_tfs_int8.h"
#include "nmsis_bench.h"

BENCH_DECLARE_VAR()

namespace mnist {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 20 * 1024;
  static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace

// The name of this function is important for Arduino compatibility.
void setup() {
  tflite::InitializeTarget();
  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  mnist::model = tflite::GetModel(___pretrained_models_st_mnist_v1_28_tfs_int8_tflite);
  if (mnist::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        mnist::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<4>  op_resolver;
  if (op_resolver.AddQuantize() != kTfLiteOk) {
      printf("Add Quantize fail!\n");
      return;
  }
  if (op_resolver.AddRelu() != kTfLiteOk) {
      printf("Add Relu fail!\n");
      return;
  }
  if (op_resolver.AddLogistic() != kTfLiteOk) {
      printf("Add Logistic fail!\n");
      return;
  }
  if (op_resolver.AddFullyConnected() != kTfLiteOk) {
      printf("Add FullyConnected fail!\n");
      return;
  }


  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      mnist::model, op_resolver, mnist::tensor_arena, mnist::kTensorArenaSize);
  mnist::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = mnist::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  mnist::input = mnist::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (mnist::input == nullptr) {
    MicroPrintf("Input tensor is null.");
    return;
  }
}


int main(int argc, char* argv[]) {
  BENCH_INIT();

  setup();

  // Get image from provider.
  // const int8_t test_data[] = {
  //   -3,-3,0,-18,-12,-8,17,25,37,24,-15,-13,-12,-3,41,-11,-28,-20,-27,-23,50,63,-15,-46
  // };
  // static_assert(sizeof(test_data) == 24, "Test data must have 24 elements");
  // memcpy(mnist::input->data.int8, test_data, 24);


  if (kTfLiteOk != GetImage(24, 1, 1, mnist::input->data.int8)) {
    MicroPrintf("Image capture failed.");
  }
  BENCH_START(minist-test);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != mnist::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(minist-test);

  TfLiteTensor* output = mnist::interpreter->output(0);

  // Process the inference results.
  const float output_scale = 0.00390625f; // Example scale (1/255 for uint8-like quantization)
  const int output_zero_point = -128;            // Example zero point (adjust per your model)
  
  float max = -1e9f; // Initialize to a very small number
  float precision = 0.0f;
  int32_t index = 0;
  
  for (int i = 0; i < 1; i++) {
      // Dequantize int8 value to float
      float score = (output->data.int8[i] - output_zero_point) * output_scale;
      printf("Output[%d]: %f\r\n", i, score);
      printf("Output[%d]: %d\r\n", i, output->data.int8[i]);
   /* Check Result */
  if (output->data.int8[0] != 121 || fabs(score - 0.972656) > 0.01) {
    printf("Result Error!\r\n");
  } 
     
  }
  

  return kTfLiteOk;
}
