/*!
    \file  README.TXT
    \brief description of the G2D  in M2M with pixel format conversion mode 
    \version 2022-7-4, V1.0.1
*/
Function description:
    This demo shows the function of how to transfer data from momory to memmory with pixel format conversion(M2M_PFC), 
the output pixel format can different from the input, according to inuput given data stored in array buffer 
to calculate the transfer result by the transfer theory, then to compare with the procedure running result 
in M2M_PFC mode.
    the main purpose is to enable configure err interrupt to verify the interrupt function, one of means to trigger is 
after enable G2D, for L4, offser must be even, if not trigger cfg err.
Test result:
    if enter interrupt serve fcn, then print pass, if not print fail.
IO connection information:
    none