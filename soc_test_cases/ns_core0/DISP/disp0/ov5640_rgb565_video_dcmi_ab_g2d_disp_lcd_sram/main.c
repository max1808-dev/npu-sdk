#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "dcmi.h"
#include "disp.h"
#include "g2d.h"
#include "ov5640.h"
#include "config.h"

uint8_t  switch_flg = 0;
uint32_t disp_cnt = 0;

void DISP_IRQHandler(void) 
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

void DCMI_IRQHandler(void)
{
    __disable_irq();
    debug("DCMI INT: 0x%x\r\n",REG32(DCMI0_BASE + 0x14));
    debug("DCMI STATE :0x%x\r\n",REG32(DCMI0_BASE + 0x0c));
    
    // Vs synchronization interrupt means trransfer completely
    if ((REG32(DCMI0_BASE + 0x014) & DCMI_INTF_VSMF) == DCMI_INTF_VSMF) {
        REG32(DCMI0_BASE + 0x018) |= DCMI_INTC_VSFC;
        //off CAP
        //REG32(DCMI0_BASE + 0x08) &= ~DCMI_CTL_CAP_ENABLE;
        //REG32(DCMI0_BASE + 0x08) &= ~DCMI_CTL_DCMIEN_ENABLE;

        // if((REG32(DCMI0_BASE + 0x0C) & DCMI_STAT_RGB565ABEF) == DCMI_STAT_RGB565ABEF) {
        //     debug("DCMI in RGB565 A addr state\r\n");
        //     G2D_Start(&hg2d, (uint32_t )(dcmi_data), (uint32_t )(g2d_data), WIDTH, HEIGHT);
        //     switch_flg = 1;
	    // } else if((REG32(DCMI0_BASE + 0x0C) & DCMI_STAT_RGB565ABEF) == 0) {
        //     debug("DCMI in RGB565 B addr state\r\n");
        //     G2D_Start(&hg2d, (uint32_t )(dcmi_data), (uint32_t )(g2d_data_switch), WIDTH, HEIGHT);
        //     switch_flg = 2;       
	    // }
        if((REG32(DCMI0_BASE + 0x0C) & DCMI_STAT_RGB565ABEF) == DCMI_STAT_RGB565ABEF) {
            debug("DCMI budffer A\r\n");
            G2D_Start(&hg2d, (uint32_t )(dcmi_data), (uint32_t )(g2d_data), WIDTH, HEIGHT);
            switch_flg = 1;
	    } else if((REG32(DCMI0_BASE + 0x0C) & DCMI_STAT_RGB565ABEF) == 0) {
            debug("DCMI budffer B\r\n");
            G2D_Start(&hg2d, (uint32_t )(dcmi_data_b_ch), (uint32_t )(g2d_data_switch), WIDTH, HEIGHT);
            switch_flg = 2;       
	    }
    } else if ((REG32(DCMI0_BASE + 0x014) & DCMI_INTF_OVRMF) == DCMI_INTF_OVRMF) {
        REG32(DCMI0_BASE + 0x018) |= DCMI_INTC_OVRFC;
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
    //before configure INT
    //__HAL_DISP_DISABLE(&DISP_Handler);
    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;
    REG32(DCMI0_BASE + 0x08) &= ~DCMI_CTL_DCMIEN_ENABLE;

    //__enable_irq();

    ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                     ECLIC_LEVEL_TRIGGER, 1, 3,
                                     DCMI_IRQHandler);
    ///*
    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP_IRQHandler);
    //*/
    ECLIC_Register_IRQ(G2D0_IRQn,  ECLIC_NON_VECTOR_INTERRUPT,
                                   ECLIC_LEVEL_TRIGGER, 1, 1,
                                   G2D0_IRQHandler);
   
    disp0_clk_div(1);

    dcmi_config(DCMI_GET_RGB565_FRM);
    g2d_config(G2D_FPCTL_FPF_RGB565, G2D_DPCTL_DPF_RGB565);
    disp_config();
    //DISP0->SRCR = DISP_IMR;
    //DISP0->GCR |= DISP_GCR_DISP_ENABLE;
    // down sample
    //REG32(DCMI0_BASE + 0X08) |= (DCMI_CTL_DSEN_ENABLE | down_sample_x | down_sample_y);
    // cut window
    //REG32(DCMI0_BASE + 0X08) |= DCMI_CTL_WDEN_ENABLE;
    //REG32(DCMI0_BASE + 0x24) = DCMI_CWSPOS_WHSP(CROP_X_OFFSET + 1) | DCMI_CWSPOS_WVSP(CROP_Y_OFFSET + 1);
    //REG32(DCMI0_BASE + 0x28) = DCMI_CWSZ_WHSZ(WIDTH - CROP_X_OFFSET) | DCMI_CWSZ_WVSZ(HEIGHT - CROP_Y_OFFSET);
    ov5640_config();
    //OV5640_OutSize_Set((1600-WIDTH)/8,(960-HEIGHT)/8,jpeg_img_size_tbl[size][0],jpeg_img_size_tbl[size][1]);//设置输出尺寸
    OV5640_OutSize_Set(0, 0 ,WIDTH, HEIGHT);
    uint32_t sys_clk = OV5640_get_sysclk(18000000);
    debug("sysclk = %d \r\n", sys_clk);
    //delay_1ms(1000);
    REG32(DCMI0_BASE + 0x08) |= DCMI_CTL_CAP_ENABLE;
    REG32(DCMI0_BASE + 0x08) |= DCMI_CTL_DCMIEN_ENABLE;
    __enable_irq();
    while(1) {
	    //delay_1ms(500);
	    //debug("INTF: 0x%x\r\n",REG32(DCMI0_BASE + 0x014));
        //debug("CTL: 0x%x\r\n",REG32(DCMI0_BASE + 0x08));
        //delay_1ms(10);
        //OV5640_Focus_Constant();
        //REG32(DCMI0_BASE + 0x08) |= DCMI_CTL_CAP_ENABLE;
        //REG32(DCMI0_BASE + 0x08) |= DCMI_CTL_DCMIEN_ENABLE;
    }
}
