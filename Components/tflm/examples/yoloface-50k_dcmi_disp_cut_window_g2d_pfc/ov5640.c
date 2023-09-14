#include "ns_i2c.h"
#include "ov5640.h"
#include "ns_lgpio.h"
#include "ov5640cfg.h"
#include "ov5640af.h"
#include "config.h"

#define OV5640_ADDR    0x3C

/**
  * \brief cofigure the I2C0 interfaces
  */
void I2C_Config(void)
{
    debug("I2C config start\r\n");
    I2C_InitTypeDef init = {0};
    init.duty = I2C_50_DUTY;
    init.clk = I2C0_SPEED;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    I2C_Init(I2C0, &init);
    debug("I2C config end\r\n");
}

void OV5640_ByteWrite_forRead(uint16_t buffer)
{
    uint32_t timeout = 0xFFFFFFFF;
    uint8_t regHigh;
    uint8_t regLow;

    regHigh = (buffer >> 8) & 0xff;
    regLow = buffer & 0xff;

  //  debug("byte write!\r\n");
    I2C_ACK(I2C0, DISABLE);
    I2C_Start(I2C0);

    if(I2C_Send_SlaveAddr(I2C0, OV5640_ADDR, I2C_DIR_WRITE, timeout) == -1) {
        debug("I2C_Send_SlaveAddr error!\r\n");
    }

    //I2C_Write(I2C0, write_address, timeout);                      //ov5640 do not have write_address
    if(I2C_Write(I2C0, regHigh, timeout) == -1) {
         debug("I2C_Write regHigh error!\r\n");
    }

    if(I2C_Write(I2C0, regLow, timeout) == -1) {
         debug("I2C_Write regLow error!\r\n");
    }
    // debug("byte write over!\r\n");
}


void OV5640_ByteWrite(uint16_t buffer,uint8_t data)
{
    uint32_t timeout = 0xFFFFFFFF;
    uint8_t regHigh;
    uint8_t regLow;

    regHigh = (buffer >> 8) & 0xff;
    regLow = buffer & 0xff;

    // debug("byte write!\r\n");
    I2C_ACK(I2C0, DISABLE);
    I2C_Start(I2C0);

    if(I2C_Send_SlaveAddr(I2C0, OV5640_ADDR, I2C_DIR_WRITE, timeout) == -1) {
        debug("I2C_Send_SlaveAddr error!\r\n");
    }

    // I2C_Write(I2C0, write_address, timeout);                      //ov5640 do not have write_address
    if(I2C_Write(I2C0, regHigh, timeout) == -1) {
         debug("I2C_Write regHigh error!\r\n");
    }

    if(I2C_Write(I2C0, regLow, timeout) == -1) {
         debug("I2C_Write regLow error!\r\n");
    }

    if(I2C_Write(I2C0, data, timeout) == -1) {
         debug("I2C_Write data error!\r\n");
    }

    // debug("byte write over!\r\n");
    // I2C_Stop(I2C0);
}

void OV5640_ByteRead(uint8_t* p_buffer)
{
    uint32_t timeout = 0xFFFFFFFF;
    I2C_ACK(I2C0, DISABLE);
    // debug("byte read!\r\n");

    // I2C_Start(I2C0);
    I2C_Restart(I2C0);
    if(I2C_Send_SlaveAddr(I2C0, OV5640_ADDR, I2C_DIR_READ, timeout) == -1) {
        debug("I2C_Send_SlaveAddr error!\r\n");
    }
    // I2C_ACK(I2C0, DISABLE); 
    // *p_buffer = I2C_Read(I2C0, timeout);
    I2C_Read(I2C0, p_buffer, timeout);
    if(*p_buffer == -1) {
        debug("I2C_Read error!\r\n");
    }
    // I2C_ACK(I2C0, DISABLE);
    debug("read data:0x%x\n", *p_buffer);
    I2C_Stop(I2C0);
   // debug("byte read over!\r\n");

}

