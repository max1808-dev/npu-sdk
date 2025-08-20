#include <stdio.h>
#include "g2d_ctest.h"
#include "disp_ctest.h"

#define FORE_SRC_FORM       G2D_FPCTL_FPF_RGB565

#define FORE_ALPHA_MODE     G2D_FPCTL_FAVCA_REPLACE_ALPHA

#define DES_COLOR_FORM      G2D_DPCTL_DPF_ARGB8888
#define DES_BUFFER          G2D_ARGB8888_OUT_BUFFER

extern uint8_t lut_buffer_8[DISP_LUT_BUFFER];
uint8_t src_buffer_8[G2D_BUFFER] = {0x12,0x23,0x56,0x78,0x89,0x91,0x12,0x34,0x45,0x56,0x67,0x78,0x89,0x91,0x34,0x45,
                                    0x13,0x24,0x57,0x79,0x8a,0x92,0x13,0x35,0x46,0x57,0x68,0x79,0x90,0x92,0x35,0x46,
                                    0x14,0x25,0x58,0x7a,0x8b,0x93,0x14,0x36,0x47,0x58,0x69,0x80,0x91,0x93,0x36,0x47,
                                    0x15,0x26,0x59,0x7b,0x8c,0x94,0x15,0x37,0x48,0x59,0x70,0x81,0x92,0x94,0x37,0x48,
                                    0x16,0x27,0x5a,0x7c,0x8d,0x95,0x16,0x38,0x49,0x5a,0x71,0x82,0x93,0x95,0x38,0x49,
                                    0x17,0x28,0x5b,0x7d,0x8e,0x96,0x17,0x39,0x4a,0x5b,0x72,0x83,0x94,0x96,0x39,0x4a,
                                    0x18,0x29,0x5c,0x7e,0x8f,0x97,0x18,0x3a,0x4b,0x5c,0x73,0x84,0x95,0x97,0x3a,0x4b,
                                    0x19,0x2a,0x5d,0x7f,0x90,0x98,0x19,0x3b,0x4c,0x5d,0x74,0x85,0x96,0x98,0x3b,0x4c,
                                    0x1a,0x2b,0x5e,0x80,0x91,0x99,0x1a,0x3c,0x4d,0x5e,0x75,0x86,0x97,0x99,0x3c,0x4d,
                                    0x1b,0x2c,0x5f,0x81,0x92,0x9a,0x1b,0x3d,0x4e,0x5f,0x76,0x87,0x98,0x9a,0x3d,0x4e,
                                    0x1c,0x2d,0x60,0x82,0x93,0x9b,0x1c,0x3e,0x4f,0x60,0x77,0x88,0x99,0x9b,0x3e,0x4f,
                                    0x1d,0x2e,0x61,0x83,0x94,0x9c,0x1d,0x3f,0x50,0x61,0x78,0x89,0x9a,0x9c,0x3f,0x50,
                                    0x1e,0x2f,0x62,0x84,0x95,0x9d,0x1e,0x40,0x51,0x62,0x79,0x8a,0x9b,0x9d,0x40,0x51,
                                    0x1f,0x30,0x63,0x85,0x96,0x9e,0x1f,0x41,0x52,0x63,0x7a,0x8b,0x9c,0x9e,0x41,0x52,
                                    0x20,0x31,0x64,0x86,0x97,0x9f,0x20,0x42,0x53,0x64,0x7b,0x8c,0x9d,0x9f,0x42,0x53,
                                    0x21,0x32,0x65,0x87,0x98,0xa0,0x21,0x43,0x54,0x65,0x7c,0x8d,0x9e,0xa0,0x43,0x54,};

uint8_t dst_buffer_8[G2D_ARGB8888_OUT_BUFFER] = {0};
uint8_t dst_calc_buffer_8[G2D_ARGB8888_OUT_BUFFER] =  {0};

static void memory_init(void)
{
    for (int i = 0; i<G2D_ARGB8888_OUT_BUFFER; i++) {
        REG8(CAL_ADDR(G2D_IN_BUF_ACC_ADDR_BASE + i)) = src_buffer_8[i];
    }
}

