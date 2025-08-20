#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "disp_ctest.h"
#include "g2d_ctest.h"
#include "dcmi_ctest.h"
#include "array_data.h"

#define G2D_BUF_A_ACC_ADDR_BASE            (0x8000000 + 1048576 - 0x2800)
#define G2D_BUF_B_ACC_ADDR_BASE            (0x8000000 + 1048576 - 0x1e00)
#define DCMI_BUF_A_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x1400)
#define DCMI_BUF_B_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0xa00)

extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern DCMI_HandleTypeDef  DCMI_Handler;
extern G2D_HandleTypeDef hg2d;

extern uint32_t disp_frame_buffer_addr;  
extern uint32_t rgb565_addr;        /* store the address A of RGB565 channel */
extern uint32_t rgb565_addr_b;
uint32_t g2d_des_buffer_addr;
uint32_t g2d_des_buffer_addr_b;

volatile uint32_t overflowcnt = 0;       /* FIFO overflow error count */
volatile uint16_t dcmiframeCnt = 0; 
volatile uint16_t g2dCnt = 0;
volatile uint8_t g2d_buffer = 0;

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
            /* start g2d */
            G2D_Start(&hg2d, (uint32_t)(rgb565_addr), (uint32_t)(g2d_des_buffer_addr), MODEL_HS, MODEL_VS);
        } else {
            g2d_buffer = 2;
            /* start g2d */
            G2D_Start(&hg2d, (uint32_t)(rgb565_addr_b), (uint32_t)(g2d_des_buffer_addr_b), MODEL_HS, MODEL_VS);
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
        
        __HAL_DISP_RELOAD_VB_CONFIG(&DISP_Handler);
    }
}

void G2D0_IRQHandler(void)
{
    if (G2D_GetITStatus(&hg2d, G2D_INTF_WCFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_WCFIFC);
    #ifndef CFG_SIMULATION
        printf("Enter configuration error interrupt! \r\n");
    #endif
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LLFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LLFIFC);
        
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LACIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LACIFC);
    #ifndef CFG_SIMULATION
        printf("Enter CLUT access error interrupt! \r\n");
    #endif
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TLMIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TLMIFC);
        
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_FTFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_FTFIFC);
        g2dCnt++;
        if (g2d_buffer == 1) {
            disp_frame_buffer_addr = g2d_des_buffer_addr;
        } else if (g2d_buffer == 2) {
            disp_frame_buffer_addr = g2d_des_buffer_addr_b;
        }
            DISP_Layer0CFBAddrConfig(&DISP_Handler, (uint32_t)(disp_frame_buffer_addr));
        /* reload register immediately and enable DISP */
        __HAL_DISP_RELOAD_IM_CONFIG(&DISP_Handler);
        __HAL_DISP_ENABLE(&DISP_Handler);
        
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TAEIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TAEIFC);
        
    }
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
    uint8_t state = 1;

    rgb565_addr = (uint32_t)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE));
    rgb565_addr_b = (uint32_t)(CAL_ADDR(DCMI_BUF_B_ACC_ADDR_BASE));
    g2d_des_buffer_addr = (uint32_t)(CAL_ADDR(G2D_BUF_A_ACC_ADDR_BASE));
    g2d_des_buffer_addr_b = (uint32_t)(CAL_ADDR(G2D_BUF_B_ACC_ADDR_BASE));
    disp_frame_buffer_addr = (uint32_t)(CAL_ADDR(G2D_BUF_A_ACC_ADDR_BASE));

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
    retVal = ECLIC_Register_IRQ(G2D0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                           ECLIC_LEVEL_TRIGGER, 1, 1,
                                           G2D0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        while (1);
    }
    
    dcmi_config();
    
    g2d_init();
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

    while (dcmiframeCnt < 1) {};    /* compare after the first frame interrupt */
    if (ERROR == MemoryCompare(arr_rgb565, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE)), 640)) {   
        state = 0;
    }    
    if ((state == 0) || (overflowcnt == 1)) {
        simulation_fail();
        while (1);
    }

    while(g2dCnt < 1) {};
    if (ERROR == MemoryCompare(arr_rgb565, (uint32_t*)(CAL_ADDR(G2D_BUF_A_ACC_ADDR_BASE)), 640)) {
        state = 0;
    }    
    if ((state == 0) || (overflowcnt == 1)) {
        simulation_fail();
        while (1);
    }

    while(dcmiframeCnt < 2) {};    /* compare after the second frame interrupt */
    if (ERROR == MemoryCompare(arr_rgb565_1, (uint32_t*)(CAL_ADDR(DCMI_BUF_B_ACC_ADDR_BASE)), 640)) {
        state = 0;
    }    
    if ((state == 0) || (overflowcnt == 1)) {
        simulation_fail();
        while (1);
    }

    while(g2dCnt < 2) {};
    if (ERROR == MemoryCompare(arr_rgb565_1, (uint32_t*)(CAL_ADDR(G2D_BUF_B_ACC_ADDR_BASE)), 640)) {
        state = 0;
    }
    if ((state == 0) || (overflowcnt == 1)) {
        simulation_fail();
        while (1);
    }

    while(dcmiframeCnt < 3) {};    /* compare after the third frame interrupt */
    if (ERROR == MemoryCompare(arr_rgb565_2, (uint32_t*)(CAL_ADDR(DCMI_BUF_A_ACC_ADDR_BASE)), 640)) {
        state = 0;
    }
    if ((state == 0) || (overflowcnt == 1)) {
        simulation_fail();
        while (1);
    }

    while(g2dCnt < 3) {};
    if (ERROR == MemoryCompare(arr_rgb565_2, (uint32_t*)(CAL_ADDR(G2D_BUF_A_ACC_ADDR_BASE)), 640)) {
        state = 0;
    }

    if (state && (overflowcnt == 0)) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    
    while (1);
}
