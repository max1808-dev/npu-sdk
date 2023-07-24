/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo shows how to configure the TIMER peripheral in PWM (Pulse Width Modulation) mode.
    The TIMxCLK frequency is set to systemcoreclock 8MHz, the prescaler is 8 so the
    ADVANCED_TIMER0 counter clock is 1MHz pwm freq 62.5Hz.

    ADVANCED_TIMER0 Channel1 duty cycle = (4000/ 16000)* 100 = 25%.
    ADVANCED_TIMER0 Channel2 duty cycle = (8000/ 16000)* 100 = 50%.
    ADVANCED_TIMER0 Channel3 duty cycle = (12000/ 16000)* 100 = 75%.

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
