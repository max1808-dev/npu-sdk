/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo shows how to use DMA with ADVANCED_TIMER0 update request to transfer data from memory
    to ADVANCED_TIMER0 capture compare register 0.

    ADVANCED_TIMER0CLK is fixed to systemcoreclock 8MHz, the ADVANCED_TIMER0 prescaler is equal to 8
    so the ADVANCED_TIMER0 counter clock used is 1MHz.

    The objective is to configure ADVANCED_TIMER0 channel 0 to generate PWM signal with
    a frequency equal to 1KHz and a variable duty cycle(25%,50%,75%) that is changed
    by the DMA after a specific number of Update DMA request.

    Connect the ADVANCED_TIMER0 pins to an oscilloscope to monitor the different waveforms:
    - T21      pad_ADVANCED_TIMER0_bkin                J44(1,3)
    - V22      pad_ADVANCED_TIMER0_etr                 J44(2,3)
    - U20      pad_ADVANCED_TIMER0_ch1_i               J43(2,3)
    - AB22     pad_ADVANCED_TIMER0_ch2_i               J43(1,3)
    - AB21     pad_ADVANCED_TIMER0_ch3_i               J43(2,4)

    The output signal as the following description:
    The channel 1 duty cycle is set to 25% / %50 / %75