void pixel_extend(uint32_t source_mode, uint32_t width, uint32_t height, uint32_t alpha_mode, uint32_t g2d_ground)
{
    uint32_t output_byte_num = 0;
    uint32_t gap_byte_num = 0;
    uint32_t pre_alpha = 0;
    uint32_t pre_red = 0;
    uint32_t pre_green = 0;
    uint32_t pre_blue = 0;

    output_byte_num = width * height * 4;

    if (g2d_ground == G2D_FORE) {
        pre_alpha = FORE_PRE_ALPHA;
        pre_red = FORE_PRE_RED;
        pre_green = FORE_PRE_GREEN;
        pre_blue = FORE_PRE_BLUE;
    } else if(g2d_ground == G2D_BACK) {
        pre_alpha = BACK_PRE_ALPHA;
        pre_red = BACK_PRE_RED;
        pre_green = BACK_PRE_GREEN;
        pre_blue = BACK_PRE_BLUE;
    } else {
        printf("para error!\r\n");
        return;
    }

    if ((source_mode == G2D_FPCTL_FPF_ARGB8888) || (source_mode == G2D_BPCTL_BPF_ARGB8888)) {
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = src_buffer_8[i];
            dst_calc_buffer_8[i + 1] = src_buffer_8[i + 1];
            dst_calc_buffer_8[i + 2] = src_buffer_8[i + 2];
            dst_calc_buffer_8[i + 3] = src_buffer_8[i + 3];
        }
        if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
            for (uint32_t i = 0;i < output_byte_num;i += 4) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            }
        } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
            for (uint32_t i = 0;i < output_byte_num;i += 4) {
                dst_calc_buffer_8[i + 3] = pre_alpha * src_buffer_8[i + 3] / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_RGB888) || (source_mode == G2D_BPCTL_BPF_RGB888)) {
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            gap_byte_num = (uint32_t)i / 4;
            dst_calc_buffer_8[i] = src_buffer_8[i - gap_byte_num];
            dst_calc_buffer_8[i + 1] = src_buffer_8[i - gap_byte_num + 1];
            dst_calc_buffer_8[i + 2] = src_buffer_8[i - gap_byte_num + 2];
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = ALPHA_DEFAULT_VAL;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * ALPHA_DEFAULT_VAL / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_RGB565) || (source_mode == G2D_BPCTL_BPF_RGB565)) {
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = RGB565_GET_B_BYTE(src_buffer_8[i / 2]);
            dst_calc_buffer_8[i + 1] = RGB565_GET_G_BYTE(src_buffer_8[i / 2],src_buffer_8[i / 2 + 1]);
            dst_calc_buffer_8[i + 2] = RGB565_GET_R_BYTE(src_buffer_8[i / 2 + 1]);
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = ALPHA_DEFAULT_VAL;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * ALPHA_DEFAULT_VAL / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_ARGB1555) || (source_mode == G2D_BPCTL_BPF_ARGB1555)) {
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = ARGB1555_GET_B_BYTE(src_buffer_8[i / 2]);
            dst_calc_buffer_8[i + 1] = ARGB1555_GET_G_BYTE(src_buffer_8[i / 2],src_buffer_8[i / 2 + 1]);
            dst_calc_buffer_8[i + 2] = ARGB1555_GET_R_BYTE(src_buffer_8[i / 2 + 1]);
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = ARGB1555_GET_A_BYTE(src_buffer_8[i / 2 + 1]);
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * ARGB1555_GET_A_BYTE(src_buffer_8[i / 2 + 1]) / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_ARGB4444) || (source_mode == G2D_BPCTL_BPF_ARGB4444)) {
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = ARGB4444_GET_B_BYTE(src_buffer_8[i / 2]);
            dst_calc_buffer_8[i + 1] = ARGB4444_GET_G_BYTE(src_buffer_8[i / 2]);
            dst_calc_buffer_8[i + 2] = ARGB4444_GET_R_BYTE(src_buffer_8[i / 2 + 1]);
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = ARGB4444_GET_A_BYTE(src_buffer_8[i / 2 + 1]);
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * ARGB4444_GET_A_BYTE(src_buffer_8[i / 2 + 1]) / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_L8) || (source_mode == G2D_BPCTL_BPF_L8)) {                        
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = lut_buffer_8[src_buffer_8[i / 4] * 4];
            dst_calc_buffer_8[i + 1] = lut_buffer_8[src_buffer_8[i / 4] * 4 + 1];
            dst_calc_buffer_8[i + 2] = lut_buffer_8[src_buffer_8[i / 4] * 4 + 2];
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = lut_buffer_8[src_buffer_8[i / 4] * 4 + 3];
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * lut_buffer_8[src_buffer_8[i / 4] * 4 + 3] / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_AL44) || (source_mode == G2D_BPCTL_BPF_AL44)) {                    
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = lut_buffer_8[AL44_GET_L_BYTE(src_buffer_8[i / 4]) * 4];
            dst_calc_buffer_8[i + 1] = lut_buffer_8[AL44_GET_L_BYTE(src_buffer_8[i / 4]) * 4 + 1];
            dst_calc_buffer_8[i + 2] = lut_buffer_8[AL44_GET_L_BYTE(src_buffer_8[i / 4]) * 4 + 2];
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = AL44_GET_A_BYTE(src_buffer_8[i / 4]);
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * AL44_GET_A_BYTE(src_buffer_8[i / 4]) / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_AL88) || (source_mode == G2D_BPCTL_BPF_AL88)) {                    
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = lut_buffer_8[src_buffer_8[i / 2] * 4];
            dst_calc_buffer_8[i + 1] = lut_buffer_8[src_buffer_8[i / 2] * 4 + 1];
            dst_calc_buffer_8[i + 2] = lut_buffer_8[src_buffer_8[i / 2] * 4 + 2];
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = src_buffer_8[i / 2 + 1];
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * src_buffer_8[i / 2 + 1] / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_L4) || (source_mode == G2D_BPCTL_BPF_L4)) {                        
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            if (i % 8 == 0) {
                dst_calc_buffer_8[i] = lut_buffer_8[L4_GET_L_BYTE(src_buffer_8[i / 8]) * 4];                   
                dst_calc_buffer_8[i + 1] = lut_buffer_8[L4_GET_L_BYTE(src_buffer_8[i / 8]) * 4 + 1];
                dst_calc_buffer_8[i + 2] = lut_buffer_8[L4_GET_L_BYTE(src_buffer_8[i / 8]) * 4 + 2];
                dst_calc_buffer_8[i + 3] = lut_buffer_8[L4_GET_L_BYTE(src_buffer_8[i / 8]) * 4 + 3];
            } else {
                dst_calc_buffer_8[i] = lut_buffer_8[L4_GET_H_BYTE(src_buffer_8[i / 8]) * 4];                   
                dst_calc_buffer_8[i + 1] = lut_buffer_8[L4_GET_H_BYTE(src_buffer_8[i / 8]) * 4 + 1];
                dst_calc_buffer_8[i + 2] = lut_buffer_8[L4_GET_H_BYTE(src_buffer_8[i / 8]) * 4 + 2];
                dst_calc_buffer_8[i + 3] = lut_buffer_8[L4_GET_H_BYTE(src_buffer_8[i / 8]) * 4 + 3];
            }
        }
        if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
            for (uint32_t i = 0;i < output_byte_num;i += 4) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            }
        } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
            for (uint32_t i = 0;i < output_byte_num;i += 4) {
                if (i % 8 == 0) {
                    dst_calc_buffer_8[i + 3] = pre_alpha * lut_buffer_8[L4_GET_L_BYTE(src_buffer_8[i / 8]) * 4 + 3] / 255;
                } else {
                    dst_calc_buffer_8[i + 3] = pre_alpha * lut_buffer_8[L4_GET_H_BYTE(src_buffer_8[i / 8]) * 4 + 3] / 255;
                }
            }
        }
    } else if((source_mode == G2D_FPCTL_FPF_A8) || (source_mode == G2D_BPCTL_BPF_A8)) {
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = pre_blue;
            dst_calc_buffer_8[i + 1] = pre_green;
            dst_calc_buffer_8[i + 2] = pre_red;
            if (alpha_mode == G2D_FPCTL_FAVCA_NO_MODIF_ALPHA) {
                dst_calc_buffer_8[i + 3] = src_buffer_8[i / 4];
            } else if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
                dst_calc_buffer_8[i + 3] = pre_alpha * src_buffer_8[i / 4] / 255;
            }
        }
    } else if ((source_mode == G2D_FPCTL_FPF_A4) || (source_mode == G2D_BPCTL_BPF_A4)) {
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            if (i % 8 == 0) {
                dst_calc_buffer_8[i] = pre_blue;
                dst_calc_buffer_8[i + 1] = pre_green;
                dst_calc_buffer_8[i + 2] = pre_red;
                dst_calc_buffer_8[i + 3] = A4_GET_L_BYTE(src_buffer_8[i / 8]);
            } else {
                dst_calc_buffer_8[i] = pre_blue;
                dst_calc_buffer_8[i + 1] = pre_green;
                dst_calc_buffer_8[i + 2] = pre_red;
                dst_calc_buffer_8[i + 3] = A4_GET_H_BYTE(src_buffer_8[i / 8]);
            }
        }
        if (alpha_mode == G2D_FPCTL_FAVCA_REPLACE_ALPHA) {
            for (uint32_t i = 0;i < output_byte_num;i += 4) {
                dst_calc_buffer_8[i + 3] = pre_alpha;
            }
        } else if (alpha_mode == G2D_FPCTL_FAVCA_COMBINE_ALPHA) {
            for (uint32_t i = 0;i < output_byte_num;i += 4) {
                if (i % 8 == 0) {
                    dst_calc_buffer_8[i + 3] = pre_alpha * A4_GET_L_BYTE(src_buffer_8[i / 8]) / 255;
                } else {
                    dst_calc_buffer_8[i + 3] = pre_alpha * A4_GET_H_BYTE(src_buffer_8[i / 8]) / 255;
                }
            }
        }
    } else {
       printf("source_mode error!\r\n");
    }
}

