#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "dcmi.h"
#include "disp.h"
#include "g2d.h"
#include "ov5640.h"
#include "config.h"

uint8_t  switch_flg = 0;
uint32_t disp_cnt = 0;

void DISP0_IRQHandler(void)
{
    __disable_irq(); 
    // register reload interrupt
    if (__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
        debug("disp reload over \r\n");
    // line interrupt
    } else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        debug("one frame display over \r\n");
        // reload at the beginning of the first line after the active display area
        DISP0->SRCR = DISP_SRCR_VBR_VB_RELOAD;
    }
    __enable_irq();
}

void DCMI0_IRQHandler(void)
{
    __disable_irq();
    
    // Vs synchronization interrupt means trransfer completely
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_VSMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_VSFC);
        if (__HAL_DCMI_GET_FLAG(&DCMI_Handler, DCMI_STAT_RGB565ABEF)) {
            debug("DCMI budffer A\r\n");
            G2D_Start(&hg2d, (uint32_t )(dcmi_data), (uint32_t )(g2d_data), WIDTH, HEIGHT);
            switch_flg = 1;
	    } else {
            debug("DCMI budffer B\r\n");
            G2D_Start(&hg2d, (uint32_t )(dcmi_data_b_ch), (uint32_t )(g2d_data_switch), WIDTH, HEIGHT);
            switch_flg = 2;       
	    }
    } else if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_OVRMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_OVRFC);
        debug("FIFO overflow int \r\n");
    }
    __enable_irq(); 
}

void G2D0_IRQHandler(void)
{
    __disable_irq();
    // configuration error interrupt
    if (G2D_GetITStatus(&hg2d, G2D_INTF_WCFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_WCFIFC);
        debug("Enter configuration error interrupt! \r\n");
    // CLUT transfer complete interrupt
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LLFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LLFIFC);
    // CLUT access error interrupt   
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_LACIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_LACIFC);
        debug("Enter CLUT access error interrupt! \r\n");
    // watermark interrupt
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TLMIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TLMIFC);
    // transfer complete interrupt    
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_FTFIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_FTFIFC);
        debug("Enter transfer complete interrupt! \r\n");
        if (switch_flg == 1) {
            disp_framebuffer = (uint32_t*)g2d_data;
        } else if (switch_flg == 2) {
            disp_framebuffer = (uint32_t*)g2d_data_switch;
        }
        DISP0->L0CFBAR = (uint32_t)disp_framebuffer;
        __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
        __HAL_DISP_ENABLE(&DISP_Handler);
        
    // transfer error interrupt    
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TAEIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TAEIFC);
        debug("Enter transfer err interrupt! \r\n");
    }
    __enable_irq();
}

int main(void)
{
    uint8_t size = 1;
    disp_framebuffer = (uint32_t *)g2d_data;
    // before configure INT
    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;
    DCMI0->CTL &= ~DCMI_CTL_DCMIEN_ENABLE;

    ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                     ECLIC_LEVEL_TRIGGER, 1, 3,
                                     DCMI0_IRQHandler);
    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP0_IRQHandler);
    ECLIC_Register_IRQ(G2D0_IRQn,  ECLIC_NON_VECTOR_INTERRUPT,
                                   ECLIC_LEVEL_TRIGGER, 1, 1,
                                   G2D0_IRQHandler);
   
    dcmi_config();
    g2d_config(G2D_FPCTL_FPF_RGB565, G2D_DPCTL_DPF_RGB565);
    disp_config();
    ov5640_config();
    OV5640_OutSize_Set(0, 0, WIDTH, HEIGHT);
    uint32_t sys_clk = OV5640_get_sysclk(25000000);
    debug("sysclk = %d \r\n", sys_clk);

    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    __enable_irq();
    while(1) {
    }
}
