/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-18, V1.0.1
*/
    Function description:
    This demo show USART0 with USART1 in normal mode transmitter.
    Configure USART_RXTX_Size is a value. When the transmitted data reaches this value, 
    the USART_RXTX_Size flag will be generated, and the received and transmitted data will 
    be compared at the same time.

    Test result:
    If the data written to USART0 TX is same to data read form USART1 RX,
    and the data written to USART1 TX is same to data read form USART0 RX, 
    print "pass", if not, print "fail".

    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 
