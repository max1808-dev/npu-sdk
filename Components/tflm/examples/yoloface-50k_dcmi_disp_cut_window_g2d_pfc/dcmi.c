
#include "dcmi.h"
#include "g2d.h"
#include "config.h"

DCMI_HandleTypeDef  DCMI_Handler;                           //DCMI句柄
uint8_t dcmi_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
uint8_t dcmi_data_b_ch[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
uint8_t yolo_face_data[REAL_SHOW_BUFFER_RGB888] __attribute__((section(".pic_data_array")));
uint8_t  switch_flg = 2;
void DCMI0_IRQHandler(void)
{
    // __disable_irq();
    
    // Vs synchronization interrupt means trransfer completely
    if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_VSMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_VSFC);
        // if (__HAL_DCMI_GET_FLAG(&DCMI_Handler, DCMI_STAT_RGB565ABEF)) {
        if (switch_flg == 2) {
            debug("DCMI budffer A\r\n");
            switch_flg = 1;
            // if (face_flg == 1) {
            //     disp_layer1_Config();
            //     face_flg = 0;
            //     debug("disp_layer1_Config\r\n");
            // } 
            DISP0->L0CFBAR = (uint32_t)dcmi_data;
            __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
            __HAL_DISP_ENABLE(&DISP_Handler);
            // G2D_Start(&hg2d, (uint32_t )(dcmi_data), (uint32_t )(yolo_face_data), WIDTH, HEIGHT);
	    } else {
            debug("DCMI budffer B\r\n");
            switch_flg = 2;
            // if (face_flg == 1) {
            //     disp_layer1_Config();
            //     face_flg = 0;
            //     debug("disp_layer1_Config\r\n");
            // } 
            DISP0->L0CFBAR = (uint32_t)dcmi_data_b_ch;
            __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
            __HAL_DISP_ENABLE(&DISP_Handler);  
            // G2D_Start(&hg2d, (uint32_t )(dcmi_data_b_ch), (uint32_t )(yolo_face_data), WIDTH, HEIGHT);  
	    }
    } else if (DCMI_GetITStatus(&DCMI_Handler, DCMI_INTF_OVRMF) == SET) {
        DCMI_ClearITStatus(&DCMI_Handler, DCMI_INTC_OVRFC);
        debug("FIFO overflow int \r\n");
    }
    // __enable_irq(); 
}

void dcmi_config()
{   
    debug("DCMI config start! \r\n");
    DCMI_Handler.Instance = DCMI0;	
    DCMI_Handler.Instance->CAMDIV = 0;  
    DCMI_Handler.Init.SynchroMode = DCMI_CTL_ESM_DISABLE;   
    DCMI_Handler.Init.PCKPolarity = DCMI_CTL_CKS_RISING_EDGE_ACTIVE;   
    DCMI_Handler.Init.CaptureRate = DCMI_CTL_FR_ALL_FRAME;   
    DCMI_Handler.Init.VSPolarity = DCMI_CTL_VPS_ACTIVE_HIGH;    
    DCMI_Handler.Init.HSPolarity = DCMI_CTL_HPS_ACTIVE_HIGH;    
    DCMI_Handler.Init.ExtendedDataMode = DCMI_CTL_DCMIF_CAP_8BITS;    
    DCMI_Handler.Init.InputMode = DCMI_CTL_TO565888_ENABLE;    
    DCMI_Handler.Init.InputFmt = DCMI_CTL_FMT565_GBRG;    
    DCMI_Handler.Init.OutputFmt = DCMI_CTL_OFMT_RGB;
    DCMI_Handler.OutCrl.RGB565EN = DCMI_OUT_CTL_RGB565EN_ENABLE;
    DCMI_Handler.OutCrl.RGB565ABEN = DCMI_OUT_CTL_RGB565ABEN_ENABLE;   
    DCMI_Handler.OutLowAddr.RGB565LowAAddr = ADDR32(dcmi_data);
    DCMI_Handler.OutLowAddr.RGB565LowBAddr = ADDR32(dcmi_data_b_ch);
    DCMI_Init(&DCMI_Handler);
    DCMI_XCLK_Config(&DCMI_Handler, ENABLE);  // Camera clk output enable
    DCMI_ITConfig(&DCMI_Handler, DCMI_INTEN_VSIE | DCMI_INTEN_OVRIE, ENABLE);
    debug("DCMI config over! \r\n");    
}

