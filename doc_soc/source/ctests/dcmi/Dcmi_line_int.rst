Dcmi_line_int
=============

Function description:
---------------------

This demo shows how to trigger **DCMI line end interrupt**.

After the DCMI finish the last line transformation will trigger the line end interrupt:

* Enable global interrupt & register **DCMI** interrupt.
* Initialize & configure the **DCMI**.
* Enable line end interrupt.
* Start to capture & enable DCMI.
* Waiting trigger the related interrupt and enter interrupt service routine.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
