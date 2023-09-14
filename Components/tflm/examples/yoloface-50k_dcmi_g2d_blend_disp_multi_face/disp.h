#ifndef _DISP_H
#define _DISP_H

#ifdef __cplusplus
#include "ns_disp.h"
extern "C" {
#else
#include "ns_disp.h"
#endif

#define RGB565_INPUT_FRAME    0
// #define RGB888_INPUT_FRAME    1
// #define ARGB4444_INPUT_FRAME  2
// #define ARGB8888_INPUT_FRAME  3
// #define ARGB1555_INPUT_FRAME  4
// #define L8_INPUT_FRAME        5
// #define AL44_INPUT_FRAME      6
// #define AL88_INPUT_FRAME      7

#define INPUT_FRAME    RGB565_INPUT_FRAME

//LCD DISP重要参数集
typedef struct
{
    uint32_t pwidth;		//LCD面板的宽度,固定参数,不随显示方向改变,如果为0,说明没有任何RGB屏接入
    uint32_t pheight;		//LCD面板的高度,固定参数,不随显示方向改变
    uint16_t hsw;			//水平同步宽度
    uint16_t vsw;			//垂直同步宽度
    uint16_t hbp;			//水平后廊
    uint16_t vbp;			//垂直后廊
    uint16_t hfp;			//水平前廊
    uint16_t vfp;			//垂直前廊
    uint8_t activelayer;	//当前层编号:0/1
    uint8_t dir;			//0,竖屏;1,横屏;
    uint16_t width;			//LCD宽度
    uint16_t height;		//LCD高度
    uint32_t pixsize;		//每个像素所占字节数
}_disp_dev;

#define LAYER1_SRAM      DISP0_RAM_BASE  
#define LAYER2_SRAM      (DISP_SRAM_BASE + 0x400)

#define RGB565_DROP_L_BYTE(valLow,valMid)                   ((valMid & 0x1c) << 3 | (valLow & 0xf8) >> 3)
#define RGB565_DROP_H_BYTE(valMid,valHigh)                  ((valHigh & 0xf8) | (valMid & 0xe0) >> 5)
//用户修改配置部分:

//定义颜色像素格式
#if (INPUT_FRAME == RGB565_INPUT_FRAME)
//画笔颜色RGB565
#define WHITE         	 0xFFFF
#define BLACK         	 0x0000
#define BLUE         	 0x001F
#define BRED             0XF81F
#define GRED 			 0XFFE0
#define GBLUE			 0X07FF
#define RED           	 0xF800//(RGB565_DROP_L_BYTE(255, 128) + (RGB565_DROP_H_BYTE(128, 0) << 8))//
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN 			 0XBC40 //棕色
#define BRRED 			 0XFC07 //棕红色
#define GRAY  			 0X8430 //灰色
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565
#elif (INPUT_FRAME == RGB888_INPUT_FRAME)
#define RED           	 0xFF0000
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB888
#elif (INPUT_FRAME == ARGB4444_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB4444
#elif (INPUT_FRAME == ARGB8888_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB8888
#elif (INPUT_FRAME == ARGB1555_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB1555
#elif (INPUT_FRAME == L8_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_L8
#elif (INPUT_FRAME == AL44_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_AL44
#elif (INPUT_FRAME == AL88_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_AL88
#else
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565
#endif

#define LCD_LAYER2_PIXFORMAT        DISP_L1PFCR_PF_RGB565

//TM 4.3 inch 480*272
#define HSW    4  //MAX:-  MIN:2 TYP:4
#define VSW    4  //MAX:-  MIN:2 TYP:4
#define HBP    43 //MAX:64  MIN:30 TYP:43
#define VBP    12 //MAX:64  MIN:2 TYP:12
#define HFP    8  //MAX:64  MIN:2 TYP:8
#define VFP    8  //MAX:64 MIN:2 TYP:8
#define WIDTH  480//480 
#define HEIGHT 272//272

#define DISP_RGB565_BUFFER  (WIDTH * HEIGHT * 2)
#define DISP_RGB888_BUFFER  (WIDTH * HEIGHT * 3)
#define DISP_ARGB8888_BUFFER  (WIDTH * HEIGHT * 4)
#define BACK_BLUE   0xff     
#define BACK_GREEN  0xff     
#define BACK_RED    0xff     
#define CONFIG_ALPHA  0x7f
#define COLOR_KEY_MASK  (0xa55a12)

#define ONE_LAYER   0
#define TWO_LAYER   1

#define REAL_SHOW_BUFFER_RGB888 (WIDTH * HEIGHT * 3)
#define REAL_SHOW_BUFFER_RGB565 (WIDTH * HEIGHT * 2)

// extern _disp_dev lcddisp;		            //管理LCD DISP参数
extern DISP_HandleTypeDef DISP_Handler;
extern uint8_t face_flg;
extern uint8_t layer_top_draw[REAL_SHOW_BUFFER_RGB565];
extern void disp_config(void);
extern void DISP0_IRQHandler(void);
extern void LCD_Cut_Window(uint32_t x_start, uint32_t y_start, uint32_t width, uint32_t height);
extern void Draw_Rectangle(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint32_t color, uint8_t flg);
extern void Clear_Layer(void);
#ifdef __cplusplus
}
#endif

#endif
