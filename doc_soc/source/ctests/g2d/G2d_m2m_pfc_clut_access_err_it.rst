G2d_m2m_pfc_clut_access_err_it
==============================

Function description:
---------------------

This demo shows how to trigger **G2D CLUT access error interrupt**.

Convert the RGB565 to RGB888 output:

* Enable global interrupt & register **G2D** interrupt.
* Configure the G2D memory-to-memory with pixel format conversion mode.
* Enable CLUT access error interrupt, and access CLUT while CLUT is loading to trigger interrupt.
* Configure & load the G2D foreground CLUT.
* Configure the G2D foreground layer and start transfer.
* Waiting trigger the related interrupt and enter interrupt service routine.

.. note::
    The access to CLUT is forbidden When CLUT is loading, otherwise, will trigger the CLUT access error interrupt.

Test result:
------------

If successfully trigger and enter interrupt service routine, then print pass, if not print fail.

IO connection:
--------------

None
