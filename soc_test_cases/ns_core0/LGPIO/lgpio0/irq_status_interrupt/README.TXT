/*!
    \file  README.TXT
    \brief description of the LGPIO ctest
     \version 2021-06-08, V1.0.0
*/
Function description:
    This demo shows LGPIO in interrupt mode.
    Configure lgpio as external input interrupt (high level). When the external input is high level, 
    an interrupt will be generated.
Test result:
     If there is an external input high level printf pass,if not printf fail.
Note:
    The high level signal is provided from tb force.
