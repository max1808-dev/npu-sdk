/*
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
#include "ns.h"
#ifndef _NS_I2C_H
#define _NS_I2C_H
#ifdef __cplusplus
extern "C" {
#endif

/**
  * \brief  I2C Data Direction Define
  */
typedef enum {
    I2C_DIR_WRITE                       = 0,/*!< I2C Write Flag */
    I2C_DIR_READ                        = 1,/*!< I2C Read Flag */
} I2C_DIRTypedef;

/**
  * \brief  I2C Mode Define
  */
typedef enum {
    I2C_MASTER_MODE                     = 0,/*!< I2C Master mode */
    I2C_SLAVE_MODE                      = 1,/*!< I2C Slave mode */
} I2C_ModeTypedef;

/**
  * \brief  I2C Duty Define
  */
typedef enum {
    I2C_30_DUTY                     = 0,/*!< I2C %30 duty */
    I2C_40_DUTY                     = 1,/*!< I2C %40 duty */
    I2C_50_DUTY                     = 2,/*!< I2C %50 duty */
} I2C_DutyTypedef;

/**
  * \brief  I2C Dma Data Size Define
  */
typedef enum {
    I2C_DMA_DATA_SIZE_BYTE       = 0x0,/*!< I2C DMA Data Size Byte */
    I2C_DMA_DATA_SIZE_WORD       = 0x2,/*!< I2C DMA Data Size Word */
} I2C_DmaDataSizeTypedef;

/**
  * \brief  I2C Init Struct Define
  */
typedef struct
{
    uint32_t clk;                           /*!< SCL clock config */
    uint16_t slave_addr;                    /*!< Slave addr config */
    I2C_DutyTypedef duty;                         /*!< SCL duty config */
    I2C_ModeTypedef mode;                   /*!< I2C mode config */
    ControlStatus scl_pull;                 /*!< SCL line pull up */
    ControlStatus sda_pull;                 /*!< SDA line pull up */
    ControlStatus dma_mode;                 /*!< dma mode config */
    I2C_DmaDataSizeTypedef dma_txdata_size; /*!< dma txdata size */
    I2C_DmaDataSizeTypedef dma_rxdata_size; /*!< dma rxdata size */
} I2C_InitTypeDef;

#define I2C_RX_SIZE_OFFSET                                            0x4 /*!< RX buffer size bitfield in bytes */
#define I2C_RX_CFG_OFFSET                                             0x8 /*!< RX channel configuration  */
#define I2C_TX_SIZE_OFFSET                                            0x10 /*!< TX buffer size bitfield in bytes */
#define I2C_TX_CFG_OFFSET                                             0x14 /*!< TX channel configuration field */
#define I2C_STATUS_OFFSET                                             0x24 /*!< I2C status register */
#define I2C_DIV_OFFSET                                                0x28 /*!< I2C clock divider */
#define I2C_SETUP_OFFSET                                              0x2c /*!< I2C setup configure register */
#define I2C_TXDATA_OFFSET                                             0x30 /*!< Transmit data register */
#define I2C_RXDATA_OFFSET                                             0x34 /*!< Receive data register */
#define I2C_INT_IE_OFFSET                                             0x38 /*!< Interrupt enable register */
#define I2C_SLAVE_ADDRESS_OFFSET                                      0x3c /*!< Slave address */
#define I2C_INT_CLR_OFFSET                                            0x40 /*!< Interrupt clear */
#define I2C_TXE_TIME_OFFSET                                           0x44 /*!< Set First SDA setup timing when the TX-FIFO is empty at slave mode */
#define I2C_TIME_OUT_OFFSET                                           0x48 /*!< SCL time out number */
#define I2C_DMA_RX_DATASIZE_OFFSET                                    0x64 /*!< The datasize of DMA RX channel */
#define I2C_DMA_TX_DATASIZE_OFFSET                                    0x68 /*!< The datasize of DMA TX channel */
#define I2C_SLV_HOLD_TUNE_OFFSET                                      0x6c /*!< I2C slv data-hold-time tune number */
#define I2C_TXFIFO_WM_OFFSET                                          0x7c /*!< The TX-FIFO  watermark level */
#define I2C_RXFIFO_WM_OFFSET                                          0x80 /*!< The RX-FIFO  watermark level */
#define I2C_DEBUG_OFFSET                                              0x98 /*!< The I2C internal signal for systerm debug */
#define I2C_IP_VERSION_OFFSET                                         0x9c /*!< The IP version of I2C-Controller */

 /* ===== I2C RX_SIZE Register definition ===== */
#define I2C_RX_SIZE_NUM_MASK                     BITS(0,19)                                   /*!< I2C RX SIZE: NUM Bit Mask */  
#define I2C_RX_SIZE_NUM_OFS                      0U                                          /*!< I2C RX SIZE: NUM Bit Offset */
#define I2C_RX_SIZE_NUM(regval)                  (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< I2C RX SIZE: NUM Bit Value */  
 
 /* ===== I2C RX_CFG Register definition ===== */
#define I2C_RX_CFG_RX_CONTINUOUS                BIT(0)                                      /*!< RX channel continuous mode bitfield: -1'b0: disable -1'b1: enable */
#define I2C_RX_CFG_RX_CONTINUOUS_OFS            0U                                          /*!< I2C RX CFG: RX_CONTINUOUS Bit Offset */
#define I2C_RX_CFG_RX_CONTINUOUS_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< I2C RX CFG: RX_CONTINUOUS Bit Value */  
#define I2C_RX_CFG_RX_CONTINUOUS_DISABLE             0x0UL                                              /*!< DISABLE */
#define I2C_RX_CFG_RX_CONTINUOUS_ENABLE              BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C rx_cfg rx_continuous bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rx_continuous bit.
  * \retval 1 This is a valid rx_continuous bit.
  */
#define IS_I2C_RX_CFG_RX_CONTINUOUS(regval)          (\
                                    ((regval) == I2C_RX_CFG_RX_CONTINUOUS_DISABLE             ) || \
                                    ((regval) == I2C_RX_CFG_RX_CONTINUOUS_ENABLE              )  \
                                                 )

