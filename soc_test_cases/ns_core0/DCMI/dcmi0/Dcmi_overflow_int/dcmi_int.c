
#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define MODEL_HS    160
#define MODEL_VS    8
#define FRAME_PIX   (MODEL_HS * MODEL_VS)

#define DCMI_BUF_A_HIST_B_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x9400)
#define DCMI_BUF_B_HIST_B_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x9000)
#define DCMI_BUF_A_HIST_G_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x8c00)
#define DCMI_BUF_B_HIST_G_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x8400)
#define DCMI_BUF_A_HIST_R_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x8000)
#define DCMI_BUF_B_HIST_R_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x7c00)
#define DCMI_BUF_A_RAW_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x7800)
#define DCMI_BUF_B_RAW_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x7300)
#define DCMI_BUF_A_JPG_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x6e00)
#define DCMI_BUF_B_JPG_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x6900)
#define DCMI_BUF_A_RCH_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x6400)
#define DCMI_BUF_B_RCH_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x5f00)
#define DCMI_BUF_A_GCH_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x5a00)
#define DCMI_BUF_B_GCH_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x5500)
#define DCMI_BUF_A_BCH_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x5000)
#define DCMI_BUF_B_BCH_ACC_ADDR_BASE              (0x8000000 + 1048576 - 0x4b00)
#define DCMI_BUF_A_GRAY_ACC_ADDR_BASE             (0x8000000 + 1048576 - 0x4600)
#define DCMI_BUF_B_GRAY_ACC_ADDR_BASE             (0x8000000 + 1048576 - 0x4100)
#define DCMI_BUF_A_RGB888_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x3c00)
#define DCMI_BUF_B_RGB888_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x2800)
#define DCMI_BUF_A_RGB565_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x1400)
#define DCMI_BUF_B_RGB565_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0xa00)

#define RCV_FRAME_TIMES     100

DCMI_HandleTypeDef  DCMI_Handler = {0};
uint32_t rgb565_addr;          /* store the address A of RGB565 channel */
uint32_t rgb888_addr;
uint32_t histen_r_addr;
uint32_t histen_g_addr;
uint32_t histen_b_addr;
uint32_t graysc_addr;
uint32_t r_addr;
uint32_t g_addr;
uint32_t b_addr;
uint32_t jpg_addr;
uint32_t raw_addr;

uint32_t rgb565_Baddr;
uint32_t rgb888_Baddr;
uint32_t histen_r_Baddr;
uint32_t histen_g_Baddr;
uint32_t histen_b_Baddr;
uint32_t graysc_Baddr;
uint32_t r_Baddr;
uint32_t g_Baddr;
uint32_t b_Baddr;
uint32_t jpg_Baddr;
uint32_t raw_Baddr;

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
    uint32_t input_mode = DCMI_CTL_TO565888_ENABLE;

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

    /* A channel addr */
    DCMI_Handler.OutLowAddr.RGB565LowAAddr = (uint32_t)(rgb565_addr);
    DCMI_Handler.OutLowAddr.ARGBLowAAddr = (uint32_t)(rgb888_addr);
    DCMI_Handler.OutLowAddr.GrayLowAAddr = (uint32_t)(graysc_addr);
    DCMI_Handler.OutLowAddr.RChannelLowAAddr = (uint32_t)(r_addr);
    DCMI_Handler.OutLowAddr.GChannelLowAAddr = (uint32_t)(g_addr);
    DCMI_Handler.OutLowAddr.BChannelLowAAddr = (uint32_t)(b_addr);
    DCMI_Handler.OutLowAddr.HistRLowAAddr = (uint32_t)(histen_r_addr);
    DCMI_Handler.OutLowAddr.HistGLowAAddr = (uint32_t)(histen_g_addr);
    DCMI_Handler.OutLowAddr.HistBLowAAddr = (uint32_t)(histen_b_addr);
    DCMI_Handler.OutLowAddr.JpgLowAAddr = (uint32_t)(jpg_addr);
    DCMI_Handler.OutLowAddr.RawLowAAddr = (uint32_t)(raw_addr);

    /* B channel addr */
    DCMI_Handler.OutLowAddr.RGB565LowBAddr = (uint32_t)(rgb565_Baddr);
    DCMI_Handler.OutLowAddr.ARGBLowBAddr = (uint32_t)(rgb888_Baddr);
    DCMI_Handler.OutLowAddr.GrayLowBAddr = (uint32_t)(graysc_Baddr);
    DCMI_Handler.OutLowAddr.RChannelLowBAddr = (uint32_t)(r_Baddr);
    DCMI_Handler.OutLowAddr.GChannelLowBAddr = (uint32_t)(g_Baddr);
    DCMI_Handler.OutLowAddr.BChannelLowBAddr = (uint32_t)(b_Baddr);
    DCMI_Handler.OutLowAddr.HistRLowBAddr = (uint32_t)(histen_r_Baddr);
    DCMI_Handler.OutLowAddr.HistGLowBAddr = (uint32_t)(histen_g_Baddr);
    DCMI_Handler.OutLowAddr.HistBLowBAddr = (uint32_t)(histen_b_Baddr);
    DCMI_Handler.OutLowAddr.JpgLowBAddr = (uint32_t)(jpg_Baddr);
    DCMI_Handler.OutLowAddr.RawLowBAddr = (uint32_t)(raw_Baddr);

    DCMI_Init(&DCMI_Handler);
    DCMI_HistConfig(&DCMI_Handler, ENABLE);
}

void main(void)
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

    /* enable global interrupt */
    __enable_irq();
    retVal = ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DCMI0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        while (1) ;
    }
    /* dcmi initial */
    rgb565_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_RGB565_ACC_ADDR_BASE));
    rgb888_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_RGB888_ACC_ADDR_BASE));
    graysc_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_GRAY_ACC_ADDR_BASE));
    r_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_RCH_ACC_ADDR_BASE));
    g_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_GCH_ACC_ADDR_BASE));
    b_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_BCH_ACC_ADDR_BASE));
    histen_r_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_HIST_R_ACC_ADDR_BASE));
    histen_g_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_HIST_G_ACC_ADDR_BASE));
    histen_b_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_HIST_B_ACC_ADDR_BASE));
    jpg_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_JPG_ACC_ADDR_BASE));
    raw_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_RAW_ACC_ADDR_BASE));

    rgb565_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_RGB565_ACC_ADDR_BASE));
    rgb888_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_RGB888_ACC_ADDR_BASE));
    graysc_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_GRAY_ACC_ADDR_BASE));
    r_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_RCH_ACC_ADDR_BASE));
    g_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_GCH_ACC_ADDR_BASE));
    b_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_BCH_ACC_ADDR_BASE));
    histen_r_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_HIST_R_ACC_ADDR_BASE));
    histen_g_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_HIST_G_ACC_ADDR_BASE));
    histen_b_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_HIST_B_ACC_ADDR_BASE));
    jpg_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_JPG_ACC_ADDR_BASE));
    raw_Baddr = (uint32_t)(CAL_ADDR(DCMI_BUF_B_RAW_ACC_ADDR_BASE));

    dcmi_config();

    /* enable Vs synchronization interrupt */
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);
    /* enable FIFO overflow interrupt */
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_OVRIE, ENABLE);

    /* start transfer */
    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);  
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while (frameCnt < RCV_FRAME_TIMES) {           /* wait until receive wanted total frames */
        if (overflowFlg == 1) {      
            break;
        }
    }                      

    /* successfully trigger and enter FIFO overflow interrupt, then print pass */
    if (overflowFlg) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) ;
}
