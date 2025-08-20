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
#include "yoloface_model_data.h"
#include "mobilenetv2_model.h"
#include "image_provider.h"
#include "face_vector_table.h"
#include "nuclei_sdk_hal.h"

#include "nmsis_bench.h"

BENCH_DECLARE_VAR()

namespace yolo {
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
  yolo::model = tflite::GetModel(yoloface_int8_tflite);
  if (yolo::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        yolo::model->version(), TFLITE_SCHEMA_VERSION);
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

namespace facenet {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 10 * 1024 * 1024;
  static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace


// The name of this function is important for Arduino compatibility.
void setup_facenet() {
  tflite::InitializeTarget();
  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  //facenet::model = tflite::GetModel(facenet_tflite);
  facenet::model = tflite::GetModel(mobilenetv2_int8_cpu_tflite);
  
  if (facenet::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        facenet::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<9>  op_resolver;
  if (op_resolver.AddAdd() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddConv2D() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddDepthwiseConv2D() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddFullyConnected() != kTfLiteOk) {
    return;
  }
 
  if (op_resolver.AddMul() != kTfLiteOk) {
    return;
  }

  if (op_resolver.AddPad() != kTfLiteOk) {
    return;
  }
  if (op_resolver.AddMean() != kTfLiteOk) {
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
      facenet::model, op_resolver, facenet::tensor_arena, facenet::kTensorArenaSize);
  facenet::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = facenet::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  facenet::input = facenet::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (facenet::input == nullptr) {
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

int main(int argc, char* argv[]) {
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
   float w_scale = 1.0;
   float h_scale = 1.0; // Define values for w_scale and h_scale
   int H, W, C;

   H = 621;
   W = 956;
   C = 3;

   w_scale = W * 1.0 / 56;
   h_scale = H * 1.0 / 56;

  // Get image from provider.
  if (kTfLiteOk != GetImage(H, W, C, yolo::input->data.int8)) {
    MicroPrintf("Image capture failed.");
  }
  BENCH_START(face_recognition);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != yolo::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }

  TfLiteTensor* outp = yolo::interpreter->output(0);
 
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
          apply_scale(&boxes[i], w_scale, h_scale);
          printf("Detected bounding box: \r\n");
          printf("x_min: %d, y_min: %d, x_max: %d, y_max: %d, prediction = %0.2f\n",
                 (int32_t)boxes[i], (int32_t)boxes[i + 1], (int32_t)boxes[i + 2], (int32_t)boxes[i + 3], (float)boxes[i + 4]);
          /* Check Result */
          if ((int32_t)boxes[i] != 507 || (int32_t)boxes[i + 1] != 96 || (int32_t)boxes[i + 2] != 712 || (int32_t)boxes[i + 3] != 347 || fabs((float)boxes[i + 4] - 0.99) > 0.01) {
            printf("Result Error!\r\n");
          }

          setup_facenet();

          float diff, sub;
          float diff_min = (float)0x7fffffff;
          int face_index = FACE_VECTOR_NUM;
          int x_min = (int32_t)boxes[i];
          int y_min = (int32_t)boxes[i + 1];
          int x_max = (int32_t)boxes[i + 2];
          int y_max =  (int32_t)boxes[i + 3];
          const char *name_table[] = {"aobma", "Trump", "Biden", "Musk", "xiaoza", "huangrengxun", "zhourunfa", "unkown"};
               // Get image from provider.
          if (kTfLiteOk != GetImage_face(x_min, y_min, x_max - x_min, y_max - y_min, C, facenet::input)) {
            MicroPrintf("ocr Image capture failed.");
          }

          // Run the model on this input and make sure it succeeds.
          if (kTfLiteOk != facenet::interpreter->Invoke()) {
            MicroPrintf("facenet invoke failed.");
          }

          MicroPrintf("facenet invoke complete.");

          TfLiteTensor* outp1 = facenet::interpreter->output(0);
          float * output1 = outp1->data.f;
          // printf("\r\noutput last:\r\n");
          // for (int k = 0; k < 128; k++) {
          //   printf("%f\r\n", output1[k]);
          // }
          // printf("\r\n");
          
          for(int j = 0; j < FACE_VECTOR_NUM; j++) {
            diff = 0;
            for (int k = 0; k < 128; k++) {
              sub = *(output1 + k) - face_vector_table[j][k];
              diff += sub * sub;
            }
          //  printf("index = %d diff = %f\r\n", j, diff);
            if (diff < diff_min) {
               diff_min = diff;
               face_index = j;
            }
          }

          printf("predict face is %s\r\n", name_table[face_index]);
          /* Check Result, Only check Top0 */
          if (strcmp(name_table[face_index], "zhourunfa") != 0) {
            printf("Result Error!\r\n");
          }
        }
    }
    BENCH_END(face_recognition);


  return kTfLiteOk;
}
