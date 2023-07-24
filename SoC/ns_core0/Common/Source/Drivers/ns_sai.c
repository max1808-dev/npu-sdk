/*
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
#include "ns.h"
#include "ns_sai.h"
#include "ns_conf.h"

/*!
 * \file     ns_sai.c
 * \brief    This file contains all the functions prototypes for the SAI firmware
  */

/**
  * \brief  Initializes the SAIx peripheral according to the specified
  *         parameters in the SAI_InitStruct.
  * \param  SAIx: Select the SAI or the SAI peripheral.
  *         This parameter can be one of the following values:
  *         SAI0, SAI1.
  * \param  SAI_InitStruct: pointer to a SAI_InitTypeDef structure
  *         that contains the configuration information for the specified SAI periphera.
  * \param  SAI_FrameInitStruct: pointer to a SAI_FrameInitTypeDef structure
  *         that contains the configuration information for the SAI frame.
  * \param  SAI_SlotInitStruct: pointer to a SAI_SlotInitTypeDef structure
  *         that contains the configuration information for the SAI slot.
  */
void SAI_Init(SAI_TypeDef *SAIx,SAI_InitTypeDef *SAI_InitStruct,SAI_FrameInitTypeDef *SAI_FrameInitStruct,SAI_SlotInitTypeDef *SAI_SlotInitStruct)
{
    uint32_t reg = 0;
    
    /*Configure SAIx AUDIOCTRL*/
    reg = SAIx->AUDIOCTRL;   
    reg &= ~(SAI_AUDIOCTRL_CKPOL | SAI_AUDIOCTRL_PORTN_MASK | SAI_AUDIOCTRL_PRTCFG_MASK | SAI_AUDIOCTRL_MODE_MASK 
            | SAI_AUDIOCTRL_SYNCEN_MASK | SAI_AUDIOCTRL_SYNCIN_MASK | SAI_AUDIOCTRL_SYNCOUT |SAI_AUDIOCTRL_REST_OF_FRL_MASK);
    reg |= (uint32_t) (SAI_InitStruct->AudioMode | SAI_InitStruct->Synchro | SAI_InitStruct->ClockPolarity | SAI_InitStruct->PortNum 
            | SAI_InitStruct->SAIProtocol | SAI_InitStruct->Syncin | SAI_InitStruct->Syncout | SAI_InitStruct->RestOfFrl);
    SAIx->AUDIOCTRL = reg;

    /*Configure SAIx GEN_CFG0*/
    reg = SAIx->GEN_CFG0; 
    reg &= ~(SAI_GEN_CFG0_LSBFIRST | SAI_GEN_CFG0_CKSTR | SAI_GEN_CFG0_TRIS| SAI_GEN_CFG0_MUTECNT_MASK | SAI_GEN_CFG0_MUTE);
    reg |= (uint32_t) (SAI_InitStruct->FirstBit | SAI_InitStruct->ClockStrobingEdge | SAI_InitStruct->TriState| SAI_InitStruct->Mutecnt | SAI_InitStruct->MuteEn);
    SAIx->GEN_CFG0 = reg;

    reg = SAIx->GEN_CFG0; 
    reg &= ~(SAI_GEN_CFG0_FSOFF | SAI_GEN_CFG0_FSPOL | SAI_GEN_CFG0_FSDEF | SAI_GEN_CFG0_FSALL_MASK | SAI_GEN_CFG0_FRL_MASK);
    reg |= (uint32_t) (SAI_FrameInitStruct->FrameLength | SAI_FrameInitStruct->ActiveFrameLength |SAI_FrameInitStruct->FSDefinition | SAI_FrameInitStruct->FSPolarity | SAI_FrameInitStruct->FSOffset);
    SAIx->GEN_CFG0 = reg;  

    /*Configure SAIx GEN_CFG1*/
    reg = SAIx->GEN_CFG1; 
    reg &= ~(SAI_GEN_CFG1_SLOTEN_MASK | SAI_GEN_CFG1_SLOTSZ_MASK | SAI_GEN_CFG1_NBSLOT_MASK | SAI_GEN_CFG1_FBOFF_MASK | SAI_GEN_CFG1_DS_MASK | SAI_GEN_CFG1_FRL_GT);
    reg |= (uint32_t) (SAI_SlotInitStruct->FirstBitOffset | SAI_SlotInitStruct->SlotSize | SAI_SlotInitStruct->SlotNumber | SAI_SlotInitStruct->Frl_Gt | SAI_SlotInitStruct->SlotActive | SAI_SlotInitStruct->DataSize);
    SAIx->GEN_CFG1 = reg; 

    /*Configure SAIx FIFOCTRL*/
    reg = SAIx->FIFOCTRL;
    reg &= ~(SAI_FIFOCTRL_FTH_MASK | SAI_FIFOCTRL_DMAEN);
    reg |= (uint32_t) (SAI_SlotInitStruct->RestoreSize | SAI_SlotInitStruct->DmaState);
    SAIx->FIFOCTRL = reg;
}

/**
  * \brief  Initializes the SAIx peripheral Clock according to the
  *         vspecified parameters in the SAI_ClockInitStruct.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  SAI_ClockInitStruct: pointer to a SAI_ClockInitTypeDef
  *         structure that contains the configuration information for the specified
  *         SAI peripheral.
  */
