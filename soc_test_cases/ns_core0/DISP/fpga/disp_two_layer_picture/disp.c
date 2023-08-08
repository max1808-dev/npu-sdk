#include "disp.h"
#include "ns_disp.h"
#include "rgb565_input_pic_data.h"

DISP_HandleTypeDef  DISP_Handler;         //DISP句柄
DISP_LayerCfgTypeDef pLayerCfg;
_disp_dev lcddisp;                                  //管理LCD DISP的重要参数

uint32_t lut_buffer_32[256] = {0, 0, 4718592, 4718592, 9502720, 9502720, 14286848, 14286848, 16128, 16128, 4734720, 4734720, 9518848, 9518848, 14302976, 14302976, 32512, 32512, 4751104, 4751104, 9535232, 9535232, 14319360, 14319360, 48896, 48896, 4767488, 4767488, 9551616, 9551616, 14335744, 14335744, 65280, 65280, 4783872, 4783872, 9568000, 9568000, 14352128, 14352128, 81408, 81408, 4800000, 4800000, 9584128, 9584128, 14368256, 14368256, 97792, 97792, 4816384, 4816384, 9600512, 9600512, 14384640, 14384640, 114176, 114176, 4832768, 4832768, 9616896, 9616896, 14401024, 14401024, 28, 28, 4718620, 4718620, 9502748, 9502748, 14286876, 14286876, 16156, 16156, 4734748, 4734748, 9518876, 9518876, 14303004, 14303004, 32540, 32540, 4751132, 4751132, 9535260, 9535260, 14319388, 14319388, 48924, 48924, 4767516, 4767516, 9551644, 9551644, 14335772, 14335772, 65308, 65308, 4783900, 4783900, 9568028, 9568028, 14352156, 14352156, 81436, 81436, 4800028, 4800028, 9584156, 9584156, 14368284, 14368284, 97820, 97820, 4816412, 4816412, 9600540, 9600540, 14384668, 14384668, 114204, 114204, 4832796, 4832796, 9616924, 9616924, 14401052, 14401052, 56, 56, 4718648, 4718648, 9502776, 9502776, 14286904, 14286904, 16184, 16184, 4734776, 4734776, 9518904, 9518904, 14303032, 14303032, 32568, 32568, 4751160, 4751160, 9535288, 9535288, 14319416, 14319416, 48952, 48952, 4767544, 4767544, 9551672, 9551672, 14335800, 14335800, 65336, 65336, 4783928, 4783928, 9568056, 9568056, 14352184, 14352184, 81464, 81464, 4800056, 4800056, 9584184, 9584184, 14368312, 14368312, 97848, 97848, 4816440, 4816440, 9600568, 9600568, 14384696, 14384696, 114232, 114232, 4832824, 4832824, 9616952, 9616952, 14401080, 14401080, 85, 85, 4718677, 4718677, 9502805, 9502805, 14286933, 14286933, 16213, 16213, 4734805, 4734805, 9518933, 9518933, 14303061, 14303061, 32597, 32597, 4751189, 4751189, 9535317, 9535317, 14319445, 14319445, 48981, 48981, 4767573, 4767573, 9551701, 9551701, 14335829, 14335829, 65365, 65365, 4783957, 4783957, 9568085, 9568085, 14352213, 14352213, 81493, 81493, 4800085, 4800085, 9584213, 9584213, 14368341, 14368341, 97877, 97877, 4816469, 4816469, 9600597, 9600597, 14384725, 14384725, 114261, 114261, 4832853, 4832853, 9616981, 9616981, 14401109, 14401109};
uint8_t subtitle_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));

void Draw_Point(uint16_t x, uint16_t y, uint16_t color)
{
    // RGB565
    subtitle_data[x*WIDTH*2 + y*2] = (uint8_t)(color & 0xFF); 
    subtitle_data[x*WIDTH*2 + y*2 + 1] = (uint8_t)((color >> 8) & 0xFF); 
}

