#include "disp.h"
#include "g2d.h"
#include "dcmi.h"
#include "ns_disp.h"
#include "config.h"

DISP_HandleTypeDef  DISP_Handler;         //DISP句柄
uint8_t layer_top_data[REAL_SHOW_BUFFER_RGB565];
uint8_t face_flg = 0;
void DISP0_IRQHandler(void) 
{
    static uint32_t refresh_flg = 0;

    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        debug("Enter register reload interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        // if (refresh_flg++ > 0x10) {
            DISP0->SRCR = DISP_SRCR_VBR_VB_RELOAD;
        // } 
        debug("Enter line interrupt! \r\n");
    }
}

void Draw_Point(uint16_t x, uint16_t y, uint32_t color)
{
    // // RGB888 
    // layer_top_data[x*WIDTH*3 + y*3] = (uint8_t)(color & 0xFF); 
    // layer_top_data[x*WIDTH*3 + y*3 + 1] = (uint8_t)((color >> 8) & 0xFF);
    // layer_top_data[x*WIDTH*3 + y*3 + 2] = (uint8_t)((color >> 16) & 0xFF);

    // RGB565 
    layer_top_data[x*WIDTH*2 + y*2] = (uint8_t)(color & 0xFF); 
    layer_top_data[x*WIDTH*2 + y*2 + 1] = (uint8_t)((color >> 8) & 0xFF);
}

void Clear_Layer(void)
{
    for (uint16_t i = 0; i < HEIGHT; i++) {
        for (uint16_t j = 0; j < WIDTH; j++) {
            Draw_Point(i, j, 0xffff);
        }
    }
}

void Draw_Rectangle(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint32_t color, uint8_t flg)
{
    for (uint16_t i = 0; i < HEIGHT; i++) {
        for (uint16_t j = 0; j < WIDTH; j++) {
            if ((j >= x0) && (j < x1) && (i == y0)) {
                Draw_Point(i, j, color);            
            } else if ((j >= x0) && (j < x1) && (i == y1)) {
                Draw_Point(i, j, color);            
            } else if ((i >= y0) && (i < y1) && (j == x0)) {
                Draw_Point(i, j, color);            
            } else if ((i >= y0) && (i < y1) && (j == x1)) {
                Draw_Point(i, j, color);            
            } else if (flg == 0) {
                Draw_Point(i, j, 0xffff);        
            }             
        }
    }   
}

//LCD初始化函数
void LCD_Init(uint32_t layernum)
{  
    DISP_LayerCfgTypeDef pLayerCfg;
    _disp_dev lcddisp;                                  //管理LCD DISP的重要参数
    
    lcddisp.pwidth = WIDTH;                    //面板宽度,单位:像素
    lcddisp.pheight = HEIGHT;                  //面板高度,单位:像素
    lcddisp.hsw = HSW;                         //水平同步宽度
    lcddisp.vsw = VSW;                         //垂直同步宽度
    lcddisp.hbp = HBP;                         //水平后廊
    lcddisp.vbp = VBP;                         //垂直后廊
    lcddisp.hfp = HFP;                         //水平前廊
    lcddisp.vfp = VFP;                         //垂直前廊

    /*disp basic configure*/
    DISP_Handler.Instance = DISP0;
    DISP_Handler.Init.HSPolarity = DISP_GCR_HSPOL_ACTIVE_LOW;
    DISP_Handler.Init.VSPolarity = DISP_GCR_VSPOL_ACTIVE_LOW;
    DISP_Handler.Init.DEPolarity = DISP_GCR_DEPOL_ACTIVE_HIGH;
    DISP_Handler.Init.PCPolarity = DISP_GCR_PCPOL_ACTIVE_HIGH;
    DISP_Handler.Init.HorizontalSync = lcddisp.hsw - 1;        //水平同步宽度
    DISP_Handler.Init.VerticalSync = lcddisp.vsw - 1;          //垂直同步宽度
    DISP_Handler.Init.AccumulatedHBP = lcddisp.hsw + lcddisp.hbp - 1; //水平同步后沿宽度
    DISP_Handler.Init.AccumulatedVBP = lcddisp.vsw + lcddisp.vbp - 1; //垂直同步后沿高度
    DISP_Handler.Init.AccumulatedActiveW = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth - 1;//有效宽度
    DISP_Handler.Init.AccumulatedActiveH = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight - 1;//有效高度
    DISP_Handler.Init.TotalWidth = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth + lcddisp.hfp - 1;   //总宽度
    DISP_Handler.Init.TotalHeigh = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight + lcddisp.vfp - 1;  //总高度
    DISP_Handler.Init.Backcolor.Red = BACK_RED;           //屏幕背景层红色部分
    DISP_Handler.Init.Backcolor.Green = BACK_GREEN;       //屏幕背景层绿色部分
    DISP_Handler.Init.Backcolor.Blue = BACK_BLUE;         //屏幕背景色蓝色部分
    DISP_Init(&DISP_Handler);

    pLayerCfg.WindowX0 = 0;                       //窗口起始X坐标
    pLayerCfg.WindowY0 = 0;                       //窗口起始Y坐标
    pLayerCfg.WindowX1 = lcddisp.pwidth;          //窗口终止X坐标
    pLayerCfg.WindowY1 = lcddisp.pheight;         //窗口终止Y坐标
    pLayerCfg.PixelFormat = LCD_LAYER1_PIXFORMAT; //像素格式
    pLayerCfg.Alpha = 255;                        //Alpha值设置，0~255,255为完全不透明
    pLayerCfg.Alpha0 = 0x0;                         //默认Alpha值
    pLayerCfg.AlphaConfig = CONFIG_ALPHA;           
    pLayerCfg.BlendingFactor1 = 4 << 8;           //设置input层混合系数   
    pLayerCfg.BlendingFactor2 = 5;                //设置back层混合系数
    pLayerCfg.FBStartAddress = (uint32_t)(dcmi_data);

    pLayerCfg.ImageWidth = lcddisp.pwidth;        //设置颜色帧缓冲区的宽度
    pLayerCfg.ImageHeight = lcddisp.pheight;      //设置颜色帧缓冲区的高度
    pLayerCfg.Backcolor.Red = 0;
    pLayerCfg.Backcolor.Green = 0;
    pLayerCfg.Backcolor.Blue = 0;

    //configure layer 1
    DISP_Layer0WindowConfig(&DISP_Handler,&pLayerCfg);   //层窗口配置,以LCD面板坐标系为基准,不要随便修改!      ///配置层0
    //configure layer 2
    if (layernum == TWO_LAYER) {
        pLayerCfg.PixelFormat = LCD_LAYER2_PIXFORMAT;
        pLayerCfg.Alpha = 120;
        pLayerCfg.FBStartAddress = layer_top_data;
        DISP_Layer1WindowConfig(&DISP_Handler,&pLayerCfg);
    }
}

void disp_config(void)
{
    debug("DISP config start!\r\n");
    Clear_Layer();
    // Draw_Rectangle(81, 213, 190, 302, RED, 0);
    LCD_Init(TWO_LAYER);
    DISP_ProgramLineEvent(&DISP_Handler,HEIGHT);          // set line interrupt
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_RRIE);  // register reload interrupt means one frame is over
    debug("DISP IER :0x%x\r\n",DISP0->IER);
    debug("DISP config end!\r\n");
}

