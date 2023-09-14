#ifndef _YOLOFACE_TEST_H
#define _YOLOFACE_TEST_H

#include <math.h>
#ifdef __cplusplus
#include "tensorflow/lite/core/c/common.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "yoloface_model_data.h"
#include "image_provider.h"
extern "C" {
#else
#include "tensorflow/lite/core/c/common.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "yoloface_model_data.h"
#include "image_provider.h"
#endif


extern int yoloface_detect(uint8_t origin_imagedata[272][480][3]); 
// extern int yoloface_detect(uint8_t origin_imagedata[272][480][2]);
extern void yoloface_setup(void);
#ifdef __cplusplus
}
#endif
#endif