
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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif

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
addr_xlen udma_base[1]={0x10100000};

#define SRAM_NUM 5

addr_xlen sram_base[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen sram_size[5]={0xfffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#else
addr_xlen sram_size[5]={0x1ffff, 0x7ff, 0xbff, 0x7ff, 0xffff};
#endif
#define READ_ONLY_NUM 1

addr_xlen read_only_start[1]={0x18100000};
addr_xlen read_only_end[1]={0x18100FFF};
#define SLV_PORT_NUM 1

addr_xlen slv_port_start[1]={0x08000000};
addr_xlen slv_port_end[1]={0x081FFFFF};
#define WRITE_ONLY_NUM 5

addr_xlen write_only_start[5]={0x30000000, 0x4F050000, 0x4F060000, 0x4F070000, 0x4F200000};
#ifdef CFG_SIMULATION
addr_xlen write_only_end[5]={0x300FFFFF, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#else
addr_xlen write_only_end[5]={0x3001ffff, 0x4F0507FF, 0x4F060FFF, 0x4F0707FF, 0x4F21FFFF};
#endif
#define DO_NOTHING_NUM 3

addr_xlen do_nothing_start[3]={0x11040000, 0x1C000000, 0x20000000};
addr_xlen do_nothing_end[3]={0x11040FFF, 0x1C03FFFF, 0x2FFFFFFF};
#endif
