/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-18, V1.0.1
*/
    Function description:
    Set the watermark depth of TX of USART0 and USART1 to 1, that is, the reception interrupt will 
    be generated at the beginning (the interrupt generation condition is that the interrupt will be 
    generated when the data in TX is less than the set depth).If there is data in Rx, a watermark 
    interrupt is generated to save the data.
    
    Test result:
    If the data written to USART0 TX is same to data read form USART1 RX,
    and the data written to USART1 TX is same to data read form USART0 RX,
    print "pass", if not, print "fail".
     
    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 