uint8_t OV5640_Read_Reg(uint16_t reg)
{
    uint8_t val = 0;
    debug("read Addr:0x%x\r\n",reg);
    OV5640_ByteWrite_forRead(reg);
    OV5640_ByteRead(&val);
    return val;
}

uint8_t OV5640_Write_Reg(uint16_t reg,uint8_t data)
{
    uint8_t val = 0;
    OV5640_ByteWrite(reg,data);
    I2C_Stop(I2C0);
   // debug("byte write data over!\r\n");
    return val;
}

uint32_t OV5640_ReadChipID(void)
{
    uint16_t reg;

    reg = OV5640_Read_Reg(OV5640_CHIPIDH);  //read ChipID high 8bit,one read function
    reg <<= 8;
    reg |= OV5640_Read_Reg(OV5640_CHIPIDL); //read ChipID low 8bit,one read function
    if (reg != OV5640_ID) {
        debug("ID:0x%x\r\n",reg);
        return 1;
    } else {
        debug("OV5640_ReadChipID OK!\r\n");
    }
    return 0;
}

void ov5640_output_disable(void)
{
    OV5640_Write_Reg(0X3017,0);
    OV5640_Write_Reg(0X3018,0);    
}

void ov5640_output_enable(void)
{
    OV5640_Write_Reg(0X3017,0xff);
    OV5640_Write_Reg(0X3018,0xff);    
}

//闪光灯控制
//mode:0,关闭
//     1,打开 
void OV5640_Flash_Ctrl(uint8_t sw)
{
	OV5640_Write_Reg(0x3016,0X02);
	OV5640_Write_Reg(0x301C,0X02); 
	if(sw)OV5640_Write_Reg(0X3019,0X02); 
	else OV5640_Write_Reg(0X3019,0X00);
} 

//测试序列
//mode:0,关闭
//     1,彩条 
//     2,色块
void OV5640_Test_Pattern(uint8_t mode)
{
	if(mode==0)OV5640_Write_Reg(0X503D,0X00);
	else if(mode==1)OV5640_Write_Reg(0X503D,0X80);
	else if(mode==2)OV5640_Write_Reg(0X503D,0X82);
    OV5640_Write_Reg(0x4741,0x00);
}

