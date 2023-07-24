#include <stdio.h>
#include "g2d_algo.h"

extern uint8_t src_buffer_8[G2D_BUFFER];
extern uint8_t lut_buffer_8[G2D_LUT_BUFFER];
extern uint8_t dst_calc_buffer_8[G2D_ARGB8888_OUT_BUFFER];
extern uint8_t dst_fore_calc_buffer_8[G2D_ARGB8888_OUT_BUFFER];
extern uint8_t dst_back_calc_buffer_8[G2D_ARGB8888_OUT_BUFFER];

void pixel_order_change(uint32_t des_mode, uint32_t width, uint32_t height)
{
    uint32_t output_byte_num = 0;
    uint8_t tmp_Buffer[G2D_ARGB8888_OUT_BUFFER] = {0};

    for (int i = 0 ; i < G2D_ARGB8888_OUT_BUFFER; i++) {
        tmp_Buffer[i] = dst_calc_buffer_8[i];
    }

    if (des_mode == G2D_DPCTL_DPF_ARGB8888) {
        output_byte_num = width * height * 4;
        printf("des_mode : G2D_ARGB8888\r\n");
        for (uint32_t i = 0;i < output_byte_num;i += 4) {
            dst_calc_buffer_8[i] = tmp_Buffer[i + 2];
            dst_calc_buffer_8[i + 1] = tmp_Buffer[i + 1];
            dst_calc_buffer_8[i + 2] = tmp_Buffer[i];
            dst_calc_buffer_8[i + 3] = tmp_Buffer[i + 3];
        }
    } else if (des_mode == G2D_DPCTL_DPF_RGB888) {
        output_byte_num = width * height * 3;
        printf("des_mode : G2D_RGB888\r\n");
        for (uint32_t i = 0;i < output_byte_num;i += 3) {
            dst_calc_buffer_8[i] = tmp_Buffer[i + 2];
            dst_calc_buffer_8[i + 1] = tmp_Buffer[i + 1];
            dst_calc_buffer_8[i + 2] = tmp_Buffer[i ];
        }
    } else if (des_mode == G2D_DPCTL_DPF_RGB565) {
        output_byte_num = width * height * 2;
        printf("des_mode : G2D_RGB565\r\n");
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
            dst_calc_buffer_8[i] = ORDER565_GET_L_BYTE(tmp_Buffer[i], tmp_Buffer[i + 1]);
            dst_calc_buffer_8[i + 1] = ORDER565_GET_H_BYTE(tmp_Buffer[i], tmp_Buffer[i + 1]);
        }
    } else if (des_mode == G2D_DPCTL_DPF_ARGB1555) {
        output_byte_num = width * height * 2;
        printf("des_mode : G2D_ARGB1555\r\n");
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
            dst_calc_buffer_8[i] = ORDER1555_GET_L_BYTE(tmp_Buffer[i], tmp_Buffer[i + 1]);
            dst_calc_buffer_8[i + 1] = ORDER1555_GET_H_BYTE(tmp_Buffer[i], tmp_Buffer[i + 1]);
        }
    } else if (des_mode == G2D_DPCTL_DPF_ARGB4444) {
        output_byte_num = width * height * 2;
        printf("des_mode : G2D_ARGB4444\r\n");
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
            dst_calc_buffer_8[i] = ORDER4444_GET_L_BYTE(tmp_Buffer[i], tmp_Buffer[i + 1]);
            dst_calc_buffer_8[i + 1] = ORDER4444_GET_H_BYTE(tmp_Buffer[i], tmp_Buffer[i + 1]);
        }
    } else {
       printf("des_mode error!\r\n");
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
        printf("Foreground pixel extend!\r\n");
        pre_alpha = FORE_PRE_ALPHA;
        pre_red = FORE_PRE_RED;
        pre_green = FORE_PRE_GREEN;
        pre_blue = FORE_PRE_BLUE;
    } else if(g2d_ground == G2D_BACK) {
        printf("Background pixel extend!\r\n");
        pre_alpha = BACK_PRE_ALPHA;
        pre_red = BACK_PRE_RED;
        pre_green = BACK_PRE_GREEN;
        pre_blue = BACK_PRE_BLUE;
    } else {
        printf("para error!\r\n");
        return;
    }

    if ((source_mode == G2D_FPCTL_FPF_ARGB8888) || (source_mode == G2D_BPCTL_BPF_ARGB8888)) {
        printf("source_mode : G2D_ARGB8888\r\n");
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
        printf("source_mode : G2D_RGB888\r\n");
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
        printf("source_mode : G2D_RGB565\r\n");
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
        printf("source_mode : G2D_ARGB1555\r\n");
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
        printf("source_mode : G2D_ARGB4444\r\n");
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
        printf("source_mode : G2D_L8\r\n");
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
        printf("source_mode : G2D_AL44\r\n");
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
        printf("source_mode : G2D_AL88\r\n");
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
        printf("source_mode : G2D_L4\r\n");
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
        printf("source_mode : G2D_A8\r\n");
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
        printf("source_mode : G2D_FP_A4\r\n");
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
       printf("destination_mode : G2D_DP_RGB888\r\n");
       output_byte_num =  width * height * 3;
       for (uint32_t i = 0;i < output_byte_num;i++) {
           dst_calc_buffer_8[i] = tmp_RGBBuffer[i];
       }
    } else if (destination_mode == G2D_DPCTL_DPF_RGB565) {
        printf("destination_mode : G2D_DP_RGB565\r\n");
        output_byte_num =  width * height * 2;
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
           gap_byte_num = i / 2;
           dst_calc_buffer_8[i] = RGB565_DROP_L_BYTE(tmp_RGBBuffer[i + gap_byte_num], tmp_RGBBuffer[i + gap_byte_num + 1]);
           dst_calc_buffer_8[i + 1] = RGB565_DROP_H_BYTE(tmp_RGBBuffer[i + gap_byte_num + 1], tmp_RGBBuffer[i + gap_byte_num + 2]);
        }
    } else if (destination_mode == G2D_DPCTL_DPF_ARGB1555) {
        printf("destination_mode : G2D_DP_ARGB1555\r\n");
        output_byte_num =  width * height * 2;
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
           gap_byte_num = i / 2;
           dst_calc_buffer_8[i] = ARGB1555_DROP_L_BYTE(tmp_RGBBuffer[i + gap_byte_num], tmp_RGBBuffer[i + gap_byte_num + 1]);
           dst_calc_buffer_8[i + 1] = ARGB1555_DROP_H_BYTE(tmp_RGBBuffer[i + gap_byte_num + 1], tmp_RGBBuffer[i + gap_byte_num + 2], tmp_AlphaBuffer[i / 2]);
        }
    } else if (destination_mode == G2D_DPCTL_DPF_ARGB4444) {
        printf("destination_mode : G2D_DP_ARGB4444\r\n");
        output_byte_num =  width * height * 2;
        for (uint32_t i = 0;i < output_byte_num;i += 2) {
           gap_byte_num = i / 2;
           dst_calc_buffer_8[i] = ARGB4444_DROP_L_BYTE(tmp_RGBBuffer[i + gap_byte_num], tmp_RGBBuffer[i + gap_byte_num + 1]);
           dst_calc_buffer_8[i + 1] = ARGB4444_DROP_H_BYTE(tmp_RGBBuffer[i + gap_byte_num + 2], tmp_AlphaBuffer[i / 2]);
        }
    }
}