#define I2C_RX_CFG_RX_EN                        BIT(1)                                      /*!< RX channel enable and start transfer bitfield: -1'b0: disable -1'b1: enable */
#define I2C_RX_CFG_RX_EN_OFS                    1U                                          /*!< I2C RX CFG: RX_EN Bit Offset */
#define I2C_RX_CFG_RX_EN_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< I2C RX CFG: RX_EN Bit Value */  
#define I2C_RX_CFG_RX_EN_DISABLE                     0x0UL                                              /*!< DISABLE */
#define I2C_RX_CFG_RX_EN_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C rx_cfg rx_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rx_en bit.
  * \retval 1 This is a valid rx_en bit.
  */
#define IS_I2C_RX_CFG_RX_EN(regval)                  (\
                                            ((regval) == I2C_RX_CFG_RX_EN_DISABLE             ) || \
                                            ((regval) == I2C_RX_CFG_RX_EN_ENABLE              )  \
                                                 )

#define I2C_RX_CFG_RX_CLR                       BIT(3)                                      /*!< RX channel clear and stop transfer: -1'b0: disable -1'b1: enable stop and clear the on-going transfer Note: This bit is used in dma-continuous mode only. */
#define I2C_RX_CFG_RX_CLR_OFS                   3U                                          /*!< I2C RX CFG: RX_CLR Bit Offset */
#define I2C_RX_CFG_RX_CLR_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< I2C RX CFG: RX_CLR Bit Value */  
#define I2C_RX_CFG_RX_CLR_DISABLE                    0x0UL                                              /*!< DISABLE */
#define I2C_RX_CFG_RX_CLR_ENABLE                     BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C rx_cfg rx_clr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rx_clr bit.
  * \retval 1 This is a valid rx_clr bit.
  */
#define IS_I2C_RX_CFG_RX_CLR(regval)                 (\
                                           ((regval) == I2C_RX_CFG_RX_CLR_DISABLE             ) || \
                                           ((regval) == I2C_RX_CFG_RX_CLR_ENABLE              )  \
                                                 )

 /* ===== I2C TX_SIZE Register definition ===== */
#define I2C_TX_SIZE_NUM_MASK                     BITS(0,19)                                   /*!< I2C TX SIZE: NUM Bit Mask */  
#define I2C_TX_SIZE_NUM_OFS                      0U                                          /*!< I2C TX SIZE: NUM Bit Offset */
#define I2C_TX_SIZE_NUM(regval)                  (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< I2C TX SIZE: NUM Bit Value */  
 
 /* ===== I2C TX_CFG Register definition ===== */
#define I2C_TX_CFG_TX_CONTINUOUS                BIT(0)                                      /*!< TX channel continuous mode bitfield: -1'b0: disable -1'b1: enable */
#define I2C_TX_CFG_TX_CONTINUOUS_OFS            0U                                          /*!< I2C TX CFG: TX_CONTINUOUS Bit Offset */
#define I2C_TX_CFG_TX_CONTINUOUS_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< I2C TX CFG: TX_CONTINUOUS Bit Value */  
#define I2C_TX_CFG_TX_CONTINUOUS_DISABLE             0x0UL                                              /*!< DISABLE */
#define I2C_TX_CFG_TX_CONTINUOUS_ENABLE              BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C tx_cfg tx_continuous bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid tx_continuous bit.
  * \retval 1 This is a valid tx_continuous bit.
  */
#define IS_I2C_TX_CFG_TX_CONTINUOUS(regval)          (\
                                    ((regval) == I2C_TX_CFG_TX_CONTINUOUS_DISABLE             ) || \
                                    ((regval) == I2C_TX_CFG_TX_CONTINUOUS_ENABLE              )  \
                                                 )

#define I2C_TX_CFG_TX_EN                        BIT(1)                                      /*!< TX channel enable and start transfer bitfield: -1'b0: disable -1'b1: enable */
#define I2C_TX_CFG_TX_EN_OFS                    1U                                          /*!< I2C TX CFG: TX_EN Bit Offset */
#define I2C_TX_CFG_TX_EN_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< I2C TX CFG: TX_EN Bit Value */  
#define I2C_TX_CFG_TX_EN_DISABLE                     0x0UL                                              /*!< DISABLE */
#define I2C_TX_CFG_TX_EN_ENABLE                      BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C tx_cfg tx_en bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid tx_en bit.
  * \retval 1 This is a valid tx_en bit.
  */
#define IS_I2C_TX_CFG_TX_EN(regval)                  (\
                                            ((regval) == I2C_TX_CFG_TX_EN_DISABLE             ) || \
                                            ((regval) == I2C_TX_CFG_TX_EN_ENABLE              )  \
                                                 )

#define I2C_TX_CFG_TX_CLR                       BIT(3)                                      /*!< TX channel clear and stop transfer: -1'b0: disable -1'b1: enable stop and clear the on-going transfer Note: This bit is used in dma-continuous mode only. */
#define I2C_TX_CFG_TX_CLR_OFS                   3U                                          /*!< I2C TX CFG: TX_CLR Bit Offset */
#define I2C_TX_CFG_TX_CLR_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< I2C TX CFG: TX_CLR Bit Value */  
#define I2C_TX_CFG_TX_CLR_DISABLE                    0x0UL                                              /*!< DISABLE */
#define I2C_TX_CFG_TX_CLR_ENABLE                     BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C tx_cfg tx_clr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid tx_clr bit.
  * \retval 1 This is a valid tx_clr bit.
  */
#define IS_I2C_TX_CFG_TX_CLR(regval)                 (\
                                           ((regval) == I2C_TX_CFG_TX_CLR_DISABLE             ) || \
                                           ((regval) == I2C_TX_CFG_TX_CLR_ENABLE              )  \
                                                 )

 /* ===== I2C STATUS Register definition ===== */
