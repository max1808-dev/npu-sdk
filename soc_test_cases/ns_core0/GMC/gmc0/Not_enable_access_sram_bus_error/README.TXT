/*!
    \file  README.TXT
    \brief description of the GMC generate a bus error
    \version 2022-08-31, V1.00.03
*/
Function description:
    This demo shows the function of generating a bus error when reading SRAM data without enable FACCEN.
Reset the No.6 bit of gmc BCR register to disable the coresponding sram memory access.

Configuration:
    SRAM BANK: BANK1
    SRAM Data width: 8bit
IO Configuration:
    When external SRAM is connected, the pins shall be bound, for ku060 FPGA and V1.1 sram board:
    pad_gmc0_gmc_addr_0:
        pin: AE16
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_1:
        pin: AF14
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_2:
        pin: AF15
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_3:
        pin: AN22
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_4:
        pin: AN21
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_5:
        pin: AM22
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_6:
        pin: AM21
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_7:
        pin: AM20
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_8:
        pin: AL20
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_9:
        pin: AK18
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_10:
        pin: AK20
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_11:
        pin: AJ18
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_12:
        pin: AJ20
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_13:
        pin: AJ24
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_14:
        pin: AJ23
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_15:
        pin: AH23
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_16:
        pin: AH22
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_17:
        pin: AD16
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_18:
        pin: AK17
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_19:
        pin: AK16
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_0:
        pin: AD19
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_1:
        pin: AD20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_2:
        pin: AE20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_3:
        pin: AF22
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_4:
        pin: AG22
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_5:
        pin: AG24
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_6:
        pin: AG25
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_7:
        pin: AE25
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_8:
        pin: AD18
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_9:
        pin: AG14
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_10:
        pin: AD21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_11:
        pin: AE21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_12:
        pin: AG15
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_13:
        pin: AF23
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_14:
        pin: AF24
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_15:
        pin: AE26
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_16:
        pin: AM16
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_17:
        pin: AM15
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_18:
        pin: AN24
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_19:
        pin: AE17
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_20:
        pin: AF17
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_21:
        pin: AE18
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_22:
        pin: AG19
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_23:
        pin: AP20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_24:
        pin: AP25
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_25:
        pin: AL24
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_26:
        pin: AL25
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_27:
        pin: AJ21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_28:
        pin: AK21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_29:
        pin: AF18
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_30:
        pin: AH19
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_31:
        pin: AP21
        io_std: LVCMOS18
    pad_gmc0_gmc_npc_nbl_0:
        pin: AP24
        io_std: LVCMOS18
    pad_gmc0_gmc_npc_nbl_1:
        pin: AL23
        io_std: LVCMOS18
    pad_gmc0_gmc_npc_nbl_2:
        pin: AE15
        io_std: LVCMOS18
    pad_gmc0_gmc_npc_nbl_3:
        pin: AL22
        io_std: LVCMOS18
    pad_gmc0_sdr_cs_n_0:
        pin: AH17
        io_std: LVCMOS18
    pad_gmc0_sdr_cs_n_1:
        pin: AH16
        io_std: LVCMOS18
    pad_gmc0_gmc_npc_nwe:
        pin: AM24
        io_std: LVCMOS18
    pad_gmc0_gmc_npc_noe:
        pin: AP15
        io_std: LVCMOS18
    pad_usart0_tx:
        pin: AF13
        io_std: LVCMOS33
    pad_usart0_rx:
        pin: AF12
        io_std: LVCMOS33

Test result:
    if the program catch exception and interrupt successfully entered, then print pass, if not print fail.
