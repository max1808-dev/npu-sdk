#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define ARR_SIZE 8

uint8_t USART0_send_buffer[ARR_SIZE]={ 0x01 ,0x02,0x03,0x04,0x05,0x06,0x07,0x08};
uint8_t USART1_receive_buffer[ARR_SIZE]={0};
uint8_t USART0_receive_buffer[ARR_SIZE]={0};
uint8_t USART1_send_buffer[ARR_SIZE]={ 0x15 ,0x12,0x13,0x14,0x15,0x16,0x17,0x18};
uint8_t USART0_send_n=0,USART0_receive_n=0,USART1_send_n=0,USART1_receive_n=0,state0=0,state1=0;

/*!
    \brief      memory compare function
    \param[in]  src: source data pointer
    \param[in]  dst: destination data pointer
    \param[in]  length: the compare data length
    \param[out] none
    \retval     ErrStatus : ERROR or SUCCESS
*/
ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint8_t length)
{
    while(length--){
        if(*src++ != *dst++)
            return ERROR;
    }
    return SUCCESS;
}

void USART0_IRQHandler(void)
{
    if (USART_GetITStatus(USART0, USART_STATUS_TXIP) == SET) {
        USART_SendData(USART0, USART0_send_buffer[USART0_send_n++]);
    }
    if (USART_GetITStatus(USART0, USART_STATUS_RXIP) == SET) {
        USART0_receive_buffer[USART0_receive_n++] = USART_ReceiveData(USART0);
    }
    if (ARR_SIZE == USART0_send_n) {
        USART_ITConfig(USART0, USART_INT_EN_TXIE, DISABLE);
    }
    if (ARR_SIZE == USART0_receive_n) {
        USART_ITConfig(USART0, USART_INT_EN_RXIE, DISABLE);
    }
}

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_STATUS_TXIP) == SET) {
        USART_SendData(USART1,USART1_send_buffer[USART1_send_n++]);
    }
    if (USART_GetITStatus(USART1, USART_STATUS_RXIP) == SET) {
        USART1_receive_buffer[USART1_receive_n++] = USART_ReceiveData(USART1);
    }
    if (ARR_SIZE == USART1_send_n) {
        USART_ITConfig(USART1, USART_INT_EN_TXIE, DISABLE);
    }
    if (ARR_SIZE == USART1_receive_n) {
        USART_ITConfig(USART1, USART_INT_EN_RXIE, DISABLE);
    }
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
    
    __enable_irq();
    ECLIC_Register_IRQ(USART0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    USART0_IRQHandler);
    ECLIC_Register_IRQ(USART1_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    USART1_IRQHandler);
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
    USART_Init(USART0, &usart_init_t);
    USART_Init(USART1, &usart_init_t);

    /* USART set watermark and config tx/rx IE */
    USART_Set_RxWaterMark(USART1, 0);
    USART_ITConfig(USART1, USART_INT_EN_RXIE, ENABLE);
    USART_Set_TxWaterMark(USART0, 1);
    USART_ITConfig(USART0, USART_INT_EN_TXIE, ENABLE);
    USART_Set_RxWaterMark(USART0, 0);
    USART_ITConfig(USART0, USART_INT_EN_RXIE, ENABLE);
    USART_Set_TxWaterMark(USART1, 1);
    USART_ITConfig(USART1, USART_INT_EN_TXIE, ENABLE);

    while (USART0_receive_n < ARR_SIZE ) {}
    while (USART0_send_n < ARR_SIZE ) {}
    while (USART1_receive_n < ARR_SIZE ) {}
    while (USART1_send_n < ARR_SIZE ) {}

    state0 = MemoryCompare(USART0_send_buffer, USART1_receive_buffer, ARR_SIZE);
    state1 = MemoryCompare(USART0_receive_buffer, USART1_send_buffer, ARR_SIZE);
    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
