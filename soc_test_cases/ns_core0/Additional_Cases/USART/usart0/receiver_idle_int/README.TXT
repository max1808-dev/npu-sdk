/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-17, V1.0.1
*/
    Function description:
    This demo show USART0 with USART1 in idle interrupt mode transmitter.
    To receive an idle interrupt, you need to configure the interrupt to receive an 
    idle mode. When USART0 sends 2 bytes of data, it will generate 2 idle interrupts 
    (USART is configured as 8bit mode).Judge whether to pass by judging whether two 
    interrupts have been reached.

    Test result:
    If the USART1 idle interrupt Handler executs twice(then disable interrupt), 
    print "pass", if not, print "fail".
    
    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 