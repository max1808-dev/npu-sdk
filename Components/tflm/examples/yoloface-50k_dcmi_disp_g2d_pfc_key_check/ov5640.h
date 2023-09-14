#ifndef _OV5640_H
#define _OV5640_H

#include <stdio.h>
#include "ns_sdk_hal.h"

//OV5640相关寄存器定义
#define OV5640_SCCB_ADDR       (0x3c)
//OV5640_SCCB_ADDR

#define OV5640_CHIPIDH         0X300A      //OV5640芯片ID高字节
#define OV5640_CHIPIDL         0X300B      //OV5640芯片ID低字节
#define OV5640_ID              0X5640      //OV5640的芯片ID

#define SOC_CLK                (50000000)
#define I2C0_SPEED             (100000)

void OV5640_AddrInit(void);
void OV5640_ByteWrite(uint16_t buffer,uint8_t data);
void OV5640_ByteRead(uint8_t* p_buffer);
uint8_t OV5640_Read_Reg(uint16_t reg);
uint32_t OV5640_ReadChipID(void);
uint32_t OV5640_BasicInit(void);
void OV5640_RGB565_Mode(void);
uint8_t OV5640_Focus_Init(void);
void OV5640_Light_Mode(uint8_t mode);
void OV5640_Color_Saturation(uint8_t sat);
void OV5640_Brightness(uint8_t bright);
void OV5640_Contrast(uint8_t contrast);
void OV5640_Sharpness(uint8_t sharp);
uint8_t OV5640_Focus_Constant(void);
void OV5640_JPEG_Mode(void);
uint8_t OV5640_Auto_Focus(void);
uint32_t OV5640_get_sysclk(uint32_t in_clk);
void loop_ms_init(uint32_t num);
void OV5640_Flash_Ctrl(uint8_t sw);
void OV5640_Test_Pattern(uint8_t mode);
uint8_t OV5640_Write_Reg(uint16_t reg,uint8_t data);

extern uint8_t OV5640_OutSize_Set(uint16_t offx,uint16_t offy,uint16_t width,uint16_t height);
extern void ov5640_config(void);
extern void ov5640_output_disable(void);
extern void ov5640_output_enable(void);

#endif
