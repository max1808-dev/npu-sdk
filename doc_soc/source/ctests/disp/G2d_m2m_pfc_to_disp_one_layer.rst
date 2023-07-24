G2d_m2m_pfc_to_disp_one_layer
=============================

Function description:
---------------------

This demo shows how to transfer **DISP** bottom layer 0 to output, the input data is from G2D output.

**G2D** transfer the RGB565 to ARGB8888 as **DISP layer 0** pixel data:

* Configure the G2D memory-to-memory mode of pixel format conversion.
* Configure & load the G2D CLUT. 
* Configure the G2D foreground layer and start transfer.
* After the transfer completion, compare the output data with the golden data.

**The DISP Model** capture the signal to get output data and compare with the golden data:

* The **CLUT** address is assigned as color look-up table for **L8, AL44, AL88** pixel format.
* Initialize & configure the **DISP bottom layer 0**, the input data is from G2D output.
* Reload immediatelly and enable DISP to transfer.
* Waiting **The Model** return the compare result by writting to RTC backup register.

Test result:
------------

If the DISP output data is same as the golden data, **The Model** will write 0x1f to RTC backup register with offset 0x68, or write 0x1e. So according to the value of RTC backup register, if equals to 0x1f, then print pass, if not print fail.

IO connection:
--------------

None