uint32_t OV5640_BasicInit(void)
{
    debug("OV5640 configured....\n\r");

    I2C_Config();
    delay_1ms(10);

    LGPIO0->PAD_GRP0_IEN &= ~(LGPIO_PinSource0 | LGPIO_PinSource1);
    LGPIO_Mode(LGPIO0,LGPIO_PinSource0,PP);
    LGPIO_Mode(LGPIO0,LGPIO_PinSource1,PP);
    // OV5640 RST set 0 to reset
    LGPIO_WriteBit(LGPIO0,LGPIO_PinSource0,0);
    delay_1ms(40);
    // OV5640 PWDN set 1 to power on
    LGPIO_WriteBit(LGPIO0,LGPIO_PinSource1,0);
    delay_1ms(10);
    // OV5640 RST set 1 to terminate reset
    LGPIO_WriteBit(LGPIO0,LGPIO_PinSource0,1);
    delay_1ms(40);

    /* Confirm ChipID */
    if (OV5640_ReadChipID() == 1) {
        return 1;
    }

    OV5640_Write_Reg(0x3103,0x11);    // system clock from pad(cam_clk), bit[1]
    OV5640_Write_Reg(0x3008,0x82);    // soft reset

    delay_1ms(20);

    //initial OV5640, UXGA(1600*1200) 
    for (uint32_t i = 0; i < sizeof(ov5640_uxga_init_reg_tbl)/4; i++) {
	    OV5640_Write_Reg(ov5640_uxga_init_reg_tbl[i][0],ov5640_uxga_init_reg_tbl[i][1]);
    }

    //检查闪光灯是否正常
	OV5640_Flash_Ctrl(1);//打开闪光灯
	delay_1ms(50);
	OV5640_Flash_Ctrl(0);//关闭闪光灯

    //OV5640_DispNormal();
    //OV5640_DispPattern();
    OV5640_Test_Pattern(0);

   /* 
debug("read specified register!\r\n");
OV5640_Read_Reg(0x3804);
OV5640_Read_Reg(0x3805);

OV5640_Read_Reg(0x3806);

OV5640_Read_Reg(0x3807);
*/
    return 0;
}
//OV5640切换为RGB565模式
void OV5640_RGB565_Mode(void) 
{
    uint16_t i=0;
    //设置:RGB565输出
    for(i=0;i<(sizeof(ov5640_rgb565_reg_tbl)/4);i++)
    {
        OV5640_Write_Reg(ov5640_rgb565_reg_tbl[i][0],ov5640_rgb565_reg_tbl[i][1]); 
    } 
    //if(lcdltdc.pwidth!=0)OV5640_Write_Reg(0X3821,0X06);//RGB屏,水平镜像
	OV5640_Write_Reg(0X3821,0X06); // RGB屏,水平镜像
} 
//初始化自动对焦
//返回值:0,成功;1,失败.
uint8_t OV5640_Focus_Init(void)
{ 
    uint16_t i; 
    uint16_t addr=0x8000;
    uint8_t state=0x8F;
    OV5640_Write_Reg(0x3000, 0x20);            //reset MCU
    // download firmware for auto focus     
    for(i=0;i<sizeof(OV5640_AF_Config);i++)    //发送配置数组
    {
        OV5640_Write_Reg(addr,OV5640_AF_Config[i]);
        addr++;
    }  
    OV5640_Write_Reg(0x3022,0x00);
    OV5640_Write_Reg(0x3023,0x00);
    OV5640_Write_Reg(0x3024,0x00);
    OV5640_Write_Reg(0x3025,0x00);
    OV5640_Write_Reg(0x3026,0x00);
    OV5640_Write_Reg(0x3027,0x00);
    OV5640_Write_Reg(0x3028,0x00);
    OV5640_Write_Reg(0x3029,0x7f);
    OV5640_Write_Reg(0x3000,0x00); 
    i=0;
    do
    {
        state = OV5640_Read_Reg(0x3029); 
        // printf("AF, 0x3029 val: %x\r\n", state);   
        delay_1ms(5);
        i++;
        if(i>1000)return 1;
    }while(state!=0x70); 
    return 0;    
}  
// //OV5640切换为JPEG模式
// void OV5640_JPEG_Mode(void)
// {
//     uint16_t i=0;
//     //设置:输出JPEG数据
//     for(i=0;i<(sizeof(OV5640_jpeg_reg_tbl)/4);i++)
//     {
//         OV5640_Write_Reg(OV5640_jpeg_reg_tbl[i][0],OV5640_jpeg_reg_tbl[i][1]);
//     }
// }
//灯光模式参数表,支持5个模式
const static uint8_t OV5640_LIGHTMODE_TBL[6][7]=
{ 
    {0x04,0X00,0X04,0X00,0X04,0X00,0X00},//Auto,自动 
    {0x06,0X1C,0X04,0X00,0X04,0XF3,0X01},//Sunny,日光   Manual Day
    {0x04,0X10,0X04,0X00,0X08,0Xb6,0X01},//Manual A
    {0x05,0X48,0X04,0X00,0X07,0XCF,0X01},//Office,办公室  Manual cwf
    {0x06,0X48,0X04,0X00,0X04,0XD3,0X01},//Cloudy,阴天  Manual Cloudy 
    {0x04,0X10,0X04,0X00,0X08,0X40,0X01},//Home,室内
}; 
//白平衡设置
//0:自动
//1:日光sunny
//2:Manual A
//3,办公室office
//4,阴天cloudy
//5,家里home
//6,Advance AWB
//7,Simple AWB
void OV5640_Light_Mode(uint8_t mode)
{
    uint8_t i;
    OV5640_Write_Reg(0x3212, 0x03);    // start group 3
    if (mode < 6) {
        for (i = 0; i < 7; i++) {
            OV5640_Write_Reg(0x3400 + i, OV5640_LIGHTMODE_TBL[mode][i]);//设置饱和度
        }
    } else if (mode == 6) {
        OV5640_Write_Reg(0x3406, 0);
        OV5640_Write_Reg(0x5192, 0x04); 
        OV5640_Write_Reg(0x5191, 0xf8);
        OV5640_Write_Reg(0x5193, 0x70);
        OV5640_Write_Reg(0x5194, 0xf0);
        OV5640_Write_Reg(0x5195, 0xf0);
        OV5640_Write_Reg(0x518d, 0x3d);
        OV5640_Write_Reg(0x518f, 0x54);
        OV5640_Write_Reg(0x518e, 0x3d);
        OV5640_Write_Reg(0x5190, 0x54);
        OV5640_Write_Reg(0x518b, 0xa8);
        OV5640_Write_Reg(0x518c, 0xa8);
        OV5640_Write_Reg(0x5187, 0x18);
        OV5640_Write_Reg(0x5188, 0x18);
        OV5640_Write_Reg(0x5189, 0x6e);
        OV5640_Write_Reg(0x518a, 0x68);
        OV5640_Write_Reg(0x5186, 0x1c);
        OV5640_Write_Reg(0x5181, 0x50);
        OV5640_Write_Reg(0x5184, 0x25);
        OV5640_Write_Reg(0x5182, 0x11);
        OV5640_Write_Reg(0x5183, 0x14);
        OV5640_Write_Reg(0x5184, 0x25);
        OV5640_Write_Reg(0x5185, 0x24);
    } else if (mode == 7) {
        OV5640_Write_Reg(0x3406, 0x0);
        OV5640_Write_Reg(0x5183, 0x94);
        OV5640_Write_Reg(0x5191, 0xff);
        OV5640_Write_Reg(0x5192, 0x00);
    }
    OV5640_Write_Reg(0x3212, 0x13);    // end group 3
    OV5640_Write_Reg(0x3212, 0xa3);    // launch group 3
}
//色彩饱和度设置参数表,支持7个等级
const static uint8_t OV5640_SATURATION_TBL[7][6]=
{ 
    {0X0C,0x30,0X3D,0X3E,0X3D,0X01},//-3 
    {0X10,0x3D,0X4D,0X4E,0X4D,0X01},//-2    
    {0X15,0x52,0X66,0X68,0X66,0X02},//-1    
    {0X1A,0x66,0X80,0X82,0X80,0X02},//+0    
    {0X1F,0x7A,0X9A,0X9C,0X9A,0X02},//+1    
    {0X24,0x8F,0XB3,0XB6,0XB3,0X03},//+2
    {0X2B,0xAB,0XD6,0XDA,0XD6,0X04},//+3
}; 
//色度设置
//sat:0~6,代表饱和度-3~3.
void OV5640_Color_Saturation(uint8_t sat)
{
    uint8_t i;
    OV5640_Write_Reg(0x3212,0x03);    //start group 3
    OV5640_Write_Reg(0x5381,0x1c);
    OV5640_Write_Reg(0x5382,0x5a);
    OV5640_Write_Reg(0x5383,0x06);
    for(i=0;i<6;i++)OV5640_Write_Reg(0x5384+i,OV5640_SATURATION_TBL[sat][i]);//设置饱和度
    OV5640_Write_Reg(0x538b, 0x98);
    OV5640_Write_Reg(0x538a, 0x01);
    OV5640_Write_Reg(0x3212, 0x13); //end group 3
    OV5640_Write_Reg(0x3212, 0xa3); //launch group 3
}

