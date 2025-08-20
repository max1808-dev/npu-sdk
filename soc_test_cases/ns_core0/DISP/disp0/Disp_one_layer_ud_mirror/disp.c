#include "disp.h"

#define DISP_LAY0_BUF_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x200)
#define DISP_LAY1_BUF_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x100)

DISP_HandleTypeDef  DISP_Handler = {0};
DISP_LayerCfgTypeDef pLayerCfg = {0};
_disp_dev lcddisp = {0};

uint8_t framebufferaddr[DISP_ARGB8888_BUFFER] = {0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                                                 0x13,0x5b,0xa6,0xaa,0x56,0xa6,0x13,0x56,0x35,0x79,0x13,0x78,0x13,0x79,0x35,0x78,
                                                 0x14,0x5c,0xa7,0xaa,0x57,0xa7,0x14,0x56,0x36,0x7a,0x14,0x78,0x14,0x7a,0x36,0x78,
                                                 0x15,0x5d,0xa8,0xaa,0x58,0xa8,0x15,0x56,0x37,0x7b,0x15,0x78,0x15,0x7b,0x37,0x78,
                                                 
                                                 };

uint8_t framebufferaddr1[DISP_ARGB8888_BUFFER] = {0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
                                                  0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
                                                  0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
                                                  0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,};

static void memory_init(void)
{
    for (int i = 0; i<DISP_ARGB8888_BUFFER; i++) {
        REG8(CAL_ADDR(DISP_LAY0_BUF_ACC_ADDR_BASE + i)) = framebufferaddr[i];
        REG8(CAL_ADDR(DISP_LAY1_BUF_ACC_ADDR_BASE + i)) = framebufferaddr1[i];
    }
}

void LCD_Init(uint32_t layernum)
{
    memory_init();
    
    lcddisp.pwidth = WIDTH;
    lcddisp.pheight = HEIGHT;
    lcddisp.hsw = HSW;
    lcddisp.vsw = VSW;
    lcddisp.hbp = HBP;
    lcddisp.vbp = VBP;
    lcddisp.hfp = HFP;
    lcddisp.vfp = VFP;

    /*disp basic configure*/
    DISP_Handler.Instance = DISP0;
    DISP_Handler.Init.HSPolarity = DISP_GCR_HSPOL_ACTIVE_LOW;
    DISP_Handler.Init.VSPolarity = DISP_GCR_VSPOL_ACTIVE_LOW;
    DISP_Handler.Init.DEPolarity = DISP_GCR_DEPOL_ACTIVE_HIGH;
    DISP_Handler.Init.PCPolarity = DISP_GCR_PCPOL_ACTIVE_HIGH;
    DISP_Handler.Init.HorizontalSync = lcddisp.hsw - 1;
    DISP_Handler.Init.VerticalSync = lcddisp.vsw - 1;
    DISP_Handler.Init.AccumulatedHBP = lcddisp.hsw + lcddisp.hbp - 1;
    DISP_Handler.Init.AccumulatedVBP = lcddisp.vsw + lcddisp.vbp - 1;
    DISP_Handler.Init.AccumulatedActiveW = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth - 1;
    DISP_Handler.Init.AccumulatedActiveH = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight - 1;
    DISP_Handler.Init.TotalWidth = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth + lcddisp.hfp - 1;
    DISP_Handler.Init.TotalHeigh = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight + lcddisp.vfp - 1;
    DISP_Handler.Init.Backcolor.Red = BACK_RED;
    DISP_Handler.Init.Backcolor.Green = BACK_GREEN;
    DISP_Handler.Init.Backcolor.Blue = BACK_BLUE;
    DISP_Init(&DISP_Handler);

    pLayerCfg.WindowX0 = 0;
    pLayerCfg.WindowY0 = 0;
    pLayerCfg.WindowX1 = lcddisp.pwidth;
    pLayerCfg.WindowY1 = lcddisp.pheight;
    pLayerCfg.PixelFormat = LCD_LAYER1_PIXFORMAT;
    pLayerCfg.Alpha = 255;
    pLayerCfg.Alpha0 = 0;
    pLayerCfg.AlphaConfig = CONFIG_ALPHA;
    pLayerCfg.BlendingFactor1 = 4 << 8;
    pLayerCfg.BlendingFactor2 = 5;
    
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR(DISP_LAY0_BUF_ACC_ADDR_BASE + WIDTH * (HEIGHT - 1) * NUM_BYTES_PER_PIXEL));
    pLayerCfg.ImageWidth = lcddisp.pwidth;
    pLayerCfg.ImageHeight = lcddisp.pheight;
    pLayerCfg.Backcolor.Red = 0x3f;
    pLayerCfg.Backcolor.Green = 0x3f;
    pLayerCfg.Backcolor.Blue = 0x3f;

    /*configure layer 1*/
    DISP_Layer0WindowConfig(&DISP_Handler, &pLayerCfg);
    /*configure layer 2*/
    if (layernum == TWO_LAYER) {
        pLayerCfg.PixelFormat = LCD_LAYER2_PIXFORMAT;
        pLayerCfg.Alpha = 100;
        pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR(DISP_LAY1_BUF_ACC_ADDR_BASE + WIDTH * (HEIGHT - 1) * NUM_BYTES_PER_PIXEL));
        DISP_Layer1WindowConfig(&DISP_Handler, &pLayerCfg);
    }
}
