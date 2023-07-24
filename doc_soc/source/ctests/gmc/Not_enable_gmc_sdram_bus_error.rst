Not_enable_gmc_sdram_bus_error
==============================

Function description:
---------------------

This demo shows that triggering the bus write exception when **disable GMC**, the *memory data bus width* is *32bits*.

* Initialize & configure the **GMC SDRAM controller**.
* Timing configuration.
* Command mode configuration.
* Refresh rate & misc configuration.
* Start & wait initiation done, but **not enable GMC**.
* Writing SDRAM to trigger exception.

.. note::
    The model is 16MB*2 16bits-width combined into 32bit width, memory data width is 32it, so the max avaliable address range is 64MB. 

Detail configuration:
---------------------

Sdram controller
^^^^^^^^^^^^^^^^
=====================  ================  ===================  ======================  =====================  =======================
  Column bit number     Row bit number    Memory data width    Internal bank Number    Write access enable      Clock divide ratio     
---------------------  ----------------  -------------------  ----------------------  ---------------------  -----------------------
         9                    13                32 bits                  4                     enable                  2   
=====================  ================  ===================  ======================  =====================  =======================

.. note:: 
    Column & row bit number according the SDRAM storage size to configure; sdc clock = gmc clock/clock divide ratio.

Timing configure
^^^^^^^^^^^^^^^^
======================  =========================  ============================  ============================  ======================  ======================  =====================  ==========================
 Load to active delay    Exit self-refresh delay    Active to pre-charge delay    Row active to active Delay    Write recovery Delay    Row pre-charge delay    Row to column delay    Delay after CKE asserted
----------------------  -------------------------  ----------------------------  ----------------------------  ----------------------  ----------------------  ---------------------  --------------------------
          2                          4                           4                             4                           2                      2                      2                        2
======================  =========================  ============================  ============================  ======================  ======================  =====================  ==========================

.. note::
    Only active to pre-charge delay's unit is gmc clk cycle, others is sdc clock cycle;

Command mode
^^^^^^^^^^^^
============  ================  ==========================  =======================
    Mode        Target bank       Refresh command number     Mode register content 
------------  ----------------  --------------------------  -----------------------
   normal          bank0/1                   1                         0x32
============  ================  ==========================  =======================

Refresh rate
^^^^^^^^^^^^
.. note::
    According the refresh period of SDRAM chip's datasheet to get propriate configure parameter.

Misc
^^^^
======================  ===================  =====================
 Auto-refresh clocks     Power-down clocks    Address mapper mode
----------------------  -------------------  ---------------------
         32                    128              bank row column
======================  ===================  =====================

Test result:
------------

If successfully trigger and enter exception callback function, then print pass, if not print fail.

IO connection:
--------------

None
