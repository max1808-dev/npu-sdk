G2d_m2m_pfc_transfer_err_it
===========================

Function description:
---------------------

This demo shows how to trigger **G2D transfer error interrupt**.

Convert the L8 to RGB888 output:

* Enable global interrupt & register **G2D** interrupt.
* Configure the G2D memory-to-memory with pixel format conversion mode.
* Configure & load the G2D foreground CLUT. 
* Enable transfer error interrupt, and setting the foreground address to 0 to trigger interrupt.
* Configure the G2D foreground layer and start transfer.
* Waiting trigger the related interrupt and enter interrupt service routine.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
