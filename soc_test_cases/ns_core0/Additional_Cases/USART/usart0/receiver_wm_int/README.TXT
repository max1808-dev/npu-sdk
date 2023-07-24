/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-17, V1.0.1
*/
    Function description:
    This demo show USART0 with USART1 in watermark timeout interrupt mode transmitter.
    Configure USART1 to receive as watermark timeout interrupt, send data through USART0, and 
    generate watermark timeout interrupt for receiving data within the specified time.

    Test result:
    If the USART1 watermark timeout interrupt Handler executs twice(then disable interrupt), 
    print "pass", if not, print "fail".
     
    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 