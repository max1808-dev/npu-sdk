#include <stdio.h>
#include "ns_g2d.h"
#include "g2d_ctest.h"
#include "dcmi_ctest.h"

#define FORE_SRC_FORM       G2D_FPCTL_FPF_RGB565

#define DES_COLOR_FORM      G2D_DPCTL_DPF_RGB565
#define DES_BUFFER          G2D_ARGB8888_OUT_BUFFER

G2D_HandleTypeDef hg2d;
G2D_LayerCfgTypeDef g2dLayerCfg;

void g2d_init(void)
{
    uint32_t fore_src_mode = FORE_SRC_FORM;
    uint32_t des_color_mode = DES_COLOR_FORM;
    uint32_t width = MODEL_HS;
    uint32_t height = MODEL_VS;
    uint32_t i = 0;

    hg2d.Instance = G2D0;
    /* Memory-to memory mode of pixel format conversion */
    hg2d.Init.Mode = G2D_CTL_PFCM_M2M;
    /* define the color format of the output image: default is ARGB8888 */
    hg2d.Init.ColorMode = des_color_mode;
    /* Line offset used for the output: default is none offset */
    hg2d.Init.OutputOffset = 0;
    
    while(__HAL_G2D_GET_IT_SOURCE(&hg2d, G2D_CTL_TEN_ENABLE) || (hg2d.Instance->FPCTL & G2D_FPCTL_FLLEN) || (hg2d.Instance->BPCTL & G2D_BPCTL_BLLEN)) {}
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_TAEIE_ENABLE); 
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_WCFIE_ENABLE);
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_LACIE_ENABLE);
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_LLFIE_ENABLE);
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_FTFIE_ENABLE);

    G2D_Init(&hg2d);
    
    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_FORE].InputAlpha = G2D_FPCTL_FPDAV(0);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_FORE].AlphaMode = G2D_FPCTL_FAVCA_NO_MODIF_ALPHA;
    /* Line offset */
    hg2d.LayerCfg[G2D_FORE].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_FORE].InputColorMode = fore_src_mode;
    
    G2D_ConfigLayer(&hg2d, G2D_FORE);
    
}
