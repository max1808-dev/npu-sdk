Dcmi_bus_err_it
===============

Function description:
---------------------

This demo shows how to trigger **DCMI bus error interrupt**.

* Enable global interrupt & register **DCMI** interrupt.
* Initialize & configure the **DCMI**, the RGB565 channle A address is setted to 0 to trigger when enable DCMI.
* Enable bus error interrupt.
* Start to capture & enable DCMI.
* Waiting trigger the related interrupt and enter interrupt service routine.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
