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
#include "ns_sdk_hal.h"

#if CFG_SIMULATION
#define SOC_CLK                (100000000)
#else
#define SOC_CLK                (SystemCoreClock)
#endif
#define EEP_FIRST_PAGE         (0x00)
#define I2C_OK                 (0)
#define I2C_FAIL               (1)
#define EEPROM_BLOCK0_ADDRESS  (0x50)
#define BUFFER_SIZE            (16)
#define I2C1_SPEED             (10000)
#define I2C1_SLAVE_ADDRESS7 (0x62)
#define I3_SLAVE_ADDRESS7 (0x72)
#define I2C_PAGE_SIZE          (16)

uint16_t eeprom_address = 0;
uint8_t i2c_buffer_write[BUFFER_SIZE] = {0};
uint8_t i2c_buffer_read[BUFFER_SIZE] = {0};

uint8_t i2c_transmitter[16] = {0};
uint8_t i2c_receiver[16] = {0};
ErrStatus state = ERROR;

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
static ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint16_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

void iomux_config(void)
{
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I2C1_SCL_IOF_OVAL, I2C1_SCL_PAD_SEL,  I2C1_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I2C1_SDA_IOF_OVAL, I2C1_SDA_PAD_SEL,  I2C1_SDA_HS_SEL, 0, 0);
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I3_SCL_IOF_OVAL, I3_SCL_IOF_OVAL,I3_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I3_SDA_IOF_OVAL, I3_SDA_IOF_OVAL,I3_SDA_HS_SEL, 0, 0);

      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I2C1_SCL_IOF_OVAL, I2C1_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I2C1_SDA_IOF_OVAL, I2C1_SDA_HS_SEL, 0, 0);
      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I3_SCL_IOF_OVAL, I3_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I3_SDA_IOF_OVAL, I3_SDA_HS_SEL, 0, 0);

      iomux_ls_iof_ival_cfg(IOMUX_BASE,I2C1_SCL_IOF_IVAL, I2C1_SCL_PAD_SEL, I2C1_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_ival_cfg(IOMUX_BASE,I2C1_SDA_IOF_IVAL, I2C1_SDA_PAD_SEL, I2C1_SDA_HS_SEL, 0, 0);
      iomux_ls_iof_ival_cfg(IOMUX_BASE,I3_SCL_IOF_IVAL, I3_SCL_IOF_OVAL,I3_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_ival_cfg(IOMUX_BASE,I3_SDA_IOF_IVAL, I3_SDA_IOF_OVAL,I3_SDA_HS_SEL, 0, 0);
}

/**
  * \brief cofigure the I2C1 interfaces
  */
void I2C_Config(void)
{
    I2C_InitTypeDef init = {0};
    init.duty = I2C_50_DUTY;
    init.clk = I2C1_SPEED;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    I2C_Init(I2C1, &init);

    init.mode = I2C_SLAVE_MODE;
    init.slave_addr = I3_SLAVE_ADDRESS7;
    I2C_Init(I3, &init);
}

/**
  * \brief initialize peripherals used by the I2C EEPROM driver
  */
void Eeprom_init()
{
    eeprom_address = EEPROM_BLOCK0_ADDRESS;
}

/**
  * \brief  write one byte to the I2C EEPROM
  * \param p_buffer: pointer to the buffer containing the data to be written to the EEPROM
  * \param write_address: EEPROM's internal address to write to
  */
void Eeprom_ByteWrite(uint8_t* p_buffer, uint8_t write_address)
{
    uint32_t timeout = 0xFFFFFFFF;
    I2C_ACK(I2C1, DISABLE);
    I2C_Start(I2C1);
    I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_WRITE, timeout);
    /* wait until I2C recv ack */
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1, I2C_STATUS_ADDR_ACK);
    I2C_Write(I2C1, write_address, timeout);
    /* wait until I2C recv ack */
    while (I2C_Get_Status(I2C1, I2C_STATUS_ACK)) {}
    I2C_Write(I2C1, *p_buffer, timeout);
    /* wait until I2C recv ack */
    while (I2C_Get_Status(I2C1, I2C_STATUS_ACK)) {}
    I2C_Stop(I2C1);
}

