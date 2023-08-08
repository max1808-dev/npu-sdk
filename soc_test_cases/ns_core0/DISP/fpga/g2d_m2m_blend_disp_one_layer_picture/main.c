#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"
#include "g2d.h"
#include "rgb565_input_pic_data.h"


#define SUBTITLE_COLOR       RED
#define SUBTITLE_BACK        WHITE
extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern uint8_t framebufferaddr[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
extern uint32_t subtitle_roll_cnt;

void DISP0_IRQHandler(void) {
    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        // printf("Enter register reload interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
        G2D_BlendingStart(&hg2d,(uint32_t )(gImage_lyf_480_272_rgb565),(uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);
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

int main(void)
{
    //before configure INT
    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;

    __enable_irq();

    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP0_IRQHandler);
    ECLIC_Register_IRQ(G2D0_IRQn,  ECLIC_NON_VECTOR_INTERRUPT,
                                   ECLIC_LEVEL_TRIGGER, 1, 2,
                                   G2D0_IRQHandler);
    // subtitle_data_init(SUBTITLE_COLOR, SUBTITLE_BACK);
    // Clear_Layer();
    // Draw_Line(80, 240, 80, 300, YELLOW);
    // Draw_Line(80, 300, 150, 300, YELLOW);
    // Draw_Line(80, 240, 150, 240, YELLOW);
    // Draw_Line(150, 240, 150, 300, YELLOW);

    // Draw_Rectangle(81, 213, 190, 302, RED, 0);    // lyf 0.94
    // Draw_Rectangle(91, 223, 186, 301, RED, 0);    // lyf 0.98
    Draw_Rectangle(91-20, 223-20, 186-20, 301-20, RED, 0);    // lyf 0.98 just
    // Draw_Rectangle(48, 153, 165, 371, RED, 0);   // hg

    // Draw_Rectangle(48, 283, 174, 386, RED, 0);   // marry  0.73
    // Draw_Rectangle(113, 124, 223, 213, RED, 1);  // marry  0x86

    printf("DISP Init Start!\r\n");
    LCD_Init(ONE_LAYER);
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT);          // set line interrupt
    g2d_config(FORE_SRC_FORM, DES_FORM);
    delay_1ms(500);
    G2D_BlendingStart(&hg2d,(uint32_t )(gImage_lyf_480_272_rgb565),(uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);  
    while(__HAL_G2D_GET_FLAG(&hg2d,G2D_INTF_FTFIF) == RESET) {}
    delay_1ms(500);
    while(1) {
        // if ((++subtitle_roll_cnt) >= HEIGHT) { 
        //     subtitle_roll_cnt = 0;
        // }
        // subtitle_data_transfer(SUBTITLE_COLOR, SUBTITLE_BACK);
        // delay_1ms(100);
        // Draw_Line(100, 50, 200, 50, RED);
    }
    return 0;
}