void pixel_compress(uint32_t destination_mode, uint32_t width, uint32_t height)
{
    uint32_t drop_alpha_byte_num = 0;
    uint32_t alpha_byte_num = 0;
    uint32_t output_byte_num = 0;
    uint32_t gap_byte_num = 0;
    uint8_t tmp_RGBBuffer[G2D_ARGB8888_OUT_BUFFER] = {0};
    uint8_t tmp_AlphaBuffer[G2D_ALPHA_BUFFER] = {0};

    alpha_byte_num = width * height;
    for (uint32_t i = 0;i < alpha_byte_num;i++) {
        tmp_AlphaBuffer[i] = dst_calc_buffer_8[i * 4 + 3];
    }

    drop_alpha_byte_num = width * height * 3;
    for (uint32_t i = 0;i < drop_alpha_byte_num;i += 3) {
        gap_byte_num = i / 3;
        tmp_RGBBuffer[i] = dst_calc_buffer_8[i + gap_byte_num];
        tmp_RGBBuffer[i + 1] = dst_calc_buffer_8[i + gap_byte_num + 1];
        tmp_RGBBuffer[i + 2] = dst_calc_buffer_8[i + gap_byte_num + 2];
    }

    if (destination_mode == G2D_DPCTL_DPF_RGB888) {
       output_byte_num =  width * height * 3;
       for (uint32_t i = 0;i < output_byte_num;i++) {
           dst_calc_buffer_8[i] = tmp_RGBBuffer[i];
       }
    } else if (destination_mode == G2D_DPCTL_DPF_RGB565) {
        output_byte_num =  width * height * 2;
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
           gap_byte_num = i / 2;
           dst_calc_buffer_8[i] = RGB565_DROP_L_BYTE(tmp_RGBBuffer[i + gap_byte_num], tmp_RGBBuffer[i + gap_byte_num + 1]);
           dst_calc_buffer_8[i + 1] = RGB565_DROP_H_BYTE(tmp_RGBBuffer[i + gap_byte_num + 1], tmp_RGBBuffer[i + gap_byte_num + 2]);
        }
    } else if (destination_mode == G2D_DPCTL_DPF_ARGB1555) {
        output_byte_num =  width * height * 2;
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
           gap_byte_num = i / 2;
           dst_calc_buffer_8[i] = ARGB1555_DROP_L_BYTE(tmp_RGBBuffer[i + gap_byte_num], tmp_RGBBuffer[i + gap_byte_num + 1]);
           dst_calc_buffer_8[i + 1] = ARGB1555_DROP_H_BYTE(tmp_RGBBuffer[i + gap_byte_num + 1], tmp_RGBBuffer[i + gap_byte_num + 2], tmp_AlphaBuffer[i / 2]);
        }
    } else if (destination_mode == G2D_DPCTL_DPF_ARGB4444) {
        output_byte_num =  width * height * 2;
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
           gap_byte_num = i / 2;
           dst_calc_buffer_8[i] = ARGB4444_DROP_L_BYTE(tmp_RGBBuffer[i + gap_byte_num], tmp_RGBBuffer[i + gap_byte_num + 1]);
           dst_calc_buffer_8[i + 1] = ARGB4444_DROP_H_BYTE(tmp_RGBBuffer[i + gap_byte_num + 2], tmp_AlphaBuffer[i / 2]);
        }
    }
}

