
#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define SAI0_S0_S0_BASE_A    SAI0_S0_S0_CFG_A_BASE
#define SAI0_S1_BASE_A    SAI0_S1_CFG_A_BASE

#define ARR_SIZE    32

uint8_t SAI0_S1_A_Send_buffer[ARR_SIZE] = {0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21,
                                                0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21,
                                                0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21,
                                                0x12,0x34,0x56,0x78,0x87,0x65,0x43,0x21};
uint8_t SAI0_S0_A_Receive_buffer[ARR_SIZE] = {0};

uint8_t state0 = 1;
uint8_t mute = 1;

void udma_config(void)
{
    UDMA_PAM2MTypeDef UDMA_PAM2MStruct={0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = (uint8_t)(SAI0_S1BASE_A + FIFO_RDAT);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = (uint8_t)(SAI0_S1A_Send_buffer);
    UDMA_PAM2MStruct.UDMA_BufferSize = 32;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_SAI0_S1TX_DMA_A;

    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = 0;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = 0;
    
    UDMA_PAM2M_Init(SAI0_S1TX_DMA_A_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct2={0};
    UDMA_PAM2MStruct2.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct2.UDMA_DstBaseAddr = (uint8_t)(SAI0_S0_A_Receive_buffer);
    UDMA_PAM2MStruct2.UDMA_SrcBaseAddr = (uint8_t)(SAI0_S0_BASE_A + FIFO_RDAT);
    UDMA_PAM2MStruct2.UDMA_BufferSize = 32;
    UDMA_PAM2MStruct2.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct2.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct2.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct2.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct2.UDMA_PER_SEL = UDMA_SEL_SAI0_S0_RX_DMA_A;

    UDMA_PAM2MStruct2.UDMA_SrcBaseAddr_H = 0x0;
    UDMA_PAM2MStruct2.UDMA_DstBaseAddr_H = 0x0;

    UDMA_PAM2M_Init(SAI0_S0_RX_DMA_A_DMA_CH, &UDMA_PAM2MStruct2);
}

void SAI0_S0_A_IRQHandler(void)
{
    /*FREQ INT state set,receive the data*/
    if (SAI_GetITStatus(SAI0_S0_CFG_A,SAI_MUTEDET_ENABLE) == SET) {
        mute = 0;
        SAI_ITConfig(SAI0_S0_CFG_A,SAI_MUTEDET_ENABLE,DISABLE);
        SAI_Config(SAI0_S0_CFG_A,DISABLE);
    }
}

int main(void)
{
    #ifdef MISC_HAS_SAI0_S0_HAS_CLK
    sai0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA_ST_HAS_CLK
    udma_st_clk_en(ENABLE);
    udma_st_set_rst(DISABLE);
    udma_st_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_SAI0_S0_RST
    sai0_set_rst(DISABLE);
    sai0_set_rst(ENABLE);
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    /*interrupt enable*/
    __enable_irq();

    /*SAI udma config*/
    udma_config();

    /*SAI1 A interrupt request*/
    ECLIC_Register_IRQ(SAI0_S0_INTR_A_O_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                     ECLIC_LEVEL_TRIGGER, 1, 1,
                                     SAI0_S0_A_IRQHandler);

    SAI_InitTypeDef sai_init_t = {0};
    SAI_FrameInitTypeDef sai_frame_t = {0};
    SAI_SlotInitTypeDef sai_slot_t = {0};
    sai_init_t.AudioMode = SAI_AUDIOCTRL_MODE_MASTER_RX;               
    sai_init_t.Synchro = SAI_EXT_SYNCHRONOUS;
    sai_init_t.ClockPolarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;
    sai_init_t.PortNum = SAI_AUDIOCTRL_PORTN_ALL_PORT_ENABLE;
    sai_init_t.SAIProtocol = SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL;
    sai_init_t.MonoStereoMode = SAI_AUDIOCTRL_MONO_DISABLE;
    sai_init_t.FirstBit = SAI_GEN_CFG0_LSBFIRST_ENABLE;
    sai_init_t.ClockStrobingEdge = SAI_GEN_CFG0_CKSTR_ENABLE;
    sai_init_t.TriState = SAI_GEN_CFG0_TRIS_DISABLE;
    sai_init_t.Syncin = SAI_AUDIOCTRL_SYNCIN_1;
    sai_init_t.Syncout = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
    sai_init_t.Mutecnt = SAI_CFG0_MUTECNT(5);
    sai_init_t.MuteEn = SAI_MUTE_ENABLE;

    sai_frame_t.FrameLength = SAI_GEN_CFG0_FRL(15);             
    sai_frame_t.ActiveFrameLength = SAI_GEN_CFG0_FSALL(7);      
    sai_frame_t.FSDefinition = SAI_GEN_CFG0_FSDEF_ENABLE;
    sai_frame_t.FSPolarity = SAI_GEN_CFG0_FSPOL_DISABLE;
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
    sai_init_t.Syncout = SAI_AUDIOCTRL_SYNCOUT_ENABLE;
    SAI_Init(SAI0_S1CFG_A, &sai_init_t,&sai_frame_t,&sai_slot_t);

    /* SAI1 A  MUTE INT enable */
    SAI_ITConfig(SAI0_S0_CFG_A,SAI_MUTEDET_ENABLE);

    /* SAI1 A start */
    SAI_Config(SAI0_S0_CFG_A,ENABLE);
    /* SAI2 A start */
    SAI_Config(SAI0_S1CFG_A,ENABLE);

    while(mute);
    /*compare the result*/
    for(uint32_t i = 0;i < ARR_SIZE;i++) {
        if(SAI0_S1A_Send_buffer[i] != SAI0_S0_A_Receive_buffer[i]) {
            printf("SAI0_S0_A_Receive_buffer[%d]: 0x%x\r\n",i,SAI0_S0_A_Receive_buffer[i]);
            state0 = 0;
        }
    }

    #ifdef CFG_SIMULATION
    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    #endif

    return 0;
}
