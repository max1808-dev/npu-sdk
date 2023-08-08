#include "g2d.h"
#include "disp.h"

#define SUBTITLE_WIDTH  32   
#define SUBTITLE_HEIGHT 32

G2D_HandleTypeDef hg2d;
uint32_t subtitle_roll_cnt = 0;
unsigned char g2d_subtitle_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array"))) = {
};
// 32*32
uint8_t subtitle_dot_matrix[] = {
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x08,0x00,0x00,0x38,0x38,0x00,0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x18,0xFC,0xFF,0xFF,0x3F,0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00,0x00,0x00,0x00,0x00,0x00,0xC0,0x00,0x00,0x00,0x80,0x01,0x00,0x00,0x06,0x03,0x00,0x00,0x0E,0x07,0x00,0x00,0x06,0x06,0x01,0x20,0x06,0x02,0x06,0x20,0x06,0x02,0x0C,0x20,0x06,0x00,0x1C,0x30,0x06,0x80,0x18,0x30,0x06,0x80,0x38,0x38,0x06,0x80,0x30,0x3C,0x06,0x80,0x10,0x00,0x06,0x80,0x00,0x00,0x06,0x80,0x01,0x00,0xFC,0xFF,0x01,0x00,0xFC,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,/*"芯",0*/
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x00,0x00,0x80,0x03,0x00,0x00,0x80,0x01,0x00,0x00,0x80,0x01,0x00,0x00,0x80,0x01,0x06,0xF0,0xFF,0xFF,0x0F,0x00,0x80,0x01,0x00,0x80,0x80,0x81,0x00,0x00,0x83,0x81,0x01,0x00,0x87,0xC1,0x01,0x00,0x8E,0xC1,0x00,0x00,0x8E,0x61,0x00,0x00,0x84,0x31,0x00,0x00,0x84,0x11,0x18,0xFC,0xFF,0xFF,0x3F,0x00,0xE0,0x05,0x00,0x00,0xE0,0x05,0x00,0x00,0xB0,0x09,0x00,0x00,0x98,0x19,0x00,0x00,0x98,0x11,0x00,0x00,0x8C,0x61,0x00,0x00,0x86,0xE1,0x00,0x00,0x83,0xC1,0x01,0x80,0x81,0x81,0x07,0x40,0x80,0x01,0x3E,0x30,0x80,0x01,0x1C,0x08,0x80,0x01,0x00,0x04,0x80,0x01,0x00,0x00,0x80,0x00,0x00,0x00,0x00,0x00,0x00,/*"来",1*/
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x30,0x00,0x07,0x00,0x3C,0x00,0x03,0xE0,0x07,0x00,0x03,0x1C,0x03,0x00,0x03,0x00,0x03,0x06,0x03,0x00,0x03,0x0C,0x03,0x00,0x03,0x18,0x03,0x00,0x03,0x18,0x03,0x00,0x23,0x00,0x03,0xFC,0x7F,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x02,0x03,0x80,0x03,0x06,0x03,0x80,0x0F,0x0C,0x03,0xC0,0x3B,0x08,0x03,0x40,0x33,0x00,0x33,0x60,0x23,0x00,0x3F,0x20,0x23,0xF0,0x03,0x10,0x83,0x0F,0x03,0x08,0x63,0x00,0x03,0x04,0x03,0x00,0x03,0x02,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x03,0x00,0x01,0x00,0x01,0x00,0x00,0x00,0x00,/*"科",2*/
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x10,0x00,0x80,0x03,0x70,0x00,0x80,0x01,0x30,0x00,0x80,0x01,0x30,0x00,0x80,0x01,0x30,0x00,0x80,0x01,0x30,0x00,0x80,0x19,0x30,0x18,0xFC,0xFF,0xFF,0x3F,0x80,0x01,0x30,0x00,0x80,0x01,0x30,0x00,0x80,0x01,0x30,0x00,0x80,0x01,0x30,0x00,0x80,0x31,0x30,0x04,0x80,0xCD,0xFF,0x0F,0x80,0x03,0x01,0x06,0xF0,0x01,0x01,0x06,0xBC,0x01,0x02,0x03,0x8C,0x01,0x02,0x03,0x80,0x01,0x86,0x01,0x80,0x01,0x84,0x01,0x80,0x01,0xCC,0x00,0x80,0x01,0x68,0x00,0x80,0x01,0x70,0x00,0x80,0x01,0x78,0x00,0x80,0x01,0xEC,0x00,0x80,0x01,0xC7,0x03,0xF8,0x81,0x01,0x1F,0xE0,0x71,0x00,0x3E,0x40,0x0C,0x00,0x00,0x00,0x00,0x00,0x00,/*"技",3*/
};

