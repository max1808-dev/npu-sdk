/*!
    \file  README.TXT
    \brief description of the LGPIO ctest
    \version 2021-5-26, V1.0.1
*/
Function description:
    This demo shows LGPIO auto test.
    Configure two gpio_pins, LGPO_PIN0 as input and LGPO_PIN1 as input, and connect through IO connection informatio.
Test result:
    Read the value of lgpio0 and lgpio1 registers,If Both are high level printf pass,if not printf fail.
Note:
    The high level signal is provided from tb force.