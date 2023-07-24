G0_sai0a_master_tx_dma_g0_sai0b_slave_rx_dma_left
======================================================

Function description:
---------------------
    This demo shows SAI g0_saina_master_tx_dma_g0_sainb_slave_rx_dma_left test,left alignment mode.

Test result:
------------
    The g0_sain_A sends data as master, g0_sain_B As a slave, it receives data, 
    and judges whether to pass by the consistency between the received and transmitted data.

IO connection:
--------------
+--------------------+---------------------+
| PAD                | PAD                 |
+====================+=====================+
| pad_sain_S0_A_FS   | pad_sain_S0_B_FS    |
+--------------------+---------------------+
| pad_sain_S0_A_SCK  | pad_sain_S0_B_SCK   |
+--------------------+---------------------+
| pad_sain_S0_A_MCLK | pad_sain_S0_B_MCLK  |
+--------------------+---------------------+
| pad_sain_S0_A_SD0  | pad_sain_S0_B_SD0   |
+--------------------+---------------------+
| pad_sain_S0_A_SD1  | pad_sain_S0_B_SD1   |
+--------------------+---------------------+
| pad_sain_S0_A_SD2  | pad_sain_S0_B_SD2   |
+--------------------+---------------------+
| pad_sain_S0_A_SD3  | pad_sain_S0_B_SD3   |
+--------------------+---------------------+

.. Note::
    The 'm' and 'n' in "saim" and "sain" indicate the peripheral number.