void g2d_init(void)
{
    G2D_HandleTypeDef hg2d = {0};
    
    G2D_LayerCfgTypeDef g2dLayerCfg = {0};
    
    uint32_t fore_src_mode = FORE_SRC_FORM;
    uint32_t fore_alpha_mode = FORE_ALPHA_MODE;
    uint32_t des_color_mode = DES_COLOR_FORM;
    uint32_t width = G2D_WIDTH;
    uint32_t height = G2D_HEIGHT;
    uint32_t i = 0;
    uint8_t state0 = 1;

    memory_init();

    pixel_extend(fore_src_mode, width, height, fore_alpha_mode, G2D_FORE);
    if(des_color_mode != G2D_DPCTL_DPF_ARGB8888) {
        pixel_compress(des_color_mode, width, height);
    }

    hg2d.Instance = G2D0;
    /* Memory-to memory mode of pixel format conversion */
    hg2d.Init.Mode = G2D_CTL_PFCM_M2M_PFC;
    /* define the color format of the output image: default is ARGB8888 */
    hg2d.Init.ColorMode = des_color_mode;
    /* Line offset used for the output: default is none offset */
    hg2d.Init.OutputOffset = 0;

    while(__HAL_G2D_GET_IT_SOURCE(&hg2d, G2D_CTL_TEN_ENABLE) || (hg2d.Instance->FPCTL & G2D_FPCTL_FLLEN) || (hg2d.Instance->BPCTL & G2D_BPCTL_BLLEN)) {}
#ifndef CFG_SIMULATION
    printf("G2D transfer start!\r\n");
#endif
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_LLFIFC);

    G2D_Init(&hg2d);
    
    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_FORE].InputAlpha = G2D_FPCTL_FPDAV(FORE_PRE_ALPHA) | FORE_PRE_BLUE | (FORE_PRE_GREEN << 8) | (FORE_PRE_RED << 16);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_FORE].AlphaMode = fore_alpha_mode;
    /* Line offset */
    hg2d.LayerCfg[G2D_FORE].InputOffset = 0;
    /* define the color format of the foreground image */
    hg2d.LayerCfg[G2D_FORE].InputColorMode = fore_src_mode;
    
    G2D_ConfigLayer(&hg2d, G2D_FORE);
    G2D_SetLineMark(&hg2d, 3);
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_FTFIE_ENABLE);
    G2D_Start(&hg2d, (uint32_t)(CAL_ADDR(G2D_IN_BUF_ACC_ADDR_BASE)), (uint32_t)(CAL_ADDR(G2D_OUT_BUF_ACC_ADDR_BASE)), G2D_WIDTH, G2D_HEIGHT);

    while(__HAL_G2D_GET_FLAG(&hg2d, G2D_INTF_FTFIF) == RESET) {}

    __HAL_G2D_CLEAR_FLAG(&hg2d,G2D_INTC_TLMIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d,G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d,G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d,G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d,G2D_INTC_FTFIFC);

    for (i = 0;i < DES_BUFFER;i++) {
        if(dst_calc_buffer_8[i] != ((uint8_t*)(CAL_ADDR(G2D_OUT_BUF_ACC_ADDR_BASE)))[i]) {
            state0 = 0;
            break;
        }
    }

    if (state0 == 0) {
        simulation_fail();
        while(1);
    } 
}
