#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"
#include "ns.h"

#define ARR_SIZE 10
#define SRC_OFFSET   0x1F800
#define DST_OFFSET   0x1FC00
#define SRC_OFFSET1   0x1F400
#define DST_OFFSET1   0x1F000
uint8_t USART0_send_buffer[ARR_SIZE] = {0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a};
uint8_t USART1_receive_buffer[ARR_SIZE] = {0};
uint8_t USART1_receive_buffer2[ARR_SIZE] = {0};
uint8_t state0 = 0;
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

/* USART PAD CONFIG */

/**
 * \brief UDMA IRQ Handler
 */
void UDMA0_IRQHandler(void)
{
    if (UDMA_PA2M_GetITStatus(USART0_USART_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        if(interrupt_time_tx > 3){
            UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_DISABLE;
            UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART0_USART_DMA_TX;
            UDMA_PAM2M_Init(USART0_USART_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);
        }
        UDMA_PA2M_ClearITStatus(USART0_USART_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        interrupt_time_tx ++;
    }
    if (UDMA_PA2M_GetITStatus(USART1_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        if(interrupt_time_rx > 3){
            UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_DISABLE;
            UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART1_USART_DMA_RX;
            UDMA_PAM2M_Init(USART1_USART_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);
        }
        UDMA_PA2M_ClearITStatus(USART1_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        interrupt_time_rx ++;
    }
}

int main(void)
{
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    #ifdef MISC_HAS_USART0_HAS_CLK
    usart0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_USART0_RST
    usart0_set_rst(DISABLE);
    usart0_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA0_HAS_CLK
    udma0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA0_RST
    udma0_set_rst(DISABLE);
    udma0_set_rst(ENABLE);
    #endif
    
    uint8_t *dst_base_addr = (uint8_t *)(TEST_SRAM_MEM_BASE + DST_OFFSET);
    uint8_t *src_base_addr = (uint8_t *)(TEST_SRAM_MEM_BASE + SRC_OFFSET);
    memset((uint8_t *)dst_base_addr, 0, ARR_SIZE );
    memcpy((uint8_t *)src_base_addr, (uint8_t *)USART0_send_buffer, ARR_SIZE);
    iomux_config();

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt UDMA0 */
    ECLIC_Register_IRQ(UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    UDMA0_IRQHandler);
    /*Enable UMDA transmission interrupt in PA2M mode*/
    UDMA_PA2M_ITConfig(USART0_USART_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    UDMA_PA2M_ITConfig(USART1_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    USART_InitTypeDef usart_init_t = {0};
    USART_StructInit(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_TXCTRL_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_DMA_EN = USART_SETUP_DMA_EN_ENABLE;
    USART_Init(USART0, &usart_init_t);
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_DISABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_DMA_EN = USART_SETUP_DMA_EN_DISABLE;
    usart_init_t.USART_RX_DMA_EN = USART_SETUP_RX_DMA_EN_ENABLE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    USART_Init(USART1, &usart_init_t);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(dst_base_addr)  ;
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(&(USART1->RXDATA));
    UDMA_PAM2MStruct.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART1_USART_DMA_RX;
    UDMA_PAM2M_Init(USART1_USART_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);
    
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(&(USART0->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(src_base_addr)  ;
    UDMA_PAM2MStruct.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART0_USART_DMA_TX;  
    UDMA_PAM2M_Init(USART0_USART_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    /* Wait for some time to complete at least one complete transmission */
    delay_1ms(1);
    memcpy((uint8_t *)USART1_receive_buffer, (uint8_t *)dst_base_addr, ARR_SIZE );
   
    state0 = MemoryCompare((uint8_t*)USART0_send_buffer, (uint8_t*)USART1_receive_buffer, ARR_SIZE);

    /*usart clean fifo*/
    while (USART_GetFlag(USART0, USART_STATUS_TX_BUSY)) {}
    while (USART_GetFlag(USART1, USART_STATUS_RX_BUSY)) {}

    USART_CleanFifo(USART1);

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
