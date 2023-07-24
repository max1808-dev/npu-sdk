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
#define TEST_I2C_BASE          (I2C0)
#define I2C0_SPEED             (100000)
#define I2C0_SLAVE_ADDRESS7    (0x62)
#define I3_SLAVE_ADDRESS7    (0x72)
#define ARRAYNUM(arr_nanme)    (uint32_t)(sizeof(arr_nanme) / sizeof(*(arr_nanme)))
#define BUFFER_SIZE            (10)
#define SRC_OFFSET   0x1F800
#define DST_OFFSET   0x1FC00

uint32_t I2C0_buff_tx[BUFFER_SIZE] = {0xf1,0xf2,0xf3,0xf4,0xf5,0xf6,0xf7,0xf8,0xf9,0xfa};
uint32_t I3_buff_rx[BUFFER_SIZE] = {0};
__IO ErrStatus state = ERROR;
volatile int  send_flag = 0;
volatile  int receive_flag = 0;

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

/**
  * \brief cofigure the I2C0 and I3 interfaces
  */
void I2C_Config(void)
{
    I2C_InitTypeDef init = {0};
    init.duty = I2C_50_DUTY;
    init.clk = I2C0_SPEED;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    init.dma_mode = ENABLE;
    I2C_Init(TEST_I2C_BASE, &init);

    init.mode = I2C_SLAVE_MODE;
    init.dma_mode = ENABLE;
    init.slave_addr = I3_SLAVE_ADDRESS7;
    I2C_Init(I3, &init);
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
    memcpy((uint32_t *)src_base_addr, (uint32_t *)I2C0_buff_tx, BUFFER_SIZE * 4);

    #ifdef MISC_HAS_I2C0_HAS_CLK
    i2c0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C0_RST
    i2c0_set_rst(DISABLE);
    i2c0_set_rst(ENABLE);
    #endif
    
    #ifdef MISC_HAS_UDMA0_HAS_CLK
    udma0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA0_RST
    udma0_set_rst(DISABLE);
    udma0_set_rst(ENABLE);
    #endif

    printf("i2c master transmit dma slave receive test\n");
    I2C_Config();

    /* send a start condition to I2C bus */
    I2C_Start(I2C0);
    /* send slave address to I2C bus */
    I2C_Send_SlaveAddr(I2C0, I3_SLAVE_ADDRESS7, I2C_DIR_WRITE, 0xFFFFFFFF);
    while (!I2C_Get_Status(I3, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I3,I2C_STATUS_ADDR_ACK );
    while (!I2C_Get_Status(I2C0, I2C_STATUS_ADDR_ACK)) {}
    I2C_Clear_Status(I2C0,I2C_STATUS_ADDR_ACK );
    
    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(&(I2C0->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(src_base_addr);
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C0_I2C_DMA_TX;  
    UDMA_PAM2M_Init(I2C0_I2C_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(&(I3->RXDATA));
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I3_I2C_DMA_RX;
    UDMA_PAM2M_Init(I3_I2C_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);

    I2C_Set_TxSize(I2C0, BUFFER_SIZE*4);
    I2C_Set_RxSize(I3, BUFFER_SIZE*4);

    I2C_RxDma_Start(I3, ENABLE);
    I2C_TxDma_Start(I2C0, ENABLE);

    I2C_Dma_Cfg(I3, ENABLE);
    I2C_Dma_Cfg(I2C0, ENABLE);
    
    while (!I2C_Get_Status(I2C0, I2C_STATUS_EOT)) {}
    I2C_Stop(I2C0);
    while (I2C_Get_RxSize(I3) > 0) {}

    I2C_Dma_Cfg(I3, DISABLE);
    I2C_Dma_Cfg(I2C0, DISABLE);

    memcpy((uint32_t *)I3_buff_rx, (uint32_t *)dst_base_addr, BUFFER_SIZE * 4);

    state = MemoryCompare((uint8_t *)I2C0_buff_tx, (uint8_t *)I3_buff_rx, BUFFER_SIZE*4);
    if (SUCCESS == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
