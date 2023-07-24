
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "array_data.h"
#include "disp.h"

DCMI_HandleTypeDef  DCMI_Handler;
extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern uint32_t *framebufferaddr;

uint32_t input_mode;            /* DCMI_CTL_TO422888_ENABLE,DCMI_CTL_TO565888_ENABLE,DCMI_CTL_RAWM_ENABLE,DCMI_JPEG_ENABLE */
uint32_t overflowcnt = 0;       /* FIFO overflow error count */
uint32_t i = 0;
uint32_t *rgb565_addr;          /* point to the address A of RGB565 channel */
uint32_t *rgb565_addr_b;
uint32_t rgb565_buffer[FRAME_PIX/2] = {0};
uint32_t rgb565_buffer_b[FRAME_PIX/2] = {0};
uint16_t frameCnt;              /* count the frame completed */
uint16_t dispframeCnt;

uint8_t state = 1;

void DCMI0_IRQHandler(void)
{
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_OVRMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_OVRFC);
        overflowcnt++;
    } 
    
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_VSMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_VSFC);
        frameCnt++;
        if (__HAL_DCMI_GET_FLAG(&DCMI_Handler, DCMI_STAT_RGB565ABEF)) {
            framebufferaddr = rgb565_addr;
        } else {
            framebufferaddr = rgb565_addr_b;
        }
        if (frameCnt >= 3) {
            DCMI_XCLK_Config(&DCMI_Handler, DISABLE);    
        }
        DISP_Handler.Instance->L0CFBAR = ADDR32(framebufferaddr);
        
        __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
        __HAL_DISP_ENABLE(&DISP_Handler);
    }
}

void DISP0_IRQHandler(void)
{
    if (__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
        dispframeCnt++;
        
    } else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
        
    } else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
        
    } else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        
        DISP_Handler.Instance->SRCR = DISP_SRCR_VBR_VB_RELOAD;
    }
}

void dcmi_config(void)
{
    input_mode = DCMI_CTL_TO565888_ENABLE;

    DCMI_Handler.Instance = DCMI0;	
    DCMI_Handler.Instance->CAMDIV = 2;  
    DCMI_Handler.Init.SynchroMode = DCMI_CTL_ESM_DISABLE;   
    DCMI_Handler.Init.PCKPolarity = DCMI_CTL_CKS_RISING_EDGE_ACTIVE;   
    DCMI_Handler.Init.CaptureRate = DCMI_CTL_FR_ALL_FRAME;   
    DCMI_Handler.Init.VSPolarity = DCMI_CTL_VPS_ACTIVE_HIGH;    
    DCMI_Handler.Init.HSPolarity = DCMI_CTL_HPS_ACTIVE_HIGH;    
    DCMI_Handler.Init.ExtendedDataMode = DCMI_CTL_DCMIF_CAP_8BITS;    
    DCMI_Handler.Init.InputMode = input_mode;    
    DCMI_Handler.Init.InputFmt = DCMI_CTL_FMT565_GBRG;    
    DCMI_Handler.Init.OutputFmt = DCMI_CTL_OFMT_RGB;
    DCMI_Handler.OutCrl.RGB565EN = DCMI_OUT_CTL_RGB565EN_ENABLE; 
    DCMI_Handler.OutCrl.RGB565ABEN = DCMI_OUT_CTL_RGB565ABEN_ENABLE;     
    DCMI_Handler.OutLowAddr.RGB565LowAAddr = ADDR32(rgb565_addr);
    DCMI_Handler.OutLowAddr.RGB565LowBAddr = ADDR32(rgb565_addr_b);
    DCMI_Init(&DCMI_Handler);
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
    disp_pix_clk_div(2);
    #endif

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    int32_t retVal = 0;
    uint8_t state = 1;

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
    
    rgb565_addr = ADDR32P(rgb565_buffer);
    rgb565_addr_b = ADDR32P(rgb565_buffer_b);
    framebufferaddr = ADDR32P(rgb565_buffer);
    dcmi_config();
    
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);
    
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_OVRIE, ENABLE);
    
    LCD_Init(ONE_LAYER);
    
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_RRIE);    
    
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT);

    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while(frameCnt < 1) {};    /* compare after the first frame interrupt */

    for (i = 0; i < 640; i++) {
        if (arr_rgb565[i] != rgb565_buffer[i]) {
            state = 0;
            printf("a0 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565[i], rgb565_buffer[i]);
            break;
        }    
    }

    for (i = 0; i < 640; i++) {
        if (arr_rgb565[i] == rgb565_buffer_b[i]) {
            state = 0;
            printf("a1 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565[i], rgb565_buffer_b[i]);
            break;
        }    
    }

    while(frameCnt < 2) {};    /* compare after the second frame interrupt */

    for (i = 0; i < 640; i++) {
        if (arr_rgb565_1[i] == rgb565_buffer[i]) {
            state = 0;
            printf("b0 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_1[i], rgb565_buffer[i]);
            break;
        }    
    }

    for (i = 0; i < 640; i++) {
        if (arr_rgb565_1[i] != rgb565_buffer_b[i]) {
            state = 0;
            printf("b1 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_1[i], rgb565_buffer_b[i]);
            break;
        }    
    }

    while(frameCnt < 3) {};    /* compare after the third frame interrupt */

    for (i = 0; i < 640; i++) {
        if (arr_rgb565_2[i] != rgb565_buffer[i]) {
            state = 0;
            printf("c0 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_2[i], rgb565_buffer[i]);
            break;
        }    
    }

    for (i = 0; i < 640; i++) {
        if (arr_rgb565_2[i] == rgb565_buffer_b[i]) {
            state = 0;
            printf("c1 index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", i, arr_rgb565_2[i], rgb565_buffer_b[i]);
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
