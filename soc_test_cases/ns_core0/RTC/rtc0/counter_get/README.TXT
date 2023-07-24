/*!
    \file  README.TXT
    \brief description of the RTC ctest
    \version 2021-5-31, V1.0.1
*/
Function description:
    This demo shows counter get data.Configure second level interrupt and overflow interrupt, 
    print the value in RTC_Counter in each second interrupt, and generate overflow interrupt 
    in case of data overflow.
Test result:
    When overflow interrupt is generated,printf pass,if not printf fail.