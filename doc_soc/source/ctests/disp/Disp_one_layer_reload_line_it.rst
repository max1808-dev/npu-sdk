Disp_one_layer_reload_line_it
=============================

Function description:
---------------------

This demo shows how to trigger **DISP transfer reload & line interrupt**.

Initialize the bottom layer 0, and enable reload & line interrupt:

* Enable global interrupt & register **DISP** interrupt.
* The **CLUT** address is assigned as color look-up table for **L8, AL44, AL88** pixel format.
* Initialize & configure the **DISP bottom layer 0**.
* Enable reload & line interrupt.
* Reload immediatelly and enable DISP to transfer.
* Waiting trigger the related interrupt and enter interrupt service routine.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
