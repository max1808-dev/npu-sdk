#include "dcmi_ctest.h"
#include "g2d_ctest.h"

DCMI_HandleTypeDef  DCMI_Handler = {0};
uint32_t rgb565_addr;    /* store the address A of RGB565 channel */
uint32_t rgb565_addr_b;  /* store the address B of RGB565 channel */
void dcmi_config(void)
{
    DCMI_Handler.Instance = DCMI0;	
    DCMI_Handler.Instance->CAMDIV = 2;  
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
    DCMI_Handler.OutLowAddr.RGB565LowAAddr = (uint32_t)(rgb565_addr);
    DCMI_Handler.OutLowAddr.RGB565LowBAddr = (uint32_t)(rgb565_addr_b);

    DCMI_Init(&DCMI_Handler);
}
