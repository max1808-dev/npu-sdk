/*!
    \file  README.TXT
    \brief description of the G2D  in R2M mode
    \version 2022-7-4, V1.0.1
*/
Function description:
    This demo shows the function of how to transfer data from register to memmory(R2M), which can configure 
the output frame: RGB565 RGB888 ARGB8888 ARGB1555 ARGB444.according to inuput given ARGB data to calculate the 
transfer result by the transfer theory, then to compare with the procedure running result in R2M mode.
    abort transfer when not finish the transfer.
Test result:
    after abort the transfer, can't complete transfer, the transfer complete flg is 0, and G2D enable status is cleared,
if yes, print pass, or print fail.
IO connection information:
    none