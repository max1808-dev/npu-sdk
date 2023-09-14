#include "g2d.h"
#include "disp.h"

G2D_HandleTypeDef hg2d;
unsigned char g2d_subtitle_data[REAL_SHOW_BUFFER_RGB888] __attribute__((section(".pic_data_array"))) = {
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
    // // RGB565
    // g2d_subtitle_data[x*WIDTH*2 + y*2] = (uint8_t)(color & 0xFF); 
    // g2d_subtitle_data[x*WIDTH*2 + y*2 + 1] = (uint8_t)((color >> 8) & 0xFF); 
    // RGB888 
    g2d_subtitle_data[x*WIDTH*3 + y*3] = (uint8_t)(color & 0xFF); 
    g2d_subtitle_data[x*WIDTH*3 + y*3 + 1] = (uint8_t)((color >> 8) & 0xFF);
    g2d_subtitle_data[x*WIDTH*3 + y*3 + 2] = (uint8_t)((color >> 16) & 0xFF);
}

void Clear_Layer(void)
{
    for (uint16_t i = 0; i < HEIGHT; i++) {
        for (uint16_t j = 0; j < WIDTH; j++) {
            Draw_Point(i, j, 0xffffff);
        }
    }
}

void Draw_Rectangle(uint16_t y0, uint16_t x0, uint16_t y1, uint16_t x1, uint16_t color, uint8_t flg)
{
    for (uint16_t i = 0; i < HEIGHT; i++) {
        for (uint16_t j = 0; j < WIDTH; j++) {
            if ((j >= x0) && (j < x1) && ((i == y0) || (i == y0 + 1))) {
                Draw_Point(i, j, color);                           
            } else if ((j >= x0) && (j < x1) && ((i == y1) || (i == y1 + 1))) {
                Draw_Point(i, j, color);            
            } else if ((i >= y0) && (i < y1) && ((j == x0) || (j == x0 - 1))) {
                Draw_Point(i, j, color);            
            } else if ((i >= y0) && (i < y1) && ((j == x1) || (j == x1 - 1))) {
                Draw_Point(i, j, color);         
            } else if (flg == 0) {
                Draw_Point(i, j, 0xffffff);        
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
