#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "g2d_algo.h"

#define FORE_SRC_FORM       G2D_FPCTL_FPF_RGB565
#define DES_BUFFER          G2D_RGB565_OUT_BUFFER

const uint8_t src_buffer_8[G2D_BUFFER] = {0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,};

uint8_t dst_buffer_8[G2D_BUFFER] = {0};
uint8_t state0 = 1;

G2D_HandleTypeDef hg2d;
G2D_CLUTCfgTypeDef g2dClut;
G2D_LayerCfgTypeDef g2dLayerCfg;

int main(void)
{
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
    uint32_t fore_src_mode = FORE_SRC_FORM;
    uint32_t width = G2D_WIDTH;
    uint32_t height = G2D_HEIGHT;

    printf("G2D M2M reg Start!\r\n");
    
    hg2d.Instance = G2D0;
    /* Memory-to memory mode of pixel format conversion */
    hg2d.Init.Mode = G2D_CTL_PFCM_M2M;
    /* define the color format of the output image: default is ARGB8888 */
    hg2d.Init.ColorMode = G2D_DPCTL_DPF_ARGB8888;
    /* Line offset used for the output: default is none offset */
    hg2d.Init.OutputOffset = 0;

    while(__HAL_G2D_GET_IT_SOURCE(&hg2d, G2D_CTL_TEN_ENABLE) || (hg2d.Instance->FPCTL & G2D_FPCTL_FLLEN) || (hg2d.Instance->BPCTL & G2D_BPCTL_BLLEN)) {}
    printf("G2D transfer start!\r\n");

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

    G2D_SetLineMark(&hg2d, 3);

    G2D_Start(&hg2d, ADDR32(src_buffer_8), ADDR32(dst_buffer_8), G2D_WIDTH, G2D_HEIGHT);

    while(__HAL_G2D_GET_FLAG(&hg2d, G2D_INTF_FTFIF) == RESET) {}
    printf("G2D Transfer Complete!\r\n");

    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_TLMIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);

    for (int i = 0;i < DES_BUFFER;i++) {
        if (src_buffer_8[i] != dst_buffer_8[i]) {
            printf("index :%d data is not same,dst_buffer:%x src_buffer_8 :%x\r\n", i, dst_buffer_8[i], src_buffer_8[i]);
            printf("\r\n G2D_M2M  test fail\r\n");
            state0 = 0;
            break;
        }
    }
    printf("\r\n G2D_M2M  test pass\r\n");

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while(1);
}
