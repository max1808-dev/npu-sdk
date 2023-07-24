#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "g2d_algo.h"

#define DES_FORM            G2D_DPCTL_DPF_RGB565
#define DES_BUFFER          G2D_RGB565_OUT_BUFFER

uint32_t src_buffer_8 = DES_COLOR;
uint8_t dst_calc_p2m_buffer[4] = {0};
uint8_t dst_buffer_8[G2D_BUFFER] = {0};

uint8_t state0 = 1;

G2D_HandleTypeDef hg2d;
G2D_CLUTCfgTypeDef g2dClut;
G2D_LayerCfgTypeDef g2dLayerCfg;

void color_split(uint32_t des_mode)
{
    uint32_t tmp = 0;
    uint32_t tmp1 = 0;
    uint32_t tmp2 = 0;
    uint32_t tmp3 = 0;
    uint32_t tmp4 = 0;

    tmp1 = src_buffer_8 & G2D_COLOR_ALPHA_1;
    tmp2 = src_buffer_8 & G2D_COLOR_RED_1;
    tmp3 = src_buffer_8 & G2D_COLOR_GREEN_1;
    tmp4 = src_buffer_8 & G2D_COLOR_BLUE_1;

    if (des_mode == G2D_DPCTL_DPF_ARGB8888) {
        tmp = (tmp3 | tmp2 | tmp1| tmp4);
        printf("des_mode: G2D_DP_ARGB8888\r\n");
    } else if (des_mode == G2D_DPCTL_DPF_RGB888) {
        tmp = (tmp3 | tmp2 | tmp4);
        printf("des_mode: G2D_DP_RGB888\r\n");
    } else if (des_mode == G2D_DPCTL_DPF_RGB565) {
        tmp2 = (tmp2 >> 19);    
        tmp3 = (tmp3 >> 10);    
        tmp4 = (tmp4 >> 3 );    
        tmp  = ((tmp3 << 5) | (tmp2 << 11) | tmp4); 
        printf("des_mode: G2D_DP_RGB565\r\n");
    } else if (des_mode == G2D_DPCTL_DPF_ARGB1555) {
        tmp1 = (tmp1 >> 31);
        tmp2 = (tmp2 >> 19);
        tmp3 = (tmp3 >> 11);
        tmp4 = (tmp4 >> 3 );
        tmp  = ((tmp3 << 5) | (tmp2 << 10) | (tmp1 << 15) | tmp4);
        printf("des_mode: G2D_DP_ARGB1555\r\n");
    } else if (des_mode == G2D_DPCTL_DPF_ARGB4444) {
        tmp1 = (tmp1 >> 28);
        tmp2 = (tmp2 >> 20);
        tmp3 = (tmp3 >> 12);
        tmp4 = (tmp4 >> 4 );
        tmp  = ((tmp3 << 4) | (tmp2 << 8) | (tmp1 << 12) | tmp4);
        printf("des_mode: G2D_DP_ARGB4444\r\n");
    } else {
        printf("color_split para error!\r\n");
        return;
    }

    dst_calc_p2m_buffer[0] = tmp & 0xff;
    dst_calc_p2m_buffer[1] = (tmp >> 8) & 0xff;
    dst_calc_p2m_buffer[2] = (tmp >> 16) & 0xff;
    dst_calc_p2m_buffer[3] = (tmp >> 24) & 0xff;
    printf("color_split over!\r\n");
}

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
    uint32_t des_mode = DES_FORM;
    uint32_t width = G2D_WIDTH;
    uint32_t height = G2D_HEIGHT;

    color_split(des_mode);
    printf("G2D R2M reg Start!\r\n");
    
    hg2d.Instance = G2D0;
    /* Register-to memory */
    hg2d.Init.Mode = G2D_CTL_PFCM_R2M;
    /* define the color format of the output image */
    hg2d.Init.ColorMode = des_mode;
    /* Line offset used for the output */
    hg2d.Init.OutputOffset = 0;

    while(__HAL_G2D_GET_IT_SOURCE(&hg2d, G2D_CTL_TEN_ENABLE) || (hg2d.Instance->FPCTL & G2D_FPCTL_FLLEN) || (hg2d.Instance->BPCTL & G2D_BPCTL_BLLEN)) {}
    printf("G2D transfer start!\r\n");
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_TAEIE_ENABLE);      
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_WCFIE_ENABLE);      
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_LACIE_ENABLE);      
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_LLFIE_ENABLE);
    
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_FTFIE_ENABLE);
    
    G2D_Init(&hg2d);
    
    G2D_SetLineMark(&hg2d, 3);
    
    G2D_Start(&hg2d, ADDR32(src_buffer_8), ADDR32(dst_buffer_8), G2D_WIDTH, G2D_HEIGHT);

    while(__HAL_G2D_GET_FLAG(&hg2d, G2D_INTF_FTFIF) == RESET) {}
    printf("G2D Transfer Complete!\r\n");
    
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_TLMIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);

    if (des_mode == G2D_DPCTL_DPF_ARGB8888) {
        for (int i = 0;i < DES_BUFFER;i += 4) {
            if (dst_calc_p2m_buffer[0] != dst_buffer_8[i]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i], dst_calc_p2m_buffer[0]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
            if (dst_calc_p2m_buffer[1] != dst_buffer_8[i + 1]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i + 1], dst_calc_p2m_buffer[1]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
            if (dst_calc_p2m_buffer[2] != dst_buffer_8[i + 2]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i + 2], dst_calc_p2m_buffer[2]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
            if (dst_calc_p2m_buffer[3] != dst_buffer_8[i + 3]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i + 3], dst_calc_p2m_buffer[3]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
        }
    } else if (des_mode == G2D_DPCTL_DPF_RGB888) {
        for(int i = 0;i < DES_BUFFER;i += 3) {
            if (dst_calc_p2m_buffer[0] != dst_buffer_8[i]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i], dst_calc_p2m_buffer[0]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
            if (dst_calc_p2m_buffer[1] != dst_buffer_8[i + 1]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i + 1], dst_calc_p2m_buffer[1]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
            if (dst_calc_p2m_buffer[2] != dst_buffer_8[i + 2]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i + 2], dst_calc_p2m_buffer[2]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
        }
    } else {
        for(int i = 0;i < DES_BUFFER;i += 2) {
            if (dst_calc_p2m_buffer[0] != dst_buffer_8[i]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i], dst_calc_p2m_buffer[0]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
            if (dst_calc_p2m_buffer[1] != dst_buffer_8[i + 1]) {
                printf("index :%d data is not same,dst_buffer:%x dst_calc_p2m_buffer :%x\r\n", i, dst_buffer_8[i + 1], dst_calc_p2m_buffer[1]);
                printf("\r\n G2D_R2M  test fail\r\n");
                state0 = 0;
                break;
            }
        }
    }

    printf("\r\n G2D_R2M  test pass\r\n");

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while(1);

}
