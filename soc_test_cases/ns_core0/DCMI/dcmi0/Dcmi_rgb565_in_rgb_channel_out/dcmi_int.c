
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "array_data.h"

#define MODEL_HS    160
#define MODEL_VS    8
#define FRAME_PIX   (MODEL_HS * MODEL_VS)

DCMI_HandleTypeDef  DCMI_Handler;

uint32_t input_mode;            /* DCMI_CTL_TO422888_ENABLE,DCMI_CTL_TO565888_ENABLE,DCMI_CTL_RAWM_ENABLE,DCMI_JPEG_ENABLE */

uint32_t *r_addr;
uint32_t *g_addr;
uint32_t *b_addr;
uint32_t bch_buffer[FRAME_PIX/4] = {0};
uint32_t gch_buffer[FRAME_PIX/4] = {0};
uint32_t rch_buffer[FRAME_PIX/4] = {0};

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
    DCMI_Handler.OutCrl.BchEN = DCMI_OUT_CTL_BCHEN_ENABLE;     
    DCMI_Handler.OutCrl.GchEN = DCMI_OUT_CTL_GCHEN_ENABLE;   
    DCMI_Handler.OutCrl.RchEN = DCMI_OUT_CTL_RCHEN_ENABLE;
    DCMI_Handler.OutLowAddr.RChannelLowAAddr = ADDR32(r_addr);
    DCMI_Handler.OutLowAddr.GChannelLowAAddr = ADDR32(g_addr);
    DCMI_Handler.OutLowAddr.BChannelLowAAddr = ADDR32(b_addr);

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
    
    r_addr = ADDR32P(rch_buffer);
    g_addr = ADDR32P(gch_buffer);
    b_addr = ADDR32P(bch_buffer);
    dcmi_config();

    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);

    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while(frameCnt < 1) {};    /* compare after the first frame interrupt */

    for (l = 0; l < 320; l++) {
        if (arr_rch[l] != rch_buffer[l]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", l, arr_rch[l], rch_buffer[l]);
            break;
        }    
    }

    for (m = 0; m < 320; m++) {
        if (arr_gch[m] != gch_buffer[m]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", m, arr_gch[m], gch_buffer[m]);
            break;
        }    
    }

    for (n = 0; n < 320; n++) {
        if (arr_bch[n] != bch_buffer[n]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", n, arr_bch[n], bch_buffer[n]);
            break;
        }    
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 2) {};    /* compare after the second frame interrupt */

    for (l = 0; l < 320; l++) {
        if(arr_rch_1[l] != rch_buffer[l]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", l, arr_rch_1[l], rch_buffer[l]);
            break;
        }    
    }

    for (m = 0; m < 320; m++) { 
        if (arr_gch_1[m] != gch_buffer[m]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", m, arr_gch_1[m], gch_buffer[m]);
            break;
        }    
    }

    for (n = 0; n < 320; n++) {
        if (arr_bch_1[n] != bch_buffer[n]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", n, arr_bch_1[n], bch_buffer[n]);
            break;
        }    
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 3) {};    /* compare after the third frame interrupt */

    for (l = 0; l < 320; l++) {
        if (arr_rch_2[l] != rch_buffer[l]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", l, arr_rch_2[l], rch_buffer[l]);
            break;
        }    
    }

    for (m = 0; m < 320; m++) {
        if (arr_gch_2[m] != gch_buffer[m]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", m, arr_gch_2[m], gch_buffer[m]);
            break;
        }    
    }

    for (n = 0;n < 320; n++) {
        if (arr_bch_2[n] != bch_buffer[n]) {
            state = 0;
            printf("index:%d data is not same, source_buffer: %x des_buffer: %x\r\n", n, arr_bch_2[n], bch_buffer[n]);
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
