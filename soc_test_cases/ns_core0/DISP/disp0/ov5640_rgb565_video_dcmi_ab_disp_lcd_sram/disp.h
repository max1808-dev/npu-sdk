#ifndef _DISP_H
#define _DISP_H

#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
 
#define CROP_X_OFFSET    50    
#define CROP_Y_OFFSET    120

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
#define LAYER2_SRAM      (DISP0_RAM_BASE + 0x400)

//画笔颜色
#define WHITE         	 0xFFFF
#define BLACK         	 0x0000
#define BLUE         	 0x001F
#define BRED             0XF81F
#define GRED 			 0XFFE0
#define GBLUE			 0X07FF
#define RED           	 0xF800
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN 			 0XBC40 //棕色
#define BRRED 			 0XFC07 //棕红色
#define GRAY  			 0X8430 //灰色

//用户修改配置部分:

//定义颜色像素格式,一般用RGB565
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565//DISP_L0PFCR_PF_RGB888//
#define LCD_LAYER2_PIXFORMAT        DISP_L1PFCR_PF_L8

//TM 4.3 inch 480*272
#define HSW    4  //MAX:-  MIN:2 TYP:4
#define VSW    4  //MAX:-  MIN:2 TYP:4
#define HBP    43 //MAX:64  MIN:30 TYP:43
#define VBP    12 //MAX:64  MIN:2 TYP:12
#define HFP    8  //MAX:64  MIN:2 TYP:8
#define VFP    8  //MAX:64 MIN:2 TYP:8
#define WIDTH  480//120 
#define HEIGHT 272//272

#define DISP_ARGB8888_BUFFER  (WIDTH * HEIGHT * 4)
#define BACK_BLUE   0     
#define BACK_GREEN  0     
#define BACK_RED    0     
#define CONFIG_ALPHA  0x7f
#define COLOR_KEY_MASK  (0xa55a12)

#define ONE_LAYER   0
#define TWO_LAYER   1

#define REAL_SHOW_BUFFER_RGB888 (WIDTH * HEIGHT * 3)
#define REAL_SHOW_BUFFER_RGB565 (WIDTH * HEIGHT * 2)

extern _disp_dev lcddisp;		            //管理LCD DISP参数
extern DISP_HandleTypeDef DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern uint32_t *disp_framebuffer;

extern void LCD_Init(uint32_t layernum);
extern void disp_config(void);

#endif
