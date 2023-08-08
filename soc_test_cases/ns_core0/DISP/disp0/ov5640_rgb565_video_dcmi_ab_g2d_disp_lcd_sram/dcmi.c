
#include "dcmi.h"
#include "config.h"

DCMI_HandleTypeDef  DCMI_Handler;                           //DCMI句柄
uint8_t dcmi_data[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));
uint8_t dcmi_data_b_ch[REAL_SHOW_BUFFER_RGB565] __attribute__((section(".pic_data_array")));

void dcmi_config(uint32_t outputFrame)
{   
    debug("DCMI config start! \r\n");

    REG32(DCMI0_BASE + 0x08) |= (DCMI_CTL_CAP_ENABLE 
                               | DCMI_CTL_TO565888_ENABLE    // input RGB565
                               //| DCMI_CTL_TO422888_ENABLE    // input YUV422 
                               | DCMI_CTL_SNAP_ENABLE 
                               | DCMI_CTL_CKS_RISING_EDGE_ACTIVE 
                               | DCMI_CTL_FR_ALL_FRAME
                               //| DCMI_CTL_ALTERNATE_4_FRAME 
                               | DCMI_CTL_DCMIF_CAP_8BITS    // RGB565、YUV422、JPEG、RAW
                               //| DCMI_EXTEND_DATA_10BIT    // RAW support 8- 10- 12- 14- 16-bit
                               //| DCMI_CTL_RAWM_ENABLE 
                               //| DCMI_JPEG_ENABLE
                               | DCMI_CTL_DSEN_ENABLE
                               //| DCMI_DSR_Y_ALTERNATE_2_LINE
                               //| DCMI_DSR_X_ALTERNATE_2_LINE 
                               | DCMI_CTL_CAMCLKEN_ENABLE 
                               | DCMI_CTL_FMT565_GBRG
                               //| DCMI_YUV422_YUYV 
                               | DCMI_CTL_WDEN_ENABLE);
    REG32(DCMI0_BASE + 0x08) &= ~DCMI_CTL_CAP_ENABLE;

    REG32(DCMI0_BASE + 0x08) &= ~DCMI_CTL_SNAP_ENABLE;

    REG32(DCMI0_BASE + 0X08) &= ~DCMI_CTL_WDEN_ENABLE;

    REG32(DCMI0_BASE + 0X08) &= ~DCMI_CTL_JM_ENABLE;
    debug("CTL: 0x%x\r\n",REG32(DCMI0_BASE + 0x08));

    //bit1 FIFO overflow interrupt, bit4, Vs synchronization interrupt
    REG32(DCMI0_BASE + 0X10) |= 0x12;    //0x3f  0x06   0x12

    if (outputFrame == DCMI_GET_RGB565_FRM) {
        // RGB565 output enable
        REG32(DCMI0_BASE + 0x30) |= DCMI_OUT_CTL_RGB565EN_ENABLE;
        REG32(DCMI0_BASE + 0x30) |= DCMI_OUT_CTL_RGB565ABEN_ENABLE;
        // RGB565 output addr
        REG32(DCMI0_BASE + 0x7c) = ADDR32(dcmi_data);
        REG32(DCMI0_BASE + 0x80) = ADDR32(dcmi_data_b_ch);
    } else if (outputFrame == DCMI_GET_ARGB8888_FRM) {
        REG32(DCMI0_BASE + 0x30) |= DCMI_OUT_CTL_RGB888EN_ENABLE;
        // RGB888 output addr  
        REG32(DCMI0_BASE + 0x74) = ADDR32(dcmi_data);
    } else {
        ;
    }

    REG32(DCMI0_BASE + 0x8c) = 0xffffffff;
    // REG32(DCMI0_BASE + 0x98) = 2;

    debug("DCMI config over! \r\n");  
}

