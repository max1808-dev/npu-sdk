/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo shows how to configure the ADVANCED_TIMER0 peripheral in single pulse mode.
    The external signal is connected to ADVANCED_TIMER0 CH0 pin and the falling edge is
    used as active edge.then The single pulse signal is output on ADVANCED_TIMER0 CH1 pin.

    The ADVANCED_TIMER0CLK frequency is set to systemcoreclock 8MHz,the prescaler is 8,so the
    ADVANCED_TIMER0 counter clock is 1MHz.

    single pulse value = (ADVANCED_TIMER0_period - ADVANCED_TIMER0_pulse) / ADVANCED_TIMER0 counter clock
                       = (1500 - 500) / 1MHz = 1 ms.

    Connect the ADVANCED_TIMER0 pins to an oscilloscope to monitor the different waveforms:
    - T21      pad_ADVANCED_TIMER0_bkin                J44(1,3)
    - V22      pad_ADVANCED_TIMER0_etr                 J44(2,3)
    - U20      pad_ADVANCED_TIMER0_ch1_i               J43(2,3)
    - AB22     pad_ADVANCED_TIMER0_ch2_i               J43(1,3)
    - AB21     pad_ADVANCED_TIMER0_ch3_i               J43(2,4)

    The output signal as the following description:
    The channel 2 output single pulse
