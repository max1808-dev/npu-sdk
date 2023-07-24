/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier Apache-2.0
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

#include "ns_i2c.h"
#include "ns_conf.h"

/**
  * \brief I2C set rx size
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param rx_size i2c rx size
  */
void I2C_Set_RxSize(I2C_TypeDef* I2Cx, uint32_t rx_size)
{
    
    I2Cx->RX_SIZE = rx_size;
}

/**
  * \brief I2C set rx size
  * \param I2Cx where x can be to select the I2C peripheral.
  * \retval size i2c rx size
  */
uint32_t I2C_Get_RxSize(I2C_TypeDef* I2Cx)
{
    uint32_t rx_size = 0;
    rx_size = I2Cx->RX_SIZE;
    return rx_size;
}

/**
  * \brief I2C set tx size
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param tx_size i2c tx size
  */
void I2C_Set_TxSize(I2C_TypeDef* I2Cx,uint32_t tx_size)
{
    I2Cx->TX_SIZE = tx_size;
}

/**
  * \brief I2C set tx size
  * \param I2Cx where x can be to select the I2C peripheral.
  * \retval size i2c tx size
  */
uint32_t I2C_Get_TxSize(I2C_TypeDef* I2Cx)
{
    uint32_t tx_size = 0;
    tx_size = I2Cx->TX_SIZE;
    return tx_size;
}

/**
  * \brief I2C tx dma mode config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_TxDma_ContinuousEn(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->TX_CFG |= I2C_TX_CFG_TX_CONTINUOUS_ENABLE;
    } else {
        I2Cx->TX_CFG &= ~(I2C_TX_CFG_TX_CONTINUOUS_ENABLE);
    }
}

/**
  * \brief I2C rx dma mode config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_RxDma_ContinuousEn(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->RX_CFG |= I2C_RX_CFG_RX_CONTINUOUS_ENABLE;
    } else {
        I2Cx->RX_CFG &= ~(I2C_RX_CFG_RX_CONTINUOUS_ENABLE);
    }
}

/**
  * \brief I2C tx dma start enable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_TxDma_Start(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->TX_CFG |= I2C_TX_CFG_TX_EN_ENABLE;
    } else {
        I2Cx->TX_CFG &= ~(I2C_TX_CFG_TX_EN_ENABLE);
    }
}

/**
  * \brief I2C rx dma start enable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_RxDma_Start(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->RX_CFG |= I2C_RX_CFG_RX_EN_ENABLE;
    } else {
        I2Cx->RX_CFG &= ~(I2C_RX_CFG_RX_EN_ENABLE);
    }
}

/**
  * \brief I2C tx fifo channel clear
  * \param I2Cx where x can be to select the I2C peripheral.
  * \note Only used in continuous mode(this function causes a soft_reset)
  */
void I2C_TxDma_Clear(I2C_TypeDef* I2Cx)
{
    I2Cx->TX_CFG |= I2C_TX_CFG_TX_CLR_ENABLE;
}

/**
  * \brief I2C rx fifo channel clear
  * \param I2Cx where x can be to select the I2C peripheral.
  * \note Only used in continuous mode(this function causes a soft_reset)
  */
void I2C_RxDma_Clear(I2C_TypeDef* I2Cx)
{
    I2Cx->RX_CFG |= I2C_RX_CFG_RX_CLR_ENABLE;
}

/**
  * \brief I2C Clk div config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param div clk div number
  */
static inline void I2C_Clk_Cfg(I2C_TypeDef* I2Cx, uint32_t div)
{
    I2Cx->DIV = div;
}

/**
  * \brief I2C core mode enable/disable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void I2C_Control_En(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->SETUP |= I2C_SETUP_ENABLE;
    } else {
        I2Cx->SETUP &= ~(I2C_SETUP_ENABLE);
    }
}

/**
  * \brief I2C write enable
  * \param I2Cx where x can be to select the I2C peripheral.
  */
void I2C_Write_En(I2C_TypeDef* I2Cx)
{
    I2Cx->SETUP |= I2C_SETUP_WRITE;
}

/**
  * \brief I2C read enable
  * \param I2Cx where x can be to select the I2C peripheral.
  */
void I2C_Read_En(I2C_TypeDef* I2Cx)
{
    I2Cx->SETUP |= I2C_SETUP_READ;
}

