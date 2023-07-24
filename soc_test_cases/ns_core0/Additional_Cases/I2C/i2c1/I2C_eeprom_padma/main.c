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

#if CFG_SIMULATION
#define SOC_CLK                (100000000)
#else
#define SOC_CLK                (SystemCoreClock)
#endif
#define EEP_FIRST_PAGE         (0x00)
#define I2C_OK                 (0)
#define I2C_FAIL               (1)
#define EEPROM_BLOCK0_ADDRESS  (0x50)
#define BUFFER_SIZE            (5)
#define I2C1_SPEED             (100000)
#define I2C1_SLAVE_ADDRESS7    (0x50)
#define I2C_PAGE_SIZE          (16)
#define SRC_OFFSET   0x1F800
#define DST_OFFSET   0x1FC00

uint16_t eeprom_address = 0;
uint16_t transmit_address = 0;
uint8_t i2c_buffer_write[BUFFER_SIZE] = {0x55, 0xaa, 0x5a, 0xa5, 0x77};
uint8_t i2c_buffer_read[BUFFER_SIZE] = {0};
uint8_t *dst_base_addr = NULL;
uint8_t *src_base_addr = NULL;
uint8_t tx_dma_done_flag = 0;
uint8_t rx_dma_done_flag = 0;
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

    iomux_ls_iof_pullup_cfg(IOMUX_BASE,I2C1_SCL_IOF_OVAL, I2C1_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE,I2C1_SDA_IOF_OVAL, I2C1_SDA_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,I2C1_SCL_IOF_IVAL, I2C1_SCL_PAD_SEL, I2C1_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE,I2C1_SDA_IOF_IVAL, I2C1_SDA_PAD_SEL, I2C1_SDA_HS_SEL, 0, 0);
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
}

/**
  * \brief initialize peripherals used by the I2C EEPROM driver
  */
void Eeprom_init()
{
    eeprom_address = EEPROM_BLOCK0_ADDRESS;
    transmit_address = EEP_FIRST_PAGE;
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
  * \brief read data from the EEPROM via DMA
  * \param read_address: EEPROM's internal address to start reading from
  */
void Eeprom_ByteReadDma(uint8_t read_address)
{
    uint32_t timeout = 0xFFFFFFFF;
    I2C_ACK(I2C1, DISABLE);
    I2C_Start(I2C1);
    
    /* send slave address to I2C bus */
    I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_WRITE, timeout);
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1,I2C_STATUS_ADDR_ACK );

    I2C_Write(I2C1, read_address, timeout);
    while (I2C_Get_Status(I2C1, I2C_STATUS_ACK)) {}

    I2C_Restart(I2C1);
    I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_READ, timeout);
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1,I2C_STATUS_ADDR_ACK );

    I2C_ACK(I2C1, ENABLE);

    I2C_Set_RxSize(I2C1,BUFFER_SIZE);
    I2C_RxDma_Start(I2C1, ENABLE);
    I2C_Dma_Cfg(I2C1, ENABLE);

    while (rx_dma_done_flag == 1) {}
    while (I2C_Get_RxSize(I2C1) > 0) {}

    I2C_ACK(I2C1, DISABLE);
    I2C_Stop(I2C1);
    I2C_Dma_Cfg(I2C1, DISABLE);
    I2C_RxDma_Start(I2C1, DISABLE);
    
}

/**
  * \brief  write bytes to the EEPROM via DMA
  * \param write_address: EEPROM's internal address to write to
  */
void Eeprom_ByteWriteDma(uint8_t write_address)
{
    uint32_t timeout = 0xFFFFFFFF;
    /* send a start condition to I2C bus */
    
    I2C_ACK(I2C1, DISABLE);
    I2C_Start(I2C1);
    /* send slave address to I2C bus */
    I2C_Send_SlaveAddr(I2C1, eeprom_address, I2C_DIR_WRITE, timeout);
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1,I2C_STATUS_ADDR_ACK );

    I2C_Write(I2C1, write_address, timeout);
    while (I2C_Get_Status(I2C1, I2C_STATUS_ACK)) {}

    /* dma mode */
    I2C_Set_TxSize(I2C1, BUFFER_SIZE);
    I2C_TxDma_Start(I2C1, ENABLE);
    I2C_Dma_Cfg(I2C1, ENABLE);

    while (tx_dma_done_flag == RESET) {}
    while (I2C_Get_TxSize(I2C1) > 0) {}
    
    I2C_Stop(I2C1);
    I2C_Dma_Cfg(I2C1, DISABLE);
    I2C_TxDma_Start(I2C1, DISABLE);
    
}

/**
 * \brief UDMA IRQ Handler
 */
void UDMA0_IRQHandler(void)
{
    if (UDMA_PA2M_GetITStatus(I2C1_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        UDMA_PA2M_ClearITStatus(I2C1_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        tx_dma_done_flag = 1;
    }
    if (UDMA_PA2M_GetITStatus(I2C1_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        UDMA_PA2M_ClearITStatus(I2C1_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        rx_dma_done_flag = 1;
    }
}

ErrStatus i2c_eeprom_test()
{
    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(&(I2C1->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(src_base_addr) ;
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C1_I2C_DMA_TX;
    UDMA_PAM2M_Init(I2C1_I2C_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(&(I2C1->RXDATA));
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C1_I2C_DMA_RX;
    UDMA_PAM2M_Init(I2C1_I2C_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);

    Eeprom_ByteWriteDma(transmit_address);

    eeprom_wait_standby_state();

    Eeprom_ByteReadDma(transmit_address);
    
    state = MemoryCompare((uint8_t *)dst_base_addr, (uint8_t *)src_base_addr, BUFFER_SIZE);

    return state;
}
/**
  * \brief main
  *
  * \return int
  */
int main(void)
{
    printf("I2C-24C02 configured....\n\r");
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    dst_base_addr = (uint8_t *)(TEST_SRAM_MEM_BASE + DST_OFFSET);
    src_base_addr = (uint8_t *)(TEST_SRAM_MEM_BASE + SRC_OFFSET);
    memset((uint8_t *)dst_base_addr, 0, BUFFER_SIZE);
    memcpy((uint8_t *)src_base_addr, (uint8_t *)i2c_buffer_write, BUFFER_SIZE);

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
    
    /* Global interrupt enable*/
    __enable_irq();

    /*register interrupt UDMA_IRQn */
    ECLIC_Register_IRQ(UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    UDMA0_IRQHandler);

    UDMA_PA2M_ITConfig(I2C1_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    UDMA_PA2M_ITConfig(I2C1_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    printf("The I2C1 is hardware interface \n\r");
    printf("The speed is %d\n", I2C1_SPEED);

    if (SUCCESS == i2c_eeprom_test()) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