#define I2C_STATUS_BUSY                         BIT(0)                                      /*!< The I2C-Bus busy status flag: This bit assert when I2C-Bus data-transfer is on progress */
#define I2C_STATUS_ARB_LOST                     BIT(1)                                      /*!< I2C arbitration lost status flag: This bit assert when arbitration lost error */
#define I2C_STATUS_ARB_LOST_OFS                 1U                                          /*!< I2C STATUS: ARB_LOST Bit Offset */
#define I2C_STATUS_ARB_LOST_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< I2C STATUS: ARB_LOST Bit Value */  
#define I2C_STATUS_ACK                          BIT(2)                                      /*!< Not Acknowledge received flag This flag is set by hardware when a NACK is received after a byte transmission. It is cleared by software by setting 1 to this bit or cleared by stop condition in i2c-bus. */
#define I2C_STATUS_ACK_OFS                      2U                                          /*!< I2C STATUS: ACK Bit Offset */
#define I2C_STATUS_ACK_VAL(regval)                  (BIT(2) & ((uint32_t)(regval) << 2))        /*!< I2C STATUS: ACK Bit Value */  
#define I2C_STATUS_EOT                          BIT(3)                                      /*!< If the register of RX_SIZE/TX_SIZE has setted done, the EOT status will be asserted when the last dma-tx-transfer or dma-rx-transfer is finished on I2C-Bus: This bit assert when the last-transfer of is finish on I2C-Bus. */
#define I2C_STATUS_EOT_OFS                      3U                                          /*!< I2C STATUS: EOT Bit Offset */
#define I2C_STATUS_EOT_VAL(regval)                  (BIT(3) & ((uint32_t)(regval) << 3))        /*!< I2C STATUS: EOT Bit Value */  
#define I2C_STATUS_BYTE_ON_GOING                BIT(4)                                      /*!< A data byte finish on master receive or master This bit assert when a data byte receive/transmit is on process */
#define I2C_STATUS_TIME_OUT                     BIT(5)                                      /*!< This bit is assert when the length of low level in SCL line is bigger than config number */
#define I2C_STATUS_TIME_OUT_OFS                 5U                                          /*!< I2C STATUS: TIME_OUT Bit Offset */
#define I2C_STATUS_TIME_OUT_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< I2C STATUS: TIME_OUT Bit Value */  
#define I2C_STATUS_SLAVE_RECEIVE                BIT(9)                                      /*!< The slave receive mode: This bit assert when master send write operate to slave, so slave will read from master soon Note:this bit is only used in I2C slave mode */
#define I2C_STATUS_SLAVE_TRANSMIT               BIT(10)                                      /*!< The slave transmit mode: This bit assert when master send read operate to slave, so slave will write to master soon Note:this bit is only used in I2C slave mode */
#define I2C_STATUS_TXFIFO_EMPTY                 BIT(12)                                      /*!< This bit assert when TX-FIFO is empty */
#define I2C_STATUS_TXFIFO_FULL                  BIT(13)                                      /*!< This bit assert when TX-FIFO is full */
#define I2C_STATUS_RXFIFO_EMPTY                 BIT(15)                                      /*!< This bit assert when RX-FIFO is empty */
#define I2C_STATUS_RXFIFO_FULL                  BIT(16)                                      /*!< This bit assert when RX-FIFO is full */
#define I2C_STATUS_TXFIFO_WM                    BIT(25)                                      /*!< TX-FIFO watermark status bit */
#define I2C_STATUS_RXFIFO_WM                    BIT(26)                                      /*!< RX-FIFO watermark status bit */
#define I2C_STATUS_ADDR_ACK                     BIT(27)                                      /*!< The ack status in addr-phase of I2C-Bus: This bit assert when the address is accepted by slave and send response ack I2C-Bus */
#define I2C_STATUS_ADDR_ACK_OFS                 27U                                          /*!< I2C STATUS: ADDR_ACK Bit Offset */
#define I2C_STATUS_ADDR_ACK_VAL(regval)             (BIT(27) & ((uint32_t)(regval) << 27))        /*!< I2C STATUS: ADDR_ACK Bit Value */  
 
 /* ===== I2C DIV Register definition ===== */
#define I2C_DIV_NUM_MASK                     BITS(0,31)                                   /*!< I2C DIV: NUM Bit Mask */  
#define I2C_DIV_NUM_OFS                      0U                                          /*!< I2C DIV: NUM Bit Offset */
#define I2C_DIV_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< I2C DIV: NUM Bit Value */  
 
 /* ===== I2C SETUP Register definition ===== */
#define I2C_SETUP_WORK_MODE                    BIT(0)                                      /*!< I2C-Controller work mode selected: -1'b0: CPU mode -1'b1: DMA mode */
#define I2C_SETUP_WORK_MODE_OFS                0U                                          /*!< I2C SETUP: WORK_MODE Bit Offset */
#define I2C_SETUP_WORK_MODE_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< I2C SETUP: WORK_MODE Bit Value */  
#define I2C_SETUP_WORK_MODE_CPU                     0x0UL                                               /*!< CPU */
#define I2C_SETUP_WORK_MODE_DMA                     BIT(0)                                                   /*!< DMA */

/**
  * \brief Check the I2C setup work_mode bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid work_mode bit.
  * \retval 1 This is a valid work_mode bit.
  */
#define IS_I2C_SETUP_WORK_MODE(regval)              (\
                                        ((regval) == I2C_SETUP_WORK_MODE_CPU                 ) || \
                                        ((regval) == I2C_SETUP_WORK_MODE_DMA                 )  \
                                                 )