const static uint8_t OV5640_COLOR_SATURATION_TBL[9][4]=
{ 
    {0X80,0x80,0X02,0X41},//+4 
    {0X70,0x70,0X02,0X41},//+3    
    {0X60,0x60,0X02,0X41},//+2    
    {0X50,0x50,0X02,0X41},//+1   
    {0X40,0x40,0X02,0X41},//0    
    {0X30,0x30,0X02,0X41},//-2    
    {0X20,0x20,0X02,0X41},//-2    
    {0X10,0x10,0X02,0X41},//-3   
    {0X00,0x00,0X02,0X41},//-4
};
// Color Saturation
//sat:0~8,代表饱和度+4~-4.
void OV5640_SetColorSaturation(uint8_t sat)
{
    uint8_t i;
    OV5640_Write_Reg(0x3212,0x03);    //start group 3
    OV5640_Write_Reg(0x5001,0xFF);
    OV5640_Write_Reg(0x5583,OV5640_COLOR_SATURATION_TBL[sat][0]);
    OV5640_Write_Reg(0x5584,OV5640_COLOR_SATURATION_TBL[sat][1]);
    OV5640_Write_Reg(0x5580,OV5640_COLOR_SATURATION_TBL[sat][2]);
    OV5640_Write_Reg(0x5588,OV5640_COLOR_SATURATION_TBL[sat][3]);
    OV5640_Write_Reg(0x3212, 0x13); //end group 3
    OV5640_Write_Reg(0x3212, 0xa3); //launch group 3
}

