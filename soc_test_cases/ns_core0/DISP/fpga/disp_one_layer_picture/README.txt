1. description
   to verify whether DISP can transfer the supported input format to RGB888 output normally  
2. the configuretion for test
   （1）the default input format of DISP forgroung layer is RGB565 which can change to other format by modify the 
INPUT_FRAM macro in disp.h file
   （2）the screen is 4.3 inch(480*272)
3. result
    no matter what format the input is, the screen all can display the picture normally,
for AL88、AL44 and L8，which can change the CLUT buffer data to display better。