
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "array_data.h"

#define MODEL_HS    160
#define MODEL_VS    8
#define FRAME_PIX   (MODEL_HS * MODEL_VS)

DCMI_HandleTypeDef  DCMI_Handler;

uint32_t input_mode;            /* DCMI_CTL_TO422888_ENABLE,DCMI_CTL_TO565888_ENABLE,DCMI_CTL_RAWM_ENABLE,DCMI_JPEG_ENABLE */

uint32_t *histen_r_addr;
uint32_t *histen_g_addr;
uint32_t *histen_b_addr;
uint32_t *graysc_addr;
uint32_t hist_r_buffer[256] = {0};
uint32_t hist_g_buffer[256] = {0};
uint32_t hist_b_buffer[256] = {0};
uint32_t gray_buffer[FRAME_PIX/4] = {0};

int i, j, k, p, q, t, l, m, n;    /* nine cycle values of self-check */

volatile uint16_t frameCnt;       /* count the frame completed */

void DCMI0_IRQHandler(void)
{
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_VSMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_VSFC);
        frameCnt++;
        DCMI_XCLK_Config(&DCMI_Handler, DISABLE);    /* close the frame transfer */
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
    DCMI_Handler.OutCrl.HistEN = DCMI_OUT_CTL_HISTEN_ENABLE;      
    DCMI_Handler.OutCrl.GrayscaEN = DCMI_OUT_CTL_GRAYSCAEN_ENABLE;     
    DCMI_Handler.OutLowAddr.GrayLowAAddr = ADDR32(graysc_addr);
    DCMI_Handler.OutLowAddr.HistRLowAAddr = ADDR32(histen_r_addr);
    DCMI_Handler.OutLowAddr.HistGLowAAddr = ADDR32(histen_g_addr);
    DCMI_Handler.OutLowAddr.HistBLowAAddr = ADDR32(histen_b_addr);

    DCMI_Init(&DCMI_Handler);
    DCMI_HistConfig(&DCMI_Handler, ENABLE);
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
    dcmi_cam_clk_div(1);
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
    
    graysc_addr = ADDR32P(gray_buffer);
    histen_r_addr = ADDR32P(hist_r_buffer);
    histen_g_addr = ADDR32P(hist_g_buffer);
    histen_b_addr = ADDR32P(hist_b_buffer);
    dcmi_config();

    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);

    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while(frameCnt < 1) {};    /* compare after the first frame interrupt */
    
    for (k = 0; k < 320; k++) {
        if (arr_gray[k] != gray_buffer[k]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", k, arr_gray[k], gray_buffer[k]);
            break;
        }    
    }

    for (p = 0; p < 256; p++) {
        if (arr_hist_r[p] != hist_r_buffer[p]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", p, arr_hist_r[p], hist_r_buffer[p]);
            break;
        }    
    }

    for (q = 0; q < 256; q++) {
        if(arr_hist_g[q] != hist_g_buffer[q]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", q, arr_hist_g[q], hist_g_buffer[q]);
            break;
        }    
    }

    for (t = 0;t < 256; t++) {
        if (arr_hist_b[t] != hist_b_buffer[t]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", t, arr_hist_b[t], hist_b_buffer[t]);
            break;
        }    
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 2) {};    /* compare after the second frame interrupt */

    for (k = 0; k < 320; k++) {
        if (arr_gray_1[k] != gray_buffer[k]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", k, arr_gray_1[k], gray_buffer[k]);
            break;
        }    
    }

    for (p = 0; p < 256; p++) {
        if (arr_hist_r_1[p] != hist_r_buffer[p]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", p, arr_hist_r_1[p], hist_r_buffer[p]);
            break;
        }    
    }

    for (q = 0; q < 256; q++) {
        if (arr_hist_g_1[q] != hist_g_buffer[q]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", q, arr_hist_g_1[q], hist_g_buffer[q]);
            break;
        }    
    }

    for (t = 0; t < 256; t++) {
        if (arr_hist_b_1[t] != hist_b_buffer[t]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", t, arr_hist_b_1[t], hist_b_buffer[t]);
            break;
        }    
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 3) {};    /* compare after the third frame interrupt */

    for (k = 0; k < 320; k++) {
        if (arr_gray_2[k] != gray_buffer[k]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", k, arr_gray_2[k], gray_buffer[k]);
            break;
        }    
    }

    for (p = 0; p < 256; p++) {
        if (arr_hist_r_2[p] != hist_r_buffer[p]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", p, arr_hist_r_2[p], hist_r_buffer[p]);
            break;
        }    
    }

    for (q = 0; q < 256; q++) {
        if (arr_hist_g_2[q] != hist_g_buffer[q]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", q, arr_hist_g_2[q], hist_g_buffer[q]);
            break;
        }    
    }

    for (t = 0; t < 256; t++) {
        if (arr_hist_b_2[t] != hist_b_buffer[t]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", t, arr_hist_b_2[t], hist_b_buffer[t]);
            break;
        }    
    }

    if (state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    return 0;
}
