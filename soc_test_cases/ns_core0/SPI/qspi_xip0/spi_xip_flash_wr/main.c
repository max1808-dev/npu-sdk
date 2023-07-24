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
#ifndef QSPI_FLASH_BASE
#define QSPI_FLASH_BASE 0x20000000
#endif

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

#define SPI_CS_ON  (QSPI_XIP_CSModeConfig(QSPI_XIP0, QSPI_XIP_CSMODE_MODE_HOLD))
#define SPI_CS_OFF (QSPI_XIP_CSModeConfig(QSPI_XIP0, QSPI_XIP_CSMODE_MODE_OFF))

uint8_t write[256] = {0};
uint8_t read[256] = {0};
/**
  * \brief configure the SPI peripheral
  */
void SPI_Init(void)
{
    QSPI_XIP_InitTypeDef spixip_init_struct = {0};
    /* deinitilize SPI and the parameters */
    QSPI_XIP_StructInit(&spixip_init_struct);
    
    spixip_init_struct.ProtolMode = QSPI_XIP_FMT_PROTO_SINGLE;
    spixip_init_struct.DataSize = QSPI_XIP_FMT_LEN_8B;
    spixip_init_struct.CPOL = QSPI_XIP_SCKMODE_CPOL_LOW;
    spixip_init_struct.CPHA = QSPI_XIP_SCKMODE_CPHA_EDGE1;
    spixip_init_struct.SCKDIV = QSPI_XIP_SCKDIV_PRESCALER_8;
    spixip_init_struct.Endian = QSPI_XIP_FMT_ENDIAN_MSB;
    spixip_init_struct.SSM = QSPI_XIP_CR_SSM_HARD;
    spixip_init_struct.DevMode = QSPI_XIP_CR_MODE_MASTER;
    spixip_init_struct.Force = (QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    QSPI_XIP_Init(QSPI_XIP0, &spixip_init_struct);
}

void SPI_WriteByte(uint8_t txdata)
{
    QSPI_XIP_DirectionConfig(QSPI_XIP0, QSPI_XIP_FMT_DIR_TX);
    while (SET == QSPI_XIP_GetFlag(QSPI_XIP0, QSPI_XIP_STATUS_TX_FULL)) {}
    QSPI_XIP_SendData(QSPI_XIP0, txdata);
    while (SET == QSPI_XIP_GetFlag(QSPI_XIP0, QSPI_XIP_STATUS_BUSY)) {}
}

uint8_t SPI_ReadByte(void)
{
    uint8_t rxdata = 0;
    QSPI_XIP_DirectionConfig(QSPI_XIP0, QSPI_XIP_FMT_DIR_RX);
    QSPI_XIP_SendData(QSPI_XIP0, Dummy_Byte);
    while (SET == QSPI_XIP_GetFlag(QSPI_XIP0, QSPI_XIP_STATUS_RX_EMPTY)) {}
    rxdata = QSPI_XIP_ReceiveData(QSPI_XIP0) & 0xFF;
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
    uint32_t value = QSPI_XIP0->FMT;
    value &= ~QSPI_XIP_FMT_PROTO_MASK;
    QSPI_XIP0->FMT = value | QSPI_XIP_FMT_PROTO_SINGLE;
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
    uint32_t value = QSPI_XIP0->FMT;
    value &= ~QSPI_XIP_FMT_PROTO_MASK;
    if (FLASH_FastReadDual == cmd) {
        QSPI_XIP0->FMT = value | QSPI_XIP_FMT_PROTO_DUAL;
    }
    if (FLASH_FastReadQuad == cmd) {
        QSPI_XIP0->FMT = value | QSPI_XIP_FMT_PROTO_QUAD;
    }
    for (int i = 0; i < 256; i++) {
        buf[i] = SPI_ReadByte();
    }
    SPI_CS_OFF;
}

void SPI_XIPTx(uint32_t cmd_code, uint32_t proto)
{
    QSPI_XIP_WriteStruct write_struct = {0};
    write_struct.WCMD_CODE = cmd_code;
    write_struct.WPAD_CNT = 0;
    write_struct.PAD_CNT_H = 0;
    write_struct.DDR_EN = 0;
    write_struct.MODE_PROTO = 0;
    write_struct.MODE_CODE = 0;
    write_struct.MODE_CNT = 0;
    write_struct.XIPRX.DATA_PROTO = proto;
    write_struct.XIPRX.ADDR_PROTO = 0;
    write_struct.XIPRX.CMD_PROTO = 0;
    write_struct.XIPRX.ADDR_LEN = 0;
    write_struct.XIPRX.ENDINA = 0;
    write_struct.XIPRX.CMD_EN = 1;
    write_struct.XIPRX.ADDR_LEN = 3;
    write_struct.XIPRX.CMD_CODE = 3;
    QSPI_XIP_WRConfig(QSPI_XIP0, &write_struct);
    QSPI_XIP_Enable(QSPI_XIP0, ENABLE);
    QSPI_XIP0->FCTRL |= QSPI_XIP_FCTRL_FLASHW_ENABLE;
}

void SPI_XIPRx(uint32_t cmd_code, uint32_t proto)
{
    QSPI_XIP_ReadStruct read_struct = {0};
    
    read_struct.PAD_CODE = 0x00;
    read_struct.CMD_CODE = cmd_code;
    read_struct.DATA_PROTO = proto;
    read_struct.ADDR_PROTO = 0;
    read_struct.CMD_PROTO = 0;
    read_struct.PAD_CNT = 8;
    read_struct.ADDR_LEN = 3;
    read_struct.ENDINA = 0;
    read_struct.CMD_EN = 1;

    QSPI_XIP_RDConfig(QSPI_XIP0, &read_struct);
    QSPI_XIP_Enable(QSPI_XIP0, ENABLE);
}

void print_data(uint8_t* data)
{
    for (int i = 0; i < 16; i++) {
        printf("%#x ", data[i]);
    }
    printf("\n");
}

/* spi xip read-write flash via normal mode */
void spi_normal_mode_test(void){
    for (int i = 0; i < 256; i++) {
        write[i] = i;
    }

    SPI_Erase(FLASH_SectorErase, 0x0);
    SPI_PageWrite(FLASH_PageProgram, write, 0x0);
    SPI_PageRead(FLASH_FastReadData, read, 0x0);
    if (0 == memcmp(write, read, 256)) {
        printf("1 line data cmp pass\n");
    } else {
        printf("1 line data cmp error\n");
        simulation_fail();
        printf("write\n");
        print_data(write);
        printf("read\n");
        print_data(read);
        while (1) {}
    }

    memset(read, 0x00, 256);

    SPI_PageRead(FLASH_FastReadDual, read, 0x0);
    if (0 == memcmp(write, read, 256)) {
        printf("2 line data cmp pass\n");
    } else {
        printf("2 line data cmp error\n");
        simulation_fail();
        printf("write\n");
        print_data(write);
        printf("read\n");
        print_data(read);
        while (1) {}
    }

    memset(read, 0x00, 256);
    SPI_Quad();
    QSPI_XIP0->FORCE &= ~(QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    SPI_PageRead(FLASH_FastReadQuad, read, 0x0);
    if (0 == memcmp(write, read, 256)) {
        printf("4 line data cmp pass\n");
    } else {
        printf("4 line data cmp error\n");
        simulation_fail();
        printf("write\n");
        print_data(write);
        printf("read\n");
        print_data(read);
        while (1) {}
    }
}

/* spi xip read-write flash via xip mode */
void spi_xip_mode_test(void){
    for (int i = 0; i < 4; i++) {
        write[i] = 0x55 + i;
    }
    
    QSPI_XIP_Enable(QSPI_XIP0, DISABLE);
    memset(read, 0x00, 4);
    QSPI_XIP0->FORCE = 3;
    SPI_Erase(FLASH_SectorErase, 0x0);
    SPI_WriteEnable();
    
    SPI_XIPTx(FLASH_PageProgram, 0);
    
    memcpy((void*)QSPI_FLASH_BASE, write, 4);

    QSPI_XIP_Enable(QSPI_XIP0, DISABLE);
    SPI_Wip();

    SPI_XIPRx(FLASH_FastReadData, 0);
    memcpy(read, (void*)QSPI_FLASH_BASE, 4);
    if (0 == memcmp(write, read, 4)) {
        printf("1 line XIP read data cmp pass\n");
    } else {
        printf("1 line XIP read data cmp error\n");
        simulation_fail();
        printf("write\n");
        print_data(write);
        printf("read\n");
        print_data(read);
        while (1) {}
    }

    memset(read, 0x00, 4);
    QSPI_XIP0->FORCE = 3;
    SPI_XIPRx(FLASH_FastReadDual, 1);
    memcpy(read, (void*)QSPI_FLASH_BASE, 4);
    if (0 == memcmp(write, read, 4)) {
        printf("2 line XIP read data cmp pass\n");
    } else {
        printf("2 line XIP read data cmp error\n");
        simulation_fail();
        printf("write\n");
        print_data(write);
        printf("read\n");
        print_data(read);
        while (1) {}
    }

    /* duad proto need to send cmd to flash via normal mode */
    QSPI_XIP_Enable(QSPI_XIP0, DISABLE);
    SPI_Quad();
    QSPI_XIP0->FORCE &= ~(QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    memset(read, 0x00, 0);

    SPI_XIPRx(FLASH_FastReadQuad, 2);
    memcpy(read, (void*)QSPI_FLASH_BASE, 0);
    if (0 == memcmp(write, read, 0)) {
        printf("4 line XIP read data cmp pass\n");
    } else {
        printf("4 line XIP read data cmp error\n");
        simulation_fail();
        printf("write\n");
        print_data(write);
        printf("read\n");
        print_data(read);
        while (1) {}
    }

    QSPI_XIP_Enable(QSPI_XIP0, DISABLE);
}

int main(void)
{
#ifdef MISC_HAS_QSPI_XIP0_HAS_CLK
    qspi_xip0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_QSPI_XIP0_RST
    qspi_xip0_set_rst(DISABLE);
    qspi_xip0_set_rst(ENABLE);
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    printf("xip start...\n");
    SPI_Init();
    SPI_ReadJEDEC();

    spi_xip_mode_test();

    spi_normal_mode_test();

    SPI_Init();
    simulation_pass();

    while (1) {}
}