#define I2C_SETUP_ENABLE                       BIT(1)                                      /*!< I2C-Core enable in CPU mode: This bit assert to enable I2C-Controller */
#define I2C_SETUP_ENABLE_OFS                   1U                                          /*!< I2C SETUP: ENABLE Bit Offset */
#define I2C_SETUP_ENABLE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< I2C SETUP: ENABLE Bit Value */  
#define I2C_SETUP_START                        BIT(2)                                      /*!< Send start condition in I2C-Bus: This bit assert to send start condition in I2C-Bus */
#define I2C_SETUP_START_OFS                    2U                                          /*!< I2C SETUP: START Bit Offset */
#define I2C_SETUP_START_VAL(regval)                (BIT(2) & ((uint32_t)(regval) << 2))        /*!< I2C SETUP: START Bit Value */  
#define I2C_SETUP_STOP                         BIT(3)                                      /*!< Send stop condition in I2C-Bus: This bit assert to send stop condition in I2C-Bus */
#define I2C_SETUP_STOP_OFS                     3U                                          /*!< I2C SETUP: STOP Bit Offset */
#define I2C_SETUP_STOP_VAL(regval)                 (BIT(3) & ((uint32_t)(regval) << 3))        /*!< I2C SETUP: STOP Bit Value */  
#define I2C_SETUP_WRITE                        BIT(4)                                      /*!< The master transmit mode */
#define I2C_SETUP_WRITE_OFS                    4U                                          /*!< I2C SETUP: WRITE Bit Offset */
#define I2C_SETUP_WRITE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< I2C SETUP: WRITE Bit Value */  
#define I2C_SETUP_READ                         BIT(5)                                      /*!< The master receiver mode */
#define I2C_SETUP_READ_OFS                     5U                                          /*!< I2C SETUP: READ Bit Offset */
#define I2C_SETUP_READ_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< I2C SETUP: READ Bit Value */  
#define I2C_SETUP_ACK                          BIT(6)                                      /*!< The ack bit for hand shake which used in master or slave mode: This bit assert when not return a response */
#define I2C_SETUP_ACK_OFS                      6U                                          /*!< I2C SETUP: ACK Bit Offset */
#define I2C_SETUP_ACK_VAL(regval)                  (BIT(6) & ((uint32_t)(regval) << 6))        /*!< I2C SETUP: ACK Bit Value */  
#define I2C_SETUP_SOFT_RESET                   BIT(7)                                      /*!< The soft-reset command to I2C-Controller logic: -1'b0: DISABLE: soft-reset de-assert -1'b1: ENABLE: soft-reset assert */
#define I2C_SETUP_SOFT_RESET_OFS               7U                                          /*!< I2C SETUP: SOFT_RESET Bit Offset */
#define I2C_SETUP_SOFT_RESET_VAL(regval)           (BIT(7) & ((uint32_t)(regval) << 7))        /*!< I2C SETUP: SOFT_RESET Bit Value */  
#define I2C_SETUP_SOFT_RESET_DISABLE                0x0UL                                               /*!< DISABLE */
#define I2C_SETUP_SOFT_RESET_ENABLE                 BIT(7)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C setup soft_reset bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid soft_reset bit.
  * \retval 1 This is a valid soft_reset bit.
  */
#define IS_I2C_SETUP_SOFT_RESET(regval)             (\
                                       ((regval) == I2C_SETUP_SOFT_RESET_DISABLE             ) || \
                                       ((regval) == I2C_SETUP_SOFT_RESET_ENABLE              )  \
                                                 )

#define I2C_SETUP_TIME_OUT                     BIT(8)                                      /*!< The SCL line timeout enable: -1'b0: disable SCL timeout -1'b1: enable SCL timeout */
#define I2C_SETUP_TIME_OUT_OFS                 8U                                          /*!< I2C SETUP: TIME_OUT Bit Offset */
#define I2C_SETUP_TIME_OUT_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< I2C SETUP: TIME_OUT Bit Value */  
#define I2C_SETUP_TIME_OUT_DISABLE                  0x0UL                                               /*!< DISABLE */
#define I2C_SETUP_TIME_OUT_ENABLE                   BIT(8)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C setup time_out bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid time_out bit.
  * \retval 1 This is a valid time_out bit.
  */
#define IS_I2C_SETUP_TIME_OUT(regval)               (\
                                         ((regval) == I2C_SETUP_TIME_OUT_DISABLE             ) || \
                                         ((regval) == I2C_SETUP_TIME_OUT_ENABLE              )  \
                                                 )

#define I2C_SETUP_10BIT_ADDR                   BIT(9)                                      /*!< The 10-bit address mode enable: -1'b0: DISABLE: 7-bit address mode -1'b1: ENABLE: 10-bit address mode */
#define I2C_SETUP_10BIT_ADDR_OFS               9U                                          /*!< I2C SETUP: 10BIT_ADDR Bit Offset */
#define I2C_SETUP_10BIT_ADDR_VAL(regval)           (BIT(9) & ((uint32_t)(regval) << 9))        /*!< I2C SETUP: 10BIT_ADDR Bit Value */  
#define I2C_SETUP_10BIT_ADDR_DISABLE                0x0UL                                               /*!< DISABLE */
#define I2C_SETUP_10BIT_ADDR_ENABLE                 BIT(9)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C setup 10bit_addr bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 10bit_addr bit.
  * \retval 1 This is a valid 10bit_addr bit.
  */
#define IS_I2C_SETUP_10BIT_ADDR(regval)             (\
                                       ((regval) == I2C_SETUP_10BIT_ADDR_DISABLE             ) || \
                                       ((regval) == I2C_SETUP_10BIT_ADDR_ENABLE              )  \
                                                 )

#define I2C_SETUP_ROLE_MODE                    BIT(11)                                      /*!< The I2C-Controller is worked in Slave or Master mode: -1'b0: Master mode -1'b1: Slave mode Note: When I2C is worked in slave mode, the clk requirement should be follow as: the Tscl is bigger than 10 * Ti2c_core_clk.   */
#define I2C_SETUP_ROLE_MODE_OFS                11U                                          /*!< I2C SETUP: ROLE_MODE Bit Offset */
#define I2C_SETUP_ROLE_MODE_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< I2C SETUP: ROLE_MODE Bit Value */  
#define I2C_SETUP_ROLE_MODE_MASTER                  0x0UL                                               /*!< MASTER */
#define I2C_SETUP_ROLE_MODE_SLAVE                   BIT(11)                                                  /*!< SLAVE */

/**
  * \brief Check the I2C setup role_mode bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid role_mode bit.
  * \retval 1 This is a valid role_mode bit.
  */
#define IS_I2C_SETUP_ROLE_MODE(regval)              (\
                                        ((regval) == I2C_SETUP_ROLE_MODE_MASTER              ) || \
                                        ((regval) == I2C_SETUP_ROLE_MODE_SLAVE               )  \
                                                 )

