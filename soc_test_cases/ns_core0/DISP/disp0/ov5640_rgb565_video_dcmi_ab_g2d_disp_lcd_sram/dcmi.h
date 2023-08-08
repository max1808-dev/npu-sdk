#ifndef _DCMI_H
#define _DCMI_H

#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"

// DCMI output frame
#define DCMI_GET_RGB565_FRM        1 
#define DCMI_GET_ARGB8888_FRM      2
#define DCMI_GET_GREYSCALE_FRM     3
#define DCMI_GET_HISTOGRAM_FRM     4 

extern DCMI_HandleTypeDef  DCMI_Handler;
extern uint8_t dcmi_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
extern uint8_t dcmi_data_b_ch[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));

extern void dcmi_config(uint32_t outputFrame);
#endif
