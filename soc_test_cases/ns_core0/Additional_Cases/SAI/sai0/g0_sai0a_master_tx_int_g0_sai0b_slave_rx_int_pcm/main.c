
#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define SAI0_S0_BASE_A    SAI0_S0_CFG_A_BASE
#define SAI0_S0_BASE_B    SAI0_S0_CFG_B_BASE

#define ARR_SIZE    16
#define FIFO_RDAT    0x14
uint8_t SAI0_S0_A_Send_buffer[ARR_SIZE ] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x08,0x07,0x06,0x05,0x04,0x03,0x02,0x01};
uint8_t SAI0_S0_B_Receive_buffer[ARR_SIZE ] = {0};

uint16_t SAI0_S0_A_send_n = 0,SAI0_S0_B_receive_n = 0;

uint8_t state0 = 1;

void SAI0_SAI0_A_INTR_IRQHandler(void)
{
    /*send over,disable the INT*/
    if(ARR_SIZE <= SAI0_S0_A_send_n) {
        SAI_ITConfig(SAI0_S0_CFG_A,SAI_INTR_ENB_OVRUDRIE_ENABLE,DISABLE);
        SAI_ITConfig(SAI0_S0_CFG_A,SAI_INTR_ENB_FREQIE_ENABLE,DISABLE);
    }
    /*FREQ INT state set,send the data*/
    if (SAI_GetITStatus(SAI0_S0_CFG_A,SAI_MSK_FREQINTMSK) == SET) {
        
        SAI_ClearITStatus(SAI0_S0_CFG_A,SAI_MSK_FREQINTMSK);
    }
}

void SAI0_SAI0_B_INTR_IRQHandler(void)
{
    /*receive over,disable the INT and SAI1 A*/
    if(ARR_SIZE == SAI0_S0_B_receive_n) {
        SAI_ITConfig(SAI0_S0_CFG_B,SAI_INTR_ENB_OVRUDRIE_ENABLE,DISABLE);
        SAI_ITConfig(SAI0_S0_CFG_B,SAI_INTR_ENB_FREQIE_ENABLE,DISABLE);
    }
    /*FREQ INT state set,receive the data*/
    if (SAI_GetITStatus(SAI0_S0_CFG_B,SAI_MSK_FREQINTMSK) == SET) {
        
        SAI0_S0_B_Receive_buffer[SAI0_S0_B_receive_n++] =  REG32(SAI0_S0_BASE_B + FIFO_RDAT);
        SAI_ClearITStatus(SAI0_S0_CFG_B,SAI_MSK_FREQINTMSK);
    }
}

void main(void)
{
    uint8_t  arrvalue = 0;
    uint32_t regValue = 0;
    uint32_t reg;

    #ifdef MISC_HAS_SAI0_HAS_CLK
    sai0_clk_en(ENABLE);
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

    /*SAI1 A interrupt request*/
    ECLIC_Register_IRQ(SAI0_SAI0_A_INTR_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                     ECLIC_LEVEL_TRIGGER, 3, 3,
                                     SAI0_SAI0_A_INTR_IRQHandler);
    /*SAI2 A interrupt request*/
    ECLIC_Register_IRQ(SAI0_SAI0_B_INTR_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                     ECLIC_LEVEL_TRIGGER, 1, 1,
                                     SAI0_SAI0_B_INTR_IRQHandler);

    SAI_InitTypeDef sai_init_t = {0};
    SAI_FrameInitTypeDef sai_frame_t = {0};
    SAI_SlotInitTypeDef sai_slot_t = {0};
   
    sai_init_t.Synchro = SAI_AUDIOCTRL_SYNCEN_ASYNCH;
    sai_init_t.ClockPolarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;
    sai_init_t.PortNum = SAI_AUDIOCTRL_PORTN_ALL_PORT_ENABLE;
    sai_init_t.SAIProtocol = SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL;
    sai_init_t.MonoStereoMode = SAI_AUDIOCTRL_MONO_DISABLE;
    sai_init_t.FirstBit = SAI_GEN_CFG0_LSBFIRST_ENABLE;
    sai_init_t.ClockStrobingEdge = SAI_GEN_CFG0_CKSTR_ENABLE;
    sai_init_t.TriState = SAI_GEN_CFG0_TRIS_DISABLE;
    sai_init_t.PdmData = SAI_AUDIOCTRL_REST_OF_FRL(0);
    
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
    sai_slot_t.Frl_Gt = (SAI_GEN_CFG1_FRL_GT_VAL(0));
    sai_init_t.AudioMode = SAI_AUDIOCTRL_MODE_MASTER_TX; 

    sai_init_t.Syncin = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;                    
    sai_init_t.Syncout = SAI_AUDIOCTRL_SYNCOUT_ENABLE;
    sai_slot_t.RestoreSize = SAI_FIFOCTRL_FTH_SIZE_8;
    /*SAI1 A reg init*/
    SAI_Init(SAI0_S0_CFG_A, &sai_init_t,&sai_frame_t,&sai_slot_t);
    /*SAI2 A reg init*/
    sai_init_t.AudioMode = SAI_AUDIOCTRL_MODE_SLAVE_RX;                
    sai_init_t.Syncin = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_init_t.Syncout = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
	sai_slot_t.RestoreSize =  SAI_FIFOCTRL_FTH(0);
	SAI_Init(SAI0_S0_CFG_B, &sai_init_t,&sai_frame_t,&sai_slot_t);

    /* SAI1 A INT enable */
    SAI_ITConfig(SAI0_S0_CFG_A,SAI_INTR_ENB_OVRUDRIE_ENABLE | SAI_INTR_ENB_FREQIE_ENABLE,ENABLE);
    /* SAI2 A INT enable */
    SAI_ITConfig(SAI0_S0_CFG_B,SAI_INTR_ENB_OVRUDRIE_ENABLE | SAI_INTR_ENB_FREQIE_ENABLE,ENABLE);
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    REG32(SAI0_S0_BASE_A + FIFO_RDAT) =  SAI0_S0_A_Send_buffer[SAI0_S0_A_send_n++];
    /* SAI2 A start */
    SAI_Config(SAI0_S0_CFG_B,ENABLE);
    /* SAI1 A start */
    SAI_Config(SAI0_S0_CFG_A,ENABLE);
    /*SAI2 A send ARR_SIZE number data*/
    while(SAI0_S0_B_receive_n < ARR_SIZE) {}
    /*SAI1 A receive ARR_SIZE number data*/
    while(SAI0_S0_A_send_n < ARR_SIZE) {}
    /*compare the result*/
    for(uint32_t i = 0;i < ARR_SIZE;i++) {
        if(SAI0_S0_B_Receive_buffer[i] == 0x12) {
            arrvalue = i;
            break;
        }  
    }
    for(uint32_t i = 0;i < ARR_SIZE-arrvalue;i++) {
        if(SAI0_S0_A_Send_buffer[i] != SAI0_S0_B_Receive_buffer[i+arrvalue]) {
            printf("SAI0_S0_B_Receive_buffer[%d]: 0x%x\r\n",i,SAI0_S0_B_Receive_buffer[i]);
            state0 = 0;
        }
    }
    
    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    
    while(1){}
}