#define I2C_SETUP_PUSH_PULL_MODE               BIT(13)                                      /*!< The SDA line push-pull enable -1'b0: OD: the SDA line is work in open-drain mode -1'b1: PP: the SDA line is work in push-pull mode */
#define I2C_SETUP_PUSH_PULL_MODE_OFS           13U                                          /*!< I2C SETUP: PUSH_PULL_MODE Bit Offset */
#define I2C_SETUP_PUSH_PULL_MODE_VAL(regval)       (BIT(13) & ((uint32_t)(regval) << 13))        /*!< I2C SETUP: PUSH_PULL_MODE Bit Value */  
#define I2C_SETUP_PUSH_PULL_MODE_OD                 0x0UL                                               /*!< OD */
#define I2C_SETUP_PUSH_PULL_MODE_PP                 BIT(13)                                                  /*!< PP */

/**
  * \brief Check the I2C setup push_pull_mode bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid push_pull_mode bit.
  * \retval 1 This is a valid push_pull_mode bit.
  */
#define IS_I2C_SETUP_PUSH_PULL_MODE(regval)         (\
                                   ((regval) == I2C_SETUP_PUSH_PULL_MODE_OD                  ) || \
                                   ((regval) == I2C_SETUP_PUSH_PULL_MODE_PP                  )  \
                                                 )

#define I2C_SETUP_SCL_PULLUP                   BIT(14)                                      /*!< The SCL line pull-up enable: -1'b0: disable pull-up resistor in SCL bus -1'b1: enable pull-up resistor in SCL bus */
#define I2C_SETUP_SCL_PULLUP_OFS               14U                                          /*!< I2C SETUP: SCL_PULLUP Bit Offset */
#define I2C_SETUP_SCL_PULLUP_VAL(regval)           (BIT(14) & ((uint32_t)(regval) << 14))        /*!< I2C SETUP: SCL_PULLUP Bit Value */  
#define I2C_SETUP_SCL_PULLUP_DISABLE                0x0UL                                               /*!< DISABLE */
#define I2C_SETUP_SCL_PULLUP_ENABLE                 BIT(14)                                                  /*!< ENABLE */

/**
  * \brief Check the I2C setup scl_pullup bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid scl_pullup bit.
  * \retval 1 This is a valid scl_pullup bit.
  */
#define IS_I2C_SETUP_SCL_PULLUP(regval)             (\
                                       ((regval) == I2C_SETUP_SCL_PULLUP_DISABLE             ) || \
                                       ((regval) == I2C_SETUP_SCL_PULLUP_ENABLE              )  \
                                                 )

#define I2C_SETUP_SDA_PULLUP                   BIT(15)                                      /*!< The SDA line pull-up enable: -1'b0: disable pull-up resistor in SDA bus -1'b1: enable pull-up resistor in SDA bus */
#define I2C_SETUP_SDA_PULLUP_OFS               15U                                          /*!< I2C SETUP: SDA_PULLUP Bit Offset */
#define I2C_SETUP_SDA_PULLUP_VAL(regval)           (BIT(15) & ((uint32_t)(regval) << 15))        /*!< I2C SETUP: SDA_PULLUP Bit Value */  
#define I2C_SETUP_SDA_PULLUP_DISABLE                0x0UL                                               /*!< DISABLE */
#define I2C_SETUP_SDA_PULLUP_ENABLE                 BIT(15)                                                  /*!< ENABLE */

/**
  * \brief Check the I2C setup sda_pullup bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid sda_pullup bit.
  * \retval 1 This is a valid sda_pullup bit.
  */
#define IS_I2C_SETUP_SDA_PULLUP(regval)             (\
                                       ((regval) == I2C_SETUP_SDA_PULLUP_DISABLE             ) || \
                                       ((regval) == I2C_SETUP_SDA_PULLUP_ENABLE              )  \
                                                 )

#define I2C_SETUP_SCL_DUTY_CYCLE_SEL_MASK      BITS(18,19)                                   /*!< I2C SETUP: SCL_DUTY_CYCLE_SEL Bit Mask */  
#define I2C_SETUP_SCL_DUTY_CYCLE_SEL_OFS       18U                                          /*!< I2C SETUP: SCL_DUTY_CYCLE_SEL Bit Offset */
#define I2C_SETUP_SCL_DUTY_CYCLE_SEL(regval)   (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< I2C SETUP: SCL_DUTY_CYCLE_SEL Bit Value */  
#define I2C_SETUP_SCL_DUTY_CYCLE_SEL_30             I2C_SETUP_SCL_DUTY_CYCLE_SEL(0)                                                 /*!< 30 */
#define I2C_SETUP_SCL_DUTY_CYCLE_SEL_40             I2C_SETUP_SCL_DUTY_CYCLE_SEL(1)                                                 /*!< 40 */
#define I2C_SETUP_SCL_DUTY_CYCLE_SEL_50             I2C_SETUP_SCL_DUTY_CYCLE_SEL(2)                                                 /*!< 50 */

/**
  * \brief Check the I2C setup scl_duty_cycle_sel bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid scl_duty_cycle_sel bits.
  * \retval 1 This is a valid scl_duty_cycle_sel bits.
  */
#define IS_I2C_SETUP_SCL_DUTY_CYCLE_SEL(regval)     (\
                               ((regval) == I2C_SETUP_SCL_DUTY_CYCLE_SEL_30                  ) || \
                               ((regval) == I2C_SETUP_SCL_DUTY_CYCLE_SEL_40                  ) || \
                               ((regval) == I2C_SETUP_SCL_DUTY_CYCLE_SEL_50                  )  \
                                                 )

#define I2C_SETUP_AUTO_END                     BIT(20)                                      /*!< The STOP condition auto send control bit. -1'b0: Enable I2C-Master send stop condition automatically when I2C-Master has detected nack phase. -1'b1: Disable I2C-Master send stop condition automatically when I2C-Master has detected nack phase. Note: this bit is used only in the Master Mode. */
#define I2C_SETUP_AUTO_END_OFS                 20U                                          /*!< I2C SETUP: AUTO_END Bit Offset */
#define I2C_SETUP_AUTO_END_VAL(regval)             (BIT(20) & ((uint32_t)(regval) << 20))        /*!< I2C SETUP: AUTO_END Bit Value */  
#define I2C_SETUP_AUTO_END_ENABLE                   0x0UL                                               /*!< ENABLE */
#define I2C_SETUP_AUTO_END_DISABLE                  BIT(20)                                                  /*!< DISABLE */

/**
  * \brief Check the I2C setup auto_end bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid auto_end bit.
  * \retval 1 This is a valid auto_end bit.
  */