const static uint8_t OV5640_HUE_COEFFICIENT_TBL[12][3]=
{ 
    {0X80,0x00,0x32},// -180° 
    {0X6f,0x40,0x32},// -150° 
    {0X40,0x6f,0x32},// -120°  
    {0X00,0x80,0x02},// -90°   
    {0X40,0x6f,0x02},// -60°
    {0X6f,0x40,0x02},// -30° 
    {0X80,0x00,0x01},// 0°
    {0X6f,0x40,0x01},// 30°
    {0X40,0x6f,0x01},// 60°   
    {0X00,0x80,0x31},// 90°
    {0X40,0x6f,0x31},// 120°
    {0X6f,0x40,0x31},// 150°
};
// Hue tuning
//sat:0~11, 代表-180°, -150°, -120°, ..., 150°.
void OV5640_SetHueCoefficient(uint8_t sat)
{
    uint8_t i;
    OV5640_Write_Reg(0x3212,0x03);    //start group 3
    OV5640_Write_Reg(0x5001,0xFF);
    OV5640_Write_Reg(0x5080,0x01);
    OV5640_Write_Reg(0x5581,OV5640_HUE_COEFFICIENT_TBL[sat][0]);
    OV5640_Write_Reg(0x5582,OV5640_HUE_COEFFICIENT_TBL[sat][1]);
    OV5640_Write_Reg(0x5588,OV5640_HUE_COEFFICIENT_TBL[sat][2]);
    OV5640_Write_Reg(0x3212, 0x13); //end group 3
    OV5640_Write_Reg(0x3212, 0xa3); //launch group 3
}

const static uint8_t OV5640_EXPOSURE_LEVEL_TBL[9][6]=
{ 
    {0X10,0x08,0x10,0x08,0x20,0x10},// -1.7EV 
    {0X18,0x10,0x18,0x10,0x30,0x10},// -1.3EV 
    {0X20,0x18,0x41,0x20,0x18,0x10},// -1.0EV 
    {0X28,0x20,0x51,0x28,0x20,0x10},// -0.7EV    
    {0X30,0x28,0x61,0x30,0x28,0x10},// -0.3EV
    {0X48,0x40,0x80,0x48,0x40,0x20},// 0.7EV
    {0X50,0x48,0x90,0x50,0x48,0x20},// 1.0EV
    {0X58,0x50,0x91,0x58,0x50,0x20},// 1.3EV
    {0X60,0x58,0xa0,0x60,0x58,0x20},// 1.7EV
};
// Exposure level
void OV5640_SetExposureLevel(uint8_t sat)
{
    uint8_t i;
    OV5640_Write_Reg(0x3212,0x03);    //start group 3
    OV5640_Write_Reg(0x3a0f,OV5640_EXPOSURE_LEVEL_TBL[sat][0]);
    OV5640_Write_Reg(0x3a10,OV5640_HUE_COEFFICIENT_TBL[sat][1]);
    OV5640_Write_Reg(0x3a1b,OV5640_HUE_COEFFICIENT_TBL[sat][2]);
    OV5640_Write_Reg(0x3a1e,OV5640_HUE_COEFFICIENT_TBL[sat][3]);
    OV5640_Write_Reg(0x3a11,OV5640_HUE_COEFFICIENT_TBL[sat][4]);
    OV5640_Write_Reg(0x3a1f,OV5640_HUE_COEFFICIENT_TBL[sat][5]);
    OV5640_Write_Reg(0x3212, 0x13); //end group 3
    OV5640_Write_Reg(0x3212, 0xa3); //launch group 3
}

