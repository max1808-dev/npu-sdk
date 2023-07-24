/*!
    \file  README.TXT
    \brief description of the sdio-wifi ctest
    \version 2021-3-18, v1.0.1
*/

Function description:
    This demo needs to connect to the marvell88w8801 sdio WiFi chip.

Test result:
    It is considered successful if the named NUCLEI_TEST_WIFI is activated.

IO Connection information:
    Connect SDIO0_SDCLK      to WIFI_CLK
    Connect SDIO0_SDCMD      to WIFI_CMD
    Connect SDIO0_SDDATA0    to WIFI_DAT0
    Connect SDIO0_SDDATA1    to WIFI_DAT1
    Connect SDIO0_SDDATA2    to WIFI_DAT2
    Connect SDIO0_SDDATA3    to WIFI_DAT3

NOTE:
    1.The download method needs to be configured as flashxip mode.
    2.The WiFi chip is marvell88w8801(Different chips may require different configurations).
