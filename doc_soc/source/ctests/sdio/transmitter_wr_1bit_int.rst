Transmitter_wr_1bit_int
=======================

Function description:
---------------------
The demo is that **SDIOn** writes data to **EMMC** and then reads data from it via cpu *1-line* interrupt mode.

Test result:
------------
If the data of **SDIOn** received is equal to **SDIOn** transmitted, print pass, if not print fail.

IO connection:
--------------
+-----------------+------------------+
| PAD             |    PAD           |
+=================+==================+
| pad_sdion_sdclk |    emmc_clk      |
+-----------------+------------------+
| pad_sdion_sdcmd |    emmc_cmd      |
+-----------------+------------------+
| pad_sdion_sddat0|    emmc_dat0     |
+-----------------+------------------+

.. Note::
    The 'n' in "sdion" indicate the peripheral number.