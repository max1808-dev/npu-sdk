G2d_m2m_pfc_cfg_err_it
======================

Function description:
---------------------

This demo shows how to trigger **G2D configuration error interrupt**.

Convert the L4 to RGB888 output:

* Enable global interrupt & register **G2D** interrupt.
* Configure the G2D memory-to-memory with pixel format conversion mode.
* Configure & load the G2D foreground CLUT. 
* Enable configuration error interrupt, and setting foreground line offset to odd for L4 input format to trigger interrupt.
* Configure the G2D foreground layer and start transfer.
* Waiting trigger the related interrupt and enter interrupt service routine.

.. note::
    For L4 input format, the line offset must be even, if not, will trigger the configuration error interrupt.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