#define IS_I2C_SETUP_AUTO_END(regval)               (\
                                         ((regval) == I2C_SETUP_AUTO_END_ENABLE              ) || \
                                         ((regval) == I2C_SETUP_AUTO_END_DISABLE             )  \
                                                 )

 /* ===== I2C TXDATA Register definition ===== */
#define I2C_TXDATA_TXD_MASK                     BITS(0,7)                                   /*!< I2C TXDATA: TXD Bit Mask */  
#define I2C_TXDATA_TXD_OFS                      0U                                          /*!< I2C TXDATA: TXD Bit Offset */
#define I2C_TXDATA_TXD(regval)                  (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< I2C TXDATA: TXD Bit Value */  
 
 /* ===== I2C RXDATA Register definition ===== */
#define I2C_RXDATA_RXD                          BITS(0,7)                
 
 /* ===== I2C INT_IE Register definition ===== */
#define I2C_INT_IE_EOT                          BIT(0)                                      /*!< The last transfer interrupt enable: -1'b0: disable -1'b1: enable */
#define I2C_INT_IE_EOT_OFS                      0U                                          /*!< I2C INT IE: EOT Bit Offset */
#define I2C_INT_IE_EOT_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< I2C INT IE: EOT Bit Value */  
#define I2C_INT_IE_EOT_DISABLE                       0x0UL                                              /*!< DISABLE */
#define I2C_INT_IE_EOT_ENABLE                        BIT(0)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C int_ie eot bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid eot bit.
  * \retval 1 This is a valid eot bit.
  */
#define IS_I2C_INT_IE_EOT(regval)                    (\
                                              ((regval) == I2C_INT_IE_EOT_DISABLE             ) || \
                                              ((regval) == I2C_INT_IE_EOT_ENABLE              )  \
                                                 )

#define I2C_INT_IE_ARBITRATION_LOST             BIT(1)                                      /*!< Arbitration lost interrupt enable: -1'b0: disable -1'b1: enable */
#define I2C_INT_IE_ARBITRATION_LOST_OFS         1U                                          /*!< I2C INT IE: ARBITRATION_LOST Bit Offset */
#define I2C_INT_IE_ARBITRATION_LOST_VAL(regval)     (BIT(1) & ((uint32_t)(regval) << 1))        /*!< I2C INT IE: ARBITRATION_LOST Bit Value */  
#define I2C_INT_IE_ARBITRATION_LOST_DISABLE             0x0UL                                              /*!< DISABLE */
#define I2C_INT_IE_ARBITRATION_LOST_ENABLE             BIT(1)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C int_ie arbitration_lost bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid arbitration_lost bit.
  * \retval 1 This is a valid arbitration_lost bit.
  */
#define IS_I2C_INT_IE_ARBITRATION_LOST(regval)       (\
                                 ((regval) == I2C_INT_IE_ARBITRATION_LOST_DISABLE             ) || \
                                 ((regval) == I2C_INT_IE_ARBITRATION_LOST_ENABLE              )  \
                                                 )

#define I2C_INT_IE_TXFIFO_WM                    BIT(2)                                      /*!< I2C TX-FIFO WM interrupt enable: -1'b0: disable -1'b1: enable */
#define I2C_INT_IE_TXFIFO_WM_OFS                2U                                          /*!< I2C INT IE: TXFIFO_WM Bit Offset */
#define I2C_INT_IE_TXFIFO_WM_VAL(regval)            (BIT(2) & ((uint32_t)(regval) << 2))        /*!< I2C INT IE: TXFIFO_WM Bit Value */  
#define I2C_INT_IE_TXFIFO_WM_DISABLE                 0x0UL                                              /*!< DISABLE */
#define I2C_INT_IE_TXFIFO_WM_ENABLE                  BIT(2)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C int_ie txfifo_wm bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid txfifo_wm bit.
  * \retval 1 This is a valid txfifo_wm bit.
  */
#define IS_I2C_INT_IE_TXFIFO_WM(regval)              (\
                                        ((regval) == I2C_INT_IE_TXFIFO_WM_DISABLE             ) || \
                                        ((regval) == I2C_INT_IE_TXFIFO_WM_ENABLE              )  \
                                                 )

#define I2C_INT_IE_RXFIFO_WM                    BIT(3)                                      /*!< I2C RX-FIFO WM interrupt enable: -1'b0: disable -1'b1: enable */
#define I2C_INT_IE_RXFIFO_WM_OFS                3U                                          /*!< I2C INT IE: RXFIFO_WM Bit Offset */
#define I2C_INT_IE_RXFIFO_WM_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< I2C INT IE: RXFIFO_WM Bit Value */  
#define I2C_INT_IE_RXFIFO_WM_DISABLE                 0x0UL                                              /*!< DISABLE */
#define I2C_INT_IE_RXFIFO_WM_ENABLE                  BIT(3)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C int_ie rxfifo_wm bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rxfifo_wm bit.
  * \retval 1 This is a valid rxfifo_wm bit.
  */
#define IS_I2C_INT_IE_RXFIFO_WM(regval)              (\
                                        ((regval) == I2C_INT_IE_RXFIFO_WM_DISABLE             ) || \
                                        ((regval) == I2C_INT_IE_RXFIFO_WM_ENABLE              )  \
                                                 )

#define I2C_INT_IE_TIME_OUT                     BIT(4)                                      /*!< SCL line time out interrupt enable: -1'b0: disable -1'b1: enable */
#define I2C_INT_IE_TIME_OUT_OFS                 4U                                          /*!< I2C INT IE: TIME_OUT Bit Offset */
#define I2C_INT_IE_TIME_OUT_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< I2C INT IE: TIME_OUT Bit Value */  
#define I2C_INT_IE_TIME_OUT_DISABLE                  0x0UL                                              /*!< DISABLE */
#define I2C_INT_IE_TIME_OUT_ENABLE                   BIT(4)                                                   /*!< ENABLE */

/**
  * \brief Check the I2C int_ie time_out bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid time_out bit.
  * \retval 1 This is a valid time_out bit.
  */
