
#include <stdio.h>
#include <stdlib.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define ARR_SIZE 10

uint8_t USART0_send_buffer[ARR_SIZE]={ 0xa1 ,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xaa};
uint8_t USART0_receive_buffer[ARR_SIZE]={0};
uint8_t USART1_receive_buffer[ARR_SIZE]={};
uint8_t USART1_send_buffer[ARR_SIZE]={ 0x11 ,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a};
int send_i=0,send_j=0,state0=0,state1=0, rece_i=0,rece_j=0;

/**
  * \brief USART1 IRQ Handler
  */
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_STATUS_CTS_RISE_FLAG) == SET) {
        USART0_receive_buffer[rece_i++] = USART_ReceiveData(USART0);
        USART_ClearITStatus(USART1, USART_STATUS_CTS_RISE_FLAG);
    } else if (USART_GetITStatus(USART1, USART_STATUS_CTS_FALL_FLAG) == SET) {
        USART0_receive_buffer[rece_i++] = USART_ReceiveData(USART0);
        USART_ClearITStatus(USART1, USART_STATUS_CTS_FALL_FLAG);
    }
}

/**
  * \brief USART0 IRQ Handler
  */
void USART0_IRQHandler(void)
{
    if (USART_GetITStatus(USART0,USART_STATUS_CTS_RISE_FLAG) == SET) {
        USART1_receive_buffer[rece_j++] = USART_ReceiveData(USART1);
        USART_ClearITStatus(USART0, USART_STATUS_CTS_RISE_FLAG);
    } else if (USART_GetITStatus(USART0,USART_STATUS_CTS_FALL_FLAG) == SET) {
        USART1_receive_buffer[rece_j++] = USART_ReceiveData(USART1);
        USART_ClearITStatus(USART0, USART_STATUS_CTS_FALL_FLAG);
    }
}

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
    
    __enable_irq();
    ECLIC_Register_IRQ(USART1_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    USART1_IRQHandler);
    ECLIC_Register_IRQ(USART0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    USART0_IRQHandler);
    USART_InitTypeDef usart_init_t = {0};
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_TXCTRL_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    /* USART hardwareflowcontrol rts cts config */
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_ENABLE | USART_SETUP_CTSE_ENABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    USART_Init(USART0, &usart_init_t);
    USART_Init(USART1, &usart_init_t);

    /* USART cts rise enable */
    USART_ITConfig(USART1, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), ENABLE);
    /* USART cts fall enable */
    USART_ITConfig(USART0, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), ENABLE);
    USART_CleanFifo(USART1);
    USART_CleanFifo(USART0);
    do {
        USART_SendData(USART0, USART0_send_buffer[send_i]);
        send_i++;
    } while((send_i) < 10);
    do {
        USART_SendData(USART1, USART1_send_buffer[send_j]);
        send_j++;
    } while(send_j < 10);
    do {
        USART1_receive_buffer[rece_i] = USART_ReceiveData(USART1);
        USART0_receive_buffer[rece_j] = USART_ReceiveData(USART0);
        rece_j++;
        rece_i++;
    } while((rece_i < ARR_SIZE) && (rece_j < ARR_SIZE));
    state0 = MemoryCompare(USART0_send_buffer, USART1_receive_buffer, ARR_SIZE);
    state1 = MemoryCompare(USART0_receive_buffer, USART1_send_buffer, ARR_SIZE);
    /* USART cts rise disable */
    USART_ITConfig(USART1, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), DISABLE);
    /* USART cts fall disable */
    USART_ITConfig(USART0, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), DISABLE);
    USART_CleanFifo(USART1);
    USART_CleanFifo(USART0);
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    USART_Init(USART0, &usart_init_t);
    USART_Init(USART1, &usart_init_t);

    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
