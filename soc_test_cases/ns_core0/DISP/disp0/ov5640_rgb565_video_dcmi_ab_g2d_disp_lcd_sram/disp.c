#include "disp.h"
#include "g2d.h"
#include "dcmi.h"
#include "config.h"

DISP_HandleTypeDef  DISP_Handler;         // DISP句柄
DISP_LayerCfgTypeDef pLayerCfg;
_disp_dev lcddisp;                        // 管理LCD DISP的重要参数
uint32_t *disp_framebuffer;
//LCD初始化函数
void LCD_Init(uint32_t layernum)
{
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
    pLayerCfg.Alpha0 = 0;                         //默认Alpha值
    pLayerCfg.AlphaConfig = CONFIG_ALPHA;           
    pLayerCfg.BlendingFactor1 = 4 << 8;           //设置input层混合系数   
    pLayerCfg.BlendingFactor2 = 5;                //设置back层混合系数
    pLayerCfg.FBStartAddress = (uint32_t)disp_framebuffer;


    pLayerCfg.ImageWidth = lcddisp.pwidth;        //设置颜色帧缓冲区的宽度
    pLayerCfg.ImageHeight = lcddisp.pheight;      //设置颜色帧缓冲区的高度
    pLayerCfg.Backcolor.Red = 0x0;	//0x3f
    pLayerCfg.Backcolor.Green = 0x0;   //0x3f
    pLayerCfg.Backcolor.Blue = 0x0;    //0x3f

    //configure layer 1
    DISP_Layer0WindowConfig(&DISP_Handler,&pLayerCfg);   //层窗口配置,以LCD面板坐标系为基准,不要随便修改!      ///配置层0
    //configure layer 2
    /*
    if (layernum == TWO_LAYER) {
        pLayerCfg.PixelFormat = LCD_LAYER2_PIXFORMAT;
        pLayerCfg.Alpha = 100;
        pLayerCfg.FBStartAddress = framebufferaddr1;
        DISP_LayerWindowConfig(&DISP_Handler,&pLayerCfg,TWO_LAYER);
    }
    */
}

void disp_config(void)
{
    debug("DISP config start!\r\n");
    LCD_Init(ONE_LAYER);
    DISP_ProgramLineEvent(&DISP_Handler,HEIGHT);          // set line interrupt
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_RRIE);  // register reload interrupt means one frame is over
    debug("DISP IER :0x%x\r\n",DISP0->IER);
    debug("DISP config end!\r\n");
}