void Clear_Layer(void)
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            Draw_Point(i, j, 0xffff);
        }
    }
}

void Draw_Line(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint16_t color)
{
    if (y0 == y1) {
        for (uint16_t i = x0; i < x1; i++) {
            Draw_Point(y0, i, color);  
        }
    } else if (x0 == x1) {
        for (uint16_t i = y0; i < y1; i++) {
            Draw_Point(i, x0, color);  
        }
    } else if (y0 < y1) {
        float k = (y1 - y0) / (x1 - x0);
        uint16_t ytemp = 0;
        for (uint16_t i = x0; i < x1; i++) {
            ytemp = y0 + k * (i - x0);
            Draw_Point(ytemp, x0, color);
        }
    } else {
        float k = (y0 - y1) / (x1 - x0);
        uint16_t ytemp = 0;
        for (uint16_t i = x0; i < x1; i++) {
            ytemp = y0 - k * (i - x0);
            Draw_Point(ytemp, x0, color);
        }
    }    
}

//LCD初始化函数
void LCD_Init(uint32_t layernum)
{  
    #if ((INPUT_FRAME == L8_INPUT_FRAME)      \
      || (INPUT_FRAME == AL88_INPUT_FRAME)    \
      || (INPUT_FRAME == AL44_INPUT_FRAME))
    
    uint32_t *lut_buffer_layer1 = (uint32_t *)LAYER1_SRAM;
    //uint8_t *lut_buffer_layer2 = (uint8_t *)LAYER2_SRAM;
    for (uint32_t i = 0;i < 256;i++) {
      lut_buffer_layer1[i] = lut_buffer_32[i];
      //lut_buffer_layer2[i] = lut_buffer_8[i];
    }
    #endif
    Clear_Layer();
    // Draw_Line(80, 240, 80, 300, YELLOW);
    // Draw_Line(80, 300, 150, 300, YELLOW);
    // Draw_Line(80, 240, 150, 240, YELLOW);
    // Draw_Line(150, 240, 150, 300, YELLOW);

    // Draw_Line(136, 0, 136, 480, RED);
    Draw_Line(0, 240, 272, 240, RED);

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
    pLayerCfg.Alpha = 0xff;                        //Alpha值设置，0~255,255为完全不透明
    pLayerCfg.Alpha0 = 0x0;                         //默认Alpha值
    pLayerCfg.AlphaConfig = CONFIG_ALPHA;           
    pLayerCfg.BlendingFactor1 = 4 << 8;           //设置input层混合系数   
    pLayerCfg.BlendingFactor2 = 5;                //设置back层混合系数
    pLayerCfg.FBStartAddress = (uint32_t)(subtitle_data);

    pLayerCfg.ImageWidth = lcddisp.pwidth;        //设置颜色帧缓冲区的宽度
    pLayerCfg.ImageHeight = lcddisp.pheight;      //设置颜色帧缓冲区的高度
    pLayerCfg.Backcolor.Red = BACK_RED;
    pLayerCfg.Backcolor.Green = BACK_RED;
    pLayerCfg.Backcolor.Blue = BACK_RED;

    //configure layer 1
    DISP_Layer0WindowConfig(&DISP_Handler,&pLayerCfg);   //层窗口配置,以LCD面板坐标系为基准,不要随便修改!      ///配置层0
    //configure layer 2
    // if (layernum == TWO_LAYER) {
    //     pLayerCfg.PixelFormat = LCD_LAYER2_PIXFORMAT;
    //     // pLayerCfg.BlendingFactor1 = 6 << 8;           //设置input层混合系数   
    //     // pLayerCfg.BlendingFactor2 = 7;                //设置back层混合系数
    //     pLayerCfg.Alpha = 100;
    //     pLayerCfg.FBStartAddress = ADDR32(subtitle_data);
    //     DISP_Layer1WindowConfig(&DISP_Handler, &pLayerCfg);
    // }
}

