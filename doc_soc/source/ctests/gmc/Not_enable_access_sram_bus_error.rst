Not_enable_access_sram_bus_error
================================

Function description:
---------------------

This demo shows that triggering the bus write exception when **Disable Flash Access**, the *memory data bus width* is *8bits*.

* Initialize & configure the **GMC SRAM controller**, but not enable FACCEN.
* Timing configuration & enable GMC.
* Writing SRAM to trigger exception.

.. note::
    The model is 2KB with 32bit width and memory data bus width is 8bits, so accessible maximux address is 2KB. 

Detail configuration:
---------------------

Sram controller
^^^^^^^^^^^^^^^
========  ===============================  ====================  =============  =====================  =======================  =================  ================  =====================  =========================  ==================
  Bank     Addr/Data multiplexing enable    Memory bank enable    Memory type    Flash access enable        Bank mapping           Data width        Write enable     Extened mode enable    Continuous clock enbale     Signale extend      
--------  -------------------------------  --------------------  -------------  ---------------------  -----------------------  -----------------  ----------------  ---------------------  -------------------------  ------------------
 bank 1               disable                       enable         Nor-Flash         **disable**         SDRAM bank2 remapped         8 bits            enable              enable                    enable                  NOE 
========  ===============================  ====================  =============  =====================  =======================  =================  ================  =====================  =========================  ==================

Timing configure
^^^^^^^^^^^^^^^^
=================  ================  =================  =================  ==============  ============  =============  ====================
 Addr setup time    Addr hold time    Data setup time     Bus turnaround    Data latency    Early time    Access mode    Clock divide ratio
-----------------  ----------------  -----------------  -----------------  --------------  ------------  -------------  --------------------
       4                  0                 4                   10               0+2             1          mode B              1+1
=================  ================  =================  =================  ==============  ============  =============  ====================

.. note::
    Only data latency's unit is gmc clk cycle, others is bus clock cycle; gmc clk = bus clk / clock divide ratio.

Test result:
------------

If successfully trigger and enter exception callback function, then print pass, if not print fail.

IO connection:
--------------

None
