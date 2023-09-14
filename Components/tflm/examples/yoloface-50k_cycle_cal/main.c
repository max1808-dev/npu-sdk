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
#include <nmsis_bench.h>
// #include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "dcmi.h"
#include "disp.h"
#include "g2d.h"
#include "ov5640.h"
#include "rgb888_input_pic_data.h"

extern int yoloface_detect(uint8_t origin_imagedata[272][480][3]);
extern void yoloface_setup(void);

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
BENCH_DECLARE_VAR();
int main(void) 
{
    BENCH_INIT();
    
    yoloface_setup();
    printf("Start yoloface detect!\r\n");
    BENCH_START(yoloface_detect);
    yoloface_detect(gImage_hg_480_272_rgb888);
    BENCH_END(yoloface_detect);

    printf("Start draw rectangle!\r\n");
    BENCH_START(Draw_Rectangle);
    Draw_Rectangle(91, 223, 186, 301, RED, 0); ;
    BENCH_END(Draw_Rectangle);
    return 0;
}
