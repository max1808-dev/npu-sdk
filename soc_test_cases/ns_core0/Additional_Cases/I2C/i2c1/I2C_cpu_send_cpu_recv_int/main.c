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

#define I2C1_SLAVE_ADDRESS7    (0x62)
#define I3_SLAVE_ADDRESS7    (0x72)

#define BUFFER_SIZE 16

uint8_t i2c_transmitter1[BUFFER_SIZE] = {0};
uint8_t i2c_receiver1[BUFFER_SIZE] = {0};
uint8_t i2c_transmitter2[BUFFER_SIZE] = {0};
uint8_t i2c_receiver2[BUFFER_SIZE] = {0};
uint8_t tx_wm_int_flag1 = 0;
uint8_t rx_wm_int_flag1 = 0;
uint8_t eot_int_flag1= 0;
uint8_t tx_wm_int_flag2 = 0;
uint8_t rx_wm_int_flag2 = 0;
uint8_t eot_int_flag2= 0;
ErrStatus state = ERROR;
ErrStatus int_state = ERROR;

/**
 * @brief handles the I2C1 interrupt
 */
void I2C1_IRQHandler(void)
{
    if(I2C_Get_IntStatus(I2C1, I2C_INT_IE_TXFIFO_WM_ENABLE) && I2C_Get_Status(I2C1, I2C_STATUS_TXFIFO_WM))
    {
        printf("I2C1 tx_fifo_wm interrupt!\n\r");
        
        I2C_Interrupt_En(I2C1, I2C_INT_IE_TXFIFO_WM_ENABLE, DISABLE);
        tx_wm_int_flag1 ++;
    }
    if(I2C_Get_IntStatus(I2C1, I2C_INT_IE_RXFIFO_WM_ENABLE) && I2C_Get_Status(I2C1, I2C_STATUS_RXFIFO_WM))
    {
        printf("I2C1 rx_fifo_wm interrupt!\n\r");
        
        I2C_Interrupt_En(I2C1, I2C_INT_IE_RXFIFO_WM_ENABLE, DISABLE);
        rx_wm_int_flag1 ++;
    }
    if(I2C_Get_IntStatus(I2C1, I2C_INT_IE_EOT_ENABLE) && I2C_Get_Status(I2C1, I2C_STATUS_EOT))
    {
        printf("I2C1 eot interrupt!\n\r");
        I2C_Interrupt_Clear(I2C1, I2C_INT_CLR_EOT);
        I2C_Interrupt_En(I2C1, I2C_INT_IE_EOT_ENABLE, DISABLE);
        eot_int_flag1 ++;
    }
}

/**
 * @brief handles the I3 interrupt
 */
void I3_IRQHandler(void)
{
    if(I2C_Get_IntStatus(I3, I2C_INT_IE_TXFIFO_WM_ENABLE) && I2C_Get_Status(I3, I2C_STATUS_TXFIFO_WM))
    {
        printf("I3 tx_fifo_wm interrupt!\n\r");
        
        I2C_Interrupt_En(I3, I2C_INT_IE_TXFIFO_WM_ENABLE, DISABLE);
        tx_wm_int_flag2 ++;
    }
    if(I2C_Get_IntStatus(I3, I2C_INT_IE_RXFIFO_WM_ENABLE) && I2C_Get_Status(I3, I2C_STATUS_RXFIFO_WM))
    {
        printf("I3 rx_fifo_wm interrupt!\n\r");
        
        I2C_Interrupt_En(I3, I2C_INT_IE_RXFIFO_WM_ENABLE, DISABLE);
        rx_wm_int_flag2 ++;
    }
    /* eot interrupt only support dma mode and master recv */
    if(I2C_Get_IntStatus(I3, I2C_INT_IE_EOT_ENABLE) && I2C_Get_Status(I3, I2C_STATUS_EOT))
    {
        printf("I3 eot interrupt!\n\r");
        I2C_Interrupt_Clear(I3, I2C_INT_CLR_EOT);
        I2C_Interrupt_En(I3, I2C_INT_IE_EOT_ENABLE, DISABLE);
        eot_int_flag2 ++;
    }
}

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint16_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/*!
    \brief      cofigure the iomux ports.
    \param[in]  none
    \param[out] none
    \retval     none
*/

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
  * \brief cofigure the I2C1 and I3 interfaces
  */
void I2C_Config(void)
{
    I2C_InitTypeDef init = {0};
    init.duty = I2C_50_DUTY;
    init.clk = 100000;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    I2C_Init(I2C1, &init);

    I2C_Set_TxSize(I2C1, BUFFER_SIZE);
    I2C_Set_RxSize(I2C1, BUFFER_SIZE);
    I2C_Set_TxFifoWmCnt(I2C1, 1);
    I2C_Set_RxFifoWmCnt(I2C1, 0);

    init.mode = I2C_SLAVE_MODE;
    init.slave_addr = I3_SLAVE_ADDRESS7;
    I2C_Init(I3, &init);

    I2C_Set_TxSize(I3, BUFFER_SIZE);
    I2C_Set_RxSize(I3, BUFFER_SIZE);
    I2C_Set_TxFifoWmCnt(I3, 1);
    I2C_Set_RxFifoWmCnt(I3, 0);
}

/**
  * \brief main
  *
  * \return int
  */
int main(void)
{
    printf("test start\n\r");
    int i;
    uint32_t timeout = 0xFFFFFFFF;

    #ifdef MISC_HAS_I2C1_HAS_CLK
    i2c1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C1_RST
    i2c1_set_rst(DISABLE);
    i2c1_set_rst(ENABLE);
    #endif
    
    iomux_config();

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt I2C1_IRQn */
    ECLIC_Register_IRQ(I2C1_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    I2C1_IRQHandler);
    /*register interrupt I3_IRQn */
    ECLIC_Register_IRQ(I3_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 2, 0,
                                    I3_IRQHandler);

    I2C_Interrupt_En(I2C1, I2C_INT_IE_EOT_ENABLE, ENABLE);
    I2C_Interrupt_En(I2C1, I2C_INT_IE_TXFIFO_WM_ENABLE, ENABLE);
    I2C_Interrupt_En(I2C1, I2C_INT_IE_RXFIFO_WM_ENABLE, ENABLE);

    I2C_Interrupt_En(I3, I2C_INT_IE_EOT_ENABLE, ENABLE);
    I2C_Interrupt_En(I3, I2C_INT_IE_TXFIFO_WM_ENABLE, ENABLE);
    I2C_Interrupt_En(I3, I2C_INT_IE_RXFIFO_WM_ENABLE, ENABLE);
    
    I2C_Config();
    for (i = 0; i < 16; i++) {
        i2c_transmitter1[i] = i + 0x80;
        i2c_transmitter2[i] = i + 0x90;
    }
    I2C_MasterSendSlaveRecv_Test(I2C1, I3, I3_SLAVE_ADDRESS7, i2c_transmitter1, i2c_receiver1, 16);

    state = MemoryCompare(i2c_transmitter1, i2c_receiver1, 16);

    I2C_MasterRecvSlaveSend_Test(I2C1, I3, I3_SLAVE_ADDRESS7, i2c_transmitter2, i2c_receiver2, 16);
    
    state &= MemoryCompare(i2c_transmitter2, i2c_receiver2, 16);

    /* delay 1ms for excute master recv eot interrupt and print it*/
    delay_1ms(1);

    if(rx_wm_int_flag1 && tx_wm_int_flag1 && eot_int_flag1 && tx_wm_int_flag2 && rx_wm_int_flag2 && eot_int_flag2)
    {
        int_state = SUCCESS;
    }

    if (state && int_state) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