/**
  * \brief write more than one byte to the EEPROM with a single write cycle
  * \param p_buffer: pointer to the buffer containing the data to be written to the EEPROM
  * \param write_address: EEPROM's internal address to write to
  * \param number_of_byte: number of bytes to write to the EEPROM
  */
void Eeprom_PageWrite(uint8_t* p_buffer, uint8_t write_address, uint8_t number_of_byte)
{
    uint32_t timeout = 0xFFFFFFFF;
    I2C_ACK(I2C1, DISABLE);
    I2C_Start(I2C1);
    I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_WRITE, timeout);
    /* wait until I2C recv ack */
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1, I2C_STATUS_ADDR_ACK);
    I2C_Write(I2C1, write_address, timeout);
    /* wait until I2C recv ack */
    while (I2C_Get_Status(I2C1, I2C_STATUS_ACK)) {}
    /* while there is data to be written */
    while (number_of_byte--) {
        /* send a data byte */
        I2C_Write(I2C1, *p_buffer, timeout);
        /* wait until I2C recv ack */
        while (I2C_Get_Status(I2C1, I2C_STATUS_ACK)) {}
        
        /* point to the next byte to be written */
        p_buffer++;
    }
    I2C_Stop(I2C1);
}

/**
  * \brief read data from the EEPROM
  * \param p_buffer: pointer to the buffer that receives the data read from the EEPROM
  * \param read_address: EEPROM's internal address to start reading from
  * \param number_of_byte: number of bytes to reads from the EEPROM
  */
void Eeprom_BufferRead(uint8_t* p_buffer, uint8_t read_address, uint16_t number_of_byte)
{
    uint32_t timeout = 0xFFFFFFFF;
    I2C_ACK(I2C1, DISABLE);
    I2C_Start(I2C1);
    I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_WRITE, timeout);
    /* wait until I2C recv ack */
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1, I2C_STATUS_ADDR_ACK);
    I2C_Write(I2C1, read_address, timeout);
    /* wait until I2C recv ack */
    while (I2C_Get_Status(I2C1, I2C_STATUS_ACK)) {}
    I2C_Restart(I2C1);
    I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_READ, timeout);
    /* wait until I2C recv ack */
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1, I2C_STATUS_ADDR_ACK);
    I2C_ACK(I2C1, ENABLE);
    while (number_of_byte) {
        if(1 == number_of_byte) {
            I2C_ACK(I2C1, DISABLE);
        }
        I2C_Read(I2C1, p_buffer, timeout);
        
        /* point to the next location where the byte read will be saved */
        p_buffer++;
        /* decrement the read bytes counter */
        number_of_byte--;
    }
    I2C_Stop(I2C1);
}

/**
  * \brief wait for EEPROM standby state
  */
void eeprom_wait_standby_state(void)
{
    uint32_t timeout = 0xFFFFFFFF;
    while(1)
    {
        /* wait until I2C bus is idle */
        while (I2C_Get_Status(I2C1, I2C_STATUS_BUSY)) {}
        I2C_ACK(I2C1, DISABLE);
        I2C_Start(I2C1);
        /* send slave address to I2C bus */
        I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_WRITE, timeout);
        /* wait until I2C recv ack */
        if(I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK))
        {
            I2C_Clear_Status(I2C1, I2C_STATUS_ADDR_ACK);
            break;
        }

        /* send a stop cmd */
        I2C_Stop(I2C1);
        delay_1ms(1);
    }
    /* send a stop cmd */
    I2C_Stop(I2C1);
}

/**
  * \brief write buffer of data to the I2C EEPROM
  * \param p_buffer: pointer to the buffer  containing the data to be written to the EEPROM
  * \param write_address: EEPROM's internal address to write to
  * \param number_of_byte: number of bytes to write to the EEPROM
  */
