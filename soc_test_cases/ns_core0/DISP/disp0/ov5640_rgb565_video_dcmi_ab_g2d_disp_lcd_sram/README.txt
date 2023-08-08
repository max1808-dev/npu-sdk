1. description
   DCMI+G2D+DISP union test to verify the DCMI module
2. the configuretion for test
   （1）configure OV5640 RGB565 mode to capture video 
   （2）configure the DCMI input mode is RGB565TORGB888, and use RGB565 AB channel to get data captured by OV5640
   （3）G2D transfer the DCMI output data using M2M mode to DISP driving the screen to diaplay
   （4）the screen is 4.3 inch(480*272)
3. result
   real-time display the video captured by OV5640.