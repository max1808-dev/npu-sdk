
#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define MODEL_HS    160
#define MODEL_VS    8
#define FRAME_PIX   (MODEL_HS * MODEL_VS)

#define RCV_FRAME_TIMES     100

DCMI_HandleTypeDef  DCMI_Handler;

uint32_t input_mode;            /* DCMI_CTL_TO422888_ENABLE,DCMI_CTL_TO565888_ENABLE,DCMI_CTL_RAWM_ENABLE,DCMI_JPEG_ENABLE */

uint32_t *rgb565_addr;          /* point to the address A of RGB565 channel */
uint32_t *rgb888_addr;
uint32_t *histen_r_addr;
uint32_t *histen_g_addr;
uint32_t *histen_b_addr;
uint32_t *graysc_addr;
uint32_t *r_addr;
uint32_t *g_addr;
uint32_t *b_addr;
uint32_t *jpg_addr;
uint32_t *raw_addr;

uint32_t *rgb565_Baddr;
uint32_t *rgb888_Baddr;
uint32_t *histen_r_Baddr;
uint32_t *histen_g_Baddr;
uint32_t *histen_b_Baddr;
uint32_t *graysc_Baddr;
uint32_t *r_Baddr;
uint32_t *g_Baddr;
uint32_t *b_Baddr;
uint32_t *jpg_Baddr;
uint32_t *raw_Baddr;

uint32_t rgb565_buffer[FRAME_PIX/2] = {0};
uint32_t rgb565_buffer_b[FRAME_PIX/2] = {0};
uint32_t rgb888_buffer[FRAME_PIX] = {0};
uint32_t rgb888_buffer_b[FRAME_PIX] = {0};
uint32_t hist_r_buffer[256] = {0};
uint32_t hist_r_buffer_b[256] = {0};
uint32_t hist_g_buffer[256] = {0};
uint32_t hist_g_buffer_b[256] = {0};
uint32_t hist_b_buffer[256] = {0};
uint32_t hist_b_buffer_b[256] = {0};
uint32_t gray_buffer[FRAME_PIX/4] = {0};
uint32_t gray_buffer_b[FRAME_PIX/4] = {0};
uint32_t bch_buffer[FRAME_PIX/4] = {0};
uint32_t bch_buffer_b[FRAME_PIX/4] = {0};
uint32_t gch_buffer[FRAME_PIX/4] = {0};
uint32_t gch_buffer_b[FRAME_PIX/4] = {0};
uint32_t rch_buffer[FRAME_PIX/4] = {0};
uint32_t rch_buffer_b[FRAME_PIX/4] = {0};
uint32_t jpg_buffer[FRAME_PIX/4] = {0};
uint32_t jpg_buffer_b[FRAME_PIX/4] = {0};
uint32_t raw_buffer[FRAME_PIX/4] = {0};
uint32_t raw_buffer_b[FRAME_PIX/4] = {0};

volatile uint16_t frameCnt = 0;       /* count the frame completed */
volatile uint16_t overflowFlg = 0;    /* FIFO overflow error flag */

void DCMI0_IRQHandler(void)
{
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_OVRMF) == SET) {
        DCMI_XCLK_Config(&DCMI_Handler, DISABLE);    /* close the frame transfer */
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_OVRFC);
        overflowFlg = 1;
    } else if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_VSMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_VSFC);
        frameCnt++;
        DCMI_XCLK_Config(&DCMI_Handler, DISABLE);    /* close the frame transfer */
        DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* enable the frame transfer */
    }   
}

