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
    /* -----------------------------------------------------------------------
    ADVANCED_TIMER0 configuration:
    generate 1 complementary PWM signal.
    ADVANCED_TIMER0CLK is fixed to systemcoreclock 8MHz, the ADVANCED_TIMER0 prescaler is equal to 8 so the
    ADVANCED_TIMER0 counter clock used is 1MHz.
    the duty cycle is computed as the following description:
    the channel 0 duty cycle is set to 30% so channel 0N is set to 70%.

    insert a dead time equal to ((32 + 31) * 16 * 4) / systemcoreclock = 504us
    configure the break feature, active at high level, and using the automatic
    output enable feature.
    use the locking parameters level1.
    ----------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara;
    TIMER_Init_TypeDef timer_initpara;
    TIMER_Break_TypeDef timer_breakpara;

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
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD4;
    timer_initpara.repetitioncounter = 0;
    Timer_Init(ADVANCED_TIMER0, &timer_initpara);
    Timer_CKDIV(ADVANCED_TIMER0, ADV_TIMER_TIM_CR1_CKD_CKD2);

    /* initialize TIMER channel output parameter struct */
    Timer_ChannelOutputStructParaInit(&timer_ocinitpara);
    /* CH0/CH0N configuration in PWM mode0 */
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC1E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC1NE_ENABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC1NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS1_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS1N_DISABLE;

    Timer_ChannelOutputConfig(ADVANCED_TIMER0, TIMER_CH_1, &timer_ocinitpara);
    Timer_ChannelOutputPulseValueConfig(ADVANCED_TIMER0, TIMER_CH_1, 300);
    Timer_ChannelOutputModeConfig(ADVANCED_TIMER0, TIMER_CH_1,  ADV_TIMER_TIM_CCMR1_OC1M_PWM1);
    Timer_ChannelOutputShadowConfig(ADVANCED_TIMER0, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1PE_DISABLE);

    /* configure TIMER break function */
    Timer_BreakStructParaInit(&timer_breakpara);
    /* automatic output enable, break, dead time and lock configuration*/
    timer_breakpara.runoffstate = ADV_TIMER_TIM_BDTR_OSSR_ENABLE;
    timer_breakpara.ideloffstate = ADV_TIMER_TIM_BDTR_OSSI_ENABLED ;
    timer_breakpara.deadtime = 0xA4;
    timer_breakpara.breakpolarity = ADV_TIMER_TIM_BDTR_BKP_LOW;
    timer_breakpara.outputautostate = ADV_TIMER_TIM_BDTR_AOE_SOFTWARE_AUTOMATICALLY;
    timer_breakpara.protectmode = ADV_TIMER_TIM_BDTR_LOCK_LOCK_OFF;
    timer_breakpara.breakstate = ADV_TIMER_TIM_BDTR_BKE_DISABLED;
    Timer_BreakConfig(ADVANCED_TIMER0, &timer_breakpara);

    /* ADVANCED_TIMER0 primary output function enable */
    Timer_PrimaryOutputConfig(ADVANCED_TIMER0, ENABLE);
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
    #ifdef MISC_HAS_ADVANCED_TIMER0_RST
    advanced_timer0_set_rst(DISABLE);
    advanced_timer0_set_rst(ENABLE);
    #endif

    iomux_config();

    TIMER_Config();

    delay_1ms(15);

    simulation_check();

    while (1) {}
}
