/*!
    \file  README.TXT
    \brief description of the DISP Blending the layer0 color and background color to output
    \version 2022-7-4, V1.0.1
*/
Function description:
    This demo shows the function of blending the layer0 color and background color data to output RGB data, and enable transfer error
interrupt to verify the interrupt function.
Test result:
    after triggering the interrupt by giving a no exist address, if enter interrupt serve fcn, then pass, if no, fail.
IO connection information:
    for ku060 FPGA board
    pad_disp0_disp_hs:
        pin: AP24
        io_std: LVCMOS18                
    pad_disp0_disp_vs:
        pin: AE15
        io_std: LVCMOS18                
    pad_disp0_disp_de:
        pin: AF14
        io_std: LVCMOS18                
    pad_disp0_disp_pixclk:
        pin: AP25
        io_std: LVCMOS18                
    pad_disp0_disp_red0:
        pin: AE26
        io_std: LVCMOS18                
    pad_disp0_disp_red1:
        pin: AE25
        io_std: LVCMOS18                
    pad_disp0_disp_red2:
        pin: AF24
        io_std: LVCMOS18                
    pad_disp0_disp_red3:
        pin: AF23
        io_std: LVCMOS18                
    pad_disp0_disp_red4:
        pin: AG25
        io_std: LVCMOS18                
    pad_disp0_disp_red5:
        pin: AG24
        io_std: LVCMOS18                
    pad_disp0_disp_red6:
        pin: AG22
        io_std: LVCMOS18                
    pad_disp0_disp_red7:
        pin: AF22
        io_std: LVCMOS18                
    pad_disp0_disp_green0:
        pin: AE21
        io_std: LVCMOS18                
    pad_disp0_disp_green1:
        pin: AD21
        io_std: LVCMOS18                
    pad_disp0_disp_green2:
        pin: AE20
        io_std: LVCMOS18                
    pad_disp0_disp_green3:
        pin: AD20
        io_std: LVCMOS18                
    pad_disp0_disp_green4:
        pin: AD18
        io_std: LVCMOS18                
    pad_disp0_disp_green5:
        pin: AD19
        io_std: LVCMOS18                
    pad_disp0_disp_green6:
        pin: AP21
        io_std: LVCMOS18                
    pad_disp0_disp_green7:
        pin: AP20
        io_std: LVCMOS18                
    pad_disp0_disp_blue0:
        pin: AF18
        io_std: LVCMOS18                
    pad_disp0_disp_blue1:
        pin: AE18
        io_std: LVCMOS18                
    pad_disp0_disp_blue2:
        pin: AF17
        io_std: LVCMOS18                
    pad_disp0_disp_blue3:
        pin: AE17
        io_std: LVCMOS18                
    pad_disp0_disp_blue4:
        pin: AL25
        io_std: LVCMOS18                
    pad_disp0_disp_blue5:
        pin: AL24
        io_std: LVCMOS18                
    pad_disp0_disp_blue6:
        pin: AM15
        io_std: LVCMOS18                
    pad_disp0_disp_blue7:
        pin: AM16
        io_std: LVCMOS18     