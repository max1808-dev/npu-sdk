#!/bin/bash
#make clean
#<<comment
time make GDBREMOTE="whswlab1:20600" STDCLIB=newlib_full USE_NACC_ALT=1 clean
time make GDBREMOTE="whswlab1:20600" STDCLIB=newlib_full USE_NACC_ALT=1 upload
sleep 10m
#comment
#python /home/shuzhuo/analyse_s.py dsp_test.elf