void SAI_ClockInit(SAI_TypeDef *SAIx,SAI_ClockInitTypeDef *SAI_ClockInitStruct)
{
    uint32_t reg = 0;

    /*Configure SAIx CKCFG*/
    reg = SAIx->CKCFG; 
    reg &= ~(SAI_CKCFG_OSR | SAI_CKCFG_NOMCK | SAI_CKCFG_MCKDIV_MASK );
    reg |= (uint32_t) (SAI_ClockInitStruct->OverSamplingRatio | SAI_ClockInitStruct->NoDivider | SAI_ClockInitStruct->Mckdiv );
    SAIx->CKCFG = reg;
}

/**
  * \brief  Enables or disables the SAI clock update.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  Status: Status of the Clock gen update.
  *                 This parameter can be: ENABLE or DISABLE.
  */
void SAI_ClockConfig(SAI_TypeDef *SAIx, ControlStatus Status)
{
    
}

/**
  * \brief  Enables or disables the SAI clock update.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  Status: Status of the Clock gen update.
  *                 This parameter can be: ENABLE or DISABLE.
  */
void SAI_Config(SAI_TypeDef *SAIx, ControlStatus Status)
{
    if (Status) {
        SAIx->AUDIOCTRL |= SAI_AUDIOCTRL_SAIEN_ENABLE;
    } else {
        SAIx->AUDIOCTRL &= SAI_AUDIOCTRL_SAIEN_ENABLE;
    }
}

/**
  * \brief  Enables or disables the specified SAI interrupts.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  SAI_IE: specifies the SAI interrupt sources to be enabled or disabled.
  *     \arg SAI_INTR_ENB_OVRUDRIE_ENABLE
  *     \arg SAI_MUTEDET_ENABLE
  *     \arg SAI_WCKCFG_ENABLE
  *     \arg SAI_AFSDET_ENABLE
  *     \arg SAI_LFSDET_ENABLE
  *     \arg SAI_INTR_ENB_FREQIE_ENABLE
  * \param  Status: Status of the specified SAIx interrupts.
  *                 This parameter can be: ENABLE or DISABLE.
  */
void SAI_ITConfig(SAI_TypeDef *SAIx, uint32_t SAI_IE, ControlStatus Status)
{
    if (Status) {
        SAIx->INTR_ENB |= (SAI_IE);
    } else {
        SAIx->INTR_ENB &= ~(SAI_IE);
    }   
}

/**
  * \brief  Checks whether the specified SAI interrupt has occurred or not.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  SAI_IT: specifies the SAI interrupt source to check.
  *     \arg SAI_MSK_OVERRUN
  *     \arg SAI_MSK_UNDERRUN
  *     \arg SAI_MSK_MUTEDETINTMSK
  *     \arg SAI_MSK_WCKCFGINTMSK
  *     \arg SAI_MSK_AFSDETINTMSK
  *     \arg SAI_MSK_LFSDETINTMSK
  *     \arg SAI_MSK_FREQINTMSK
  * \retval SET: the specified SAI interrupt is SET.
  * \retval RESET: the specified SAI interrupt is RESET.
  */
FlagStatus SAI_GetITStatus(SAI_TypeDef *SAIx, uint32_t SAI_IT)
{
    if (SAIx->MSK & SAI_IT) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * \brief  Checks whether the specified SAI flag is set or not.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  SAI_FLAG: specifies the SAI flag to check.
  *     \arg SAI_INT_STATUS_OVERRUN
  *     \arg SAI_INT_STATUS_UNDERRUN
  *     \arg SAI_INT_STATUS_MUTEDET
  *     \arg SAI_INT_STATUS_WCKCFG
  *     \arg SAI_INT_STATUS_AFSDET
  *     \arg SAI_INT_STATUS_LFSDET
  *     \arg SAI_INT_STATUS_FREQ
  *     \arg SAI_FLVL_EMPTY
  *     \arg SAI_FLVL_UNDER_1QF
  *     \arg SAI_FLVL_OVER_1QF_UNDER_HF
  *     \arg SAI_FLVL_OVER_HF_UNDER_3QF
  *     \arg SAI_FLVL_OVER_3QF_UNDER_FULL
  *     \arg SAI_FLVL_FULL
  * \retval SET: the specified SAI flag is SET.
  * \retval RESET: the specified SAI flag is RESET.
  */
FlagStatus SAI_GetFlag(SAI_TypeDef *SAIx, uint32_t SAI_FLAG)
{
    if (SAIx->INT_STATUS & SAI_FLAG) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * \brief  Clears the specified SAI interrupt source.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  SAI_CLR: specifies the SAI interrupt source to clear.
  *     \arg SAI_CLR_COVRUDR
  *     \arg SAI_CLR_CWCKCFG
  *     \arg SAI_CLR_CAFSDET
  *     \arg SAI_CLR_CLFSDET
  */
void SAI_ClearITStatus(SAI_TypeDef *SAIx, uint32_t SAI_CLR)
{
    SAIx->INT_CLR |= SAI_CLR;
}

/**
  * \brief  Transmits single data through the SAIx peripheral.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \param  Data: the data to transmit.
  */
void SAI_SendData(SAI_TypeDef *SAIx, uint32_t Data)
{
    while ((SAIx->INT_STATUS & SAI_INT_STATUS_FREQ) != SAI_INT_STATUS_FREQ);
    SAIx->FIFO_RDAT = Data & 0xFFFFFFFF;
}

/**
  * \brief  Returns the most recent received data by the SAIx peripheral.
  * \param  SAIx: where x can be 0, 1 to select the SAI peripheral.
  * \return the received data.
  */
uint32_t SAI_ReceiveData(SAI_TypeDef *SAIx)
{
    while ((SAIx->INT_STATUS & SAI_INT_STATUS_FREQ) != SAI_INT_STATUS_FREQ);
    return (uint32_t)((SAIx->FIFO_RDAT) & 0xFFFFFFFF);
}
