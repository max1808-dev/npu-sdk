/*!
    \file  README.TXT
    \brief description of the G2D in M2M mode
    \version 2022-7-4, V1.0.1
*/
Function description:
    This demo shows the function of how to transfer data from momory(flash) to memmory(M2M), which need configure 
the same frame of input and output: RGB565 RGB888 ARGB8888 ARGB1555 ARGB444.juset need to compare the source data 
stored in FLASH(using flashxip mode to compile) with the procedure running result in M2M mode.
Test result:
    the source data is same as the running result, then print pass, if not print fail.
IO connection information:
    none