#define IS_I2C_INT_IE_TIME_OUT(regval)               (\
                                         ((regval) == I2C_INT_IE_TIME_OUT_DISABLE             ) || \
                                         ((regval) == I2C_INT_IE_TIME_OUT_ENABLE              )  \
                                                 )

 /* ===== I2C SLAVE_ADDRESS Register definition ===== */
#define I2C_SLAVE_ADDRESS_SLAVE_ADDRESS_MASK           BITS(0,9)                                   /*!< I2C SLAVE ADDRESS: SLAVE_ADDRESS Bit Mask */  
#define I2C_SLAVE_ADDRESS_SLAVE_ADDRESS_OFS            0U                                          /*!< I2C SLAVE ADDRESS: SLAVE_ADDRESS Bit Offset */
#define I2C_SLAVE_ADDRESS_SLAVE_ADDRESS(regval)        (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< I2C SLAVE ADDRESS: SLAVE_ADDRESS Bit Value */  
 
 /* ===== I2C INT_CLR Register definition ===== */
#define I2C_INT_CLR_EOT                          BIT(0)                                      /*!< Clear last transfer interrupt */
#define I2C_INT_CLR_EOT_OFS                      0U                                          /*!< I2C INT CLR: EOT Bit Offset */
#define I2C_INT_CLR_EOT_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< I2C INT CLR: EOT Bit Value */  
#define I2C_INT_CLR_ARBITRATION_LOST             BIT(1)                                      /*!< Clear arbitration lost interrupt */
#define I2C_INT_CLR_ARBITRATION_LOST_OFS         1U                                          /*!< I2C INT CLR: ARBITRATION_LOST Bit Offset */
#define I2C_INT_CLR_ARBITRATION_LOST_VAL(regval)     (BIT(1) & ((uint32_t)(regval) << 1))        /*!< I2C INT CLR: ARBITRATION_LOST Bit Value */  
#define I2C_INT_CLR_TIME_OUT                     BIT(4)                                      /*!< Clear SCL line time out interrupt */
#define I2C_INT_CLR_TIME_OUT_OFS                 4U                                          /*!< I2C INT CLR: TIME_OUT Bit Offset */
#define I2C_INT_CLR_TIME_OUT_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< I2C INT CLR: TIME_OUT Bit Value */  
 
 /* ===== I2C TXE_TIME Register definition ===== */
#define I2C_TXE_TIME_NUM_MASK                     BITS(0,4)                                   /*!< I2C TXE TIME: NUM Bit Mask */  
#define I2C_TXE_TIME_NUM_OFS                      0U                                          /*!< I2C TXE TIME: NUM Bit Offset */
#define I2C_TXE_TIME_NUM(regval)                  (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< I2C TXE TIME: NUM Bit Value */  
 
 /* ===== I2C TIME_OUT Register definition ===== */
#define I2C_TIME_OUT_NUM_MASK                     BITS(0,15)                                   /*!< I2C TIME OUT: NUM Bit Mask */  
#define I2C_TIME_OUT_NUM_OFS                      0U                                          /*!< I2C TIME OUT: NUM Bit Offset */
#define I2C_TIME_OUT_NUM(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< I2C TIME OUT: NUM Bit Value */  
 
 /* ===== I2C DMA_RX_DATASIZE Register definition ===== */
#define I2C_DMA_RX_DATASIZE_RX_DATASIZE_MASK             BITS(0,1)                                   /*!< I2C DMA RX DATASIZE: RX_DATASIZE Bit Mask */  
#define I2C_DMA_RX_DATASIZE_RX_DATASIZE_OFS              0U                                          /*!< I2C DMA RX DATASIZE: RX_DATASIZE Bit Offset */
#define I2C_DMA_RX_DATASIZE_RX_DATASIZE(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< I2C DMA RX DATASIZE: RX_DATASIZE Bit Value */  
#define I2C_DMA_RX_DATASIZE_RX_DATASIZE_BYTE                  I2C_DMA_RX_DATASIZE_RX_DATASIZE(0)                                       /*!< BYTE */

/**
  * \brief Check the I2C dma_rx_datasize rx_datasize bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid rx_datasize bits.
  * \retval 1 This is a valid rx_datasize bits.
  */
#define IS_I2C_DMA_RX_DATASIZE_RX_DATASIZE(regval)            (\
                                      ((regval) == I2C_DMA_RX_DATASIZE_RX_DATASIZE_BYTE                )  \
                                                 )

 /* ===== I2C DMA_TX_DATASIZE Register definition ===== */
#define I2C_DMA_TX_DATASIZE_TX_DATASIZE_MASK             BITS(0,1)                                   /*!< I2C DMA TX DATASIZE: TX_DATASIZE Bit Mask */  
#define I2C_DMA_TX_DATASIZE_TX_DATASIZE_OFS              0U                                          /*!< I2C DMA TX DATASIZE: TX_DATASIZE Bit Offset */
#define I2C_DMA_TX_DATASIZE_TX_DATASIZE(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< I2C DMA TX DATASIZE: TX_DATASIZE Bit Value */  
#define I2C_DMA_TX_DATASIZE_TX_DATASIZE_BYTE                  I2C_DMA_TX_DATASIZE_TX_DATASIZE(0)                                       /*!< BYTE */

/**
  * \brief Check the I2C dma_tx_datasize tx_datasize bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid tx_datasize bits.
  * \retval 1 This is a valid tx_datasize bits.
  */
#define IS_I2C_DMA_TX_DATASIZE_TX_DATASIZE(regval)            (\
                                      ((regval) == I2C_DMA_TX_DATASIZE_TX_DATASIZE_BYTE                )  \
                                                 )

 /* ===== I2C SLV_HOLD_TUNE Register definition ===== */