void dcmi_config(void)
{
    input_mode = DCMI_CTL_TO565888_ENABLE;

    DCMI_Handler.Instance = DCMI0;	
    DCMI_Handler.Instance->CAMDIV = 0;  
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
    DCMI_Handler.OutCrl.RGB888EN = DCMI_OUT_CTL_RGB888EN_ENABLE;     
    DCMI_Handler.OutCrl.HistEN = DCMI_OUT_CTL_HISTEN_ENABLE;      
    DCMI_Handler.OutCrl.GrayscaEN = DCMI_OUT_CTL_GRAYSCAEN_ENABLE;     
    DCMI_Handler.OutCrl.BchEN = DCMI_OUT_CTL_BCHEN_ENABLE;     
    DCMI_Handler.OutCrl.GchEN = DCMI_OUT_CTL_GCHEN_ENABLE;   
    DCMI_Handler.OutCrl.RchEN = DCMI_OUT_CTL_RCHEN_ENABLE;
    DCMI_Handler.OutCrl.JpgEN = DCMI_OUT_CTL_JEGEN_ENABLE;
    DCMI_Handler.OutCrl.RawEN = DCMI_OUT_CTL_RAWEN_ENABLE;
    DCMI_Handler.OutCrl.HistABEN = DCMI_OUT_CTL_HISTABEN_ENABLE;
    DCMI_Handler.OutCrl.GrayscaABEN = DCMI_OUT_CTL_GRAYSCAABEN_ENABLE;
    DCMI_Handler.OutCrl.RGB565ABEN = DCMI_OUT_CTL_RGB565ABEN_ENABLE;
    DCMI_Handler.OutCrl.RGB888ABEN = DCMI_OUT_CTL_RGB888ABEN_ENABLE;
    DCMI_Handler.OutCrl.BchABEN = DCMI_OUT_CTL_BCHABEN_ENABLE;
    DCMI_Handler.OutCrl.GchABEN = DCMI_OUT_CTL_GCHABEN_ENABLE;
    DCMI_Handler.OutCrl.RchABEN = DCMI_OUT_CTL_RCHABEN_ENABLE;
    DCMI_Handler.OutCrl.JpgABEN = DCMI_OUT_CTL_JEGABEN_ENABLE;
    DCMI_Handler.OutCrl.RawABEN = DCMI_OUT_CTL_RAWABEN_ENABLE;

    DCMI_Handler.OutLowAddr.RGB565LowAAddr = ADDR32(rgb565_addr);
    DCMI_Handler.OutLowAddr.ARGBLowAAddr = ADDR32(rgb888_addr);
    DCMI_Handler.OutLowAddr.GrayLowAAddr = ADDR32(graysc_addr);
    DCMI_Handler.OutLowAddr.RChannelLowAAddr = ADDR32(r_addr);
    DCMI_Handler.OutLowAddr.GChannelLowAAddr = ADDR32(g_addr);
    DCMI_Handler.OutLowAddr.BChannelLowAAddr = ADDR32(b_addr);
    DCMI_Handler.OutLowAddr.HistRLowAAddr = ADDR32(histen_r_addr);
    DCMI_Handler.OutLowAddr.HistGLowAAddr = ADDR32(histen_g_addr);
    DCMI_Handler.OutLowAddr.HistBLowAAddr = ADDR32(histen_b_addr);
    DCMI_Handler.OutLowAddr.JpgLowAAddr = ADDR32(jpg_addr);
    DCMI_Handler.OutLowAddr.RawLowAAddr = ADDR32(raw_addr);

    DCMI_Handler.OutLowAddr.RGB565LowBAddr = ADDR32(rgb565_Baddr);
    DCMI_Handler.OutLowAddr.ARGBLowBAddr = ADDR32(rgb888_Baddr);
    DCMI_Handler.OutLowAddr.GrayLowBAddr = ADDR32(graysc_Baddr);
    DCMI_Handler.OutLowAddr.RChannelLowBAddr = ADDR32(r_Baddr);
    DCMI_Handler.OutLowAddr.GChannelLowBAddr = ADDR32(g_Baddr);
    DCMI_Handler.OutLowAddr.BChannelLowBAddr = ADDR32(b_Baddr);
    DCMI_Handler.OutLowAddr.HistRLowBAddr = ADDR32(histen_r_Baddr);
    DCMI_Handler.OutLowAddr.HistGLowBAddr = ADDR32(histen_g_Baddr);
    DCMI_Handler.OutLowAddr.HistBLowBAddr = ADDR32(histen_b_Baddr);
    DCMI_Handler.OutLowAddr.JpgLowBAddr = ADDR32(jpg_Baddr);
    DCMI_Handler.OutLowAddr.RawLowBAddr = ADDR32(raw_Baddr);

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
    dcmi_cam_clk_div(0);
    #endif

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    int32_t retVal = 0;

    __enable_irq();
    retVal = ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DCMI0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        return 0;
    }
    
    rgb565_addr = ADDR32P(rgb565_buffer);
    rgb888_addr = ADDR32P(rgb888_buffer);
    graysc_addr = ADDR32P(gray_buffer);
    r_addr = ADDR32P(rch_buffer);
    g_addr = ADDR32P(gch_buffer);
    b_addr = ADDR32P(bch_buffer);
    histen_r_addr = ADDR32P(hist_r_buffer);
    histen_g_addr = ADDR32P(hist_g_buffer);
    histen_b_addr = ADDR32P(hist_b_buffer);
    jpg_addr = ADDR32P(jpg_buffer);
    raw_addr = ADDR32P(raw_buffer);

    rgb565_Baddr = ADDR32P(rgb565_buffer_b);
    rgb888_Baddr = ADDR32P(rgb888_buffer_b);
    graysc_Baddr = ADDR32P(gray_buffer_b);
    r_Baddr = ADDR32P(rch_buffer_b);
    g_Baddr = ADDR32P(gch_buffer_b);
    b_Baddr = ADDR32P(bch_buffer_b);
    histen_r_Baddr = ADDR32P(hist_r_buffer_b);
    histen_g_Baddr = ADDR32P(hist_g_buffer_b);
    histen_b_Baddr = ADDR32P(hist_b_buffer_b);
    jpg_Baddr = ADDR32P(jpg_buffer_b);
    raw_Baddr = ADDR32P(raw_buffer_b);
    dcmi_config();

    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);
    
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_OVRIE, ENABLE);

    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);  
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while (frameCnt < RCV_FRAME_TIMES) {           /* wait until receive wanted total frames */
        if (overflowFlg == 1) {      
            break;
        }
    }                      

    if (overflowFlg) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    return 0;
}
