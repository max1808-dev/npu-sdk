M2m_repeat_mode
===============

Function description:
---------------------

This demo shows **memory to memory** data transfer working in repeat mode.

The source & destination address is increasing automatically:

* Enable global interrupt & register **UDMA** interrupt.
* Enable full transfer interrupt.
* Initialize & configure the udma.
* Set transfer repeat times equal to 10 and start dma data transfer.
* Counter the number of transformation when trigger and enter interrupt service routine.
* Compare the data in destination address with the data in source address after finish 10 times transformation. 

Main Configuration:
-------------------

Udma m2m configure
^^^^^^^^^^^^^^^^^^
==========  =============  ====================  ====================  =============  =============  =========== 
   Mode      Buffer size     Des address mode      Src address mode      Src width      Des width      Channel  
----------  -------------  --------------------  --------------------  -------------  -------------  -----------
  repeat       64 bytes         increasing            increasing          32 bits         8 bits         CH0
==========  =============  ====================  ====================  =============  =============  ===========

Test result:
------------

If the data writted to buffer by DMA is same as the source data, then print pass, if not print fail.

IO connection:
--------------

None
