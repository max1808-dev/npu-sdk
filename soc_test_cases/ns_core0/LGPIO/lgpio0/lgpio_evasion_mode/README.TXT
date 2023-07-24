/*!
    \file  README.TXT
    \brief description of the LGPIO ctest
    \version 2021-3-18, V1.0.0
*/
Function description:
    This demo shows LGPIO evasion mode case.
    Configure two gpio_pins, LGPO_PIN0 as input and LGPO_PIN1 as output, and connect through IO connection informatio.
Test result:
    By default, pin0 of lgpio0 is configured as a high-level model through TB. This will cause pin0 to be configured 
    as a rising edge to trigger an interrupt when pin0 is input, which will trigger an interrupt upon power on. This 
    problem must be avoided through power on initialization.
    if output IO as same as input IO printf pass,if not printf fail.

IO Connection information:
   connect LGPIO0_0 to LGPIO0_1
