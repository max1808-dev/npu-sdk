/*!
    \file  README.TXT
    \brief description of the sdio 1 bit cpu transmitter ctest(based on basic emmc model)
    \version 2021-3-18, v1.0.1
*/

Function description:
    The demo is that SDIO0 writes data to EMMC and then reads data from it via cpu 1-line interrupt mode.

Test result:
    If the data of SDIO0 received is equal to SDIO0 transmitted, print pass, if not print fail.

IO Connection information:
    Connect SDIO0_SDCLK      to EMMC_CLK
    Connect SDIO0_SDCMD      to EMMC_CMD
    Connect SDIO0_SDDATA0    to EMMC_DAT0
