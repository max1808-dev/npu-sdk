/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-17, V1.0.1
*/
    Function description:
    This demo show USART0 with USART1 in parity error interrupt mode transmitter.
    Configure the usart into two parity check modes, one for odd and one for even. The received 
    USART is configured as parity error mode. When USART0 sends data, USART1 receives data, 
    which will parse the error and generate parity interrupt error.

    Test result:
    If the USART1 parity error interrupt Handler executs twice(then disable interrupt), 
    print "pass", if not, print "fail".
     
    IO Connection information:
    connect USART0 TX to USART1 RX 
    connect USART0 RX to USART1 TX 