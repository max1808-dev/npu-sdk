
#include "dcmi.h"
#include "config.h"

DCMI_HandleTypeDef  DCMI_Handler;                           //DCMI句柄
uint8_t dcmi_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
uint8_t dcmi_data_b_ch[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));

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

