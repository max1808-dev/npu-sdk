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

#define G2D_ARGB8888_OUT_BUFFER  (G2D_WIDTH * G2D_HEIGHT * 4)
#define G2D_RGB888_OUT_BUFFER    (G2D_WIDTH * G2D_HEIGHT * 3)
#define G2D_RGB565_OUT_BUFFER    (G2D_WIDTH * G2D_HEIGHT * 2)
#define G2D_ARGB1555_OUT_BUFFER  (G2D_WIDTH * G2D_HEIGHT * 2)
#define G2D_ARGB4444_OUT_BUFFER  (G2D_WIDTH * G2D_HEIGHT * 2)
#define G2D_ALPHA_BUFFER         (G2D_WIDTH * G2D_HEIGHT)

extern void g2d_init(void);

#endif
