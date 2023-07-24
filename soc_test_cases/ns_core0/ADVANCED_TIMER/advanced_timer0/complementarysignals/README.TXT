/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo shows how to configure the ADVANCED_TIMER0 peripheral to generate three complementary ADVANCED_TIMER0 signals. ADVANCED_TIMER0CLK is fixed
    to systemcoreclock 8MHz, the ADVANCED_TIMER0 prescaler is equal to 400, so the ADVANCED_TIMER0 counter clock
    used is 20KHz and the PWM frequency is 1.25Hz.

    Connect the ADVANCED_TIMER0 pins to an oscilloscope to monitor the different waveforms:
    - T21      pad_ADVANCED_TIMER0_bkin                J44(1,3)
    - V22      pad_ADVANCED_TIMER0_etr                 J44(2,3)
    - U20      pad_ADVANCED_TIMER0_ch1_i               J43(2,3)
    - AB22     pad_ADVANCED_TIMER0_ch2_i               J43(1,3)
    - AB21     pad_ADVANCED_TIMER0_ch3_i               J43(2,4)

    The output signal as the following description:
    The channel 1 duty cycle is set to 25%
    The channel 2 duty cycle is set to 50%
    The channel 3 duty cycle is set to 75%
