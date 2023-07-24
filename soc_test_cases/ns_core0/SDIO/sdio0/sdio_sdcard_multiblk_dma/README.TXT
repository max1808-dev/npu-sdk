/*!
    \file  README.TXT
    \brief description of the sdio 1/4 bit dma transmitter ctest(based on basic SDCard model)
    \version 2021-3-18, v1.0.1
*/

Function description:
    The demo is that SDIO0 writes data to SDCard and then reads data from it via dma 1/4-line mode.
    NOTE: 
        1.1/4 line and cpu/dma mode is configurable.
        2.The data of transmitting is multiple blocks(n*512bytes).

Test result:
    If the data of SDIO0 received is equal to SDIO0 transmitted, print the corresponding correct string, if not print the fail one.

IO Connection information:
    Connect SDIO0_SDCLK      to SDCard_CLK
    Connect SDIO0_SDCMD      to SDCard_CMD
    Connect SDIO0_SDDATA0    to SDCard_DAT0
    Connect SDIO0_SDDATA1    to SDCard_DAT1
    Connect SDIO0_SDDATA2    to SDCard_DAT2
    Connect SDIO0_SDDATA3    to SDCard_DAT3
