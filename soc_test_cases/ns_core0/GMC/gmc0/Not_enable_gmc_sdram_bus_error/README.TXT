/*!
    \file  README.TXT
    \brief description of the GMC generate a bus error
    \version 2022-08-31, V1.00.03
*/
Function description:
    This demo shwos the function of generating a bus error when reading SDRAM data without enable gmc controller.
Reset the No.31 bit of gmc BCR register to disable GMC controller.
Configuration
    SDRAM row address width: 13
    SDRAM col address width: 9
    SDRAM data width: 32bit

IO Configuration:
    When external SDRAM is connected, the pins shall be bound, for ku060 FPGA and V2.1 sdram board:
    gmc0_gmc_dq_dir:
        pin: AG24
        io_std: LVCMOS18
    gmc0_gmc_ctl_dir:
        pin: AG25
        io_std: LVCMOS18
    pad_gmc0_sdr_clk:
        pin: AJ18
        io_std: LVCMOS18
    pad_gmc0_sdr_cke_0:
        pin: AK18
        io_std: LVCMOS18
    pad_gmc0_sdr_cs_n_0:
        pin: AE26
        io_std: LVCMOS18
    pad_gmc0_ras_n:
        pin: AE25
        io_std: LVCMOS18
    pad_gmc0_cas_n:
        pin: AF24
        io_std: LVCMOS18
    pad_gmc0_we_n:
        pin: AF23
        io_std: LVCMOS18
    pad_gmc0_sdr_dqm_0:
        pin: AD20
        io_std: LVCMOS18
    pad_gmc0_sdr_dqm_1:
        pin: AE20
        io_std: LVCMOS18
    pad_gmc0_sdr_dqm_2:
        pin: AF22
        io_std: LVCMOS18
    pad_gmc0_sdr_dqm_3:
        pin: AG22
        io_std: LVCMOS18
    pad_gmc0_sdr_ba_0:
        pin: AH19
        io_std: LVCMOS18
    pad_gmc0_sdr_ba_1:
        pin: AG19
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_0:
        pin: AD16
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_1:
        pin: AD15
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_2:
        pin: AM22
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_3:
        pin: AN22
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_4:
        pin: AG15
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_5:
        pin: AG14
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_6:
        pin: AL22
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_7:
        pin: AL23
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_8:
        pin: AP16
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_9:
        pin: AP15
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_10:
        pin: AM24
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_11:
        pin: AN24
        io_std: LVCMOS18
    pad_gmc0_gmc_addr_12:
        pin: AJ21
        io_std: LVCMOS18               
    pad_gmc0_gmc_dq_0:
        pin: AK17
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_1:
        pin: AK16
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_2:
        pin: AJ23
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_3:
        pin: AJ24
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_4:
        pin: AH22
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_5:
        pin: AH23
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_6:
        pin: AJ20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_7:
        pin: AK20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_8:
        pin: AL20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_9:
        pin: AM20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_10:
        pin: AM21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_11:
        pin: AN21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_12:
        pin: AF15
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_13:
        pin: AF14
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_14:
        pin: AE16
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_15:
        pin: AE15
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_16:
        pin: AP24
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_17:
        pin: AP25
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_18:
        pin: AM16
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_19:
        pin: AM15
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_20:
        pin: AL24
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_21:
        pin: AL25
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_22:
        pin: AE17
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_23:
        pin: AF17
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_24:
        pin: AE18
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_25:
        pin: AF18
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_26:
        pin: AP20
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_27:
        pin: AP21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_28:
        pin: AD19
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_29:
        pin: AD18
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_30:
        pin: AD21
        io_std: LVCMOS18
    pad_gmc0_gmc_dq_31:
        pin: AE21
        io_std: LVCMOS18

    pad_usart0_tx:
        pin: N22
        io_std: LVCMOS33
    pad_usart0_rx:
        pin: M22
        io_std: LVCMOS33
Test result:
    if the program catch exception and interrupt successfully entered, then print pass, if not print fail.