    
/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-16, V1.0.1
*/
    Function description:
    This demo show USART0 with USART1 in hardware flow control mode.
    When CTSE=1, the status bit (CTS_RISE_FLAG and CTS_FALL_FLAG) is automatically set by hardware as soon
    as the CTS input toggles. It indicates when the receiver becomes ready or not ready for communication.

    Test result:
    If the data written to USART0 TX is same to data read form USART1 RX,
    and the data written to USART1 TX is same to data read form USART0 RX print "pass", if not, 
    print "fail".
    
    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 
    connect USART0 CTS to USART1 RTS 
    connect USART0 RTS to USART1 CTS 