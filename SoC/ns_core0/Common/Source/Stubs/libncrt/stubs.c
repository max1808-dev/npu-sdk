#include <stdint.h>
#include <nuclei_sdk_hal.h>

int metal_tty_putc(int c)
{
    if (c == '\n') {
        USART_SendData(SOC_DEBUG_USART, '\r');
    }
    USART_SendData(SOC_DEBUG_USART, (uint8_t)c);
    return 0;
}

int metal_tty_getc(void)
{
    int c = (int)USART_ReceiveData(SOC_DEBUG_USART);
    return c;
}

void exit(int fd)
{
    while (1) {
        __WFI();
    }
}

__WEAK void __libc_fini_array(void)
{

}

__WEAK void __libc_init_array(void)
{

}
