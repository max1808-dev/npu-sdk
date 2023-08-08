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
        // printf("Enter line interrupt! \r\n");
    }
}

int main(void)
{
    //before configure INT
    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;

    __enable_irq();

    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP_IRQHandler);

    printf("DISP Init Start!\r\n");
    LCD_Init(ONE_LAYER);

    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT);          // set line interrupt
    printf("enable disp \r\n");
    /* Reload immediately and enable disp */
    __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
    __HAL_DISP_ENABLE(&DISP_Handler);
    while(1) {
    }
    return 0;
}
