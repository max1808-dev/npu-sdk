
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "array_data.h"
#include "disp.h"

#define DCMI_BUF_A_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x1400)
#define DCMI_BUF_B_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0xa00)

DCMI_HandleTypeDef  DCMI_Handler = {0};
extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern uint32_t framebufferaddr;
uint32_t rgb565_addr;          /* store the address A of RGB565 channel */
uint32_t rgb565_addr_b;

volatile uint32_t overflowcnt = 0;       /* FIFO overflow error count */
volatile uint16_t frameCnt = 0;              /* count the frame completed */
volatile uint16_t dispframeCnt = 0;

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
        DISP_Layer0CFBAddrConfig(&DISP_Handler, (uint32_t)(framebufferaddr));
        /* reload register immediately and enable DISP */
        __HAL_DISP_RELOAD_IM_CONFIG(&DISP_Handler);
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
        
        __HAL_DISP_RELOAD_VB_CONFIG(&DISP_Handler);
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
    DCMI_Handler.OutCrl.RGB565ABEN = DCMI_OUT_CTL_RGB565ABEN_ENABLE;     
    DCMI_Handler.OutLowAddr.RGB565LowAAddr = (uint32_t)(rgb565_addr);
    DCMI_Handler.OutLowAddr.RGB565LowBAddr = (uint32_t)(rgb565_addr_b);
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
    disp_pix_clk_div(60);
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
    retVal = ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                            ECLIC_LEVEL_TRIGGER, 1, 1,
                                            DISP0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        while (1);
    }
    /* dcmi initial */
    rgb565_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE));
    rgb565_addr_b = (uint32_t)(CAL_ADDR(DCMI_BUF_B_ACC_ADDR_BASE));
    framebufferaddr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE));
    dcmi_config();
    /* enable Vs synchronization interrupt */
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE, ENABLE);
    /* enable FIFO overflow interrupt */
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_OVRIE, ENABLE);
    /* initial foreground layer */
    LCD_Init(ONE_LAYER);
    /* enable reload interrupt */
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_RRIE);    
    /* enable line interrupt */
    DISP_ProgramLineEvent(&DISP_Handler, HEIGHT);

    /* start transfer */
    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);
    
    while(frameCnt < 1) {};    /* compare after the first frame interrupt */

    if (ERROR == MemoryCompare(arr_rgb565, (uint32_t*)CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE), 640)) {
        state = 0;
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (SUCCESS == MemoryCompare(arr_rgb565, (uint32_t*)CAL_ADDR(DCMI_BUF_B_ACC_ADDR_BASE), 640)) {
        state = 0;
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    while(frameCnt < 2) {};    /* compare after the second frame interrupt */

    if (SUCCESS == MemoryCompare(arr_rgb565_1, (uint32_t*)CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE), 640)) {
        state = 0;    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (ERROR == MemoryCompare(arr_rgb565_1, (uint32_t*)CAL_ADDR(DCMI_BUF_B_ACC_ADDR_BASE), 640)) {
        state = 0;
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    while(frameCnt < 3) {};    /* compare after the third frame interrupt */

    if (ERROR == MemoryCompare(arr_rgb565_2, (uint32_t*)CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE), 640)) {
        state = 0;    
    }
    if (!state) {
        simulation_fail();
        while (1);
    }

    if (SUCCESS == MemoryCompare(arr_rgb565_2, (uint32_t*)CAL_ADDR(DCMI_BUF_B_ACC_ADDR_BASE), 640)) {
        state = 0;
    }
    
    if (state && (overflowcnt == 0)) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1);
}