//亮度设置
//bright:0~8,代表亮度-4~4.
void OV5640_Brightness(uint8_t bright)
{
    uint8_t brtval;
    if(bright<4)brtval=4-bright;
    else brtval=bright-4;
    OV5640_Write_Reg(0x3212,0x03);    //start group 3
    OV5640_Write_Reg(0x5587,brtval<<4);
    if(bright<4)OV5640_Write_Reg(0x5588,0x09);
    else OV5640_Write_Reg(0x5588,0x01);
    OV5640_Write_Reg(0x3212,0x13); //end group 3
    OV5640_Write_Reg(0x3212,0xa3); //launch group 3
}
//对比度设置
//contrast:0~6,代表亮度-3~3.
void OV5640_Contrast(uint8_t contrast)
{
    uint8_t reg0val=0X00;//contrast=3,默认对比度
    uint8_t reg1val=0X20;
      switch(contrast)
    {
        case 0://-3
            reg1val=reg0val=0X14;
            break;
        case 1://-2
            reg1val=reg0val=0X18;
            break;
        case 2://-1
            reg1val=reg0val=0X1C;
            break;
        case 4://1
            reg0val=0X10;
            reg1val=0X24;
            break;
        case 5://2
            reg0val=0X18;
            reg1val=0X28;
            break;
        case 6://3
            reg0val=0X1C;
            reg1val=0X2C;
            break;
    }
    OV5640_Write_Reg(0x3212,0x03); //start group 3
    OV5640_Write_Reg(0x5585,reg0val);
    OV5640_Write_Reg(0x5586,reg1val);
    OV5640_Write_Reg(0x3212,0x13); //end group 3
    OV5640_Write_Reg(0x3212,0xa3); //launch group 3
}

//锐度设置
//sharp:0~33,0,关闭;33,auto;其他值,锐度范围.
void OV5640_Sharpness(uint8_t sharp)
{
    if(sharp<33)//设置锐度值
    {
        OV5640_Write_Reg(0x5308,0x65);
        OV5640_Write_Reg(0x5302,sharp);
    }else    //自动锐度
    {
        OV5640_Write_Reg(0x5308,0x25);
        OV5640_Write_Reg(0x5300,0x08);
        OV5640_Write_Reg(0x5301,0x30);
        OV5640_Write_Reg(0x5302,0x10);
        OV5640_Write_Reg(0x5303,0x00);
        OV5640_Write_Reg(0x5309,0x08);
        OV5640_Write_Reg(0x530a,0x30);
        OV5640_Write_Reg(0x530b,0x04);
        OV5640_Write_Reg(0x530c,0x06);
    }
}
uint32_t OV5640_get_sysclk(uint32_t in_clk)
{
    // calculate sysclk
    uint32_t temp1, temp2;
    uint32_t Multiplier, PreDiv, VCO, SysDiv, Pll_rdiv, Bit_div2x, sclk_rdiv, sysclk;
    uint32_t sclk_rdiv_map[] = {
    1, 2, 4, 8};
    temp1 = OV5640_Read_Reg(0x3034);
    temp2 = temp1 & 0x0f;
    if (temp2 == 8 || temp2 == 10) {
        Bit_div2x = temp2 / 2;
    }
    temp1 = OV5640_Read_Reg(0x3035);
    SysDiv = temp1>>4;
    if(SysDiv == 0) {
        SysDiv = 16;
    }
    temp1 = OV5640_Read_Reg(0x3036);
    Multiplier = temp1;
    temp1 = OV5640_Read_Reg(0x3037);
    PreDiv = temp1 & 0x0f;
    Pll_rdiv = ((temp1 >> 4) & 0x01) + 1;
    temp1 = OV5640_Read_Reg(0x3108);
    temp2 = temp1 & 0x03;
    sclk_rdiv = sclk_rdiv_map[temp2];
    VCO = in_clk * Multiplier / PreDiv;
    sysclk = VCO / SysDiv / Pll_rdiv * 2 / Bit_div2x / sclk_rdiv;
    return sysclk;
}
//自动单次对焦
uint8_t OV5640_Auto_Single_Focus(void)
{
    uint8_t temp = 0;
    uint16_t timeout = 0; 

    // focus
    OV5640_Write_Reg(0x3022,0x03); 
    do 
    {
        // check status
        temp = OV5640_Read_Reg(0x3029); 
        timeout++;
	    delay_1ms(5);
    } while ((temp != 0x10) && (timeout != 1000));
    if (temp != 0x10) {
        debug("focus timeout and fail\r\n");   
    } else {
        OV5640_Write_Reg(0x3022,0x06); 
    } 
    return 1; 
}

