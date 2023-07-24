/*!
    \file  readme.txt
    \brief description of the advanced timer ctest
    \version 2022-5-23, V1.0.1
*/
    Function description:
    This demo shows how to configure the ADVANCED_TIMER0 peripheral to auto test.
    ADV_TIME0_CH1N_O and ADV_TIME0_CH3N_O output a single pulse
    ADV_TIME0_CH2 and ADV_TIME0_CH4 sampling the signals.
    
    Test result:
    This demo captures the channel by reading'{per_inst}TIMER_CH_2 and '{per_inst}TIMER_CH_4, 
    when '{per_inst}TIMER_CH_4 minus' {per_inst}TIMER_CH_2 When the value of the register is 
    equal to the value of ch1 print "pass", if not, print "fail".

    IO Connection information:
    tran(	ADV_TIME0_CH2         ,  ADV_TIME0_CH1N_O );
    tran(	ADV_TIME0_CH4         ,  ADV_TIME0_CH1N_O );
