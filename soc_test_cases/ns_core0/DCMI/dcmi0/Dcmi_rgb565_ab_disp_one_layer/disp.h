#ifndef _DISP_H
#define _DISP_H

#include "ns_disp.h"

typedef struct
{
    uint32_t pwidth;
    uint32_t pheight;
    uint16_t hsw;
    uint16_t vsw;
    uint16_t hbp;
    uint16_t vbp;
    uint16_t hfp;
    uint16_t vfp;
    uint8_t activelayer;
    uint8_t dir;
    uint16_t width;
    uint16_t height;
    uint32_t pixsize;
}_disp_dev;

extern _disp_dev lcddisp;
extern DISP_HandleTypeDef DISP_Handler;

#define LAYER1_SRAM      DISP0_RAM_BASE
#define LAYER2_SRAM      (DISP0_RAM_BASE + 0x400)

#define HSW     2
#define VSW     2
#define HBP     2
#define VBP     2
#define HFP     2
#define VFP     2
#define WIDTH   160
#define HEIGHT  8
#define DISP_ARGB8888_BUFFER  (WIDTH * HEIGHT * 4)
#define DISP_RGB565_BUFFER    (WIDTH * HEIGHT * 2)
#define BACK_BLUE   0
#define BACK_GREEN  0
#define BACK_RED    0
#define CONFIG_ALPHA  0x7f
#define COLOR_KEY_MASK  (0xa55a12)

#define MODEL_HS    160
#define MODEL_VS    8
#define FRAME_PIX   (MODEL_HS * MODEL_VS)

#define ONE_LAYER   0
#define TWO_LAYER   1

#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565
#define LCD_LAYER2_PIXFORMAT        DISP_L1PFCR_PF_ARGB8888

void LCD_Init(uint32_t layernum);

#endif