//持续自动对焦,当失焦后,会自动继续对焦
//返回值:0,成功;其他,失败.
uint8_t OV5640_Focus_Constant(void)
{
    uint8_t temp=0;   
    uint16_t retry=0; 
    OV5640_Write_Reg(0x3023,0x01);
    OV5640_Write_Reg(0x3022,0x08);//发送IDLE指令 
    do 
    {
        temp=OV5640_Read_Reg(0x3023); 
        retry++;
        if(retry>1000)return 2;
        delay_1ms(5);
    } while(temp!=0x00);

    debug("start send focus instrutction!\r\n"); 
    OV5640_Write_Reg(0x3023,0x01);
    OV5640_Write_Reg(0x3022,0x04);//发送持续对焦指令 
    retry=0;
    do 
    {
        temp=OV5640_Read_Reg(0x3023); 
        retry++;
        if(retry>1000)return 2;
        delay_1ms(5);
    }while(temp!=0x00);//0,对焦完成;1:正在对焦
    OV5640_Write_Reg(0x3022,0x08);//结束自动对焦
    return 0;
}

uint8_t OV5640_OutSize_Set(uint16_t offx,uint16_t offy,uint16_t width,uint16_t height)
{
    OV5640_Write_Reg(0X3212,0X03);      //开始组3
    //以下设置决定实际输出尺寸(带缩放)
    debug("width: %d\r\n",width);
    debug("height:%d\r\n",height);
    OV5640_Read_Reg(0x3808);
    OV5640_Write_Reg(0x3808,width>>8);    //设置实际输出宽度高字节
    OV5640_Read_Reg(0x3808);
    OV5640_Read_Reg(0x3809);
    OV5640_Write_Reg(0x3809,width&0xff);//设置实际输出宽度低字节
    OV5640_Read_Reg(0x3809);
    OV5640_Read_Reg(0x380a);
    OV5640_Write_Reg(0x380a,height>>8);//设置实际输出高度高字节
    OV5640_Read_Reg(0x380a);
    OV5640_Read_Reg(0x380b);
    OV5640_Write_Reg(0x380b,height&0xff);//设置实际输出高度低字节
    OV5640_Read_Reg(0x380b);
    //以下设置决定输出尺寸在ISP上面的取图范围
    //范围:xsize-2*offx,ysize-2*offy
    OV5640_Write_Reg(0x3810,offx>>8);    //设置X offset高字节
    OV5640_Write_Reg(0x3811,offx&0xff);//设置X offset低字节

    OV5640_Write_Reg(0x3812,offy>>8);    //设置Y offset高字节
    OV5640_Write_Reg(0x3813,offy&0xff);//设置Y offset低字节

    OV5640_Write_Reg(0X3212,0X13);        //结束组3
    OV5640_Write_Reg(0X3212,0Xa3);        //启用组3设置
    return 0;
}

