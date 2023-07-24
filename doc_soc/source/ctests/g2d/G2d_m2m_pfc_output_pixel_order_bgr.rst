G2d_m2m_pfc_output_pixel_order_bgr
==================================

Function description:
---------------------

This demo shows the **G2D Memory-to-Memory with pixel format conversion Mode**.

Convert the RGB565 to RGB888 output, the output order is BGR:

* Configure the G2D memory-to-memory with pixel format conversion mode, and set the output order is BGR.
* Configure & load the G2D foreground CLUT. 
* Configure the G2D foreground layer and start transfer.
* After the transfer completion, compare the output data with the golden data.

Test result:
------------

If the output result is same as the standard data calculated by software, then print pass, if not print fail.

IO connection:
--------------

None
