Corner_feature_test
===================

Function description:
---------------------
The demo is that tests some corner features that are inconvenient to test for IC verifier.

Test result:
------------
If the expected function executes successfully, print pass, if not print fail.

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
| pad_sdion_sddat1|    emmc_dat1     |
+-----------------+------------------+
| pad_sdion_sddat2|    emmc_dat2     |
+-----------------+------------------+
| pad_sdion_sddat3|    emmc_dat3     |
+-----------------+------------------+
| pad_sdion_sddat4|    emmc_dat4     |
+-----------------+------------------+
| pad_sdion_sddat5|    emmc_dat5     |
+-----------------+------------------+
| pad_sdion_sddat6|    emmc_dat6     |
+-----------------+------------------+
| pad_sdion_sddat7|    emmc_dat7     |
+-----------------+------------------+

.. Note::
    * The 'n' in "sdion" indicate the peripheral number.
    * Feature:
        * 1.Receive 136 bits response and handle it as expected.
        * 2.Receive 48 bits response and handle it as expected.