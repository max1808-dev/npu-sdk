#ifndef _G2D_H_
#define _G2D_H_

#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"
#include "ns_g2d.h"
//g2d basic
#define ALPHA_DEFAULT_VAL   0xff
#define G2D_LUT_BUFFER      1024

//user use
#define G2D_BUFFER          256                                     ///can longer than  G2D_ARGB8888_OUT_BUFFER      other: (G2D_ARGB8888_OUT_BUFFER < 256 ? 256 : G2D_ARGB8888_OUT_BUFFER)
#define FORE_PRE_ALPHA      0x7f
#define FORE_PRE_RED        0x7f
#define FORE_PRE_GREEN      0x8f
#define FORE_PRE_BLUE       0x9f
#define BACK_PRE_ALPHA      0x7f
#define BACK_PRE_RED        0x7f
#define BACK_PRE_GREEN      0x8f
#define BACK_PRE_BLUE       0x9f
#define DES_PRE_ALPHA       0x12
#define DES_PRE_RED         0x34
#define DES_PRE_GREEN       0x56
#define DES_PRE_BLUE        0x78
#define DES_COLOR           ((DES_PRE_ALPHA << 24) | (DES_PRE_RED << 16) | (DES_PRE_GREEN << 8) | DES_PRE_BLUE)

#define FORE_SRC_FORM               G2D_FPCTL_FPF_RGB888
#define BACK_SRC_FORM               G2D_BPCTL_BPF_RGB565
#define DES_FORM                    G2D_DPCTL_DPF_RGB565

extern G2D_HandleTypeDef hg2d;
extern uint8_t g2d_subtitle_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));

extern void G2D0_IRQHandler(void);
extern void g2d_config(uint32_t fore_src_mode, uint32_t back_src_mode, uint32_t des_mode);
extern void subtitle_data_transfer(uint16_t drawcolor, uint16_t backcolor);
extern void subtitle_data_init(uint16_t drawcolor, uint16_t backcolor);
extern void Draw_Line(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint16_t color);
extern void Draw_Rectangle(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint16_t color, uint8_t flg);
extern void Clear_Layer(void);

#endif
