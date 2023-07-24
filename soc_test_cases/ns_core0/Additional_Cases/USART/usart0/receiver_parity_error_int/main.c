#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define ARR_SIZE 10

uint8_t USART0_send_buffer[ARR_SIZE]={ 0x11 ,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a};
uint8_t err_count=0;
uint8_t state=0;

/**
  * \brief USART1 IRQ Handler
  */

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_STATUS_RX_ERROR_PARITY) != 0) {
        err_count++;
        USART_ClearITStatus(USART1, USART_STATUS_RX_ERROR_PARITY);
    }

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
    
    __enable_irq();
    ECLIC_Register_IRQ(USART1_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_POSTIVE_EDGE_TRIGGER, 1, 1,
                                    USART1_IRQHandler);

    USART_InitTypeDef usart_init_t = {0};
    USART_StructInit(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_TXCTRL_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    /* USART0 parity even config */
    usart_init_t.USART_Parity = (USART_SETUP_PARITY_EN | USART_SETUP_PARITY_SEL_DISABLE);
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    USART_Init(USART0, &usart_init_t);
    /* USART1 parity odd config */
    usart_init_t.USART_Parity = (USART_SETUP_PARITY_EN | USART_SETUP_PARITY_SEL);
    USART_Init(USART1, &usart_init_t);
    /* USART1 parity irq enable */
    USART_ITConfig(USART1, USART_INT_EN_PARITY_IRQ_EN,ENABLE);

    for (uint8_t i = 0; i < ARR_SIZE; i++) {
        USART_SendData(USART0, USART0_send_buffer[i]);
    }
    while (err_count < ARR_SIZE) {}
    if (err_count == ARR_SIZE) {
        state = 1;
    }
    /* USART1 parity irq disable */
    USART_ITConfig(USART1, USART_INT_EN_PARITY_IRQ_EN,DISABLE);
    if (state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
