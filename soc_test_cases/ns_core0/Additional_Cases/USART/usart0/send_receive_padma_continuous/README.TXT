/*!
    \file  README.TXT
    \brief description of the USART ctest
    \version 2022-5-19, V1.0.0
*/
    Function description:
    This demo is send_receive_padma_continuous, test with two groups of USART.
    In this demo, the '{per_inst}_TX is configured as DMA mode and the '{per1_inst}_RX
    is configured as DMA mode. Through IO connection, the data will be sent through
    '{per_inst}_TX  and received by '{per1_inst}_RX.The data will be sent 4 times 
    in a row to turn off DMA_ Continuous interrupt, compare the data after a delay 
    of 1ms, and then continue the above operation to compare the data again.
    
    Test result:
    This dmo show '{per_inst}_TX send data, '{per1_inst}_RX receive data,
    if '{per_inst}_TX send data equals '{per1_inst}_RX receive data,
    print "pass",if not, print "fail".

    IO Connection information:
    connect '{per_inst} TX_DMA to '{per1_inst} RX_DMA