uint16_t OV5640_get_HTS(void)
{
    // read HTS from register settings
    uint16_t HTS;
    HTS = OV5640_Read_Reg(0x380c);
    HTS = (HTS<<8) + OV5640_Read_Reg(0x380d);
    return HTS;
}
uint16_t OV5640_get_VTS(void)
{
    // read VTS from register settings
    uint16_t VTS;
    VTS = OV5640_Read_Reg(0x380e);
    VTS = (VTS<<8) + OV5640_Read_Reg(0x380f);
    return VTS;
}

void OV5640_set_bandingfilter(void)
{
    uint32_t band_step60, max_band60, band_step50, max_band50;
    // read preview PCLK
    uint32_t preview_sysclk = OV5640_get_sysclk(2500);   // input clk / 10000
    printf("preview_sysclk: %d\r\n", preview_sysclk);
    // read preview HTS
    uint16_t preview_HTS = OV5640_get_HTS();
    // read preview VTS
    uint16_t preview_VTS = OV5640_get_VTS();
    // calculate banding filter
    // 60Hz
    band_step60 = preview_sysclk * 100/preview_HTS * 100/120;
    OV5640_Write_Reg(0x3a0a, (band_step60 >> 8));
    OV5640_Write_Reg(0x3a0b, (band_step60 & 0xff));
    max_band60 = (preview_VTS-4)/band_step60;
    OV5640_Write_Reg(0x3a0d, max_band60);
    // 50Hz
    band_step50 = preview_sysclk * 100/preview_HTS;
    OV5640_Write_Reg(0x3a08, (band_step50 >> 8));
    OV5640_Write_Reg(0x3a09, (band_step50 & 0xff));
    max_band50 = (preview_VTS-4)/band_step50;
    OV5640_Write_Reg(0x3a0e, max_band50);
}

int OV5640_set_AE_target(int target)
{
    // stable in high
    int fast_high, fast_low;
    int AE_low = target * 23 / 25; // 0.92
    int AE_high = target * 27 / 25; // 1.08
    fast_high = AE_high<<1;
    if(fast_high>255)
    fast_high = 255;
    fast_low = AE_low>>1;
    OV5640_Write_Reg(0x3a0f, AE_high);
    OV5640_Write_Reg(0x3a10, AE_low);
    OV5640_Write_Reg(0x3a1b, AE_high);
    OV5640_Write_Reg(0x3a1e, AE_low);
    OV5640_Write_Reg(0x3a11, fast_high);
    OV5640_Write_Reg(0x3a1f, fast_low);
    return 0;
}


void ov5640_config(void)
{
    while(OV5640_BasicInit()) {}
    debug("start configuration mode!\r\n");
    printf("0x380a: %x\r\n", OV5640_Read_Reg(0x380a));
    printf("0x380c: %x\r\n", OV5640_Read_Reg(0x380c));
    OV5640_RGB565_Mode();    //RGB565模式
    if(OV5640_Focus_Init() != 0) {
    	debug("ov5640 focus init fail!\r\n");
    }
  
    // OV5640_Light_Mode(6);    //自动模式
    // OV5640_Color_Saturation(3);//色彩饱和度0
    // // OV5640_SetColorSaturation(0);
    // OV5640_Brightness(4);    //亮度0
    // OV5640_Contrast(3);        //对比度0
    // OV5640_Sharpness(33);    //自动锐度
    // // OV5640_SetHueCoefficient(0);// hue
    // // OV5640_SetExposureLevel(9);//
    // // OV5640_set_AE_target(56);
    // // OV5640_set_bandingfilter();
    if(OV5640_Focus_Constant() != 0) //启动持续对焦   
    {
        debug("auto focus error!auto focus error!auto focus error!\r\n");
    }
    debug("focus constant over!\r\n");

}



