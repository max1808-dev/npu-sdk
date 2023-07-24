/*!
    \file  README.TXT
    \brief description of the sdio 8 bit cpu transmitter ctest(based on basic emmc model)
    \version 2021-3-18, v1.0.1
*/

Function description:
    The demo is that tests some corner features that are inconvenient to test for IC verifier.
    Note(features):
    1.Receive 136 and 48 bits response and handle it as expected.
Test result:
    If the expected function executes successfully, print pass, if not print fail.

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
