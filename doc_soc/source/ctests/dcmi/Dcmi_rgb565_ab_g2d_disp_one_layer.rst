Dcmi_rgb565_ab_g2d_disp_one_layer
=================================

Function description:
---------------------

This demo shows the union of **DCMI, G2D & DISP**.

**The DCMI Model** inputs 3 frames data repeatedly after starting the DCMI:

* Enable global interrupt & register **DCMI** interrupt.
* Initialize & configure the **DCMI**, enable RGB565 A & B channel output.
* Enable vertical synchronization signal interrupt, triggering the interrupt means one frame transfer done.
* Start to capture & enable DCMI.
* In all 3 times transformation, compare the result with the golden data in every transformation to check.

**The G2D** accelerates the data moving from DCMI output to DISP input:

* Enable global interrupt & register **G2D** interrupt.
* Initialize & configure the **G2D**, enable memory-to-memory mode.
* Enable transfer complete interrupt, if triggering the interrupt, then to start DISP.
* When DCMI one frame transfer done, then start G2D transformation.
* In all 3 times transformation, compare the result with the golden data in every transformation to check.

**The DISP** transfer the data from G2D to output:

* Enable global interrupt & register **DISP** interrupt.
* Initialize & configure the **DISP bottom layer0**.
* Enable reload & line interrupt
* Reload immediatelly and enable DISP to transfer after entering the G2D transfer complete interrupt.

Test result:
------------

In all 3 times transformation, if the DCMI & G2D output data is same as the golden data, and no DCMI overflow occurs, then print pass, if not print fail.

IO connection:
--------------

None
