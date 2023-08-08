#include "g2d.h"
#include "config.h"

G2D_HandleTypeDef hg2d;
uint8_t g2d_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
uint8_t g2d_data_switch[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));

void g2d_config(uint32_t fore_src_mode, uint32_t des_mode)
{
    debug("G2D and fore layer config start!\r\n");

    hg2d.Instance = G2D0;
    hg2d.Init.Mode = G2D_CTL_PFCM_M2M;
    hg2d.Init.ColorMode = des_mode;
    hg2d.Init.OutputOffset = 0;

    // ensure not enable G2D and fore or back ground CLUT, or to configure will trigger err
    while(__HAL_G2D_GET_IT_SOURCE(&hg2d,G2D_CTL_TEN_ENABLE) || (G2D0->FPCTL & G2D_FPCTL_FLLEN) || (G2D0->BPCTL & G2D_BPCTL_BLLEN)) {}
    __HAL_G2D_ENABLE_IT(&hg2d,G2D_CTL_FTFIE_ENABLE);
    G2D_Init(&hg2d);

    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_FORE].InputAlpha = G2D_FPCTL_FPDAV(0);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_FORE].AlphaMode = G2D_FPCTL_FAVCA_NO_MODIF_ALPHA;
    /* Line offset */
    hg2d.LayerCfg[G2D_FORE].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_FORE].InputColorMode = fore_src_mode;

    G2D_ConfigLayer(&hg2d,G2D_FORE);
    //G2D_SetLineMark(&hg2d,8);
    debug("G2D config end!\r\n");
}
