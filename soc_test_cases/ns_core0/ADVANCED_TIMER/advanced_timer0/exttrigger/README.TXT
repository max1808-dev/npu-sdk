/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo shows how to start TIMER peripherals with an external trigger.

    ADVANCED_TIMER0 is configured as slave timer for an external trigger connected to ADVANCED_TIMER0
    CI0 pin:
    - The ADVANCED_TIMER0 CI0FE0 is used as trigger input.
    - Rising edge is used to start the ADVANCED_TIMER0: event mode.
    - ADVANCED_TIMER0 CH2 is used PWM Mode 0.
    The starts of the ADVANCED_TIMER0 counter are controlled by the external trigger.

    Connect the ADVANCED_TIMER0 CH0 pin to +3V3 on the board as a external trigger with a
    rising edge.

    Connect the ADVANCED_TIMER0 pins to an oscilloscope to monitor the different waveforms:
    - T21      pad_ADVANCED_TIMER0_bkin                J44(1,3)
    - V22      pad_ADVANCED_TIMER0_etr                 J44(2,3)
    - U20      pad_ADVANCED_TIMER0_ch1_i               J43(2,3)
    - AB22     pad_ADVANCED_TIMER0_ch2_i               J43(1,3)
    - AB21     pad_ADVANCED_TIMER0_ch3_i               J43(2,4)

    The output signal as the following description:
    The channel 2 duty cycle is set to %50
