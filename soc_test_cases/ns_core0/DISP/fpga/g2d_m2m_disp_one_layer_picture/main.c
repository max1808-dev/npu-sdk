#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"
#include "g2d.h"
#include "rgb565_input_pic_data.h"

// #define DEBUG

#ifdef DEBUG
#define debug(argc, argv...) ({printf(argc, ##argv);})
#else
#define debug(argc, argv...)
#endif

#define SUBTITLE_COLOR       RED
#define SUBTITLE_BACK        WHITE
extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern uint8_t framebufferaddr[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
extern uint32_t subtitle_roll_cnt;

void DISP0_IRQHandler(void) {
    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        debug("Enter register reload interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
        G2D_Start(&hg2d, (uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);  
        // G2D_BlendingStart(&hg2d,(uint32_t )(gImage_lyf_480_272_rgb565),(uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        DISP0->SRCR = DISP_SRCR_VBR_VB_RELOAD;
        debug("Enter line interrupt! \r\n");
    }
}

void G2D0_IRQHandler(void)
{
    __disable_irq();
    // configuration error interrupt
    if (G2D_GetITStatus(&hg2d, G2D_INTF_WCFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_WCFIFC);
        debug("Enter configuration error interrupt! \r\n");
    // CLUT transfer complete interrupt
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LLFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LLFIFC);
    // CLUT access error interrupt   
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LACIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LACIFC);
        debug("Enter CLUT access error interrupt! \r\n");
    // watermark interrupt
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TLMIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TLMIFC);
    // transfer complete interrupt    
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_FTFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_FTFIFC);
        debug("G2D transfer completely \r\n");
        __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
        __HAL_DISP_ENABLE(&DISP_Handler);
    // transfer error interrupt    
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TAEIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TAEIFC);
        debug("Enter transfer err interrupt! \r\n");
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

    // Draw_Line(136, 0, 136, 480, RED);
    // Draw_Line(0, 240, 272, 240, RED);
    Draw_Rectangle(50, 20, 200, 400, RED);

    printf("DISP Init Start!\r\n");
    LCD_Init(ONE_LAYER);
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT);          // set line interrupt
    g2d_config(FORE_SRC_FORM, DES_FORM);
    delay_1ms(500);
    G2D_Start(&hg2d, (uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);  
    // G2D_BlendingStart(&hg2d,(uint32_t )(gImage_lyf_480_272_rgb565),(uint32_t )(g2d_subtitle_data),(uint32_t )(framebufferaddr),WIDTH,HEIGHT);  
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
