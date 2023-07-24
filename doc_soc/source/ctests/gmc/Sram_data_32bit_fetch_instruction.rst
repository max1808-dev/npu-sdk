Sram_data_32bit_fetch_instruction
=================================

Function description:
---------------------

This demo shows the function of **Fetch Instruction** from SRAM to execute, the *memory data bus width* is *32bits*.

* Initialize & configure the **GMC SRAM controller**.
* Timing configuration & enable GMC.
* Writing the instruction value to SRAM bank1 address, then fetch & execute instruction in SRAM:

.. note::
    The model is 2KB with 32bit width and memory data bus width is 32bits, so accessible maximux address is 8KB. 

Detail configuration:
---------------------

Sram controller
^^^^^^^^^^^^^^^
========  ===============================  ====================  =============  =====================  =======================  =================  ================  =====================  =========================  ==================
  Bank     Addr/Data multiplexing enable    Memory bank enable    Memory type    Flash access enable        Bank mapping           Data width        Write enable     Extened mode enable    Continuous clock enbale     Signale extend      
--------  -------------------------------  --------------------  -------------  ---------------------  -----------------------  -----------------  ----------------  ---------------------  -------------------------  ------------------
 bank 1               disable                       enable         Nor-Flash           enable            SDRAM bank2 remapped         32 bits            enable              enable                    enable                  NOE 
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

If successfully execute the instruction in sram, then print pass, if not print fail.

IO connection:
--------------

None
