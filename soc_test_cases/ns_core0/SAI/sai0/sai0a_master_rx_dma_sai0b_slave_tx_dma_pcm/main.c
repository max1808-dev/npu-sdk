
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ns_sdk_hal.h"

#define SAI0_S0_BASE_A    SAI0_S0_CFG_A_BASE
#define SAI0_S0_BASE_B    SAI0_S0_CFG_B_BASE

#define ARR_SIZE    32
#define FIFO_RDAT    0x14

#define SRC_DATA_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x200)
#define DES_DATA_ACC_ADDR_BASE           (0x8000000 + 1048576 - 0x100)

uint8_t SAI0_S0_B_Send_buffer[ARR_SIZE] = {0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21,
                                                0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21,
                                                0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21,
                                                0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21};
uint8_t SAI0_S0_A_Receive_buffer[ARR_SIZE] = {0};

uint8_t state0 = 1;
uint8_t mute = 1;

void UDMA0_IRQHandler(void)
{
     if (UDMA_PA2M_GetITStatus(SAI0_SAI_0_A_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == SET) {
        state0 =0;
        UDMA_PA2M_ClearITStatus(SAI0_SAI_0_A_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
     }
}

void main(void)
{
    #ifdef MISC_HAS_SAI0_HAS_CLK
    sai0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA0_HAS_CLK
    udma0_clk_en(ENABLE);
    udma0_set_rst(DISABLE);
    udma0_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_SAI0_RST
    sai0_set_rst(DISABLE);
    sai0_set_rst(ENABLE);
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    /*interrupt enable*/
    __enable_irq();
    uint8_t  arrvalue = 0;

    uint8_t *dst_base_addr = (uint8_t *)(SRC_DATA_ACC_ADDR_BASE);
    uint8_t *src_base_addr = (uint8_t *)(DES_DATA_ACC_ADDR_BASE);
    memset((uint8_t *)dst_base_addr, 0, ARR_SIZE );
    memcpy((uint8_t *)src_base_addr, (uint8_t *)SAI0_S0_B_Send_buffer, ARR_SIZE);

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct={0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = ADDR32(SAI0_S0_BASE_B + FIFO_RDAT);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR(ADDR32(src_base_addr));
    UDMA_PAM2MStruct.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_SAI0_SAI_0_B_TX_DMA;

    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = 0x0;
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = 0x0;
    
    UDMA_PAM2M_Init(SAI0_SAI_0_B_TX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct2={0};
    UDMA_PAM2MStruct2.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct2.UDMA_DstBaseAddr = CAL_ADDR(ADDR32(dst_base_addr));
    UDMA_PAM2MStruct2.UDMA_SrcBaseAddr = ADDR32(SAI0_S0_BASE_A + FIFO_RDAT);
    UDMA_PAM2MStruct2.UDMA_BufferSize = ARR_SIZE;
    UDMA_PAM2MStruct2.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct2.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct2.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct2.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct2.UDMA_PER_SEL = UDMA_SEL_SAI0_SAI_0_A_RX_DMA;

    UDMA_PAM2MStruct2.UDMA_DstBaseAddr_H = 0x0;
    UDMA_PAM2MStruct2.UDMA_SrcBaseAddr_H = 0x0;

    UDMA_PAM2M_Init(SAI0_SAI_0_A_RX_DMA_DMA_CH, &UDMA_PAM2MStruct2);

    /* DMA interrupt request */
    ECLIC_Register_IRQ(UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                    ECLIC_LEVEL_TRIGGER, 1, 0,
                    UDMA0_IRQHandler);
    UDMA_PA2M_ITConfig(SAI0_SAI_0_A_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    SAI_InitTypeDef sai_init_t = {0};
    SAI_FrameInitTypeDef sai_frame_t = {0};
    SAI_SlotInitTypeDef sai_slot_t = {0};
   
    sai_init_t.Synchro = SAI_AUDIOCTRL_SYNCEN_ASYNCH;
    sai_init_t.ClockPolarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;
    sai_init_t.PortNum = SAI_AUDIOCTRL_PORTN_PORT0_ENABLE;
    sai_init_t.SAIProtocol = SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL;
    sai_init_t.MonoStereoMode = SAI_AUDIOCTRL_MONO_DISABLE;
    sai_init_t.FirstBit = SAI_GEN_CFG0_LSBFIRST_ENABLE;
    sai_init_t.ClockStrobingEdge = SAI_GEN_CFG0_CKSTR_ENABLE;
    sai_init_t.TriState = SAI_GEN_CFG0_TRIS_DISABLE;
    sai_init_t.AudioMode = SAI_AUDIOCTRL_MODE_MASTER_RX;               
    sai_init_t.Syncin = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_init_t.Syncout = SAI_AUDIOCTRL_SYNCOUT_ENABLE;

    sai_frame_t.FrameLength = SAI_GEN_CFG0_FRL(15);             
    sai_frame_t.ActiveFrameLength = SAI_GEN_CFG0_FSALL(0);      
    sai_frame_t.FSDefinition = SAI_GEN_CFG0_FSDEF_DISABLE;
    sai_frame_t.FSPolarity = SAI_GEN_CFG0_FSPOL_ENABLE;
    sai_frame_t.FSOffset = SAI_GEN_CFG0_FSOFF_ENABLE;

    sai_slot_t.FirstBitOffset = SAI_GEN_CFG1_FBOFF(0);
    sai_slot_t.SlotSize = SAI_GEN_CFG1_SLOTSZ_DATASIZE;
    sai_slot_t.SlotNumber = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_t.SlotActive = SAI_GEN_CFG1_SLOTEN_ACTIVE_0 | SAI_GEN_CFG1_SLOTEN_ACTIVE_1;
    sai_slot_t.DataSize = SAI_GEN_CFG1_DS_8;
    sai_slot_t.RestoreSize = SAI_FIFOCTRL_FTH_SIZE_8;
    sai_slot_t.DmaState = SAI_FIFOCTRL_DMAEN_ENABLE;                   

    /* SAI1 A reg init */
    SAI_Init(SAI0_S0_CFG_A, &sai_init_t,&sai_frame_t,&sai_slot_t);
    /* SAI2 A reg init */
    sai_init_t.AudioMode = SAI_AUDIOCTRL_MODE_SLAVE_TX;                
    sai_init_t.Syncin = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_init_t.Syncout = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
    SAI_Init(SAI0_S0_CFG_B, &sai_init_t,&sai_frame_t,&sai_slot_t);
    
    /* SAI0_S0_B start */
    SAI_Config(SAI0_S0_CFG_B,ENABLE);
    /* SAI0_S0_A start */
    SAI_Config(SAI0_S0_CFG_A,ENABLE);

    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  0x00;
    while(state0){}
    memcpy((uint8_t *)SAI0_S0_A_Receive_buffer, (uint8_t *)dst_base_addr, ARR_SIZE );
    /*compare the result*/
    for(uint32_t i = 0;i < ARR_SIZE;i++) {
        if(SAI0_S0_A_Receive_buffer[i] == 0x12) {
            arrvalue = i;
            break;
        }  
    }
    for(uint32_t i = 0;i < (ARR_SIZE-arrvalue);i++) {
        if(SAI0_S0_B_Send_buffer[i] != SAI0_S0_A_Receive_buffer[i+arrvalue]) {
            printf("SAI0_S0_A_Receive_buffer[%d]: 0x%x\r\n",i,SAI0_S0_A_Receive_buffer[i]);
            state0 = 1;
        }
    }

    if (state0) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while(1){}
}
