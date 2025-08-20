
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "array_data.h"

#define MODEL_HS    160
#define MODEL_VS    8
#define FRAME_PIX   (MODEL_HS * MODEL_VS)

#define DCMI_BUF_A_CHANNEL_B_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0xf00)
#define DCMI_BUF_A_CHANNEL_G_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0xa00)
#define DCMI_BUF_A_CHANNEL_R_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x500)

DCMI_HandleTypeDef  DCMI_Handler = {0};
uint32_t r_addr;
uint32_t g_addr;
uint32_t b_addr;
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
    DCMI_Handler.OutCrl.BchEN = DCMI_OUT_CTL_BCHEN_ENABLE;     
    DCMI_Handler.OutCrl.GchEN = DCMI_OUT_CTL_GCHEN_ENABLE;   
    DCMI_Handler.OutCrl.RchEN = DCMI_OUT_CTL_RCHEN_ENABLE;
    DCMI_Handler.OutLowAddr.RChannelLowAAddr = (uint32_t)(r_addr);
    DCMI_Handler.OutLowAddr.GChannelLowAAddr = (uint32_t)(g_addr);
    DCMI_Handler.OutLowAddr.BChannelLowAAddr = (uint32_t)(b_addr);

    DCMI_Init(&DCMI_Handler);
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
    r_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_CHANNEL_R_ACC_ADDR_BASE));
    g_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_CHANNEL_G_ACC_ADDR_BASE));
    b_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_CHANNEL_B_ACC_ADDR_BASE));
    dcmi_config();

    /* enable Vs synchronization interrupt */
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);
    /* start transfer */
    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while(frameCnt < 1) {};    /* compare after the first frame interrupt */

    if (ERROR == MemoryCompare(arr_rch, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_R_ACC_ADDR_BASE)), 320)) {
        state = 0;  
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (ERROR == MemoryCompare(arr_gch, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_G_ACC_ADDR_BASE)), 320)) {
        state = 0;    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (ERROR == MemoryCompare(arr_bch, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_B_ACC_ADDR_BASE)), 320)) {
        state = 0;    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 2) {};    /* compare after the second frame interrupt */

    if (ERROR == MemoryCompare(arr_rch_1, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_R_ACC_ADDR_BASE)), 320)) {
        state = 0;    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (ERROR == MemoryCompare(arr_gch_1, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_G_ACC_ADDR_BASE)), 320)) {
        state = 0;   
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (ERROR == MemoryCompare(arr_bch_1, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_B_ACC_ADDR_BASE)), 320)) {
        state = 0;    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);    /* open the frame transfer */

    while(frameCnt < 3) {};    /* compare after the third frame interrupt */

    if (ERROR == MemoryCompare(arr_rch_2, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_R_ACC_ADDR_BASE)), 320)) {
        state = 0;    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (ERROR == MemoryCompare(arr_gch_2, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_G_ACC_ADDR_BASE)), 320)) {
        state = 0;   
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (ERROR == MemoryCompare(arr_bch_2, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_CHANNEL_B_ACC_ADDR_BASE)), 320)) {
        state = 0;    
    }

    /* all output channel correctlly output, then print pass */
    if (state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1);
}
