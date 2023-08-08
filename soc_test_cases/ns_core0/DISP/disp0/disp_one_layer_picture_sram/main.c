#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "disp.h"

extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;

void DISP_IRQHandler(void) {
    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        // printf("Enter register reload interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        DISP0->SRCR = DISP_SRCR_VBR_VB_RELOAD;
        printf("Enter line interrupt! \r\n");
    }
}

int main(void)
{
    uint32_t i = 0;
   
    disp_pix_clk_div(1);
    
    //before configure INT
    // __HAL_DISP_DISABLE(&DISP_Handler);
    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;

    ///*
    __enable_irq();

    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP_IRQHandler);
    //*/

    printf("DISP register Start!\r\n");
    LCD_Init(ONE_LAYER);

    DISP0->LIPCR = HEIGHT;
    
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_LIE);
    
    printf("enable disp \r\n");
    __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
    __HAL_DISP_ENABLE(&DISP_Handler);
    // REG32(0x300F0000) = 0x12345;
    // REG32(0x300F1000) = 0x6789a; 
    // REG32(0x300F1100) = 0xbcdef; 
    // printf("REG32(0x300F0000): %x, REG32(0x300F1000): %x, REG32(0x300F1100): %x\r\n", REG32(0x300F0000), REG32(0x300F1000), REG32(0x300F1100));
    while(1) {
    }
}
