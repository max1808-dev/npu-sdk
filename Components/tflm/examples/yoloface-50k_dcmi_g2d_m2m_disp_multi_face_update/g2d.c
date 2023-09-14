#include "g2d.h"
#include "disp.h"
#include "dcmi.h"
#include "config.h"
#include "ov5640.h"

G2D_HandleTypeDef hg2d;
uint8_t g2d_data[REAL_SHOW_BUFFER_RGB565];
uint8_t g2d_data_switch[REAL_SHOW_BUFFER_RGB565];

void G2D0_IRQHandler(void)
{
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
            if (face_flg == 0) {
                DISP0->L0CFBAR = (uint32_t)g2d_data;
            } else {
                DISP0->L0CFBAR = (uint32_t)g2d_data_switch;
            }
            __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
            __HAL_DISP_ENABLE(&DISP_Handler);
            // if (face_show_flg == 1) {
            //     ;
            // } else {
            //     DISP0->L0CFBAR = (uint32_t)g2d_data;
            //     __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
            //     __HAL_DISP_ENABLE(&DISP_Handler);
            // }
            
        } else if (switch_flg == 2) {
            // if (face_show_flg == 1) {
            //     ;
            // } else {
            //     DISP0->L0CFBAR = (uint32_t)g2d_data_switch;
            //     __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
            //     __HAL_DISP_ENABLE(&DISP_Handler);
            // }
            if (face_flg == 0) {
                DISP0->L0CFBAR = (uint32_t)g2d_data_switch;
            } else {
                DISP0->L0CFBAR = (uint32_t)g2d_data;
            }
            __HAL_DISP_RELOAD_CONFIG(&DISP_Handler);
            __HAL_DISP_ENABLE(&DISP_Handler);
        }
        
    // transfer error interrupt    
    } else if (G2D_GetITStatus(&hg2d, G2D_INTF_TAEIF)) {
        G2D_ClearITStatus(&hg2d, G2D_INTC_TAEIFC);
        debug("Enter transfer err interrupt! \r\n");
    }
}

void g2d_m2m_config(uint32_t fore_src_mode, uint32_t des_mode)
{
    debug("G2D M2M config start!\r\n");
    hg2d.Instance = G2D0;
    hg2d.Init.Mode = G2D_CTL_PFCM_M2M;//G2D_CTL_PFCM_M2M_BLEND;//G2D_CTL_PFCM_M2M_PFC;//
    hg2d.Init.ColorMode = des_mode;
    hg2d.Init.OutputOffset = 0;
    __HAL_G2D_DISABLE(&hg2d);
    // ensure not enable G2D and fore or back ground CLUT, or to configure will trigger err
    while(__HAL_G2D_GET_IT_SOURCE(&hg2d,G2D_CTL_TEN_ENABLE) || (G2D0->FPCTL & G2D_FPCTL_FLLEN) || (G2D0->BPCTL & G2D_BPCTL_BLLEN)) {}
    __HAL_G2D_ENABLE_IT(&hg2d,G2D_CTL_FTFIE_ENABLE);
    G2D_Init(&hg2d);

    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_FORE].InputAlpha = G2D_FPCTL_FPDAV(220);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_FORE].AlphaMode = G2D_FPCTL_FAVCA_REPLACE_ALPHA;// G2D_FPCTL_FAVCA_NO_MODIF_ALPHA;//
    /* Line offset */
    hg2d.LayerCfg[G2D_FORE].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_FORE].InputColorMode = fore_src_mode;

    G2D_ConfigLayer(&hg2d,G2D_FORE);
    debug("G2D M2M config end!\r\n");
}

void g2d_blend_config(uint32_t fore_src_mode, uint32_t back_src_mode, uint32_t des_mode)
{
    debug("G2D blend config start!\r\n");

    __HAL_G2D_DISABLE(&hg2d);
    // ensure not enable G2D and fore or back ground CLUT, or to configure will trigger err
    while(__HAL_G2D_GET_IT_SOURCE(&hg2d,G2D_CTL_TEN_ENABLE) || (G2D0->FPCTL & G2D_FPCTL_FLLEN) || (G2D0->BPCTL & G2D_BPCTL_BLLEN)) {}
    __HAL_G2D_ENABLE_IT(&hg2d,G2D_CTL_FTFIE_ENABLE);

    uint32_t tmp = hg2d.Instance->CTL;
    /* Clear Mode bits */
    tmp &= (uint32_t)~G2D_CTL_PFCM_MASK;
    tmp |= G2D_CTL_PFCM_M2M_BLEND;
    /* Write to G2D CTL register */
    hg2d.Instance->CTL = tmp;

    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_FORE].InputAlpha = G2D_FPCTL_FPDAV(220);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_FORE].AlphaMode = G2D_FPCTL_FAVCA_REPLACE_ALPHA;// G2D_FPCTL_FAVCA_COMBINE_ALPHA;//G2D_FPCTL_FAVCA_NO_MODIF_ALPHA;//
    /* Line offset */
    hg2d.LayerCfg[G2D_FORE].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_FORE].InputColorMode = fore_src_mode;
    G2D_ConfigLayer(&hg2d,G2D_FORE);


    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_BACK].InputAlpha = G2D_FPCTL_FPDAV(255);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_BACK].AlphaMode = G2D_BPCTL_BAVCA_REPLACE_ALPHA;//G2D_BPCTL_BAVCA_COMBINE_ALPHA;//G2D_BPCTL_BAVCA_NO_MODIF_ALPHA;
    /* Line offset */
    hg2d.LayerCfg[G2D_BACK].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_BACK].InputColorMode = back_src_mode;
    G2D_ConfigLayer(&hg2d,G2D_BACK);
    //G2D_SetLineMark(&hg2d,8);
    debug("G2D blend config end!\r\n");
}