void pixel_blend(uint32_t width, uint32_t height)
{
    uint32_t alpha_byte_num = 0;
    uint8_t tmp_ForeAlphaBuffer[G2D_ALPHA_BUFFER] = {0};
    uint8_t tmp_BackAlphaBuffer[G2D_ALPHA_BUFFER] = {0};

    alpha_byte_num = width * height;
    for (uint32_t i = 0;i < alpha_byte_num;i++) {
        tmp_ForeAlphaBuffer[i] = dst_fore_calc_buffer_8[i * 4 + 3];
        tmp_BackAlphaBuffer[i] = dst_back_calc_buffer_8[i * 4 + 3];
    }

    for (uint32_t i = 0;i < G2D_ARGB8888_OUT_BUFFER;i += 4) {
        dst_calc_buffer_8[i] = (tmp_BackAlphaBuffer[i / 4] * (255 - tmp_ForeAlphaBuffer[i / 4]) * dst_back_calc_buffer_8[i] + (255 * tmp_ForeAlphaBuffer[i / 4] * dst_fore_calc_buffer_8[i])) / (tmp_BackAlphaBuffer[i / 4] * (255 - tmp_ForeAlphaBuffer[i / 4]) + 255 * tmp_ForeAlphaBuffer[i / 4]);               
        dst_calc_buffer_8[i + 1] = (tmp_BackAlphaBuffer[i / 4] * (255 - tmp_ForeAlphaBuffer[i / 4]) * dst_back_calc_buffer_8[i + 1] + (255 * tmp_ForeAlphaBuffer[i / 4] * dst_fore_calc_buffer_8[i + 1])) / (tmp_BackAlphaBuffer[i / 4] * (255 - tmp_ForeAlphaBuffer[i / 4]) + 255 * tmp_ForeAlphaBuffer[i / 4]);   
        dst_calc_buffer_8[i + 2] = (tmp_BackAlphaBuffer[i / 4] * (255 - tmp_ForeAlphaBuffer[i / 4]) * dst_back_calc_buffer_8[i + 2] + (255 * tmp_ForeAlphaBuffer[i / 4] * dst_fore_calc_buffer_8[i + 2])) / (tmp_BackAlphaBuffer[i / 4] * (255 - tmp_ForeAlphaBuffer[i / 4]) + 255 * tmp_ForeAlphaBuffer[i / 4]);   
        dst_calc_buffer_8[i + 3] = ((tmp_ForeAlphaBuffer[i / 4] + tmp_BackAlphaBuffer[i / 4]) * 255 - (tmp_ForeAlphaBuffer[i / 4] * tmp_BackAlphaBuffer[i / 4])) / 255;     
    }
}