void G2D0_IRQHandler(void)
{
    __disable_irq();
    // configuration error interrupt
    if (G2D_GetITStatus(&hg2d, G2D_INTF_WCFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_WCFIFC);
        printf("Enter configuration error interrupt! \r\n");
    // CLUT transfer complete interrupt
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LLFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LLFIFC);
    // CLUT access error interrupt   
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LACIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LACIFC);
        printf("Enter CLUT access error interrupt! \r\n");
    // watermark interrupt
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TLMIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TLMIFC);
    // transfer complete interrupt    
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_FTFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_FTFIFC);
        // printf("G2D transfer completely \r\n");
        __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
        __HAL_DISP_ENABLE(&DISP_Handler);
    // transfer error interrupt    
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TAEIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TAEIFC);
        printf("Enter transfer err interrupt! \r\n");
    }
    __enable_irq();
}

void Draw_Point(uint16_t x, uint16_t y, uint16_t color)
{
    // RGB565
    g2d_subtitle_data[x*WIDTH*2 + y*2] = (uint8_t)(color & 0xFF); 
    g2d_subtitle_data[x*WIDTH*2 + y*2 + 1] = (uint8_t)((color >> 8) & 0xFF); 
}

void Clear_Layer(void)
{
    for (uint16_t i = 0; i < HEIGHT; i++) {
        for (uint16_t j = 0; j < WIDTH; j++) {
            Draw_Point(i, j, 0xffff);
        }
    }
}

void Draw_Rectangle(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint16_t color, uint8_t flg)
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

