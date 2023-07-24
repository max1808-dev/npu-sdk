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

#define SOC_CLK                (SystemCoreClock)
#define TEST_I2C_BASE          (I2C1)
#define I2C1_SPEED             (100000)
#define I2C1_SLAVE_ADDRESS7    (0x62)
#define I3_SLAVE_ADDRESS7    (0x72)
#define ARRAYNUM(arr_nanme)    (uint32_t)(sizeof(arr_nanme) / sizeof(*(arr_nanme)))
#define BUFFER_SIZE            (10)
#define SRC_OFFSET   0x1F800
#define DST_OFFSET   0x1FC00

uint8_t I2C1_buff_tx[BUFFER_SIZE] = {0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa};
uint8_t I3_buff_rx[BUFFER_SIZE] = {0};
__IO ErrStatus state = ERROR;
uint8_t interrupt_time_tx = 0;
uint8_t interrupt_time_rx = 0;
UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};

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

void iomux_config(void)
{
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I2C1_SCL_IOF_OVAL, I2C1_SCL_PAD_SEL,  I2C1_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I2C1_SDA_IOF_OVAL, I2C1_SDA_PAD_SEL,  I2C1_SDA_HS_SEL, 0, 0);
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I3_SCL_IOF_OVAL, I3_SCL_IOF_OVAL, I3_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_oval_cfg(IOMUX_BASE,I3_SDA_IOF_OVAL, I3_SDA_IOF_OVAL, I3_SDA_HS_SEL, 0, 0);

      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I2C1_SCL_IOF_OVAL, I2C1_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I2C1_SDA_IOF_OVAL, I2C1_SDA_HS_SEL, 0, 0);
      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I3_SCL_IOF_OVAL, I3_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_pullup_cfg(IOMUX_BASE,I3_SDA_IOF_OVAL, I3_SDA_HS_SEL, 0, 0);

      iomux_ls_iof_ival_cfg(IOMUX_BASE,I2C1_SCL_IOF_IVAL, I2C1_SCL_PAD_SEL, I2C1_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_ival_cfg(IOMUX_BASE,I2C1_SDA_IOF_IVAL, I2C1_SDA_PAD_SEL, I2C1_SDA_HS_SEL, 0, 0);
      iomux_ls_iof_ival_cfg(IOMUX_BASE,I3_SCL_IOF_IVAL, I3_SCL_IOF_OVAL, I3_SCL_HS_SEL, 0, 0);
      iomux_ls_iof_ival_cfg(IOMUX_BASE,I3_SDA_IOF_IVAL, I3_SDA_IOF_OVAL, I3_SDA_HS_SEL, 0, 0);

}

/**
  * \brief cofigure the I2C1 and I3 interfaces
  */
void I2C_Config(void)
{
    I2C_InitTypeDef init = {0};
    init.duty = I2C_50_DUTY;
    init.clk = I2C1_SPEED;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    init.dma_mode = ENABLE;
    init.dma_txdata_size = I2C_DMA_DATA_SIZE_BYTE;
    I2C_Init(TEST_I2C_BASE, &init);

    init.mode = I2C_SLAVE_MODE;
    init.dma_mode = ENABLE;
    init.slave_addr = I3_SLAVE_ADDRESS7;
    init.dma_rxdata_size = I2C_DMA_DATA_SIZE_BYTE;
    I2C_Init(I3, &init);
}

/**
 * \brief UDMA IRQ Handler
 */
