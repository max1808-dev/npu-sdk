/*!
    \file  README.TXT
    \brief description of the G2D  in M2M with foreground and background pixel format conversion and blending mode 
    \version 2022-7-4, V1.0.1
*/
Function description:
    This demo shows the function of how to transfer data from momory to memmory with foreground and background 
pixel format conversion and blending(M2M_BLEND), the intput pixel data including the foreground and background,
first convert the two input datas frome one pixel frame to output frame, then blending them to get the
finally data. first calculate the transfer result by the transfer theory, then to compare with the procedure 
running result in M2M_BLEND mode.
Test result:
    the calculated result is same as the running result, then print pass, if not print fail.
IO connection information:
    none