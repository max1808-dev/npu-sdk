/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-17, V1.0.1
*/
    Function description:
    This demo show USART0 with USART1 in overflow interrupt mode transmitter.
    To receive overflow interrupt, you need to configure the interrupt as overflow mode. In addition 
    to sending busy waiting, you can send data continuously to make the received data overflow.

    Test result:
    If the USART1 overflow interrupt Handler executs twice(then disable interrupt),
    print "pass", if not, print "fail".
     
    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 