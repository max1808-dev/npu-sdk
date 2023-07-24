/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo shows how to configure the ADVANCED_TIMER0 peripheral to generate complementary signals, to insert a defined dead time
    value, to use the break feature and to lock the desired parameters.

    ADVANCED_TIMER0CLK is fixed to systemcoreclock 8MHz, the ADVANCED_TIMER0 prescaler is equal to 8 ,so
    the ADVANCED_TIMER0 counter clock used is 1MHz . the Clock division is ADV_TIMER_TIM_CR1_CKD_CKD4 so
    the dead-time and sampling clock is 4 * 1MHz

    The dead time is computed as the following description:
    DTG[7:5] = 0xx: DT = DTG[7:0] * tDTS
    DTG[7:5] = 10x: DT = (64 + DTG[5:0]) * 2 * tDTS
    DTG[7:5] = 110: DT = (32 + DTG[4:0]) * 8 * tDTS
    DTG[7:5] = 111: DT = (32 + DTG[4:0]) * 16 * tDTS

    Connect the ADVANCED_TIMER0 pins to an oscilloscope to monitor the different waveforms:
    - T21      pad_ADVANCED_TIMER0_bkin                J44(1,3)
    - V22      pad_ADVANCED_TIMER0_etr                 J44(2,3)
    - AB22     pad_ADVANCED_TIMER0_ch2_i               J43(1,3)
    - U20      pad_ADVANCED_TIMER0_ch1_i               J43(2,3)
    - AB21     pad_ADVANCED_TIMER0_ch3_i               J43(2,4)

    The output signal as the following description:
    ADVANCED_TIMER0_BRKIN connect to 3V3 then the break of the wave can be observed
    through the oscilloscope.
    The channel 1 freq is 1KHz
    The channel 1 duty is set to 30% actual is %17
