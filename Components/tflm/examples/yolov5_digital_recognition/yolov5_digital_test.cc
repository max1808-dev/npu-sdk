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
#include "yolov5_digital_model_data.h"
#include "image_provider.h"
#include "nmsis_bench.h"
#include "nuclei_sdk_hal.h"

BENCH_DECLARE_VAR()

namespace {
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
  model = tflite::GetModel(digital_int8_tflite);
  if (model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        model->version(), TFLITE_SCHEMA_VERSION);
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

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    int16_t x_min, y_min; // 左上角坐标
    int16_t x_max, y_max; // 右下角坐标
    int16_t label_index;
    float score;      // 置信度分数
} Bbox;

Bbox boxes[128];

float iou(Bbox a, Bbox b) {
    int inter_x_min = MAX(a.x_min, b.x_min);
    int inter_y_min = MAX(a.y_min, b.y_min);
    int inter_x_max = MIN(a.x_max, b.x_max);
    int inter_y_max = MIN(a.y_max, b.y_max);

    int inter_area = MAX(inter_x_max - inter_x_min + 1, 0.0f) * MAX(inter_y_max - inter_y_min + 1, 0.0f);
    int box_a_area = (a.x_max - a.x_min + 1) * (a.y_max - a.y_min + 1);
    int box_b_area = (b.x_max - b.x_min + 1) * (b.y_max - b.y_min + 1);

    return inter_area * 1.0 / (box_a_area + box_b_area - inter_area);
}

// 用于交换两个Bbox
void swap_bbox(Bbox* a, Bbox* b) {
    Bbox temp = *a;
    *a = *b;
    *b = temp;
}

// qsort 比较函数
int compare(const void* a, const void* b) {
    Bbox bbox_a = *(Bbox*)a;
    Bbox bbox_b = *(Bbox*)b;
    if (bbox_a.score > bbox_b.score) return -1;
    else if (bbox_a.score < bbox_b.score) return 1;
    else return 0;
}

void nms(Bbox* boxes, int num_boxes, float iou_threshold, Bbox** out_boxes, int* out_num_boxes) {
    // 首先根据置信度分数进行降序排序
    qsort(boxes, num_boxes, sizeof(Bbox), compare);

    int selected[num_boxes];
    int count = 0;

    for (int i = 0; i < num_boxes; ++i) {
        int keep = 1;
        for (int j = 0; j < count; ++j) {
            if (iou(boxes[i], boxes[selected[j]]) > iou_threshold) {
                keep = 0;
                break;
            }
        }
        if (keep) {
            selected[count++] = i;
        }
    }

    *out_boxes = (Bbox*)malloc(count * sizeof(Bbox));
    for (int i = 0; i < count; ++i) {
        (*out_boxes)[i] = boxes[selected[i]];
    }
    *out_num_boxes = count;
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

#define BOX_THRESHOLD 0.6
#define CLASS_THRESHOLD 0.6

extern uint32_t layer_num;
const unsigned char *labels[] = {"one","two","three","four","five","six","seven","eight"};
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
   int H, W, C;

   H = 224;
   W = 224;
   C = 3;

  // Get image from provider.
  if (kTfLiteOk != GetImage(W, H, C, input)) {
    MicroPrintf("Image capture failed.");
  }

#if 0
  for (int i = 0; i < 640 * 640 * 3; i++) {
   if (i % 16 == 0)
      printf("\r\n");
    printf("%u, ", (input->data.uint8)[i]);
  }
  printf("\r\n finish \r\n");
#endif
  BENCH_START(yolov5_number);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(yolov5_number);

  //MicroPrintf("Invoke complete. layer number = %d\r\n", layer_num);
  TfLiteTensor* outp = interpreter->output(0);
  uint8_t *output = outp->data.uint8;

  float box_confidence, class_prob, score;
  const unsigned char *class_name = NULL;
  int16_t max_idx = 0;
  int16_t x, y, w, h;
  int16_t x_min, x_max, y_min, y_max;
  float max_shape = 640;
  int num_boxes = 0;
  Bbox* out_boxes;
  int out_num_boxes;
  #define QUANTIZATION 0.009031372144818306
  for (int i = 0; i < 25200 * 13; i += 13) {
    box_confidence = output[i + 4] * QUANTIZATION;
    if (box_confidence < BOX_THRESHOLD)
      continue;
    
    max_idx = argmax(&output[i + 5], 8);
    class_prob = output[i + 5 + max_idx] * QUANTIZATION;
    
    if (class_prob < CLASS_THRESHOLD)
      continue;
    score = box_confidence * class_prob;
    class_name = labels[max_idx];
    
    x = output[i] * QUANTIZATION * W;
    y = output[i + 1] * QUANTIZATION * H;
    w = output[i + 2] * QUANTIZATION * W;
    h = output[i + 3] * QUANTIZATION * H;
    
    x_min = x - w / 2;
    y_min = y - h / 2;
    x_max = x + w / 2;
    y_max = y + h / 2;

    boxes[num_boxes].x_min = x_min;
    boxes[num_boxes].x_max = x_max;
    boxes[num_boxes].y_min = y_min;
    boxes[num_boxes].y_max = y_max;
    boxes[num_boxes].label_index = max_idx;
    boxes[num_boxes].score = score;
    num_boxes++;
  }

  // 调用NMS
  nms(boxes, num_boxes, 0.4f, &out_boxes, &out_num_boxes);

  // 输出结果
  printf("After NMS, %d boxes are kept.\n", out_num_boxes);
  for (int i = 0; i < out_num_boxes; ++i) {
      printf(" class is %s, Box %d: (%d, %d, %d, %d), Score: %.2f\n", labels[out_boxes[i].label_index], i,
              out_boxes[i].x_min, out_boxes[i].y_min, out_boxes[i].x_max, out_boxes[i].y_max, out_boxes[i].score);
  }
  /* Check Result */
  if (strcmp(labels[out_boxes[0].label_index], "six") != 0 || out_boxes[0].x_min != 145 || out_boxes[0].y_min != 11 || out_boxes[0].x_max != 201 || out_boxes[0].y_max != 81 || fabs(out_boxes[0].score - 0.91) > 0.01) {
      printf("Result Error!\r\n");
  }
  if (strcmp(labels[out_boxes[1].label_index], "eight") != 0 || out_boxes[1].x_min != 154 || out_boxes[1].y_min != 102 || out_boxes[1].x_max != 206 || out_boxes[1].y_max != 176 || fabs(out_boxes[1].score - 0.91) > 0.01) {
      printf("Result Error!\r\n");
  }
  if (strcmp(labels[out_boxes[2].label_index], "seven") != 0 || out_boxes[2].x_min != 81 || out_boxes[2].y_min != 106 || out_boxes[2].x_max != 137 || out_boxes[2].y_max != 176 || fabs(out_boxes[2].score - 0.88) > 0.01) {
      printf("Result Error!\r\n");
  }
  if (strcmp(labels[out_boxes[3].label_index], "five") != 0 || out_boxes[3].x_min != 79 || out_boxes[3].y_min != 13 || out_boxes[3].x_max != 131 || out_boxes[3].y_max != 87 || fabs(out_boxes[3].score - 0.88) > 0.01) {
      printf("Result Error!\r\n");
  }

  printf("complete!\r\n");
  return kTfLiteOk;
}
