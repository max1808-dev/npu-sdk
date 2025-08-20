
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "array_data.h"

#define MODEL_HS         160
#define MODEL_VS         8
#define FRAME_PIX        (MODEL_HS * MODEL_VS)

#define DCMI_BUF_A_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x1400)
#define DCMI_BUF_B_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0xa00)

DCMI_HandleTypeDef  DCMI_Handler = {0};
uint32_t rgb888_addr;          /* store the address A of RGB888 channel */
uint32_t arr_rgb888_smp[1280];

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
    DCMI_Handler.OutCrl.RGB888EN = DCMI_OUT_CTL_RGB888EN_ENABLE;     
    DCMI_Handler.OutLowAddr.ARGBLowAAddr = (uint32_t)(rgb888_addr);

    DCMI_Init(&DCMI_Handler);
    DCMI_HistConfig(&DCMI_Handler, ENABLE);
}

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint32_t* src, uint32_t* dst, uint32_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
void getDonwsampleData(uint32_t* src, uint32_t* dst, uint16_t line_start, uint16_t lines, uint16_t smp_lines, uint16_t pix_start, uint16_t pixes, uint16_t smp_pixes)
{
    uint32_t index = 0;
    for (int i = line_start; i < lines; i += smp_lines) {
        for (int j = pix_start; j < pixes; j += smp_pixes) {
            dst[index++] = src[j + i * pixes];
        }
    }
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
    
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    uint32_t down_sample_x = DCMI_CTL_DSR_X_ALTERNATE_2_PIXEL;
    uint32_t down_sample_y = DCMI_CTL_DSR_Y_ALTERNATE_2_LINE;
    uint32_t smp_every_num_lines = 0;
    uint32_t smp_every_num_pixels = 0;
    uint32_t pixel_index_off = 0;
    uint32_t line_index_off = 0;
    uint32_t pixels_num = 0;
    int32_t retVal = 0;
    int i, j;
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
    rgb888_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE));
    dcmi_config();
    /* down sample function configure */
    DCMI_DsenConfig(&DCMI_Handler, ENABLE, down_sample_x, down_sample_y);
    /* enable Vs synchronization interrupt */
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);
    /* start transfer */
    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while(frameCnt < 1) {};    /* compare after the first frame interrupt */

    if (down_sample_y == DCMI_CTL_DSR_Y_ALTERNATE_2_LINE) { 
        smp_every_num_lines = 2;
        line_index_off = 1;
    } else if (down_sample_x == DCMI_CTL_DSR_Y_ALTERNATE_4_LINE) { 
        smp_every_num_lines = 4;
        line_index_off = 3;
    } else if (down_sample_x == DCMI_CTL_DSR_Y_ALTERNATE_8_LINE) { 
        smp_every_num_lines = 8;
        line_index_off = 7;
    } else { 
        smp_every_num_lines = 1;
        line_index_off = 1;
    }

    if (down_sample_x == DCMI_CTL_DSR_X_ALTERNATE_2_PIXEL) { 
        smp_every_num_pixels = 2 * 4 / 4;
        pixel_index_off = 1;
    } else if (down_sample_x == DCMI_CTL_DSR_X_ALTERNATE_4_PIXEL) { 
        smp_every_num_pixels = 4 * 4 / 4;
        pixel_index_off = 3;
    } else if (down_sample_x == DCMI_CTL_DSR_X_ALTERNATE_8_PIXEL) { 
        smp_every_num_pixels = 8 * 4 / 4;
        pixel_index_off = 7;
    } else { 
        smp_every_num_pixels = 1;
        pixel_index_off = 1;
    }

    pixels_num = MODEL_VS / smp_every_num_lines * MODEL_HS / smp_every_num_pixels;

    /* get down sample data */
    getDonwsampleData(arr_rgb888, arr_rgb888_smp, line_index_off, MODEL_VS, smp_every_num_lines, pixel_index_off, MODEL_HS, smp_every_num_pixels);

    /* compare with the output data */
    if (ERROR == MemoryCompare(arr_rgb888_smp, (uint32_t*)CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE), pixels_num)) {
        state = 0; 
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 2) {};    /* compare after the second frame interrupt */

    /* get down sample data */
    getDonwsampleData(arr_rgb888_1, arr_rgb888_smp, line_index_off, MODEL_VS, smp_every_num_lines, pixel_index_off, MODEL_HS, smp_every_num_pixels);
    
    /* compare with the output data */  
    if (ERROR == MemoryCompare(arr_rgb888_smp, (uint32_t*)CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE), pixels_num)) {
        state = 0; 
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 3) {};    /* compare after the third frame interrupt */

    simulation_pass();
    while (1);
}
