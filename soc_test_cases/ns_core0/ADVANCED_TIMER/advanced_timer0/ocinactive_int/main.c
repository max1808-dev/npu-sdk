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

/**
  * \brief This function handles ADVANCED_TIMER0 interrupt request.
  */
void ADVANCED_TIMER0_IRQHandler(void)
{
    if (SET == Timer_InterruptFlagGet(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC1IE_ENABLE)) {
        /* clear channel 0 interrupt bit */
        Timer_InterruptFlagClear(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC1IE_ENABLE);
        #ifndef CFG_SIMULATION
        printf("ch1 irq\n");
        #endif
    } else if (SET == Timer_InterruptFlagGet(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC2IE_ENABLE)) {
        /* clear channel 1 interrupt bit */
        Timer_InterruptFlagClear(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC2IE_ENABLE);
        #ifndef CFG_SIMULATION
        printf("ch2 irq\n");
        #endif
    } else if (SET == Timer_InterruptFlagGet(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC3IE_ENABLE)) {
        /* clear channel 1 interrupt bit */
        Timer_InterruptFlagClear(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC3IE_ENABLE);
        #ifndef CFG_SIMULATION
        printf("ch3 irq\n");
        #endif
    } else if (SET == Timer_InterruptFlagGet(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC4IE_ENABLE)) {
        /* clear channel 1 interrupt bit */
        Timer_InterruptFlagClear(ADVANCED_TIMER0, ADV_TIMER_TIM_DIER_CC4IE_ENABLE);
        #ifndef CFG_SIMULATION
        printf("ch4 irq\n");
        #endif
    }
}

/**
  * \brief configure the TIMER peripheral
  */
void TIMER_Config(void)
{
    /* ---------------------------------------------------------------
    ADVANCED_TIMER0 Configuration:
    ADVANCED_TIMER0CLK = SystemCoreClock / 800 = 10K,
    And generate 3 signals with 3 different delays:
    ADVANCED_TIMER0_CH0 delay = 4000/10000  = 0.4s
    ADVANCED_TIMER0_CH1 delay = 8000/10000  = 0.8s
    ADVANCED_TIMER0_CH2 delay = 12000/10000 = 1.2s
    --------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara;
    TIMER_Init_TypeDef timer_initpara;

    /* initialize TIMER init parameter struct */
    Timer_StructParaInit(&timer_initpara);
    /* ADVANCED_TIMER0 configuration */
    #ifdef CFG_SIMULATION
    timer_initpara.prescaler = 0;
    #else
    timer_initpara.prescaler = 800 - 1;
    #endif
    timer_initpara.alignedmode = ADV_TIMER_TIM_CR1_CMS_EDGE_ALIGNED;
    timer_initpara.counterdirection = ADV_TIMER_TIM_CR1_DIR_DISABLED;
    timer_initpara.period = 65535;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD1;
    timer_initpara.repetitioncounter = 0;
    Timer_Init(ADVANCED_TIMER0, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    Timer_ChannelOutputStructParaInit(&timer_ocinitpara);
    /* CH0,CH1 and CH2 configuration in OC active mode */
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC1E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC1NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC1NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS1_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS1N_DISABLE;

    Timer_ChannelOutputConfig(ADVANCED_TIMER0, TIMER_CH_1, &timer_ocinitpara);
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC2E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC2NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC2P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC2NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS2_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS2N_DISABLE;
    Timer_ChannelOutputConfig(ADVANCED_TIMER0, TIMER_CH_2, &timer_ocinitpara);
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC3E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC3NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC3P_HIGH;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC3NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS3_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS3N_DISABLE;
    Timer_ChannelOutputConfig(ADVANCED_TIMER0, TIMER_CH_3, &timer_ocinitpara);

    /* CH0 configuration in OC active mode */
    Timer_ChannelOutputPulseValueConfig(ADVANCED_TIMER0,TIMER_CH_1,4000);
    Timer_ChannelOutputModeConfig(ADVANCED_TIMER0, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1M_SET_ACTIVE);
    Timer_ChannelOutputShadowConfig(ADVANCED_TIMER0, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1PE_DISABLE);

    /* CH1 configuration in OC active mode */
    Timer_ChannelOutputPulseValueConfig(ADVANCED_TIMER0,TIMER_CH_2,8000);
    Timer_ChannelOutputModeConfig(ADVANCED_TIMER0, TIMER_CH_2, ADV_TIMER_TIM_CCMR1_OC2M_SET_ACTIVE);
    Timer_ChannelOutputShadowConfig(ADVANCED_TIMER0, TIMER_CH_2, ADV_TIMER_TIM_CCMR1_OC2PE_DISABLE);

    /* CH2 configuration in OC active mode */
    Timer_ChannelOutputPulseValueConfig(ADVANCED_TIMER0,TIMER_CH_3,12000);
    Timer_ChannelOutputModeConfig(ADVANCED_TIMER0, TIMER_CH_3, ADV_TIMER_TIM_CCMR2_OC3M_SET_ACTIVE);
    Timer_ChannelOutputShadowConfig(ADVANCED_TIMER0, TIMER_CH_3, ADV_TIMER_TIM_CCMR2_OC3PE_DISABLE);
    Timer_InterruptEnable(ADVANCED_TIMER0, (ADV_TIMER_TIM_DIER_CC1IE | ADV_TIMER_TIM_DIER_CC2IE | ADV_TIMER_TIM_DIER_CC3IE));
    /* ADVANCED_TIMER0 primary output enable */
    Timer_PrimaryOutputConfig(ADVANCED_TIMER0, ENABLE);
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
    #ifdef MISC_HAS_ADVANCED_TIMER0_RST
    advanced_timer0_set_rst(DISABLE);
    advanced_timer0_set_rst(ENABLE);
    #endif

    iomux_config();

    /* Global interrupt enable*/
    __enable_irq();
    ECLIC_Register_IRQ(ADVANCED_TIMER0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    ADVANCED_TIMER0_IRQHandler);
    TIMER_Config();
    delay_1ms(27);

    simulation_check();

    while(1) {}
}
