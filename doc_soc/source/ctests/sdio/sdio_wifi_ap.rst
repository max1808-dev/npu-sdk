Sdio_wifi_ap
============

Function description:
---------------------
This demo needs to connect to the *marvell88w8801* sdio **WiFi** chip.

Test result:
------------
It is considered successful if the named NUCLEI_TEST_WIFI is activated.

IO connection:
--------------
+-----------------+------------------+
| PAD             |    PAD           |
+=================+==================+
| pad_sdion_sdclk |      wifi_clk    |
+-----------------+------------------+
| pad_sdion_sdcmd |      wifi_cmd    |
+-----------------+------------------+
| pad_sdion_sddat0|      wifi_dat0   |
+-----------------+------------------+
| pad_sdion_sddat1|      wifi_dat1   |
+-----------------+------------------+
| pad_sdion_sddat2|      wifi_dat2   |
+-----------------+------------------+
| pad_sdion_sddat3|      wifi_dat3   |
+-----------------+------------------+

.. Note::
    * The 'n' in "sdion" indicate the peripheral number.
    * The download method needs to be configured as flashxip mode.
    * The **WiFi** chip is marvell88w8801(Different chips may require different configurations).