void UDMA0_IRQHandler(void)
{
    if (UDMA_PA2M_GetITStatus(I2C1_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        if(interrupt_time_tx > 3){
            UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_DISABLE;
            UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C1_I2C_DMA_TX;
            UDMA_PAM2M_Init(I2C1_I2C_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);
        }
        UDMA_PA2M_ClearITStatus(I2C1_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        interrupt_time_tx ++;
    }
    if (UDMA_PA2M_GetITStatus(I3_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        if(interrupt_time_rx > 3){
            UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_DISABLE;
            UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I3_I2C_DMA_RX;
            UDMA_PAM2M_Init(I3_I2C_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);
        }
        UDMA_PA2M_ClearITStatus(I3_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        interrupt_time_rx ++;
    }
}

/**
  * \brief main
  *
  * \return int
  */
int main(void)
{
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    uint32_t *dst_base_addr = (uint32_t *)(TEST_SRAM_MEM_BASE + DST_OFFSET);
    uint32_t *src_base_addr = (uint32_t *)(TEST_SRAM_MEM_BASE + SRC_OFFSET);
    memset((uint32_t *)dst_base_addr, 0, BUFFER_SIZE * 4);
    memcpy((uint32_t *)src_base_addr, (uint32_t *)I2C1_buff_tx, BUFFER_SIZE * 4);

    #ifdef MISC_HAS_I2C1_HAS_CLK
    i2c1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C1_RST
    i2c1_set_rst(DISABLE);
    i2c1_set_rst(ENABLE);
    #endif
    
    #ifdef MISC_HAS_UDMA0_HAS_CLK
    udma0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA0_RST
    udma0_set_rst(DISABLE);
    udma0_set_rst(ENABLE);
    #endif

    printf("i2c master transmit dma slave dma receive test\n");
    iomux_config();

    I2C_Config();

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt UDMA_IRQn */
    ECLIC_Register_IRQ(UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    UDMA0_IRQHandler);

    UDMA_PA2M_ITConfig(I2C1_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    UDMA_PA2M_ITConfig(I3_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    /* send a start condition to I2C bus */
    I2C_Start(I2C1);
    /* send slave address to I2C bus */
    I2C_Send_SlaveAddr(I2C1, I3_SLAVE_ADDRESS7, I2C_DIR_WRITE, 0xFF);
    while (!I2C_Get_Status(I3, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I3, I2C_STATUS_ADDR_ACK);
    while (!I2C_Get_Status(I2C1, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C1, I2C_STATUS_ADDR_ACK);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(&(I2C1->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(src_base_addr) ;
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C1_I2C_DMA_TX;  
    UDMA_PAM2M_Init(I2C1_I2C_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(&(I3->RXDATA));
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I3_I2C_DMA_RX;
    UDMA_PAM2M_Init(I3_I2C_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);

    /* config i2c dma mode and size */
    I2C_Set_TxSize(I2C1, BUFFER_SIZE);
    I2C_Set_RxSize(I3, BUFFER_SIZE);

    I2C_TxDma_ContinuousEn(I2C1, ENABLE);
    I2C_RxDma_ContinuousEn(I3, ENABLE);

    I2C_RxDma_Start(I3, ENABLE);
    I2C_TxDma_Start(I2C1, ENABLE);

    I2C_Dma_Cfg(I3, ENABLE);
    I2C_Dma_Cfg(I2C1, ENABLE);

    while (interrupt_time_tx <= 3 && interrupt_time_rx <= 3) {}
    I2C_Stop(I2C1);

    I2C_Dma_Cfg(I3, DISABLE);
    I2C_Dma_Cfg(I2C1, DISABLE);
    I2C_RxDma_Start(I3, DISABLE);
    I2C_TxDma_Start(I2C1, DISABLE);
    I2C_TxDma_ContinuousEn(I2C1, DISABLE);
    I2C_RxDma_ContinuousEn(I3, DISABLE);

    /* clear channel */
    I2C_TxDma_Clear(I2C1);
    I2C_RxDma_Clear(I3);

    /* wait 1ms for completing trans*/
    delay_1ms(1);
    memcpy((uint32_t *)I3_buff_rx, (uint32_t *)dst_base_addr, BUFFER_SIZE * 4);
    state = MemoryCompare((uint8_t *)I2C1_buff_tx, (uint8_t *)I3_buff_rx, BUFFER_SIZE);

    if (SUCCESS == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
