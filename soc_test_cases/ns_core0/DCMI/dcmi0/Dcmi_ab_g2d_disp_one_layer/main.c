#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "disp_ctest.h"
#include "g2d_ctest.h"
#include "dcmi_ctest.h"
#include "array_data.h"

extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern DCMI_HandleTypeDef  DCMI_Handler;
extern G2D_HandleTypeDef hg2d;
extern uint32_t *disp_frame_buffer;  
extern uint32_t *rgb565_addr;        /* point to the address A of RGB565 channel */
extern uint32_t *rgb565_addr_b;
uint32_t *g2d_des_buffer_addr;
uint32_t *g2d_des_buffer_addr_b;
uint32_t dcmi_buffer_a[FRAME_PIX/2] = {0};
uint32_t dcmi_buffer_b[FRAME_PIX/2] = {0};
uint32_t g2d_buffer_a[FRAME_PIX/2] = {0};
uint32_t g2d_buffer_b[FRAME_PIX/2] = {0};            
uint32_t overflowcnt = 0;       /* FIFO overflow error count */
uint32_t i = 0;
uint16_t dcmiframeCnt; 
uint16_t dispframeCnt; 
uint16_t g2dCnt;
uint8_t state = 1;
uint8_t g2d_buffer = 0;

void DCMI0_IRQHandler(void)
{
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_OVRMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_OVRFC);
        overflowcnt++;
    }
    
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_VSMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_VSFC);
        dcmiframeCnt++;
        
        if (dcmiframeCnt%2) {
            g2d_buffer = 1;
            
            G2D_Start(&hg2d, ADDR32(rgb565_addr), ADDR32(g2d_des_buffer_addr), MODEL_HS, MODEL_VS);
        } else {
            g2d_buffer = 2;
            
            G2D_Start(&hg2d, ADDR32(rgb565_addr_b), ADDR32(g2d_des_buffer_addr_b), MODEL_HS, MODEL_VS);
        }
        if (dcmiframeCnt >= 3) {
            DCMI_XCLK_Config(&DCMI_Handler, DISABLE);
            __HAL_DCMI_DISABLE(&DCMI_Handler);    
        }
    }
}

void DISP0_IRQHandler(void)
{
    if (__HAL_DISP_GET_IT_SOURCE(&DISP_Handler, DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler, DISP_ICR_CRRIF);
        
    } else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler, DISP_ICR_CTERRIF);
        
    } else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler, DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler, DISP_ICR_CFUIF);
        
    } else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler, DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler, DISP_ICR_CLIF);
        dispframeCnt++;
        
        DISP_Handler.Instance->SRCR = DISP_SRCR_VBR_VB_RELOAD;
    }
}

void G2D0_IRQHandler(void)
{
    if (G2D_GetITStatus(&hg2d, G2D_INTF_WCFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_WCFIFC);
        printf("Enter configuration error interrupt! \r\n");
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LLFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LLFIFC);
        
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LACIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LACIFC);
        printf("Enter CLUT access error interrupt! \r\n");
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TLMIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TLMIFC);
        
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_FTFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_FTFIFC);
        g2dCnt++;
        if (g2d_buffer == 1) {
            disp_frame_buffer = g2d_des_buffer_addr;
            DISP_Handler.Instance->L0CFBAR = ADDR32(disp_frame_buffer);
        } else if (g2d_buffer == 2) {
            disp_frame_buffer = g2d_des_buffer_addr_b;
            DISP_Handler.Instance->L0CFBAR = ADDR32(disp_frame_buffer);
        }
        
        __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
        __HAL_DISP_ENABLE(&DISP_Handler);
        
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TAEIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TAEIFC);
        
    }
}

int main(void)
{
    #ifdef MISC_HAS_DCMI0_HAS_CLK
    dcmi0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_DCMI0_RST
    dcmi0_set_rst(DISABLE);
    dcmi0_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_DCMI_CAM_CLK_DIV
    dcmi_cam_clk_div(3);
    #endif

    #ifdef MISC_HAS_DISP0_HAS_CLK
    disp0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_DISP0_RST
    disp0_set_rst(DISABLE);
    disp0_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_DISP_PIX_CLK_DIV
    disp_pix_clk_div(0);
    #endif

    #ifdef MISC_HAS_G2D0_HAS_CLK
    g2d0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_G2D0_RST
    g2d0_set_rst(DISABLE);
    g2d0_set_rst(ENABLE);
    #endif

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    int32_t retVal = 0;

    rgb565_addr = ADDR32P(dcmi_buffer_a);
    rgb565_addr_b = ADDR32P(dcmi_buffer_b);
    g2d_des_buffer_addr = ADDR32P(g2d_buffer_a);
    g2d_des_buffer_addr_b = ADDR32P(g2d_buffer_b);
    disp_frame_buffer = ADDR32P(g2d_buffer_a);

    __enable_irq();
    retVal = ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                            ECLIC_LEVEL_TRIGGER, 1, 1,
                                            DCMI0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        return 0;
    }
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
    
    dcmi_config();
    
    g2d_init();
    
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);
    
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_OVRIE, ENABLE);
    
    LCD_Init(ONE_LAYER);
    
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_RRIE);    
    
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT);

    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);

    while(dcmiframeCnt < 1) {};    /* compare after the first frame interrupt */
    for (i = 0; i < 640; i++) {
        if (arr_rgb565[i] != dcmi_buffer_a[i]) {
            state = 0;
            printf("dcmi 1 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565[i], dcmi_buffer_a[i]);
            break;
        }    
    }

    while(g2dCnt < 1) {};
    for (i = 0; i < 640; i++) {
        if (arr_rgb565[i] != g2d_buffer_a[i]) {
            state = 0;
            printf("g2d 1 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565[i], g2d_buffer_a[i]);
            break;
        }    
    }

    while(dcmiframeCnt < 2) {};    /* compare after the second frame interrupt */
    for (i = 0; i < 640; i++) {
        if (arr_rgb565_1[i] != dcmi_buffer_b[i]) {
            state = 0;
            printf("dcmi 2 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_1[i], dcmi_buffer_b[i]);
            break;
        }    
    }

    while(g2dCnt < 2) {};
    for (i = 0; i < 640; i++) {
        if (arr_rgb565_1[i] != g2d_buffer_b[i]) {
            state = 0;
            printf("g2d 2 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_1[i], g2d_buffer_b[i]);
            break;
        }    
    }

    while(dcmiframeCnt < 3) {};    /* compare after the third frame interrupt */
    for (i = 0; i < 640; i++) {
        if (arr_rgb565_2[i] != dcmi_buffer_a[i]) {
            state = 0;
            printf("dcmi 3 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_2[i], dcmi_buffer_a[i]);
            break;
        }    
    }

    while(g2dCnt < 3) {};
    for (i = 0; i < 640; i++) {
        if (arr_rgb565_2[i] != g2d_buffer_a[i]) {
            state = 0;
            printf("g2d 3 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_2[i], g2d_buffer_a[i]);
            break;
        }    
    }

    if (state && (overflowcnt == 0)) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    
    return 0;
}
