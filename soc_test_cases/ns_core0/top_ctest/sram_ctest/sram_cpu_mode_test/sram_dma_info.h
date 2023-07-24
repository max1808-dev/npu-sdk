
        /*
        NOTE: this file is automacally generated from csv file.
        */
            
#ifndef SRAM_DMA_INFO_H

#define SRAM_DMA_INFO_H

#include <stdio.h>
#define READ_ONLY_NUM 1
#define ADDR_SIZE 32
#define UDMA_NUM 1
#define UDMA_M2M0_IRQn UDMA0_IRQn 
#define UDMA_M2M0_CH0_M2M_IRQ UDMA0_CH0_M2M_IRQ 
#define UDMA_M2M0_IRQHandler UDMA0_IRQHandler 
addr_xlen udma_base[1]={0x10020000};

#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x1811FFFF};
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif
