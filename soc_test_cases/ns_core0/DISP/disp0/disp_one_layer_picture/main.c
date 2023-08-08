#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "disp.h"

extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;

void DISP0_IRQHandler(void) {
    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        printf("Enter register reload interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        printf("Enter line interrupt! \r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        DISP0->SRCR = DISP_SRCR_VBR_VB_RELOAD;
        printf("Enter line interrupt! \r\n");
    }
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

    printf("DISP register Start!\r\n");
    LCD_Init(ONE_LAYER);

    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_RRIE_ENABLE);    
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT); 
    
    printf("enable disp \r\n");
    __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
    __HAL_DISP_ENABLE(&DISP_Handler);

    while(1) {
    }
}
