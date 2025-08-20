
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "array_data.h"

#define MODEL_HS         160
#define MODEL_VS         8
#define FRAME_PIX        (MODEL_HS * MODEL_VS)
#define CROP_X_OFFSET    4    /* index from 0 start, 0 means to first pixel, and must to align-4 for test */
#define CROP_Y_OFFSET    2    /* index from 0 start, 0 means to first line */

#define DCMI_BUF_A_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x1400)
#define DCMI_BUF_B_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0xa00)

DCMI_HandleTypeDef  DCMI_Handler = {0};
uint32_t rgb565_addr;          /* store the address A of RGB565 channel */

volatile uint16_t frameCnt = 0;       /* count the frame completed */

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
    uint32_t input_mode = DCMI_CTL_TO565888_ENABLE;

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
    DCMI_Handler.OutLowAddr.RGB565LowAAddr = (uint32_t)(rgb565_addr);

    DCMI_Init(&DCMI_Handler);
    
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
    dcmi_cam_clk_div(1);
    #endif

    #ifdef MISC_HAS_SRAM0_HAS_CLK
    sram0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_SRAM0_RST
    sram0_set_rst(DISABLE);
    sram0_set_rst(ENABLE);
    #endif
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    int i;
    int32_t retVal = 0;
    uint8_t state = 1;
    
    /* enable global interrupt */
    __enable_irq();
    retVal = ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                                  ECLIC_LEVEL_TRIGGER, 1, 1,
                                                  DCMI0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        while (1);
    }
    /* dcmi initial */
    rgb565_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE));
    dcmi_config();

    /* configure and enable the crop function */
    DCMI_CropConfig(&DCMI_Handler, ENABLE, CROP_X_OFFSET, CROP_Y_OFFSET, MODEL_HS - CROP_X_OFFSET, MODEL_VS - CROP_Y_OFFSET);
    /* enable Vs synchronization interrupt */
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);

    /* start transfer */
    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while(frameCnt < 1) {};    /* compare after the first frame interrupt */

    uint32_t pixel_offset_per_line = CROP_X_OFFSET * 2 / 4;
    uint32_t start_pixel = CROP_Y_OFFSET * 80;
    uint32_t sram_store_addr = 0;
    for (i = start_pixel; i < 640; i++) {
        if ((i % 80) >= pixel_offset_per_line) {
            sram_store_addr = i - start_pixel - pixel_offset_per_line  * (i / 80 - CROP_Y_OFFSET + 1);
            if (arr_rgb565[i] != ((uint32_t*)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE)))[sram_store_addr]) {
                
                state = 0;
                break;
            }
        }    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 2) {};    /* compare after the second frame interrupt */

    pixel_offset_per_line = CROP_X_OFFSET * 2 / 4;
    start_pixel = CROP_Y_OFFSET * 80;
    for (i = start_pixel; i < 640; i++) {
        if ((i % 80) >= pixel_offset_per_line) {
            sram_store_addr = i - start_pixel - pixel_offset_per_line  * (i / 80 - CROP_Y_OFFSET + 1);
            if (arr_rgb565_1[i] != ((uint32_t*)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE)))[sram_store_addr]) {
                
                state = 0;
                break;
            }
        }    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 3) {};    /* compare after the third frame interrupt */

    pixel_offset_per_line = CROP_X_OFFSET * 2 / 4;
    start_pixel = CROP_Y_OFFSET * 80;
    for (i = start_pixel; i < 640; i++) {
        if ((i % 80) >= pixel_offset_per_line) {
            sram_store_addr = i - start_pixel - pixel_offset_per_line  * (i / 80 - CROP_Y_OFFSET + 1);
            if (arr_rgb565_2[i] != ((uint32_t*)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE)))[sram_store_addr]) {
                
                state = 0;
                break;
            }
        }    
    }

    /* if output data is the crop window, then print pass */ 
    if (state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1);
}
