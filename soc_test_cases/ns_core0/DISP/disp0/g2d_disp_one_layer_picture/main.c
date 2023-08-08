#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "disp.h"
#include "g2d.h"
#if (INPUT_FRAME == RGB565_INPUT_FRAME)
#include "rgb565_input_pic_data.h"
#elif (INPUT_FRAME == RGB888_INPUT_FRAME)
#include "rgb888_input_pic_data.h"
#elif (INPUT_FRAME == ARGB4444_INPUT_FRAME)
#include "argb4444_input_pic_data.h"
#elif (INPUT_FRAME == ARGB8888_INPUT_FRAME)
#include "argb8888_input_pic_data.h"
#elif (INPUT_FRAME == ARGB1555_INPUT_FRAME)
#include "argb1555_input_pic_data.h"
#elif (INPUT_FRAME == L8_INPUT_FRAME)
#include "l8_input_pic_data.h"
#elif (INPUT_FRAME == AL44_INPUT_FRAME)
#include "al44_input_pic_data.h"
#elif (INPUT_FRAME == AL88_INPUT_FRAME)
#include "al88_input_pic_data.h"
#else
#include "rgb565_input_pic_data.h"
#endif

void DISP0_IRQHandler(void) {
    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        printf("Enter register reload interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        printf("Enter fifo under interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        DISP0->SRCR = DISP_SRCR_VBR_VB_RELOAD;
        printf("Enter line interrupt! \r\n");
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
        printf("Enter transfer complete interrupt! \r\n");
        disp_framebuffer = (uint32_t*)g2d_data;
        DISP0->L0CFBAR = (uint32_t)disp_framebuffer;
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
    #ifdef MISC_HAS_DISP0_HAS_CLK
    disp0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_DISP0_RST
    disp0_set_rst(DISABLE);
    disp0_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_DISP_PIX_CLK_DIV
    disp_pix_clk_div(1);
    #endif

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    int32_t retVal = 0;

    __enable_irq();
    retVal = ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                            ECLIC_LEVEL_TRIGGER, 1, 1,
                                            DISP0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        return 0;
    }
    retVal = ECLIC_Register_IRQ(G2D0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                            ECLIC_LEVEL_TRIGGER, 1, 1,
                                            G2D0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        return 0;
    }

    disp_framebuffer = (uint32_t *)g2d_data;
    g2d_config(G2D_FPCTL_FPF_ARGB8888, G2D_DPCTL_DPF_ARGB8888);
    printf("DISP register Start!\r\n");
    LCD_Init(ONE_LAYER);
    __HAL_DISP_DISABLE(&DISP_Handler);
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_RRIE_ENABLE);    
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT); 
    G2D_Start(&hg2d, (uint32_t )(gImage_argb8888_input_pic_data), (uint32_t )(g2d_data), WIDTH, HEIGHT);
    // printf("enable disp \r\n");
    // __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
    // __HAL_DISP_ENABLE(&DISP_Handler);

    while(1) {
    }
}
