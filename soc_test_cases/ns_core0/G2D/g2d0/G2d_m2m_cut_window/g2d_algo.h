#ifndef _G2D_ALGO_H_
#define _G2D_ALGO_H_

#include "ns_g2d.h"

#define ALPHA_DEFAULT_VAL   0xff
#define G2D_LUT_BUFFER      1024

#define G2D_BUFFER          256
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

#define G2D_WIDTH           4
#define G2D_HEIGHT          8

#define G2D_CUT_X0_START    2              
#define G2D_CUT_Y0_START    4              
#define G2D_CUT_X1_END      1              
#define G2D_CUT_Y1_END      1              
#define G2D_CUT_ARGB8888_OUT_BUFFER    ((G2D_CUT_X0_START - G2D_CUT_X1_END + 1) * (G2D_CUT_Y0_START - G2D_CUT_Y1_END + 1) * 4)
#define G2D_CUT_RGB888_OUT_BUFFER      ((G2D_CUT_X0_START - G2D_CUT_X1_END + 1) * (G2D_CUT_Y0_START - G2D_CUT_Y1_END + 1) * 3)
#define G2D_CUT_RGB565_OUT_BUFFER      ((G2D_CUT_X0_START - G2D_CUT_X1_END + 1) * (G2D_CUT_Y0_START - G2D_CUT_Y1_END + 1) * 2)
#define G2D_CUT_ARGB1555_OUT_BUFFER    ((G2D_CUT_X0_START - G2D_CUT_X1_END + 1) * (G2D_CUT_Y0_START - G2D_CUT_Y1_END + 1) * 2)
#define G2D_CUT_ARGB4444_OUT_BUFFER    ((G2D_CUT_X0_START - G2D_CUT_X1_END + 1) * (G2D_CUT_Y0_START - G2D_CUT_Y1_END + 1) * 2)
#define G2D_CUT_ALPHA_OUT_BUFFER       ((G2D_CUT_X0_START - G2D_CUT_X1_END + 1) * (G2D_CUT_Y0_START - G2D_CUT_Y1_END + 1))

#define G2D_ARGB8888_OUT_BUFFER  (G2D_WIDTH * G2D_HEIGHT * 4)
#define G2D_RGB888_OUT_BUFFER    (G2D_WIDTH * G2D_HEIGHT * 3)
#define G2D_RGB565_OUT_BUFFER    (G2D_WIDTH * G2D_HEIGHT * 2)
#define G2D_ARGB1555_OUT_BUFFER  (G2D_WIDTH * G2D_HEIGHT * 2)
#define G2D_ARGB4444_OUT_BUFFER  (G2D_WIDTH * G2D_HEIGHT * 2)
#define G2D_ALPHA_BUFFER         (G2D_WIDTH * G2D_HEIGHT)

#define RGB565_GET_B_BYTE(valLow)                           ((valLow & 0x1f) << 3 | (valLow & 0x1c) >> 2)
#define RGB565_GET_G_BYTE(valLow,valHigh)                   ((valHigh & 0x07) << 5 | (valLow & 0xe0) >> 3 | (valHigh & 0x06) >> 1)
#define RGB565_GET_R_BYTE(valHigh)                          ((valHigh & 0xf8) | (valHigh & 0xe0) >> 5)
#define ARGB1555_GET_B_BYTE(valLow)                         ((valLow & 0x1f) << 3 | (valLow & 0x1c) >> 2)
#define ARGB1555_GET_G_BYTE(valLow,valHigh)                 ((valHigh & 0x03) << 6 | (valLow & 0xe0) >> 2 | (valHigh & 0x03) << 1 | (valLow & 0x80) >> 7)
#define ARGB1555_GET_R_BYTE(valHigh)                        ((valHigh & 0x7c) << 1 | (valHigh & 0x70) >> 4)
#define ARGB1555_GET_A_BYTE(valHigh)                        ((valHigh & 0x80) | (valHigh & 0x80) >> 1 | (valHigh & 0x80) >> 2 | (valHigh & 0x80) >> 3 | (valHigh & 0x80) >> 4 | (valHigh & 0x80) >> 5 | (valHigh & 0x80) >> 6 | (valHigh & 0x80) >> 7)
#define ARGB4444_GET_B_BYTE(valLow)                         ((valLow & 0x0f) << 4 | (valLow & 0x0f))
#define ARGB4444_GET_G_BYTE(valLow)                         ((valLow & 0xf0) | (valLow & 0xf0) >> 4)
#define ARGB4444_GET_R_BYTE(valHigh)                        ((valHigh & 0x0f) << 4 | (valHigh & 0x0f))
#define ARGB4444_GET_A_BYTE(valHigh)                        ((valHigh & 0xf0) | (valHigh & 0xf0) >> 4)
#define AL44_GET_A_BYTE(val)                                ((val & 0xf0) | (val & 0xf0) >> 4)
#define AL44_GET_L_BYTE(val)                                ((val & 0x0f) << 4 | (val & 0x0f))
#define L4_GET_H_BYTE(val)                                  ((val & 0xf0) | (val & 0xf0) >> 4)          
#define L4_GET_L_BYTE(val)                                  ((val & 0x0f) << 4 | (val & 0x0f))          
#define A4_GET_H_BYTE(val)                                  ((val & 0xf0) | (val & 0xf0) >> 4)          
#define A4_GET_L_BYTE(val)                                  ((val & 0x0f) << 4 | (val & 0x0f))          

#define RGB565_DROP_L_BYTE(valLow,valMid)                   ((valMid & 0x1c) << 3 | (valLow & 0xf8) >> 3)
#define RGB565_DROP_H_BYTE(valMid,valHigh)                  ((valHigh & 0xf8) | (valMid & 0xe0) >> 5)
#define ARGB1555_DROP_L_BYTE(valLow,valMid)                 ((valMid & 0x38) << 2 | (valLow & 0xf8) >> 3)
#define ARGB1555_DROP_H_BYTE(valMid,valHigh,valAlpha)       ((valAlpha & 0x80) | (valHigh & 0xf8) >> 1 | (valMid & 0xc0) >> 6)
#define ARGB4444_DROP_L_BYTE(valLow,valMid)                 ((valMid & 0xf0) | (valLow & 0xf0) >> 4)
#define ARGB4444_DROP_H_BYTE(valHigh,valAlpha)              ((valAlpha & 0xf0) | (valHigh & 0xf0) >> 4)

void pixel_extend(uint32_t source_mode, uint32_t width, uint32_t height, uint32_t alpha_mode, uint32_t g2d_ground);
void pixel_compress(uint32_t destination_mode, uint32_t width, uint32_t height);
void pixel_blend(uint32_t width, uint32_t height);

#endif
