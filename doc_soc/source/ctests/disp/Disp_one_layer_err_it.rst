Disp_one_layer_err_it
=====================

Function description:
---------------------

This demo shows how to trigger **DISP transfer error interrupt**.

Trigger the transfer error interrupt when initialize the bottom layer 0 by giving a non-existent address:

* Enable global interrupt & register **DISP** interrupt.
* The **CLUT** address is assigned as color look-up table for **L8, AL44, AL88** pixel format.
* Initialize & configure the **DISP bottom layer 0**, the color frame buffer start address is setted to 0.
* Enable transfer error interrupt.
* Reload immediatelly and enable DISP to transfer.
* Waiting trigger the related interrupt and enter interrupt service routine.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