void Draw_Line(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint16_t color)
{
    // if (y0 == y1) {
    //     printf("V liine!\r\n");
    //     for (uint16_t i = x0; i < x1; i++) {
    //         Draw_Point(y0, i, color);  
    //     }
    // } else if (x0 == x1) {
    //     printf("H liine!\r\n");
    //     for (uint16_t i = y0; i < y1; i++) {
    //         Draw_Point(i, x0, color);  
    //     }
    // } else if (y0 < y1) {
    //     float k = (y1 - y0) / (x1 - x0);
    //     uint16_t ytemp = 0;
    //     for (uint16_t i = x0; i < x1; i++) {
    //         ytemp = y0 + k * (i - x0);
    //         Draw_Point(ytemp, x0, color);
    //     }
    // } else {
    //     float k = (y0 - y1) / (x1 - x0);
    //     uint16_t ytemp = 0;
    //     for (uint16_t i = x0; i < x1; i++) {
    //         ytemp = y0 - k * (i - x0);
    //         Draw_Point(ytemp, x0, color);
    //     }
    // }   

    if (y0 == y1) {
        printf("V liine!\r\n");
        for (uint16_t i = 0; i < HEIGHT; i++) {
            for (uint16_t j = 0; j < WIDTH; j++) {
                if ((j >= x0) && (j < x1) && (i == y0)) {
                    Draw_Point(i, j, color);            
                } else {
                    Draw_Point(i, j, 0xffff);        
                }             
            }
        }
    } else if (x0 == x1) {
        printf("H liine!\r\n");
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

void subtitle_data_init(uint16_t drawcolor, uint16_t backcolor)
{
    for (uint16_t i = 0; i < HEIGHT; i++) {
        for (uint16_t j = 0; j < WIDTH; j++) {
            if (i >= (uint16_t)sizeof(subtitle_dot_matrix)*8/SUBTITLE_WIDTH) {
                Draw_Point(i, j, backcolor);
            } else if (j >= SUBTITLE_WIDTH) {
                Draw_Point(i, j, backcolor);  
            } else if ((subtitle_dot_matrix[j/8 + i*SUBTITLE_WIDTH/8] >> (j%8)) & 0x01) {
                Draw_Point(i, j, drawcolor);
            } else {
                Draw_Point(i, j, backcolor);
            } 
        }
    }
}

void subtitle_data_transfer(uint16_t drawcolor, uint16_t backcolor)
{
    //printf("subtitle_roll_cnt = %d \r\n", subtitle_roll_cnt);
    //printf("sizeof(subtitle_dot_matrix) = %d \r\n", sizeof(subtitle_dot_matrix));
    if (subtitle_roll_cnt > 0) { 
        // back color fill th old subtitle
        for (uint16_t i = subtitle_roll_cnt-1; i < subtitle_roll_cnt; i++) {
            for (uint16_t j = 0; j < SUBTITLE_WIDTH; j++) {
                Draw_Point(i, j, backcolor);    
            }
        }   
    }

    // refresh the subtitle
    for (uint16_t i = subtitle_roll_cnt; i < (uint16_t)sizeof(subtitle_dot_matrix)*8/SUBTITLE_WIDTH + subtitle_roll_cnt; i++) {
        if (i >= HEIGHT) {
            break;
        } else {
            for (uint16_t j = 0; j < SUBTITLE_WIDTH; j++) {
                if ((subtitle_dot_matrix[j/8 + (i - subtitle_roll_cnt)*SUBTITLE_WIDTH/8] >> (j%8)) & 0x01) {
                    Draw_Point(i, j, drawcolor);
                } else {
                    Draw_Point(i, j, backcolor);
                }    
            }
        }
    } 
}

void g2d_config(uint32_t fore_src_mode, uint32_t back_src_mode, uint32_t des_mode)
{
    printf("G2D config start!\r\n");

    hg2d.Instance = G2D0;
    hg2d.Init.Mode = G2D_CTL_PFCM_M2M_BLEND;
    hg2d.Init.ColorMode = des_mode;
    hg2d.Init.OutputOffset = 0;

    // ensure not enable G2D and fore or back ground CLUT, or to configure will trigger err
    while(__HAL_G2D_GET_IT_SOURCE(&hg2d,G2D_CTL_TEN_ENABLE) || (G2D0->FPCTL & G2D_FPCTL_FLLEN) || (G2D0->BPCTL & G2D_BPCTL_BLLEN)) {}
    __HAL_G2D_ENABLE_IT(&hg2d,G2D_CTL_FTFIE_ENABLE);
    G2D_Init(&hg2d);

    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_FORE].InputAlpha = G2D_FPCTL_FPDAV(120);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_FORE].AlphaMode = G2D_FPCTL_FAVCA_REPLACE_ALPHA;//G2D_FPCTL_FAVCA_NO_MODIF_ALPHA;//
    /* Line offset */
    hg2d.LayerCfg[G2D_FORE].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_FORE].InputColorMode = fore_src_mode;

    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_BACK].InputAlpha = G2D_FPCTL_FPDAV(150);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_BACK].AlphaMode = G2D_BPCTL_BAVCA_REPLACE_ALPHA;//G2D_BPCTL_BAVCA_NO_MODIF_ALPHA;//
    /* Line offset */
    hg2d.LayerCfg[G2D_BACK].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_BACK].InputColorMode = back_src_mode;

    G2D_ConfigLayer(&hg2d,G2D_FORE);
    G2D_ConfigLayer(&hg2d,G2D_BACK);
    //G2D_SetLineMark(&hg2d,8);
    printf("G2D config end!\r\n");
}
