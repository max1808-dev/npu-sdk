#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define ARR_SIZE 10

uint16_t USART0_send_buffer[ARR_SIZE]={ 0x101 ,0x102,0x103,0x104,0x105,0x106,0x107,0x108,0x109,0x10a};
uint16_t USART1_receive_buffer[ARR_SIZE]={0};
uint16_t USART0_receive_buffer[ARR_SIZE]={0};
uint16_t USART1_send_buffer[ARR_SIZE]={ 0x1F6 ,0x1F7,0x1F8,0x1F9,0x1FA,0x1FB,0x1FC,0x1FD,0x1FE,0x1FF};

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint16_t* src, uint16_t* dst, uint16_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/* USART PAD CONFIG */

void main(void )
{
    #ifdef MISC_HAS_USART0_HAS_CLK
    usart0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_USART0_RST
    usart0_set_rst(DISABLE);
    usart0_set_rst(ENABLE);
    #endif
    
    USART_InitTypeDef usart_init_t = {0};
    USART_StructInit(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_9;        
    usart_init_t.USART_StopBits = USART_TXCTRL_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    USART_Init(USART1, &usart_init_t);
    USART_Init(USART0, &usart_init_t);

    int i = 0, j = 0, state0 = 0, state1 = 0;
    USART_CleanFifo(USART0);
    do {
        USART_Send9Bit(USART1, USART1_send_buffer[i]);
        USART0_receive_buffer[i] = USART_Receive9Bit(USART0);
    } while ((++i) < ARR_SIZE);
    USART_CleanFifo(USART1);
    do {
        USART_Send9Bit(USART0, USART0_send_buffer[j]);
        USART1_receive_buffer[j] = USART_Receive9Bit(USART1);
    } while ((++j) < ARR_SIZE);
    state0 = MemoryCompare(USART0_send_buffer, USART1_receive_buffer, ARR_SIZE);
    state1 = MemoryCompare(USART0_receive_buffer, USART1_send_buffer, ARR_SIZE);
    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
