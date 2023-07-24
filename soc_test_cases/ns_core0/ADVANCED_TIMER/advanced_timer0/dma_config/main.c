/**
  * Copyright (c) 2019 Nuclei Limited. All rights reserved.
  *
  * SPDX-License-Identifier: Apache-2.0
  *
  * Licensed under the Apache License, Version 2.0 (the License); you may
  * not use this file except in compliance with the License.
  * You may obtain a copy of the License at
  *
  * www.apache.org/licenses/LICENSE-2.0
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an AS IS BASIS, WITHOUT
  * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  */

#include <stdio.h>
#include "ns_libopt.h"
#include "ns_sdk_hal.h"

#define ADVANCED_TIMER0_CH0CV_ADDR       (ADVANCED_TIMER0_BASE + 0x34)
#define TRANSFER_NUM            (3)
uint32_t buffer[TRANSFER_NUM] = {250, 500, 750};
#define DMA_PA_MODE_Continuous  (0x40)

/**
  * \brief configure the DMA peripheral
  */

void DMA_Config(void)
{
    UDMA_PAM2MTypeDef UDMA_PAM2MStruct;
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = (addr_xlen)ADVANCED_TIMER0_CH0CV_ADDR;
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = (addr_xlen)buffer;
    UDMA_PAM2MStruct.UDMA_BufferSize = sizeof(buffer);
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_32BIT;
    UDMA_PAM2MStruct.UDMA_Mode = DMA_PA_MODE_Continuous;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_ADVANCED_TIMER0_UEV;
    UDMA_PAM2M_Init(ADVANCED_TIMER0_UEV_DMA_CH, &UDMA_PAM2MStruct);

}

/**
  * \brief configure the TIMER peripheral
  */
void TIMER_Config(void)
{
    /* ADVANCED_TIMER0 DMA Transfer example -------------------------------------------------
    ADVANCED_TIMER0CLK = 8 MHz, Prescaler = 8
    ADVANCED_TIMER0 counter clock = systemcoreclock/8 = 1MHz.

    the objective is to configure ADVANCED_TIMER0 channel 1 to generate PWM
    signal with a frequency equal to 1KHz and a variable duty cycle(25%, 50%, 75%) that
    is changed by the DMA after a specific number of update DMA request.

    the number of this repetitive requests is defined by the ADVANCED_TIMER0 repetition counter,
    each 2 update requests, the ADVANCED_TIMER0 Channel 0 duty cycle changes to the next new
    value defined by the buffer .
    -----------------------------------------------------------------------------*/
    TIMER_Output_TypeDef timer_ocinitpara;
    TIMER_Init_TypeDef timer_initpara;

    /* initialize TIMER init parameter struct */
    Timer_StructParaInit(&timer_initpara);
    /* ADVANCED_TIMER0 configuration */
    #ifdef CFG_SIMULATION
    timer_initpara.prescaler = 0;
    #else
    timer_initpara.prescaler = 8 - 1;
    #endif
    timer_initpara.alignedmode = ADV_TIMER_TIM_CR1_CMS_EDGE_ALIGNED;
    timer_initpara.counterdirection = ADV_TIMER_TIM_CR1_DIR_DISABLED;
    timer_initpara.period = 1000;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD1;
    timer_initpara.repetitioncounter = 1;
    Timer_Init(ADVANCED_TIMER0, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    Timer_ChannelOutputStructParaInit(&timer_ocinitpara);
    /* CH0 configuration in PWM1 mode */
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC1E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC1NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC1NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS1_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS1N_DISABLE;
    Timer_ChannelOutputConfig(ADVANCED_TIMER0, TIMER_CH_1, &timer_ocinitpara);

    Timer_ChannelOutputPulseValueConfig(ADVANCED_TIMER0, TIMER_CH_1, buffer[0]);
    Timer_ChannelOutputModeConfig(ADVANCED_TIMER0, TIMER_CH_1,  ADV_TIMER_TIM_CCMR1_OC1M_PWM1);
    Timer_ChannelOutputShadowConfig(ADVANCED_TIMER0, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1PE_DISABLE);

    /* ADVANCED_TIMER0 primary output enable */
    Timer_PrimaryOutputConfig(ADVANCED_TIMER0, ENABLE);
    /* ADVANCED_TIMER0 update DMA request enable */
    Timer_DmaEnable(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_UDE_ENABLE);

    /* auto-reload preload enable */
    Timer_AutoReloadShadowEnable(ADVANCED_TIMER0);

    /* ADVANCED_TIMER0 counter enable */
    Timer_Enable(ADVANCED_TIMER0);

}

void iomux_config(void)
{
    iomux_ls_iof_oval_cfg(IOMUX_BASE,ADVANCED_TIMER0_TIM_CH1_IOF_OVAL,ADVANCED_TIMER0_TIM_CH1_PAD_SEL,ADVANCED_TIMER0_TIM_CH1_HS_SEL,0,0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,ADVANCED_TIMER0_TIM_CH2_IOF_OVAL,ADVANCED_TIMER0_TIM_CH2_PAD_SEL,ADVANCED_TIMER0_TIM_CH2_HS_SEL,0,0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,ADVANCED_TIMER0_TIM_CH3_IOF_OVAL,ADVANCED_TIMER0_TIM_CH3_PAD_SEL,ADVANCED_TIMER0_TIM_CH3_HS_SEL,0,0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,ADVANCED_TIMER0_TIM_CH4_IOF_OVAL,ADVANCED_TIMER0_TIM_CH4_PAD_SEL,ADVANCED_TIMER0_TIM_CH4_HS_SEL,0,0);
}

/**
  * \brief main
  *
  * \return int
  */
int main(void)
{
    #ifdef MISC_HAS_ADVANCED_TIMER0_HAS_CLK
    advanced_timer0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_UDMA_ST_HAS_CLK
    udma_st_set_rst(DISABLE);
    udma_st_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_ADVANCED_TIMER0_RST
    advanced_timer0_set_rst(DISABLE);
    advanced_timer0_set_rst(ENABLE);
    #endif

    iomux_config();

    DMA_Config();
    TIMER_Config();
    delay_1ms(30);

    simulation_check();

    while(1) {}
}