/**
  * \brief I2C timeout enable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_TimeOut_En(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->SETUP |= I2C_SETUP_TIME_OUT_ENABLE;
    } else {
        I2Cx->SETUP &= ~(I2C_SETUP_TIME_OUT_ENABLE);
    }
}

/**
  * \brief I2C 10bit addr mode enable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void I2C_10BitAddr_En(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->SETUP |= I2C_SETUP_10BIT_ADDR_ENABLE;
    } else {
        I2Cx->SETUP &= ~(I2C_SETUP_10BIT_ADDR_ENABLE);
    }
}

/**
  * \brief I2C slave mode
  * \param I2Cx where x can be to select the I2C peripheral.
  */
static inline void I2C_Slave_Cfg(I2C_TypeDef* I2Cx)
{
    I2Cx->SETUP |= I2C_SETUP_ROLE_MODE_SLAVE;
}

/**
  * \brief I2C master mode
  * \param I2Cx where x can be to select the I2C peripheral.
  */
static inline void I2C_Master_Cfg(I2C_TypeDef* I2Cx)
{
    I2Cx->SETUP |= I2C_SETUP_ROLE_MODE_MASTER;
}

/**
  * \brief I2C SCL io pull enable/disable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void I2C_SCLPull_En(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->SETUP |= I2C_SETUP_SCL_PULLUP_ENABLE;
    } else {
        I2Cx->SETUP &= ~(I2C_SETUP_SCL_PULLUP_ENABLE);
    }
}

/**
  * \brief I2C SDA io pull enable/disable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void I2C_SDAPull_En(I2C_TypeDef* I2Cx, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->SETUP |= I2C_SETUP_SDA_PULLUP_ENABLE;
    } else {
        I2Cx->SETUP &= ~(I2C_SETUP_SDA_PULLUP_ENABLE);
    }
}

/**
  * \brief I2C interrupt enable config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param interrupt
  *     \arg I2C_EOT_INT_IE_ENABLE
  *     \arg I2C_ARBITRATION_LOST_INT_IE_ENABLE
  *     \arg I2C_TXFIFO_WM_INT_IE_ENABLE
  *     \arg I2C_RXFIFO_WM_INT_IE_ENABLE
  *     \arg I2C_TIME_OUT_INT_IE_ENABLE
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_Interrupt_En(I2C_TypeDef* I2Cx, uint32_t interrupt, ControlStatus status)
{
    
    if (ENABLE == status) {
        I2Cx->INT_IE |= interrupt;
    } else {
        I2Cx->INT_IE &= ~(interrupt);
    }
}

/**
  * \brief I2C slave addr config
  *
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param addr i2c config slave addr while in slave mode
  */
static inline void I2C_SlaveAddr_Cfg(I2C_TypeDef* I2Cx, uint16_t addr)
{
    I2Cx->SLAVE_ADDRESS &= ~(I2C_SLAVE_ADDRESS_SLAVE_ADDRESS_MASK);
    I2Cx->SLAVE_ADDRESS |= I2C_SLAVE_ADDRESS_SLAVE_ADDRESS(addr);
}

/**
  * \brief I2C interrupt clear
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param interrupt
  *     \arg I2C_INT_CLR_EOT
  *     \arg I2C_INT_CLR_ARBITRATION_LOST
  *     \arg I2C_INT_CLR_TIME_OUT
  */
void I2C_Interrupt_Clear(I2C_TypeDef* I2Cx, uint32_t interrupt)
{
    I2Cx->INT_CLR |= interrupt;
}

/**
  * \brief I2C Interrupt enable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param interrupt
  *     \arg I2C_INT_IE_EOT_ENABLE
  *     \arg I2C_INT_IE_ARBITRATION_LOST_INT_IE_ENABLE
  *     \arg I2C_INT_IE_TXFIFO_WM_ENABLE
  *     \arg I2C_INT_IE_RXFIFO_WM_ENABLE
  *     \arg I2C_INT_IE_TIME_OUT_INT_IE_ENABLE
  * \return status
  */
