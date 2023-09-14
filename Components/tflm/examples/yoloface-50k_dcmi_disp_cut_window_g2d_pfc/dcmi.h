#ifndef _DCMI_H
#define _DCMI_H

#include <stdio.h>

#ifdef __cplusplus
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"
extern "C" {
#else
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"
#endif


// DCMI output frame
#define DCMI_GET_RGB565_FRM        1 
#define DCMI_GET_ARGB8888_FRM      2
#define DCMI_GET_GREYSCALE_FRM     3
#define DCMI_GET_HISTOGRAM_FRM     4 

extern DCMI_HandleTypeDef  DCMI_Handler;
extern uint8_t dcmi_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
extern uint8_t dcmi_data_b_ch[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
extern uint8_t yolo_face_data[REAL_SHOW_BUFFER_RGB888] __attribute__((section(".pic_data_array")));
extern uint8_t  switch_flg;
extern void dcmi_config(void);
extern void DCMI0_IRQHandler(void);

#ifdef __cplusplus
}
#endif
#endif
