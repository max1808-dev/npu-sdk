/**
  * Copyright (c) 2019 Nuclei Limited. All rights reserved.
  *
  * SPDX-License-Identifier: Apache-2.0
  *
  * Licensed under the Apache License, Version 2.0 (the License); you may
  * not use this file except in compliance with the License.
  * You may obtain a copy of the License at
  *
  * www.apache.org/licenses/LICENSE-2.0
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an AS IS BASIS, WITHOUT
  * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  */

#include <stdio.h>
#include <string.h>
#include "ns_sdk_hal.h"

#define  sFLASH_ID              0XEF7019    

/* flash operation cmd instruction */
#define FLASH_WriteEnable               0x06
#define FLASH_WriteDisable              0x04
#define FLASH_ReadStatusReg1		    0x05
#define FLASH_ReadStatusReg2		    0x35
#define FLASH_ReadStatusReg3		    0x15
#define FLASH_WriteStatusReg1           0x01
#define FLASH_WriteStatusReg2           0x31
#define FLASH_WriteStatusReg3           0x11
#define FLASH_ReadData                  0x03
#define FLASH_FastReadData              0x0B
#define FLASH_FastReadDual              0x3B
#define FLASH_FastReadQuad              0x6B
#define FLASH_PageProgram               0x02
#define FLASH_BlockErase                0xD8
#define FLASH_SectorErase               0x20
#define FLASH_ChipErase                 0xC7
#define FLASH_PowerDown                 0xB9
#define FLASH_ReleasePowerDown          0xAB
#define FLASH_DeviceID                  0xAB
#define FLASH_ManufactDeviceID          0x90
#define FLASH_JedecDeviceID             0x9F
#define FLASH_Enable4ByteAddr           0xB7
#define FLASH_Exit4ByteAddr             0xE9

/* WIP(busy) flag */
#define WIP_Flag                  0x01
#define Dummy_Byte                0xFF

#define SPI_CS_ON  (QSPI_CSModeConfig(QSPI2, QSPI_CSMODE_MODE_HOLD))
#define SPI_CS_OFF (QSPI_CSModeConfig(QSPI2, QSPI_CSMODE_MODE_OFF))

/**
  * \brief configure the SPI peripheral
  */
void SPI_Init(void)
{
    QSPI_InitTypeDef spi_init_struct = {0};
    /* deinitilize SPI and the parameters */
    QSPI_StructInit(&spi_init_struct);
    
    spi_init_struct.ProtolMode = QSPI_FMT_PROTO_SINGLE;
    spi_init_struct.DataSize = QSPI_FMT_LEN_8B;
    spi_init_struct.CPOL = QSPI_SCKMODE_CPOL_LOW;
    spi_init_struct.CPHA = QSPI_SCKMODE_CPHA_EDGE1;
    spi_init_struct.SCKDIV = QSPI_SCKDIV_PRESCALER_8;
    spi_init_struct.Endian = QSPI_FMT_ENDIAN_MSB;
    spi_init_struct.SSM = QSPI_CR_SSM_HARD;
    spi_init_struct.DevMode = QSPI_CR_MODE_MASTER;
    spi_init_struct.Force = (QSPI_FORCE_EN | QSPI_FORCE_WP);
    QSPI_Init(QSPI2, &spi_init_struct);
}

void SPI_WriteByte(uint8_t txdata)
{
    QSPI_DirectionConfig(QSPI2, QSPI_FMT_DIR_TX);
    while (SET == QSPI_GetFlag(QSPI2, QSPI_STATUS_TX_FULL)) {}
    QSPI_SendData(QSPI2, txdata);
    while (SET == QSPI_GetFlag(QSPI2, QSPI_STATUS_BUSY)) {}
}

uint8_t SPI_ReadByte(void)
{
    uint8_t rxdata = 0;
    QSPI_DirectionConfig(QSPI2, QSPI_FMT_DIR_RX);
    QSPI_SendData(QSPI2, Dummy_Byte);
    while (SET == QSPI_GetFlag(QSPI2, QSPI_STATUS_RX_EMPTY)) {}
    rxdata = QSPI_ReceiveData(QSPI2) & 0xFF;
    return rxdata;
}

void SPI_ReadJEDEC(void)
{
    SPI_CS_ON;
    SPI_WriteByte(FLASH_JedecDeviceID);
    for (int i = 0; i < 3; i++) {
        printf("JEDEC[%d]:%#x\n", i, SPI_ReadByte());
    }
    SPI_CS_OFF;
}

void SPI_Wip(void)
{
    uint8_t temp = 0;
    SPI_CS_ON;
    SPI_WriteByte(FLASH_ReadStatusReg1);
    do {
        temp = SPI_ReadByte() & WIP_Flag;
    } while (temp);
    SPI_CS_OFF;
}

void SPI_WriteEnable(void)
{
    SPI_CS_ON;
    SPI_WriteByte(FLASH_WriteEnable);
    SPI_CS_OFF;
}

void SPI_Quad(void)
{
    uint32_t value = QSPI2->FMT;
    value &= ~QSPI_FMT_PROTO_MASK;
    QSPI2->FMT = value | QSPI_FMT_PROTO_SINGLE;
    SPI_WriteEnable();
    SPI_CS_ON;
    SPI_WriteByte(FLASH_WriteStatusReg2);
    SPI_WriteByte(0x1 << 1);
    SPI_CS_OFF;
    SPI_Wip();
}

