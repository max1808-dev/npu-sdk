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
#include "yolov5_model_plate.h"
#include "lprnet_model_ocr.h"
#include "image_provider.h"
#include "nuclei_sdk_hal.h"
#include "nmsis_bench.h"

BENCH_DECLARE_VAR()

namespace yolo {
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
  yolo::model = tflite::GetModel(yolov5_best_int8_tflite);
  if (yolo::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        yolo::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<11>  op_resolver;
  if (op_resolver.AddQuantize() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddPad() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddConv2D() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddLogistic() != kTfLiteOk) {
    return;
  }

  if (op_resolver.AddMul() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddAdd() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddConcatenation() != kTfLiteOk) {
    return;
  }
    if (op_resolver.AddMaxPool2D() != kTfLiteOk) {
    return;
  }

  if (op_resolver.AddResizeNearestNeighbor() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddReshape() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddStridedSlice() != kTfLiteOk) {
    return;
  }

  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      yolo::model, op_resolver, yolo::tensor_arena, yolo::kTensorArenaSize);
  yolo::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = yolo::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  yolo::input = yolo::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (yolo::input == nullptr) {
    MicroPrintf("Input tensor is null.");
    return;
  }
}


const char chars[84][6] = {"jing", "hu", "jin", "yu", "ji", "ji", "meng", "liao", "ji", "hei", "su", "zhe", "wan", "min", "gan", "lu", "yu", "e", "xiang", "yue", "gui",
         "qiong", "chuan", "gui", "yun", "zang", "shan", "gan", "qing", "ning", "xin", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "A",
         "B", "C", "D", "E", "F", "G", "H", "J", "K", "L", "M", "N", "P", "Q", "R", "S", "T", "U", "V", "W", "X",
         "Y", "Z","gang","xue","shi","jing","ao","gua","jun","bei","nan","guang","shen","lan","cheng","ji","hai","ming","hang","kong"
};

uint16_t argmax(uint8_t *data, uint16_t length)
{
  uint8_t max = data[0];
  uint16_t index = 0;
  
  for (int i = 1; i < length; i++) {
    if (data[i] > max) {
      max = data[i];
      index = i;
    }
  }
  return index;
}

namespace lprnet {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 5 * 1024 * 1024;
  static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace


// The name of this function is important for Arduino compatibility.
void setup_lprnet() {
  tflite::InitializeTarget();
  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  lprnet::model = tflite::GetModel(ocr_model_quant_int8_tflite);
  if (lprnet::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        lprnet::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<11>  op_resolver;
  if (op_resolver.AddQuantize() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddPad() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddConv2D() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddLogistic() != kTfLiteOk) {
    return;
  }

  if (op_resolver.AddMul() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddAdd() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddConcatenation() != kTfLiteOk) {
    return;
  }
    if (op_resolver.AddMaxPool2D() != kTfLiteOk) {
    return;
  }

  if (op_resolver.AddResizeNearestNeighbor() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddReshape() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddStridedSlice() != kTfLiteOk) {
    return;
  }

  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      lprnet::model, op_resolver, lprnet::tensor_arena, lprnet::kTensorArenaSize);
  lprnet::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = lprnet::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  lprnet::input = lprnet::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (lprnet::input == nullptr) {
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

// extern uint32_t layer_num;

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
   int H, W, C;

   H = 720;
   W = 720;
   C = 3;

  // Get image from provider.
  if (kTfLiteOk != GetImage(W, H, C, yolo::input)) {
    MicroPrintf("Image capture failed.");
  }
  BENCH_START(yolov5_lprnet);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != yolo::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(yolov5_lprnet);
 // MicroPrintf("Invoke complete.");
  TfLiteTensor* outp = yolo::interpreter->output(0);
  uint8_t *output = outp->data.uint8;

  float score;
  int max_idx = 0;
  int x, y, w, h;
  int score_u16 = 0, score_max = 0;
  #define YOLO_QUANTIZATION 0.0074273087084293365
  for (int i = 0; i < 25200 * 6; i += 6) {
    score_u16 = (output[i + 4] - 2) * (output[i + 5] - 2);
    if (score_u16 > score_max) {
      score_max = score_u16;
      max_idx = i;
    }
  }
  
  score = score_max * YOLO_QUANTIZATION * YOLO_QUANTIZATION;
  x = (output[max_idx    ] - 2) * YOLO_QUANTIZATION * W;
  y = (output[max_idx + 1] - 2) * YOLO_QUANTIZATION * H;
  w = (output[max_idx + 2] - 2) * YOLO_QUANTIZATION * W;
  h = (output[max_idx + 3] - 2) * YOLO_QUANTIZATION * H;
  
  x = x - w / 2;
  y = y - h / 2;
  
//  printf("\r\n Score is %f, position is (%d %d %d %d) layer_cnt = %d\r\n",  score, x, y, w, h, layer_num);
#if 1
  setup_lprnet();
  
   // Get image from provider.
  if (kTfLiteOk != GetImage_ocr(x, y, w, h, C, lprnet::input)) {
    MicroPrintf("ocr Image capture failed.");
  }

  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != lprnet::interpreter->Invoke()) {
    MicroPrintf("Lprnet invoke failed.");
  }
//  MicroPrintf("Lprnet invoke complete.");
  outp = lprnet::interpreter->output(0);
  output = outp->data.uint8;

#if 0 
  for (int i = 0; i < 16; i++) {
    for (int j = 0; j < 84; j++)
      printf("%u ", *(output + 84 * i + j));
    printf("\r\n");
  }
#endif

 unsigned char res[50] = {'\0'};
 uint16_t len = 0;
 int last_max_idx = -1;
 for (int i = 2; i < 16; i++) {
      max_idx = argmax(&output[i * 84], 84);
      if (max_idx == last_max_idx) {
        continue;
      } else {
        last_max_idx = max_idx;
      }
      strcpy(res + len, chars[max_idx]);
      len += strlen(chars[max_idx]);
 }
 
 printf("result is %s\r\n", res);

  /* Check Result */
  if (strcmp(res, "luAB5540") != 0) {
    printf("Result Error!\r\n");
  }
#endif
  return kTfLiteOk;
}

