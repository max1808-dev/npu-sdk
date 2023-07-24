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
  * \brief configure the TIMER peripheral
  */
void TIMER_Config(void)
{
    /* TIMER with an external trigger -------------------------------------
    ADVANCED_TIMER0 is configured as slave timer for an external trigger connected
    to ADVANCED_TIMER0 CI1 pin :
    - The ADVANCED_TIMER0 CI0FE0 is used as trigger input
    - rising edge is used to start the ADVANCED_TIMER0: event mode.
    - ADVANCED_TIMER0 CH3 is used PWM Mode 0.
    the starts of the ADVANCED_TIMER0 counter are controlled by the
    external trigger.
    -------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara;
    TIMER_Init_TypeDef timer_initpara;
    TIMER_Input_TypeDef timer_icinitpara;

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
    timer_initpara.repetitioncounter = 0;
    Timer_Init(ADVANCED_TIMER0, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    Timer_ChannelOutputStructParaInit(&timer_ocinitpara);
     /* CH2 configuration in OC PWM0 mode */
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC3P_HIGH;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC3NP_HIGH;
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC3E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC3NE_DISABLE;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS3_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS3N_DISABLE;
    Timer_ChannelOutputConfig(ADVANCED_TIMER0, TIMER_CH_3, &timer_ocinitpara);
    Timer_ChannelOutputPulseValueConfig(ADVANCED_TIMER0, TIMER_CH_3, 500);
    Timer_ChannelOutputModeConfig(ADVANCED_TIMER0, TIMER_CH_3,  ADV_TIMER_TIM_CCMR2_OC3M_PWM1);
    Timer_ChannelOutputShadowConfig(ADVANCED_TIMER0, TIMER_CH_3, ADV_TIMER_TIM_CCMR2_OC3PE_DISABLE);

    /* initialize TIMER channel input parameter struct */
    Timer_ChannelInputStructParaInit(&timer_icinitpara);
    /* ADVANCED_TIMER0 CH0 input capture configuration */
    timer_icinitpara.icpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_icinitpara.icselection = ADV_TIMER_TIM_CCMR1_CC1S_OUTPUT;
    timer_icinitpara.icprescaler = ADV_TIMER_TIM_CCMR1_1_IC1PSC_NO_PRESCALER;
    timer_icinitpara.icfilter = ADV_TIMER_TIM_CCMR1_1_IC1F_FL1_N2;
    Timer_InputCaptureConfig(ADVANCED_TIMER0, TIMER_CH_1, &timer_icinitpara);
    /* ADVANCED_TIMER0 primary output enable */
    Timer_PrimaryOutputConfig(ADVANCED_TIMER0, ENABLE);
    /* slave mode selection: ADVANCED_TIMER0 */
    /* ADVANCED_TIMER0 input trigger: external trigger connected to CI0 */
    Timer_InputTriggerSourceSelect(ADVANCED_TIMER0, ADV_TIMER_TIM_SMCR_TS_TI1FP1);
    Timer_SlaveModeSelect(ADVANCED_TIMER0, ADV_TIMER_TIM_SMCR_SMS_TRIGGER);

    /* auto-reload preload enable */
    Timer_AutoReloadShadowEnable(ADVANCED_TIMER0);

}

void iomux_config(void)
{
    iomux_ls_iof_ival_cfg(IOMUX_BASE,ADVANCED_TIMER0_TIM_CH1_IOF_IVAL,ADVANCED_TIMER0_TIM_CH1_PAD_SEL,ADVANCED_TIMER0_TIM_CH1_HS_SEL,0,0);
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

    TIMER_Config();
    delay_1ms(15);

    simulation_check();

    while(1) {}
}
