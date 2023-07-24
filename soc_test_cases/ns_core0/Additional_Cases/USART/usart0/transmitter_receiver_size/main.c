#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define ARR_SIZE 6

#define TX_RX_SIZE 6

uint8_t USART0_send_buffer[ARR_SIZE] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05};
uint8_t USART1_receive_buffer[ARR_SIZE] = {0};
uint8_t USART0_receive_buffer[ARR_SIZE] = {};
uint8_t USART1_send_buffer[ARR_SIZE] = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15};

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
    while (length--){
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/* USART PAD CONFIG */

void main(void)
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
    /* USART_InitStruct members default value */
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

    USART_Init(USART0, &usart_init_t);
    USART_Init(USART1, &usart_init_t);

    USART_Set_RXSize(USART0,TX_RX_SIZE);
    USART_Set_TXSize(USART0,TX_RX_SIZE);
    USART_Set_RXSize(USART1,TX_RX_SIZE);
    USART_Set_TXSize(USART1,TX_RX_SIZE);

    int i = 0, j = 0, state0 = 0, state1 = 0;
    /* clean USART1 FIFO */
    USART_CleanFifo(USART1);
    do {
        USART_SendData(USART0, USART0_send_buffer[i]);
    } while ((++i) < ARR_SIZE);

    while (!USART_GetTransferFlag(USART0, USART_STATUS_TX_EOT)) {}

    for (int i = 0; i < ARR_SIZE; i++) {
        USART1_receive_buffer[i] = USART_ReceiveData(USART1);
    }
    
    /* clean USART0 FIFO */
    USART_CleanFifo(USART0);
    do {
        USART_SendData(USART1, USART1_send_buffer[j]);
        USART0_receive_buffer[j] = USART_ReceiveData(USART0);
    } while ((++j) < ARR_SIZE);

    while (!USART_GetTransferFlag(USART0, USART_STATUS_RX_EOT)) {}

    state0 = MemoryCompare(USART0_send_buffer, USART1_receive_buffer, ARR_SIZE);
    state1 = MemoryCompare(USART0_receive_buffer, USART1_send_buffer, ARR_SIZE);

    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
