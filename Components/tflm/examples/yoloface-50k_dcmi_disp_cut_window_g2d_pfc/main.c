/* Copyright 2023 The TensorFlow Authors. All Rights Reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/

#include <math.h>
// #include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "dcmi.h"
#include "disp.h"
#include "g2d.h"
#include "ov5640.h"

extern int yoloface_detect(uint8_t origin_imagedata[272][480][3]);
extern void yoloface_setup(void);

extern uint8_t layer_top_draw[REAL_SHOW_BUFFER_RGB565];

#define BTN_2_KEY   LGPIO_ReadInputDataBit(LGPIO0, LGPIO_PinSource2) 
#define BTN_3_KEY   LGPIO_ReadInputDataBit(LGPIO0, LGPIO_PinSource3) 

//按键处理函数
//返回按键值
//mode:0,不支持连续按;1,支持连续按;
//0，没有任何按键按下
//1，BTN2按下
//2，BTN3按下
uint8_t KEY_Scan(uint8_t mode)
{	 
	static uint8_t key_up = 1;  // 按键按松开标志
	if (mode) {                 // 支持连按	
        key_up = 1;  
    }           	  
	if (key_up && ((BTN_2_KEY == 0) || (BTN_3_KEY == 0))) {
		delay_1ms(10);//去抖动 
		key_up = 0;
		if (BTN_2_KEY == 0) {
            printf("Btn2\r\n");
            return 1;
        } else if (BTN_3_KEY == 0) {
            printf("Btn3\r\n");
            return 2;
        } else {
            printf("No Btn\r\n");
        }
	} else if ((BTN_2_KEY != 0) && (BTN_3_KEY != 0)) {
        key_up = 1;
    } 	    
 	return 0;// 无按键按下
}
int main(void) 
{
    // before configure INT
    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;
    DCMI0->CTL &= ~DCMI_CTL_DCMIEN_ENABLE;

    ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                     ECLIC_LEVEL_TRIGGER, 1, 3,
                                     DCMI0_IRQHandler);
    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP0_IRQHandler);
    /* Input */
    LGPIO0->PAD_GRP0_IEN |= (LGPIO_PinSource2 | LGPIO_PinSource3);

    yoloface_setup();
    dcmi_config();
    g2d_config(G2D_FPCTL_FPF_RGB565, G2D_DPCTL_DPF_RGB888);
    disp_config();
    ov5640_config();
    // uint8_t dig_zoom = 2;
    // uint16_t xoffset = 16 + (2592 - 2592/dig_zoom)/2;
    // uint16_t yoffset = 4 + (1944 - 1944/dig_zoom)/2;
    uint16_t xoffset = 16;
    uint16_t yoffset = 4;
    printf("xoffset: %d, yoffset: %d\r\n", xoffset, yoffset);
    OV5640_OutSize_Set(xoffset, yoffset, WIDTH, HEIGHT);
    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    __enable_irq();
    while (1) {
        uint8_t keynum = KEY_Scan(0);
        if (keynum == 1) {
            if (switch_flg == 1) {
                G2D_Start(&hg2d, (uint32_t )(dcmi_data), (uint32_t )(yolo_face_data), WIDTH, HEIGHT);
            } else if (switch_flg == 2) {
                G2D_Start(&hg2d, (uint32_t )(dcmi_data_b_ch), (uint32_t )(yolo_face_data), WIDTH, HEIGHT);
            } 
            while (G2D_GetITStatus(&hg2d, G2D_INTF_FTFIF) == RESET);
            printf("Start yoloface detect!\r\n");
            yoloface_detect(yolo_face_data);
        } else if (keynum == 2) {
            OV5640_Auto_Single_Focus();
        }
        // delay_1ms(500);
        if (switch_flg == 1) {
            G2D_Start(&hg2d, (uint32_t )(dcmi_data), (uint32_t )(yolo_face_data), WIDTH, HEIGHT);
        } else if (switch_flg == 2) {
            G2D_Start(&hg2d, (uint32_t )(dcmi_data_b_ch), (uint32_t )(yolo_face_data), WIDTH, HEIGHT);
        } 
        while (G2D_GetITStatus(&hg2d, G2D_INTF_FTFIF) == RESET);
        // printf("Start yoloface detect!\r\n"); 
        yoloface_detect(yolo_face_data);

        // if (switch_flg == 1) {
        //     yoloface_detect(dcmi_data);
        // } else if (switch_flg == 2) {
        //     yoloface_detect(dcmi_data_b_ch);
        // } 
    }
    return 0;
}
