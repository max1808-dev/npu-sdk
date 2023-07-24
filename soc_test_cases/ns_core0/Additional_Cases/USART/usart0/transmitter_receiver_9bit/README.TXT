/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-18, V1.0.1
*/
    Function description:
    Connect two groups of USARTs according to the connection mode,Configure 
    wordlength to 9 bits, send data through USART0_TX, USART1_RX 
    receives data and stores it in USART1_buffer.Similarly, USART1_TX 
    sends data, USART0_RX receives data and stores it in USART0_buffer.
    
    Test result:
    If the data written to USART0 TX is same to data read form USART1 RX,
    and the data written to USART1 TX is same to data read form USART0 RX, 
    print "pass", if not, print "fail".

    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 