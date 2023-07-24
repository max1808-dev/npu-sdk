#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "g2d_algo.h"

#define FORE_SRC_FORM       G2D_FPCTL_FPF_ARGB8888
#define DES_BUFFER          G2D_CUT_ARGB8888_OUT_BUFFER
#define BYTES_PER_PIXEL     4     

uint8_t src_buffer_8[G2D_BUFFER] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
                                    0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20,
                                    0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
                                    0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40,
                                    0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50,
                                    0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60,
                                    0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70,
                                    0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80,
                                    0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90,
                                    0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0,
                                    0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0,
                                    0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0,
                                    0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd0,
                                    0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf, 0xe0,
                                    0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf0,
                                    0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff, 0x00,};

uint8_t dst_buffer_8[G2D_BUFFER] = {0};
uint8_t state0 = 1;
uint8_t src_buffer_8_smp[G2D_BUFFER];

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
    uint32_t down_sample_x = G2D_SAMCTL_SAMX(1);    
    uint32_t down_sample_y = G2D_SAMCTL_SAMY(1);    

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
    
    G2D_SetSampleRate(&hg2d, ENABLE, down_sample_y, down_sample_x);
    
    G2D_Start(&hg2d, ADDR32(src_buffer_8), ADDR32(dst_buffer_8), G2D_WIDTH, G2D_HEIGHT);

    while(__HAL_G2D_GET_FLAG(&hg2d, G2D_INTF_FTFIF) == RESET) {}
    printf("G2D Transfer Complete!\r\n");

    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_TLMIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);

    uint32_t smp_every_num_lines = 0;
    uint32_t smp_every_num_pixels = 0;
    uint32_t pixel_index_off = 0;
    uint32_t line_index_off = 0;
    uint32_t jmp_line_cnt = 0;
    uint32_t jmp_pixel_cnt = 0;
    uint32_t src_index = 0;
    uint32_t des_index = 0;

    if (down_sample_y != G2D_SAMCTL_SAMY(0)) { 
        smp_every_num_lines = down_sample_y >> 1;
        
        line_index_off = (smp_every_num_lines % 2) ? (smp_every_num_lines/2 + 1) : smp_every_num_lines/2;
    } else { 
        smp_every_num_lines = 1;
        line_index_off = 0;
    }

    if (down_sample_x != G2D_SAMCTL_SAMX(0)) { 
        smp_every_num_pixels = (down_sample_x >> 5) * BYTES_PER_PIXEL;
        
        pixel_index_off = ((down_sample_x >> 5) % 2) ? ((down_sample_x >> 5)/2 + 1) * BYTES_PER_PIXEL: ((down_sample_x >> 5)/2) * BYTES_PER_PIXEL;
    } else { 
        smp_every_num_pixels = BYTES_PER_PIXEL;
        pixel_index_off = 0;
    }

    for (uint32_t i = 0; i < G2D_HEIGHT; i++) {
        if (i < line_index_off) {  
                continue;
        } else {                                
            jmp_line_cnt++;
        }

        if ((smp_every_num_lines != 1)          
         && (jmp_line_cnt > 1)
         && (jmp_line_cnt <= smp_every_num_lines)) {
            if (jmp_line_cnt == smp_every_num_lines) {
                jmp_line_cnt = 0;
            }
            continue;
        } else if(smp_every_num_lines == 1) {    
            jmp_line_cnt = 0;
        }

        des_index = i * G2D_WIDTH * BYTES_PER_PIXEL;
        for (uint32_t j = 0; j < G2D_WIDTH * BYTES_PER_PIXEL; j++) {         
            if (j < pixel_index_off) {              
                continue;
            } else {                                
                jmp_pixel_cnt++;
            }

            if ((smp_every_num_pixels != BYTES_PER_PIXEL)          
             && (jmp_pixel_cnt > BYTES_PER_PIXEL)
             && (jmp_pixel_cnt <= (smp_every_num_pixels + BYTES_PER_PIXEL))) {
                if (jmp_pixel_cnt == (smp_every_num_pixels + BYTES_PER_PIXEL)) {
                    jmp_pixel_cnt = 0;
                }
                continue;
            } else if (smp_every_num_pixels == BYTES_PER_PIXEL) {
                jmp_pixel_cnt = 0;
            }

            src_index = i * G2D_WIDTH * BYTES_PER_PIXEL + j;
            
            if (src_buffer_8[src_index] != dst_buffer_8[des_index]) {
                printf("src_index :%x, des_index: %x, src_buffer_8:%x, dst_buffer :%x\r\n", src_index, des_index, src_buffer_8[src_index], dst_buffer_8[des_index]);
                state0 = 0;
                break;
            }
            des_index++;
        }
    }

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while(1);
}
