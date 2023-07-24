Dcmi_rgb565_in_gray_histen_out
==============================

Function description:
---------------------

This demo shows to how to transfer **DCMI RGB565** to gray & histen output.

**The Model** inputs 3 frames data repeatedly after starting the DCMI:

* Enable global interrupt & register **DCMI** interrupt.
* Initialize & configure the **DCMI**, enable gray & histen channel output.
* Enable vertical synchronization signal interrupt, triggering the interrupt means one frame transfer done.
* Start to capture & enable DCMI.
* In all 3 times transformation, compare the result with the golden data in every transformation to check.

Test result:
------------

In all 3 times transformation, if the output data is same as the golden data, then print pass, if not print fail.

IO connection:
----------------

None
