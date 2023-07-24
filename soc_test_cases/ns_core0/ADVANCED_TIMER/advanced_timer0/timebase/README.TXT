/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo is based on the Nuclei-DDR200T board, it shows how to configure the
    TIMER peripheral in timing mode with the corresponding interrupt request for channel 0
    in order to generate a time base.

    The TIMxCLK frequency is set to systemcoreclock 8MHz, the prescaler is 400, so the TIMER1
    counter clock is 20KHz.

    TIMER1 configuration is timing mode, and the timing is 0.2s(4000/20000 = 0.2s), and
    the CH0 update rate = TIMER1 counter clock/CH0CV = 20000/4000 = 5Hz.

    Enable the channel 0 interrupt, so the TIMER1 generates an interrupt each 0.2s, in
    the handler routine, LED1 is toggled each 0.2s.

    Connect the ADVANCED_TIMER0 pins to an oscilloscope to monitor the different waveforms:
    - T21      pad_ADVANCED_TIMER0_bkin                J44(1,3)
    - V22      pad_ADVANCED_TIMER0_etr                 J44(2,3)
    - U20      pad_ADVANCED_TIMER0_ch1_i               J43(2,3)
    - AB22     pad_ADVANCED_TIMER0_ch2_i               J43(1,3)
    - AB21     pad_ADVANCED_TIMER0_ch3_i               J43(2,4)

    The output signal as the following description:
      when TIMx_CNT=TIMx_CCR1 irq is comming(continue mode)
    Test result:
    When the timer generates an interrupt for 0.2S, the pass state is generated,print "pass", if not, print "fail".
