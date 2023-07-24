/*!
    \file  README.TXT
    \brief description of the sdio 1/4/8 bit cpu transmitter ctest(based on basic emmc model)
    \version 2021-3-18, v1.0.1
*/

Function description:
    The demo is that SDIO0 writes data to EMMC and then reads data from it via cpu 1/4/8-line mode.
    NOTE: 
        1/4/8 line and cpu/dma mode is configurable.

Test result:
    If the data of SDIO0 received is equal to SDIO0 transmitted, print the corresponding correct string, if not print the fail one.

IO Connection information:
    Connect SDIO0_SDCLK      to EMMC_CLK
    Connect SDIO0_SDCMD      to EMMC_CMD
    Connect SDIO0_SDDATA0    to EMMC_DAT0
    Connect SDIO0_SDDATA1    to EMMC_DAT1
    Connect SDIO0_SDDATA2    to EMMC_DAT2
    Connect SDIO0_SDDATA3    to EMMC_DAT3
    Connect SDIO0_SDDATA4    to EMMC_DAT4
    Connect SDIO0_SDDATA5    to EMMC_DAT5
    Connect SDIO0_SDDATA6    to EMMC_DAT6
    Connect SDIO0_SDDATA7    to EMMC_DAT7
