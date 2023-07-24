/*!
    \file  README.TXT
    \brief description of the DCMI transform one frame data to another delivered to DISP output
    \version 2022-7-4, V1.0.3
*/
Function description:
    This demo shows the function of transforming the input RGB565 data to RGB565 stored in external SRAM0 using channel A & B as DISP input, 
then DISP output without pixel convertion.
Test result:
    if DCMI output data stored in SRAM is same as the golden data, then print pass, if not print fail.
IO Connection information:
    for ku060 FPGA board
    pad_dcmi0_dcmi_hs: 
        pin: AM24
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_vs: 
        pin: AP16
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix_clk: 
        pin: AN22
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_camclk: 
        pin: AL23
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix8: 
        pin: AM22
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix9: 
        pin: AK18
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix10: 
        pin: AJ18
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix11: 
        pin: AD16
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix12: 
        pin: AD15
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix13: 
        pin: AL22
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix14:
        pin: AG15
        io_std: LVCMOS18                
    pad_dcmi0_dcmi_pix15: 
        pin: AG14
        io_std: LVCMOS18