Dcmi_rgb565_ab_disp_one_layer
=============================

Function description:
---------------------

This demo shows the union of **DCMI & DISP**.

**The DCMI Model** inputs 3 frames data repeatedly after starting the DCMI:

* Enable global interrupt & register **DCMI** interrupt.
* Initialize & configure the **DCMI**, enable RGB565 A & B channel output.
* Enable vertical synchronization signal interrupt, triggering the interrupt means one frame transfer done.
* Start to capture & enable DCMI.
* In all 3 times transformation, compare the result with the golden data in every transformation to check.

**The DISP** transfer the RGB565 input data to RGB888 output, the input data is from DCMI RGB565 A or B channel output:

* Enable global interrupt & register **DISP** interrupt.
* Initialize & configure the **DISP bottom layer0**.
* Enable reload & line interrupt
* Reload Immediatelly and enable DISP to transfer.

Test result:
------------

In all 3 times transformation, if the DCMI output data is same as the golden data and no overflow occurs, then print pass, if not print fail.

IO connection:
--------------

None