void Eeprom_BufferWrite(uint8_t* p_buffer, uint8_t write_address, uint16_t number_of_byte)
{
    uint8_t number_of_page = 0, number_of_single = 0, address = 0, count = 0;

    address = write_address % I2C_PAGE_SIZE;
    count = I2C_PAGE_SIZE - address;
    number_of_page =  number_of_byte / I2C_PAGE_SIZE;
    number_of_single = number_of_byte % I2C_PAGE_SIZE;

    /* if write_address is I2C_PAGE_SIZE aligned  */
    if (0 == address) {
        while (number_of_page--) {
            Eeprom_PageWrite(p_buffer, write_address, I2C_PAGE_SIZE);
            eeprom_wait_standby_state();
            write_address +=  I2C_PAGE_SIZE;
            p_buffer += I2C_PAGE_SIZE;
        }
        if (0 != number_of_single) {
            Eeprom_PageWrite(p_buffer, write_address, number_of_single);
            eeprom_wait_standby_state();
        }
    } else {
        /* if write_address is not I2C_PAGE_SIZE aligned */
        if (number_of_byte < count) {
            Eeprom_PageWrite(p_buffer, write_address, number_of_byte);
            eeprom_wait_standby_state();
        } else {
            number_of_byte -= count;
            number_of_page =  number_of_byte / I2C_PAGE_SIZE;
            number_of_single = number_of_byte % I2C_PAGE_SIZE;
            if (0 != count) {
                Eeprom_PageWrite(p_buffer, write_address, count);
                eeprom_wait_standby_state();
                write_address += count;
                p_buffer += count;
            }
            /* write page */
            while (number_of_page--) {
                Eeprom_PageWrite(p_buffer, write_address, I2C_PAGE_SIZE);
                eeprom_wait_standby_state();
                write_address +=  I2C_PAGE_SIZE;
                p_buffer += I2C_PAGE_SIZE;
            }
            /* write single */
            if (0 != number_of_single) {
                Eeprom_PageWrite(p_buffer, write_address, number_of_single);
                eeprom_wait_standby_state();
            }
        }
    }
}

/**
  * \brief I2C read and write functions
  *
  * \retval I2C_OK or I2C_FAIL
  */
uint8_t i2c_24lc04b_test(void)
{
    uint16_t i;

    printf("24LC04B writing...\n\r");

    /* initialize i2c_buffer_write */
    for (i = 0;i < BUFFER_SIZE; i++) {
        i2c_buffer_write[i] = i;
    }
    /* EEPROM data write */
    Eeprom_BufferWrite(i2c_buffer_write, EEP_FIRST_PAGE, BUFFER_SIZE);
    printf("24LC04B reading...\n\r");
    /* EEPROM data read */
    Eeprom_BufferRead(i2c_buffer_read, EEP_FIRST_PAGE, BUFFER_SIZE);
    /* compare the read buffer and write buffer */
    for (i = 0; i < BUFFER_SIZE; i++) {
        if (i2c_buffer_read[i] != i2c_buffer_write[i]) {
            printf("Err:data read and write aren't matching.\n\r");
            return I2C_FAIL;
        }
    }
    printf("I2C-24LC04B test passed!\n\r");
    return I2C_OK;
}

/**
  * \brief main
  *
  * \return int
  */
int main(void)
{
    printf("I2C-24LC04B configured....\n\r");

    #ifdef MISC_HAS_I2C1_HAS_CLK
    i2c1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C1_RST
    i2c1_set_rst(DISABLE);
    i2c1_set_rst(ENABLE);
    #endif
    
    iomux_config();

    /* configure I2C */
    I2C_Config();

    /* initialize EEPROM */
    Eeprom_init();

    printf("The I2C1 is hardware interface \n\r");
    printf("The speed is %d\n", I2C1_SPEED);

    for (int i = 0; i < 16; i++) {
        i2c_transmitter[i] = i + 0x80;
    }
    /* read-write eeprom */
    state = i2c_24lc04b_test();

    delay_1ms(1);
    /* send data to slave i2c */
    I2C_MasterRecvSlaveSend_Test(I2C1, I3, I3_SLAVE_ADDRESS7, i2c_transmitter, i2c_receiver, 16);

    state &= MemoryCompare(i2c_transmitter, i2c_receiver, 16);

    if (I2C_OK == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
