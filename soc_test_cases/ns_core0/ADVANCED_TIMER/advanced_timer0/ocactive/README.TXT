/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo shows how to configure the TIMER peripheral to generate three 
    different signals with three different delays.
    The TIMxCLK frequency is set to systemcoreclock 8MHz, the prescaler is 800
    so the ADVANCED_TIMER0 counter clock is 10KHz.

    And generate 3 signals with 3 different delays:
    ADVANCED_TIMER0_CH0 delay = 4000/10K  = 0.4s
    ADVANCED_TIMER0_CH1 delay = 8000/10K  = 0.8s
    ADVANCED_TIMER0_CH2 delay = 12000/10K = 1.2s

    Connect the ADVANCED_TIMER0 pins to an oscilloscope to monitor the different waveforms:
    - T21      pad_ADVANCED_TIMER0_bkin                J44(1,3)
    - V22      pad_ADVANCED_TIMER0_etr                 J44(2,3)
    - U20      pad_ADVANCED_TIMER0_ch1_i               J43(2,3)
    - AB22     pad_ADVANCED_TIMER0_ch2_i               J43(1,3)
    - AB21     pad_ADVANCED_TIMER0_ch3_i               J43(2,4)

    The output signal as the following description:
    when TIMx_CNT=TIMx_CCR1 signal to high
