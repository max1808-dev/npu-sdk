#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define ARR_SIZE 10

uint8_t USART0_send_buffer[ARR_SIZE]={ 0x01 ,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a};
uint8_t USART1_receive_buffer[ARR_SIZE]={0};
uint8_t USART0_receive_buffer[ARR_SIZE]={};
uint8_t USART1_send_buffer[ARR_SIZE]={ 0x11 ,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a};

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
    #ifdef MISC_HAS_USART0_HAS_CLK
    usart0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_USART0_RST
    usart0_set_rst(DISABLE);
    usart0_set_rst(ENABLE);
    #endif
    
    /* USART half duplex mode enable */
    USART_SimplexConfig(USART0, ENABLE);
    USART_SimplexConfig(USART1, ENABLE);
    USART_InitTypeDef usart_init_t = {0};
    USART_StructInit(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_TXCTRL_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    /* USART0 tx enable rx disable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    USART_Init(USART0, &usart_init_t);
    /* USART1 tx disable rx enable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_DISABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    USART_Init(USART1, &usart_init_t);
    int i = 0, j = 0, state0 = 0, state1 = 0;
    USART_CleanFifo(USART1);
    do {
        USART_SendData(USART0, USART0_send_buffer[i]);
        USART1_receive_buffer[i] = USART_ReceiveData(USART1);
    } while ((++i) < ARR_SIZE);
    /* USART1 tx enable rx disable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    USART_Init(USART1, &usart_init_t);
    /* USART0 rx enable tx disable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_DISABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    USART_Init(USART0,&usart_init_t);
    USART_CleanFifo(USART0);
    do {
        USART_SendData(USART1, USART1_send_buffer[j]);
        USART0_receive_buffer[j] = USART_ReceiveData(USART0);
    } while((++j) < ARR_SIZE);
    /* compare receive data with send data */
    state0 = MemoryCompare(USART0_send_buffer, USART1_receive_buffer, ARR_SIZE);
    state1 = MemoryCompare(USART0_receive_buffer, USART1_send_buffer, ARR_SIZE);
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    USART_Init(USART0, &usart_init_t);
    
    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
