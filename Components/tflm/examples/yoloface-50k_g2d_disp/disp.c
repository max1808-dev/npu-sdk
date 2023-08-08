#include "disp.h"
#include "g2d.h"
#include "ns_disp.h"
#include "image_provider.h"

DISP_HandleTypeDef  DISP_Handler;         //DISP句柄
uint8_t framebufferaddr[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));

void DISP0_IRQHandler(void) 
{
    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        // printf("Enter register reload interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
        G2D_BlendingStart(&hg2d,(uint32_t )(image_data_tmp),(uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        DISP0->SRCR = DISP_SRCR_VBR_VB_RELOAD;
        // printf("Enter line interrupt! \r\n");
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
    pLayerCfg.FBStartAddress = (uint32_t)(framebufferaddr);

    pLayerCfg.ImageWidth = lcddisp.pwidth;        //设置颜色帧缓冲区的宽度
    pLayerCfg.ImageHeight = lcddisp.pheight;      //设置颜色帧缓冲区的高度
    pLayerCfg.Backcolor.Red = 0;
    pLayerCfg.Backcolor.Green = 0;
    pLayerCfg.Backcolor.Blue = 0;

    //configure layer 1
    DISP_Layer0WindowConfig(&DISP_Handler,&pLayerCfg);   //层窗口配置,以LCD面板坐标系为基准,不要随便修改!      ///配置层0
    //configure layer 2
    /*
    if (layernum == TWO_LAYER) {
        pLayerCfg.PixelFormat = LCD_LAYER2_PIXFORMAT;
        pLayerCfg.Alpha = 100;
        pLayerCfg.FBStartAddress = framebufferaddr1;
        DISP_Layer1WindowConfig(&DISP_Handler,&pLayerCfg,TWO_LAYER);
    }
    */
}

