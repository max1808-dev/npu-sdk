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
// #include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"
#include "g2d.h"
#include "tensorflow/lite/core/c/common.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "yoloface_model_data.h"
#include "image_provider.h"

namespace {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 136 * 1024;
  static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace

// The name of this function is important for Arduino compatibility.
void setup() {
  tflite::InitializeTarget();
  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  model = tflite::GetModel(yoloface_int8_tflite);
  if (model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<9>  op_resolver;
  if (op_resolver.AddPad() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddConv2D() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddLeakyRelu() != kTfLiteOk) {
    return;
  }

  if (op_resolver.AddDepthwiseConv2D() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddMaxPool2D() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddAdd() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddConcatenation() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddQuantize() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddDequantize() != kTfLiteOk) {
    return;
  }

  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      model, op_resolver, tensor_arena, kTensorArenaSize);
  interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  input = interpreter->input(0);

  // Make sure the input has the properties we expect
  if (input == nullptr) {
    MicroPrintf("Input tensor is null.");
    return;
  }
}

float output[7][7][3][6];
void non_max_suppression(float *prediction, float *outp, float conf_thres, int input_size) {
    int count = 0;
    for (int i = 0; i < input_size; i += 6) {
        if (prediction[i + 4] > conf_thres) {
            // xywh2xyxy
            outp[count * 5 + 0] = prediction[i + 0] - prediction[i + 2] / 2;
            outp[count * 5 + 1] = prediction[i + 1] - prediction[i + 3] / 2;
            outp[count * 5 + 2] = prediction[i + 0] + prediction[i + 2] / 2;
            outp[count * 5 + 3] = prediction[i + 1] + prediction[i + 3] / 2;

            outp[count * 5 + 4] = prediction[i + 4];
            count += 1;
        }
    }
}

void apply_scale(float *detect, float w_scale, float h_scale) {
    detect[0] *= w_scale;
    detect[1] *= h_scale;
    detect[2] *= w_scale;
    detect[3] *= h_scale;
}

int main(int argc, char* argv[]) {
   setup();
   float w_scale = 1.0;
   float h_scale = 1.0; // Define values for w_scale and h_scale
   int H, W, C;

   H = 272;
   W = 480;
   C = 3;

   w_scale = W * 1.0 / 56;
   h_scale = H * 1.0 / 56;

    /* g2d, disp init */
    __enable_irq();
    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP0_IRQHandler);
    ECLIC_Register_IRQ(G2D0_IRQn,  ECLIC_NON_VECTOR_INTERRUPT,
                                   ECLIC_LEVEL_TRIGGER, 1, 2,
                                   G2D0_IRQHandler);
    LCD_Init(ONE_LAYER);
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT);          // set line interrupt
    g2d_config(FORE_SRC_FORM, BACK_SRC_FORM, DES_FORM);
    // G2D_BlendingStart(&hg2d,(uint32_t )(image_data_tmp),(uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);
  // Get image from provider.
  if (kTfLiteOk != GetImage(H, W, C, input->data.int8)) {
    MicroPrintf("Image capture failed.");
  }

  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }

  TfLiteTensor* outp = interpreter->output(0);
 
  // Initialize output tensor with values
  int index = 0;
  int nx = 7;
  int ny = 7;
  for (int i = 0; i < nx; i++) {
    for (int j = 0; j < ny; j++) {
        for (int k = 0; k < 3; k++) {
            for (int l = 0; l < 6; l++) {
                output[i][j][k][l] = ((float)(outp->data.int8[index++]) + 15) * 0.14218327403068542;
            }
        }
    }
  }

  // Initialize anchors with values
  float anchors[3][1][1][2] = {0.0f};
  anchors[0][0][0][0] = 9;
  anchors[0][0][0][1] = 14;
  anchors[1][0][0][0] = 12;
  anchors[1][0][0][1] = 17;
  anchors[2][0][0][0] = 22;
  anchors[2][0][0][1] = 21;

   // Reshape and transpose output tensor
    float transposed_output[3][nx][ny][6];
    for (int i = 0; i < nx; i++) {
        for (int j = 0; j < ny; j++) {
            for (int k = 0; k < 3; k++) {
                for (int l = 0; l < 6; l++) {
                    transposed_output[k][i][j][l] = output[i][j][k][l];
                }
            }
        }
    }

    // Generate grid coordinates
    float grid[1][nx][ny][2];
    for (int i = 0; i < nx; i++) {
        for (int j = 0; j < ny; j++) {
            grid[0][i][j][0] = j;
            grid[0][i][j][1] = i;
        }
    }
    // Apply transformations to output tensor
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < nx; j++) {
            for (int k = 0; k < ny; k++) {
                // Apply sigmoid to coordinates
                transposed_output[i][j][k][0] = (1 / (1 + expf(-transposed_output[i][j][k][0])) + grid[0][j][k][0]) * 8;
                transposed_output[i][j][k][1] = (1 / (1 + expf(-transposed_output[i][j][k][1])) + grid[0][j][k][1]) * 8;
                
                // Apply exponentiation and anchor multiplication to dimensions
                transposed_output[i][j][k][2] = expf(transposed_output[i][j][k][2]) * anchors[i][0][0][0];
                transposed_output[i][j][k][3] = expf(transposed_output[i][j][k][3]) * anchors[i][0][0][1];
                
                // Apply sigmoid to confidence scores
                transposed_output[i][j][k][4] = 1 / (1 + expf(-transposed_output[i][j][k][4]));
                transposed_output[i][j][k][5] = 1 / (1 + expf(-transposed_output[i][j][k][5]));
            }
        }
    }
 
    // Flatten output tensor
    int num_boxes = nx * ny * 3;
    float flattened_output[num_boxes * 6];
    for (int i = 0; i < num_boxes; i++) {
        flattened_output[i * 6] = transposed_output[i / (nx * ny)][(i / ny) % nx][i % ny][0];
        flattened_output[i * 6 + 1] = transposed_output[i / (nx * ny)][(i / ny) % nx][i % ny][1];
        flattened_output[i * 6 + 2] = transposed_output[i / (nx * ny)][(i / ny) % nx][i % ny][2];
        flattened_output[i * 6 + 3] = transposed_output[i / (nx * ny)][(i / ny) % nx][i % ny][3];
        flattened_output[i * 6 + 4] = transposed_output[i / (nx * ny)][(i / ny) % nx][i % ny][4];
        flattened_output[i * 6 + 5] = transposed_output[i / (nx * ny)][(i / ny) % nx][i % ny][5];
    }
 
    // Apply non-maximum suppression
    // [x_min, y_min, x_max, y_max, confidence]
    float boxes[num_boxes * 5] = {0};
    float conf_thres = 0.7;
    non_max_suppression(flattened_output, boxes, conf_thres, num_boxes * 6);

    // Apply scaling and print bounding boxes
    for (int i = 0; i < sizeof(boxes) / sizeof(boxes[0]); i += 5) {
        if (boxes[i + 4] > conf_thres) {
          // __disable_irq();
          // __HAL_G2D_DISABLE(&hg2d);
          // __HAL_DISP_DISABLE(&DISP_Handler);
          apply_scale(&boxes[i], w_scale, h_scale);
          printf("Detected bounding box: \r\n");
          printf("x_min: %d, y_min: %d, x_max: %d, y_max: %d, prediction = %0.2f\r\n",
                 (int32_t)boxes[i], (int32_t)boxes[i + 1], (int32_t)boxes[i + 2], (int32_t)boxes[i + 3], boxes[i + 4]);
          Draw_Rectangle((uint16_t)boxes[i + 1], (uint16_t)boxes[i], (uint16_t)boxes[i + 3], (uint16_t)boxes[i + 2], RED, 0);
          G2D_BlendingStart(&hg2d,(uint32_t )(image_data_tmp),(uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);
          break;
        }
    }
  return kTfLiteOk;
}
