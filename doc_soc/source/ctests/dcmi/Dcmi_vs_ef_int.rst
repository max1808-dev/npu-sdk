Dcmi_vs_ef_int
==============

Function description:
---------------------

This demo shows how to trigger **DCMI vertical synchronization signal and frame end interrupt**.

After the DCMI finish the transformation will trigger the vertical synchronization signal and frame end interrupt:

* Enable global interrupt & register **DCMI** interrupt.
* Initialize & configure the **DCMI**.
* Enable vertical synchronization signal and frame end interrupt.
* Start to capture & enable DCMI.
* Waiting trigger the related interrupt and enter interrupt service routine.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
