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

uint8_t USART0_send_buffer[ARR_SIZE]={ 0x11 ,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a};
uint8_t USART1_receive_buffer[ARR_SIZE]={ 0};
uint8_t USART0_receive_buffer[ARR_SIZE]={};
uint8_t USART1_send_buffer[ARR_SIZE]={ 0xB1 ,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBa};
uint8_t err_count=0;
uint8_t state0=0,state1=0;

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
    
    iomux_config();
    uint8_t *dst_base_addr = (uint8_t *)(TEST_SRAM_MEM_BASE + DST_OFFSET);
    uint8_t *src_base_addr = (uint8_t *)(TEST_SRAM_MEM_BASE + SRC_OFFSET);
    memset((uint8_t *)dst_base_addr, 0, ARR_SIZE );
    memcpy((uint8_t *)src_base_addr, (uint8_t *)USART0_send_buffer, ARR_SIZE);

    uint8_t *dst_base_addr1 = (uint8_t *)(TEST_SRAM_MEM_BASE + DST_OFFSET1);
    uint8_t *src_base_addr1 = (uint8_t *)(TEST_SRAM_MEM_BASE + SRC_OFFSET1);
    memset((uint8_t *)dst_base_addr1, 0, ARR_SIZE );
    memcpy((uint8_t *)src_base_addr1, (uint8_t *)USART1_send_buffer, ARR_SIZE);

    UDMA_PA2M_ITConfig(USART1_USART_DMA_RX_DMA_IRQ, UDMA_FTRANS_IRQ, ENABLE);
    UDMA_PA2M_ITConfig(USART0_USART_DMA_RX_DMA_IRQ, UDMA_FTRANS_IRQ, ENABLE);

    USART_InitTypeDef usart_init_t = {0};
    USART_StructInit(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_TXCTRL_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_DMA_EN = USART_SETUP_DMA_EN_ENABLE;
    usart_init_t.USART_RX_DMA_EN = USART_SETUP_RX_DMA_EN_ENABLE;
    USART_Init(USART0, &usart_init_t);
    USART_Init(USART1, &usart_init_t);

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(dst_base_addr) ;
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(&(USART1->RXDATA));
    UDMA_PAM2MStruct.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART1_USART_DMA_RX;
    UDMA_PAM2M_Init(USART1_USART_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(&(USART0->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(src_base_addr)  ;
    UDMA_PAM2MStruct.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART0_USART_DMA_TX;  
    UDMA_PAM2M_Init(USART0_USART_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(dst_base_addr1);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(&(USART0->RXDATA));
    UDMA_PAM2MStruct.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART0_USART_DMA_RX;  
    UDMA_PAM2M_Init(USART0_USART_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(&(USART1->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = ADDR32(src_base_addr1);
    UDMA_PAM2MStruct.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_USART1_USART_DMA_TX;
    UDMA_PAM2M_Init(USART1_USART_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    while (UDMA_PA2M_GetITStatus(USART1_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == 0){};
    while (UDMA_PA2M_GetITStatus(USART0_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == 0){};
    memcpy((uint8_t *)USART1_receive_buffer, (uint8_t *)dst_base_addr, ARR_SIZE );
    memcpy((uint8_t *)USART0_receive_buffer, (uint8_t *)dst_base_addr1, ARR_SIZE );

    state0 = MemoryCompare((uint8_t*)USART0_send_buffer, (uint8_t*)USART1_receive_buffer, ARR_SIZE);
    state1 = MemoryCompare(USART1_send_buffer, USART0_receive_buffer, ARR_SIZE);
    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