void SPI_Erase(uint8_t cmd, uint32_t addr)
{
    SPI_WriteEnable();
    SPI_CS_ON;
    SPI_WriteByte(cmd);
    SPI_WriteByte(addr >> 16);
    SPI_WriteByte(addr >> 8);
    SPI_WriteByte(addr);
    SPI_CS_OFF;
    SPI_Wip();
}

void SPI_PageWrite(uint8_t cmd, uint8_t* buf, uint32_t addr)
{
    SPI_WriteEnable();
    SPI_CS_ON;
    SPI_WriteByte(cmd);
    SPI_WriteByte(addr >> 16);
    SPI_WriteByte(addr >> 8);
    SPI_WriteByte(addr);
    for (int i = 0; i < 256; i++) {
        SPI_WriteByte(buf[i]);
    }
    SPI_CS_OFF;
    SPI_Wip();
}

void SPI_PageRead(uint8_t cmd, uint8_t* buf, uint32_t addr)
{
    SPI_CS_ON;
    SPI_WriteByte(cmd);
    SPI_WriteByte(addr >> 16);
    SPI_WriteByte(addr >> 8);
    SPI_WriteByte(addr);
    SPI_WriteByte(Dummy_Byte);
    uint32_t value = QSPI2->FMT;
    value &= ~QSPI_FMT_PROTO_MASK;
    if (FLASH_FastReadDual == cmd) {
        QSPI2->FMT = value | QSPI_FMT_PROTO_DUAL;
    }
    if (FLASH_FastReadQuad == cmd) {
        QSPI2->FMT = value | QSPI_FMT_PROTO_QUAD;
    }
    for (int i = 0; i < 256; i++) {
        buf[i] = SPI_ReadByte();
    }
    SPI_CS_OFF;
}

void print_data(uint8_t* data)
{
    for (int i = 0; i < 16; i++) {
        printf("%#x ", data[i]);
    }
    printf("\n");
}

void iomux_config(void)
{

    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_SCK_IOF_OVAL, QSPI2_SCK_PAD_SEL, QSPI2_SCK_HS_SEL, 0, 0);
    
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_CS_0_IOF_OVAL, QSPI2_CS_0_PAD_SEL, QSPI2_CS_0_HS_SEL, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_0_IOF_OVAL, QSPI2_DQ_0_PAD_SEL, QSPI2_DQ_0_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_0_IOF_IVAL, QSPI2_DQ_0_PAD_SEL, QSPI2_DQ_0_HS_SEL, 0, 0);
    
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_1_IOF_OVAL, QSPI2_DQ_1_PAD_SEL, QSPI2_DQ_1_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_1_IOF_OVAL, QSPI2_DQ_1_PAD_SEL, QSPI2_DQ_1_HS_SEL, 0, 0);
    
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_2_IOF_OVAL, QSPI2_DQ_2_PAD_SEL, QSPI2_DQ_2_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_2_IOF_IVAL, QSPI2_DQ_2_PAD_SEL, QSPI2_DQ_2_HS_SEL, 0, 0);
    
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_3_IOF_OVAL, QSPI2_DQ_3_PAD_SEL, QSPI2_DQ_3_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, QSPI2_DQ_3_IOF_IVAL, QSPI2_DQ_3_PAD_SEL, QSPI2_DQ_3_HS_SEL, 0, 0);
}

int main(void)
{
    uint8_t write_buf[256] = {0};
    uint8_t read_buf[256] = {0};

#ifdef MISC_HAS_QSPI2_HAS_CLK
    qspi2_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_QSPI2_RST
    qspi2_set_rst(DISABLE);
    qspi2_set_rst(ENABLE);
#endif

    iomux_config();

    for (int i = 0; i < 256; i++) {
        write_buf[i] = i;
    }
    SPI_Init();
    SPI_ReadJEDEC();

    SPI_Erase(FLASH_SectorErase, 0x0);
    SPI_PageWrite(FLASH_PageProgram, write_buf, 0x0);
    SPI_PageRead(FLASH_FastReadData, read_buf, 0x0);
    if (0 == memcmp(write_buf, read_buf, 256)) {
        printf("1 line data cmp pass\n");
    } else {
        printf("1 line data cmp error\n");
        simulation_fail();
        printf("write_buf\n");
        print_data(write_buf);
        printf("read_buf\n");
        print_data(read_buf);
        while (1) {}
    }

    memset(read_buf, 0x00, 256);

    SPI_PageRead(FLASH_FastReadDual, read_buf, 0x0);
    if (0 == memcmp(write_buf, read_buf, 256)) {
        printf("2 line data cmp pass\n");
    } else {
        printf("2 line data cmp error\n");
        simulation_fail();
        printf("write_buf\n");
        print_data(write_buf);
        printf("read_buf\n");
        print_data(read_buf);
        while (1) {}
    }

    memset(read_buf, 0x00, 256);
    SPI_Quad();
    QSPI2->FORCE &= ~(QSPI_FORCE_EN | QSPI_FORCE_WP);
    SPI_PageRead(FLASH_FastReadQuad, read_buf, 0x0);
    if (0 == memcmp(write_buf, read_buf, 256)) {
        printf("4 line data cmp pass\n");
    } else {
        printf("4 line data cmp error\n");
        simulation_fail();
        printf("write_buf\n");
        print_data(write_buf);
        printf("read_buf\n");
        print_data(read_buf);
        while (1) {}
    }

    SPI_Init();
    simulation_pass();

    while (1) {}
}