#define I2C_SLV_HOLD_TUNE_TUNE_NUM_MASK                BITS(0,8)                                   /*!< I2C SLV HOLD TUNE: TUNE_NUM Bit Mask */  
#define I2C_SLV_HOLD_TUNE_TUNE_NUM_OFS                 0U                                          /*!< I2C SLV HOLD TUNE: TUNE_NUM Bit Offset */
#define I2C_SLV_HOLD_TUNE_TUNE_NUM(regval)             (BITS(0,8) & ((uint32_t)(regval) << 0))        /*!< I2C SLV HOLD TUNE: TUNE_NUM Bit Value */  
#define I2C_SLV_HOLD_TUNE_TUNE_EN                      BIT(31)                                      /*!< Tuning enable */
#define I2C_SLV_HOLD_TUNE_TUNE_EN_OFS                  31U                                          /*!< I2C SLV HOLD TUNE: TUNE_EN Bit Offset */
#define I2C_SLV_HOLD_TUNE_TUNE_EN_VAL(regval)              (BIT(31) & ((uint32_t)(regval) << 31))        /*!< I2C SLV HOLD TUNE: TUNE_EN Bit Value */  
 
 /* ===== I2C TXFIFO_WM Register definition ===== */
#define I2C_TXFIFO_WM_CNT_MASK                     BITS(0,1)                                   /*!< I2C TXFIFO WM: CNT Bit Mask */  
#define I2C_TXFIFO_WM_CNT_OFS                      0U                                          /*!< I2C TXFIFO WM: CNT Bit Offset */
#define I2C_TXFIFO_WM_CNT(regval)                  (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< I2C TXFIFO WM: CNT Bit Value */  
 
 /* ===== I2C RXFIFO_WM Register definition ===== */
#define I2C_RXFIFO_WM_CNT_MASK                     BITS(0,1)                                   /*!< I2C RXFIFO WM: CNT Bit Mask */  
#define I2C_RXFIFO_WM_CNT_OFS                      0U                                          /*!< I2C RXFIFO WM: CNT Bit Offset */
#define I2C_RXFIFO_WM_CNT(regval)                  (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< I2C RXFIFO WM: CNT Bit Value */  
 
 /* ===== I2C DEBUG Register definition ===== */
#define I2C_DEBUG_STATUS                       BITS(0,14)                
 
 /* ===== I2C IP_VERSION Register definition ===== */
#define I2C_IP_VERSION_VERSION_NUM                  BITS(0,31)                

/* I2C control enable status input parameter check */
#define IS_I2C_ControlStatus(status)          (((status) == DISABLE) || ((status) == ENABLE))

void I2C_TimeOut_En(I2C_TypeDef* i2cx, ControlStatus status);
void I2C_TimeOut_Cfg(I2C_TypeDef* i2cx, uint16_t num);
void I2C_Interrupt_En(I2C_TypeDef* i2cx, uint32_t interrupt, ControlStatus status);
void I2C_Interrupt_Clear(I2C_TypeDef* i2cx, uint32_t interrupt);
FlagStatus I2C_Get_IntStatus(I2C_TypeDef* i2cx, uint32_t interrupt);
void I2C_SoftReset_En(I2C_TypeDef* i2cx);
void I2C_Dma_Cfg(I2C_TypeDef* i2cx, ControlStatus status);
FlagStatus I2C_Get_Status(I2C_TypeDef* i2cx, uint32_t status);
void I2C_Start(I2C_TypeDef* i2cx);
void I2C_Restart(I2C_TypeDef* i2cx);
void I2C_Stop(I2C_TypeDef* i2cx);
void I2C_ACK(I2C_TypeDef* i2cx, ControlStatus status);
void I2C_Init(I2C_TypeDef* i2cx, I2C_InitTypeDef* init);
int8_t I2C_Send_SlaveAddr(I2C_TypeDef* i2cx, uint8_t addr, I2C_DIRTypedef dir, uint32_t timeout);
int8_t I2C_Write(I2C_TypeDef* i2cx, uint8_t data, uint32_t timeout);
uint8_t I2C_Read(I2C_TypeDef* i2cx, uint8_t* data, uint32_t timeout);
void I2C_Write_En(I2C_TypeDef* i2cx);
void I2C_Read_En(I2C_TypeDef* i2cx);
void I2C_Clear_Status(I2C_TypeDef* i2cx, uint32_t status);

void I2C_Set_RxSize(I2C_TypeDef* i2cx,uint32_t rx_size);
uint32_t I2C_Get_RxSize(I2C_TypeDef* i2cx);
void I2C_Set_TxSize(I2C_TypeDef* i2cx,uint32_t tx_size);
uint32_t I2C_Get_TxSize(I2C_TypeDef* i2cx);

void I2C_Set_RxFifoWmCnt(I2C_TypeDef* i2cx,uint8_t rx_size);
uint8_t I2C_Get_RxFifoWmCnt(I2C_TypeDef* i2cx);
void I2C_Set_TxFifoWmCnt(I2C_TypeDef* i2cx,uint8_t tx_size);
uint8_t I2C_Get_TxFifoWmCnt(I2C_TypeDef* i2cx);

/*==== The following API is I2C usage example ====*/

uint32_t I2C_MasterWriteBytes(I2C_TypeDef* i2cx, uint8_t* data, uint32_t bytes);
uint32_t I2C_MasterReadBytes(I2C_TypeDef* i2cx, uint8_t* data, uint32_t bytes);
void I2C_TxDma_ContinuousEn(I2C_TypeDef* i2cx, ControlStatus status);
void I2C_RxDma_ContinuousEn(I2C_TypeDef* i2cx, ControlStatus status);
void I2C_TxDma_Start(I2C_TypeDef* i2cx, ControlStatus status);
void I2C_RxDma_Start(I2C_TypeDef* i2cx, ControlStatus status);
void I2C_TxDma_Clear(I2C_TypeDef* i2cx);
void I2C_RxDma_Clear(I2C_TypeDef* i2cx);
void I2C_DmaTxDateSize_Cfg(I2C_TypeDef* i2cx, I2C_DmaDataSizeTypedef tx_size);
void I2C_DmaRxDateSize_Cfg(I2C_TypeDef* i2cx, I2C_DmaDataSizeTypedef rx_size);
/*==== The following API is for I2C Test Case ====*/
void I2C_MasterRecvSlaveSend_Test(I2C_TypeDef* i2cx_m, I2C_TypeDef* i2cx_s, uint8_t slave_addr, uint8_t* send, uint8_t* recv, uint32_t len);
void I2C_MasterSendSlaveRecv_Test(I2C_TypeDef* i2cx_m, I2C_TypeDef* i2cx_s, uint8_t slave_addr, uint8_t* send, uint8_t* recv, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* _NS_I2C_H */