FlagStatus I2C_Get_IntStatus(I2C_TypeDef* I2Cx, uint32_t interrupt)
{
    if (interrupt == ((I2Cx->INT_IE) & interrupt)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * \brief I2C TXE time config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param time the time between txe_clr and SCL release for first bit
  */
static inline void I2C_TxeTime_Cfg(I2C_TypeDef* I2Cx, uint8_t time)
{
    I2Cx->TXE_TIME = time;
}

/**
  * \brief I2C time out num config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param num time out number
  */
void I2C_TimeOut_Cfg(I2C_TypeDef* I2Cx, uint16_t num)
{
    I2Cx->TIME_OUT = num;
}

/**
  * \brief I2C software reset
  * \param I2Cx where x can be to select the I2C peripheral.
  */
void I2C_SoftReset_En(I2C_TypeDef* I2Cx)
{
    I2Cx->SETUP |= I2C_SETUP_SOFT_RESET_ENABLE;
    I2Cx->SETUP &= ~(I2C_SETUP_SOFT_RESET_ENABLE);
}

/**
  * \brief I2C dma mode enable/disable
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_Dma_Cfg(I2C_TypeDef* I2Cx, ControlStatus status)
{
    if (ENABLE == status) {
        I2Cx->SETUP |= I2C_SETUP_WORK_MODE_DMA;
    } else {
        I2Cx->SETUP &= ~(I2C_SETUP_WORK_MODE_DMA);
    }
}

/**
  * \brief I2C get status
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg I2C_STATUS_BUSY
  *     \arg I2C_STATUS_ARB_LOST
  *     \arg I2C_STATUS_ACK
  *     \arg I2C_STATUS_EOT
  *     \arg I2C_STATUS_BYTE_ON_GOING
  *     \arg I2C_STATUS_TIME_OUT
  *     \arg I2C_STATUS_I2C_SLAVE_RECEIVE
  *     \arg I2C_STATUS_SLAVE_TRANSMIT
  *     \arg I2C_STATUS_TXFIFO_EMPTY
  *     \arg I2C_STATUS_TXFIFO_FULL
  *     \arg I2C_STATUS_RXFIFO_EMPTY
  *     \arg I2C_STATUS_RXFIFO_FULL
  *     \arg I2C_STATUS_TXFIFO_WM
  *     \arg I2C_STATUS_RXFIFO_WM
  *     \arg I2C_STATUS_ADDR_ACK
  * \return FlagStatus
  */
FlagStatus I2C_Get_Status(I2C_TypeDef* I2Cx, uint32_t status)
{
    if (status == ((I2Cx->STATUS) & status)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * \brief I2C clear status
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg I2C_STATUS_ARB_LOST
  *     \arg I2C_STATUS_EOT
  *     \arg I2C_STATUS_TIME_OUT
  *     \arg I2C_STATUS_ADDR_ACK
  */
void I2C_Clear_Status(I2C_TypeDef* I2Cx, uint32_t status)
{
    I2Cx->STATUS |= status;
}

/**
  * \brief I2C send start commond
  * \param I2Cx where x can be to select the I2C peripheral.
  */
void I2C_Start(I2C_TypeDef* I2Cx)
{
    while (I2C_Get_Status(I2Cx, I2C_STATUS_BUSY)) {}
    I2Cx->SETUP |= I2C_SETUP_START;
}

/**
  * \brief I2C send restart commond
  * \param I2Cx where x can be to select the I2C peripheral.
  */
void I2C_Restart(I2C_TypeDef* I2Cx)
{
    I2Cx->SETUP |= I2C_SETUP_START;
}

/**
  * \brief I2C send stop commond
  * \param I2Cx where x can be to select the I2C peripheral.
  */
void I2C_Stop(I2C_TypeDef* I2Cx)
{
    I2Cx->SETUP |= I2C_SETUP_STOP;
    while(I2Cx->SETUP & I2C_SETUP_STOP){}
}

/**
  * \brief I2C ACK ENABLE
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void I2C_ACK(I2C_TypeDef* I2Cx, ControlStatus status)
{
    if (ENABLE == status) {
        I2Cx->SETUP &= ~(I2C_SETUP_ACK);
    } else {
        I2Cx->SETUP |= I2C_SETUP_ACK;
    }
}

/**
  * \brief DMA tx data size config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param size tx data size
  */
void I2C_DmaTxDateSize_Cfg(I2C_TypeDef* I2Cx, I2C_DmaDataSizeTypedef size)
{
    I2Cx->DMA_TX_DATASIZE = size;
}

/**
  * \brief DMA rx data size config
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param size rx data size
  */
void I2C_DmaRxDateSize_Cfg(I2C_TypeDef* I2Cx, I2C_DmaDataSizeTypedef size)
{
    I2Cx->DMA_RX_DATASIZE = size;
}

/**
  * \brief I2C set SCL duty
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param duty after scl rise time
  *     \arg I2C_SETUP_SCL_DUTY_CYCLE_SEL_30
  *     \arg I2C_SETUP_SCL_DUTY_CYCLE_SEL_40
  *     \arg I2C_SETUP_SCL_DUTY_CYCLE_SEL_50
  */
void I2C_Set_SclDuty(I2C_TypeDef* I2Cx, uint32_t duty)
{
    assert_param(IS_I2C_SCL_DUTY_CYCLE_SEL(duty));
    I2Cx->SETUP &= ~(I2C_SETUP_SCL_DUTY_CYCLE_SEL_MASK);
    switch (duty) {
        case I2C_30_DUTY:
            I2Cx->SETUP |= I2C_SETUP_SCL_DUTY_CYCLE_SEL_30;
            break;
        case I2C_40_DUTY:
            I2Cx->SETUP |= I2C_SETUP_SCL_DUTY_CYCLE_SEL_40;
            break;
        case I2C_50_DUTY:
            I2Cx->SETUP |= I2C_SETUP_SCL_DUTY_CYCLE_SEL_50;
            break;
        default:
            break;
    }
}

/**
  * \brief  Initializes the I2Cx peripheral according to the specified
  *         parameters in the I2C_InitStruct.
  * \param  I2Cx where x can be to select the I2C peripheral.
  * \param  init pointer to a I2C_InitTypeDef structure that
  *         contains the configuration information for the specified I2C peripheral.
  */
void I2C_Init(I2C_TypeDef* I2Cx, I2C_InitTypeDef* init)
{
    uint32_t clk_div = 0;
    I2C_Dma_Cfg(I2Cx, DISABLE);
    I2C_Control_En(I2Cx, DISABLE);
    I2C_SoftReset_En(I2Cx);
    I2C_Set_SclDuty(I2Cx, init->duty);
    switch (init->duty) {
        case I2C_30_DUTY:
        case I2C_50_DUTY:
            clk_div = ((SystemCoreClock / init->clk) / 6) - 1;
            break;
        case I2C_40_DUTY:
            clk_div = ((SystemCoreClock / init->clk) / 5) - 1;
            break;
        default:
            break;
    }
    I2C_Clk_Cfg(I2Cx, clk_div);
    switch (init->mode) {
        case I2C_MASTER_MODE:
            I2C_Master_Cfg(I2Cx);
            break;
        case I2C_SLAVE_MODE:
            I2C_Slave_Cfg(I2Cx);
            break;
        default:
            break;
    }
    I2C_SlaveAddr_Cfg(I2Cx, init->slave_addr);
    I2C_SCLPull_En(I2Cx, init->scl_pull);
    I2C_SDAPull_En(I2Cx, init->sda_pull);
    I2C_Control_En(I2Cx, ENABLE);
    I2C_DmaTxDateSize_Cfg(I2Cx, init->dma_txdata_size);
    I2C_DmaRxDateSize_Cfg(I2Cx, init->dma_rxdata_size);
}

/**
  * \brief I2C set rx fifo watermark count
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param rx_size i2c rx fifo watermark count
  */
void I2C_Set_RxFifoWmCnt(I2C_TypeDef* I2Cx,uint8_t rx_size)
{
    I2Cx->RXFIFO_WM = rx_size;
}

/**
  * \brief I2C get rx fifo watermark count
  * \param I2Cx where x can be to select the I2C peripheral.
  * \retval rx_size
  */
uint8_t I2C_Get_RxFifoWmCnt(I2C_TypeDef* I2Cx)
{
    uint8_t rx_size = 0;
    rx_size = I2Cx->RXFIFO_WM;
    return rx_size;
}

/**
  * \brief I2C set tx fifo watermark count
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param tx_size i2c tx fifo watermark count
  */
void I2C_Set_TxFifoWmCnt(I2C_TypeDef* I2Cx,uint8_t tx_size)
{
    I2Cx->TXFIFO_WM = tx_size;
}

/**
  * \brief I2C get tx fifo watermark count
  * \param I2Cx where x can be to select the I2C peripheral.
  * \retval tx_size
  */
uint8_t I2C_Get_TxFifoWmCnt(I2C_TypeDef* I2Cx)
{
    uint8_t tx_size = 0;
    tx_size = I2Cx->TXFIFO_WM;
    return tx_size;
}

/**
  * \brief I2C send slave addr
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param addr slave addr without r/w bit
  * \param dir
  *     \arg I2C_DIR_WRITE
  *     \arg I2C_DIR_READ
  * \param timeout wait status times
  * \retval 0 ok
  * \retval -1 send slave addr timeout
  */
int8_t I2C_Send_SlaveAddr(I2C_TypeDef* I2Cx, uint8_t addr, I2C_DIRTypedef dir, uint32_t timeout)
{
    uint8_t send_data = (addr << 1) | dir;
    I2Cx->TXDATA = send_data;
    I2C_Write_En(I2Cx);
    while (I2C_Get_Status(I2Cx, I2C_STATUS_BYTE_ON_GOING)) {
        if (!timeout--) {
            return -1;
        }
    }
    return 0;
}

/**
  * \brief I2C write data to slave
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param data write data
  * \param timeout wait status times
  * \retval 0 ok
  * \retval -1 write data timeout
  */
int8_t I2C_Write(I2C_TypeDef* I2Cx, uint8_t data, uint32_t timeout)
{
    I2Cx->TXDATA = data;
    if (I2Cx->SETUP & I2C_SETUP_ROLE_MODE_SLAVE) {
        /* Slave mode */
        while (!I2C_Get_Status(I2Cx, I2C_STATUS_TXFIFO_EMPTY)) {
            if (!timeout--) {
                return -1;
            }
        }
    } else {
        /* Master mode */
        I2C_Write_En(I2Cx);
        while (I2C_Get_Status(I2Cx, I2C_STATUS_BYTE_ON_GOING)) {
            if (!timeout--) {
                return -1;
            }
        }
    }
    return 0;
}

/**
  * \brief I2C read data from slave
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param data read data
  * \param timeout wait status times
  * \retval 0 ok
  * \retval -1 read data timeout
  */
uint8_t I2C_Read(I2C_TypeDef* I2Cx, uint8_t* data, uint32_t timeout)
{
    if (I2Cx->SETUP & I2C_SETUP_ROLE_MODE_SLAVE) {
        /* Slave mode */
        while (!I2C_Get_Status(I2Cx, I2C_STATUS_SLAVE_TRANSMIT)) {
            if (!timeout--) {
                return -1;
            }
        }
    } else {
        /* Master mode */
        I2C_Read_En(I2Cx);
        while (I2C_Get_Status(I2Cx, I2C_STATUS_BYTE_ON_GOING)) {
            if (!timeout--) {
                return -1;
            }
        }
    }
    *data = I2Cx->RXDATA;
    return 0;
}

/**
  * \brief I2C write data to slave
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param data write data
  * \param timeout wait status times
  *
  * \retval 0 ok
  */
static int8_t I2C_Send(I2C_TypeDef* I2Cx, uint8_t data, uint32_t timeout)
{
    I2Cx->TXDATA = data;
    if (I2Cx->SETUP & I2C_SETUP_ROLE_MODE_SLAVE) {
    } else {
        I2C_Write_En(I2Cx);
    }
    
    return 0;
}

/**
  * \brief I2C read data from slave
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param timeout wait status times
  * \retval data read data
  */
static uint8_t I2C_Recv(I2C_TypeDef* I2Cx ,uint32_t timeout)
{
    uint8_t data;
    if (I2Cx->SETUP & I2C_SETUP_ROLE_MODE_SLAVE) {
    } else {
        I2C_Read_En(I2Cx);
    }
    data = I2Cx->RXDATA;
    return data;
}

/*==== The following API is I2C usage example ====*/
/**
  * \brief I2C master write
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param data write data
  * \param bytes write data bytes
  * \retval 0 ok
  * \retval -1 error
  */
uint32_t I2C_MasterWriteBytes(I2C_TypeDef* I2Cx,uint8_t* data, uint32_t bytes)
{
    uint32_t timeout = 0xFFFFFFFF;
#ifndef FIFO_SELF_TEST
    I2C_Set_TxSize(I2Cx,bytes);
#endif
    /* send slave address to I2C bus */
    for (int i = 0; i < bytes; i++) {
        while (I2C_Get_Status(I2Cx, I2C_STATUS_TXFIFO_FULL)) {
            if (!timeout--) {
                return -1;
            }
        }
        I2C_Send(I2Cx, data[i], timeout);
    }
#ifndef FIFO_SELF_TEST
    while(I2C_Get_TxSize(I2Cx)>0) {};
#endif
    return 0;
}

/**
  * \brief I2C master read
  * \param I2Cx where x can be to select the I2C peripheral.
  * \param data read data
  * \param bytes read data bytes
  * \retval 0 ok
  * \retval -1 error
  */
uint32_t I2C_MasterReadBytes(I2C_TypeDef* I2Cx, uint8_t* data, uint32_t bytes)
{
    uint32_t timeout = 0xFFFF;
#ifndef FIFO_SELF_TEST
    I2C_Set_RxSize(I2Cx,bytes);
#endif
    /* config acknowledge */
    I2C_ACK(I2Cx, ENABLE);
    for (int i = 0; i < bytes; i++) {
        if(i == (bytes - 1)) {
            I2C_ACK(I2Cx, DISABLE);
        }
        while (I2C_Get_Status(I2Cx, I2C_STATUS_RXFIFO_EMPTY)) {
            if (!timeout--) {
                return -1;
            }
        }
        I2C_Read_En(I2Cx);
        data[i] = I2C_Recv(I2Cx, timeout);
    }
#ifndef FIFO_SELF_TEST
    while(I2C_Get_RxSize(I2Cx)>0) {};
#endif
    return 0;
}

/*==== The following API is for I2C Test Case ====*/
/**
  * \brief this api for master receive slave send test case
  * \param i2cx_m master i2c
  * \param i2cx_s slave i2c
  * \param slave_addr slave i2c slave addr
  * \param send slave i2c need to send data
  * \param recv master i2c receive data
  * \param len data length, len(send) == len(recv)
  */
void I2C_MasterRecvSlaveSend_Test(I2C_TypeDef* i2cx_m, I2C_TypeDef* i2cx_s, uint8_t slave_addr, uint8_t* send, uint8_t* recv, uint32_t len)
{
    /* send a start condition to I2C bus */
    I2C_Start(i2cx_m);
    /* send slave address to I2C bus */
    I2C_Send_SlaveAddr(i2cx_m, slave_addr, I2C_DIR_READ, 0xFFFFFFFF);
    while (!I2C_Get_Status(i2cx_s, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(i2cx_s,I2C_STATUS_ADDR_ACK );
    while (!I2C_Get_Status(i2cx_m, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(i2cx_m,I2C_STATUS_ADDR_ACK );
    I2C_ACK(i2cx_m, ENABLE);
    for (int i = 0; i < len; i++) {
        if (i == (len - 1)) {
            /* disable acknowledge */
            I2C_ACK(i2cx_m, DISABLE);
        }
        /* send a data byte */
        i2cx_s->TXDATA = send[i];
        I2C_Read_En(i2cx_m);
        while (!I2C_Get_Status(i2cx_s, I2C_STATUS_TXFIFO_EMPTY)) {}
        while (I2C_Get_Status(i2cx_m, I2C_STATUS_BYTE_ON_GOING)) {}
        /* read a data from I2C_DATA */
        recv[i] = i2cx_m->RXDATA;
    }
    /* send a stop condition to I2C bus */
    I2C_Stop(i2cx_m);
}

/**
  * \brief this api for master send slave receive test case
  * \param i2cx_m master i2c
  * \param i2cx_s slave i2c
  * \param slave_addr slave i2c slave addr
  * \param send master i2c need to send data
  * \param recv slave i2c receive data
  * \param len data length, len(send) == len(recv)
  */
void I2C_MasterSendSlaveRecv_Test(I2C_TypeDef* i2cx_m, I2C_TypeDef* i2cx_s, uint8_t slave_addr, uint8_t* send, uint8_t* recv, uint32_t len)
{
    uint32_t addr;
    while (I2C_Get_Status(i2cx_m, I2C_STATUS_BUSY)) {}
    /* send a start condition to I2C bus */
    I2C_Start(i2cx_m);
    /* send slave address to I2C bus */
    I2C_Send_SlaveAddr(i2cx_m, slave_addr, I2C_DIR_WRITE, 0xFFFFFFFF);
    while (I2C_Get_Status(i2cx_m, I2C_STATUS_BYTE_ON_GOING)) {}
    while (I2C_Get_Status(i2cx_m, I2C_STATUS_ACK)) {}
    
    /* read slave address from I2C_DATA */
    addr = i2cx_s->RXDATA;
    for (int i = 0; i < len; i++) {
        /* send a data byte */
        i2cx_m->TXDATA = send[i];
        I2C_Write_En(i2cx_m);
        while (I2C_Get_Status(i2cx_m, I2C_STATUS_BYTE_ON_GOING)) {}
        while (I2C_Get_Status(i2cx_s, I2C_STATUS_RXFIFO_FULL)) {}
        /* read a data from I2C_DATA */
        recv[i] = i2cx_s->RXDATA;
    }
    /* send a stop condition to I2C bus */
    I2C_Stop(i2cx_m);
}
