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
#include "ns_gmc.h"

/*!
 * \file     ns_gmc.c
 * \brief    This file contains all the functions prototypes for the GMC firmware
 */

/**
  * \brief  Initialize GMC Nor SRAM parameter.
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Init the init value struct of the GMC_NoRSRAM
  */
void GMC_NORSRAMInit(GMC_TypeDef *gmcx, GMC_NORSRAM_InitTypeDef* Init)
{
    uint32_t tmpr = 0;

    if (Init->NSBank == GMC_NORSRAM_BANK1) {
        tmpr = gmcx->BCR0;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BCR0_MBKEN | GMC_BCR0_MUXEN | GMC_BCR0_MTYP_MASK |
                             GMC_BCR0_MWID_MASK | GMC_BCR0_FACCEN | GMC_BCR0_BURSTEN |
                             GMC_BCR0_WAITPOL | GMC_BCR0_CPSIZE_MASK | GMC_BCR0_WAITCFG |
                             GMC_BCR0_WREN | GMC_BCR0_WAITEN | GMC_BCR0_EXTMOD  |
                             GMC_BCR0_ASYNCWAIT | GMC_BCR0_CBURSTRW | GMC_BCR0_CCLKEN | 
                             GMC_BCR0_WFDIS | GMC_BCR0_BMAP_MASK | GMC_BCR0_EXTEND_MASK));
    } else if (Init->NSBank == GMC_NORSRAM_BANK2) {
        tmpr = gmcx->BCR1;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BCR1_MBKEN | GMC_BCR1_MUXEN | GMC_BCR1_MTYP_MASK |
                             GMC_BCR1_MWID_MASK | GMC_BCR1_FACCEN | GMC_BCR1_BURSTEN |
                             GMC_BCR1_WAITPOL | GMC_BCR1_CPSIZE_MASK | GMC_BCR1_WAITCFG |
                             GMC_BCR1_WREN | GMC_BCR1_WAITEN | GMC_BCR1_EXTMOD  |
                             GMC_BCR1_ASYNCWAIT | GMC_BCR1_CBURSTRW | GMC_BCR1_CCLKEN | 
                             GMC_BCR1_WFDIS));
    } else if (Init->NSBank == GMC_NORSRAM_BANK3) {
        tmpr = gmcx->BCR2;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BCR2_MBKEN | GMC_BCR2_MUXEN | GMC_BCR2_MTYP_MASK |
                             GMC_BCR2_MWID_MASK | GMC_BCR2_FACCEN | GMC_BCR2_BURSTEN |
                             GMC_BCR2_WAITPOL | GMC_BCR2_CPSIZE_MASK | GMC_BCR2_WAITCFG |
                             GMC_BCR2_WREN | GMC_BCR2_WAITEN | GMC_BCR2_EXTMOD  |
                             GMC_BCR2_ASYNCWAIT | GMC_BCR2_CBURSTRW | GMC_BCR2_CCLKEN | 
                             GMC_BCR2_WFDIS));
    } else if (Init->NSBank == GMC_NORSRAM_BANK4) {
        tmpr = gmcx->BCR3;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BCR3_MBKEN | GMC_BCR3_MUXEN | GMC_BCR3_MTYP_MASK |
                             GMC_BCR3_MWID_MASK | GMC_BCR3_FACCEN | GMC_BCR3_BURSTEN |
                             GMC_BCR3_WAITPOL | GMC_BCR3_CPSIZE_MASK | GMC_BCR3_WAITCFG |
                             GMC_BCR3_WREN | GMC_BCR3_WAITEN | GMC_BCR3_EXTMOD  |
                             GMC_BCR3_ASYNCWAIT | GMC_BCR3_CBURSTRW | GMC_BCR3_CCLKEN | 
                             GMC_BCR3_WFDIS));
    }

    /* Set SRAM/NOR device control parameters */
    tmpr |= (uint32_t)(Init->DataAddressMux    |                    Init->MemoryBKEN           |                    Init->MemoryType           |                    Init->FlashAccess          |                    Init->MemoryDataWidth      |                    Init->BurstAccessMode      |                    Init->WaitSignalPolarity   |                    Init->WaitSignalActive     |                    Init->WriteOperation       |                    Init->WaitSignal           |                    Init->ExtendedMode         |                    Init->AsynchronousWait     |                    Init->WriteBurst           |                    Init->ContinuousClock      |                    Init->PageSize             |                    Init->WriteFifo);   
    
    if (Init->NSBank == GMC_NORSRAM_BANK1) {
        gmcx->BCR0 = tmpr | Init->BMAP | Init->SignalExtend;
    } else if (Init->NSBank == GMC_NORSRAM_BANK2) {
        gmcx->BCR0 = Init->BMAP | Init->SignalExtend;
        gmcx->BCR1 = tmpr;
    } else if (Init->NSBank == GMC_NORSRAM_BANK3) {
        gmcx->BCR0 = Init->BMAP | Init->SignalExtend;
        gmcx->BCR2 = tmpr;
    } else if (Init->NSBank == GMC_NORSRAM_BANK4) {
        gmcx->BCR0 = Init->BMAP | Init->SignalExtend;
        gmcx->BCR3 = tmpr;
    }
}

/**
  * \brief  Initialize GMC Nor SRAM parameter.
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Init the init value struct of the GMC_NoRSRAM
  * \param  Timing the init value struct of the GMC_NORSRAM_Timing
  */
void GMC_NORSRAM_TimingInit(GMC_TypeDef *gmcx, GMC_NORSRAM_InitTypeDef* Init, GMC_NORSRAM_TimingTypeDef *Timing)
{
    uint32_t tmpr = 0;

    if (Init->NSBank == GMC_NORSRAM_BANK1) {
        tmpr = gmcx->BTR0;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BTR0_ADDSET_MASK | GMC_BTR0_ADDHLD_MASK | GMC_BTR0_DATAST_MASK |
                             GMC_BTR0_BUSTURN_MASK | GMC_BTR0_CLKDIV_MASK | GMC_BTR0_DATLAT_MASK | 
                             GMC_BTR0_ACCMOD_MASK | GMC_BTR0_EARLYTIME_MASK));
    } else if (Init->NSBank == GMC_NORSRAM_BANK2) {
        tmpr = gmcx->BTR1;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BTR1_ADDSET_MASK | GMC_BTR1_ADDHLD_MASK | GMC_BTR1_DATAST_MASK |
                             GMC_BTR1_BUSTURN_MASK | GMC_BTR1_CLKDIV_MASK | GMC_BTR1_DATLAT_MASK | 
                             GMC_BTR1_ACCMOD_MASK | GMC_BTR1_EARLYTIME_MASK));
    } else if (Init->NSBank == GMC_NORSRAM_BANK3) {
        tmpr = gmcx->BTR2;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BTR2_ADDSET_MASK | GMC_BTR2_ADDHLD_MASK | GMC_BTR2_DATAST_MASK |
                             GMC_BTR2_BUSTURN_MASK | GMC_BTR2_CLKDIV_MASK | GMC_BTR2_DATLAT_MASK | 
                             GMC_BTR2_ACCMOD_MASK | GMC_BTR2_EARLYTIME_MASK));
    } else if (Init->NSBank == GMC_NORSRAM_BANK4) {
        tmpr = gmcx->BTR3;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BTR3_ADDSET_MASK | GMC_BTR3_ADDHLD_MASK | GMC_BTR3_DATAST_MASK |
                             GMC_BTR3_BUSTURN_MASK | GMC_BTR3_CLKDIV_MASK | GMC_BTR3_DATLAT_MASK | 
                             GMC_BTR3_ACCMOD_MASK | GMC_BTR3_EARLYTIME_MASK));
    }

    /* Initialize according to the value of timing structure */
    tmpr |= (uint32_t)(Timing->AddressSetupTime         |                       Timing->AddressHoldTime          |                       Timing->DataSetupTime            |                       Timing->BusTurnAroundDuration    |                       Timing->CLKDivision              |                       Timing->DataLatency              |                       Timing->AccessMode               |                       Timing->EarlyTime);
    
    /*- assign a avlue to the corresponding register according to the selected bank */
    if (Init->NSBank == GMC_NORSRAM_BANK1) {
        gmcx->BTR0 = tmpr;
    } else if (Init->NSBank == GMC_NORSRAM_BANK2) {
        gmcx->BTR1 = tmpr;
    } else if (Init->NSBank == GMC_NORSRAM_BANK3) {
        gmcx->BTR2 = tmpr;
    } else if (Init->NSBank == GMC_NORSRAM_BANK4) {
        gmcx->BTR3 = tmpr;
    }     
}

/**
  * \brief  Initialize GMC Nor SRAM parameter.
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Init the init value struct of the GMC_NoRSRAM
  * \param  Timing the init value struct of the GMC_NORSRAM_Timing
  * \param  ExtendedMode enable or not extend mode
  */
void GMC_NORSRAM_ExtendedTimingInit(GMC_TypeDef *gmcx, GMC_NORSRAM_InitTypeDef* Init, GMC_NORSRAM_TimingTypeDef *Timing, uint32_t ExtendedMode)
{
    uint32_t tmpr = 0;

    if (Init->NSBank == GMC_NORSRAM_BANK1) {
        tmpr = gmcx->BWTR0;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BWTR0_ADDSET_MASK  | GMC_BWTR0_ADDHLD_MASK | GMC_BWTR0_DATAST_MASK |
                             GMC_BWTR0_BUSTURN_MASK | GMC_BWTR0_ACCMOD_MASK));
    } else if (Init->NSBank == GMC_NORSRAM_BANK2) {
        tmpr = gmcx->BWTR1;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BWTR1_ADDSET_MASK  | GMC_BWTR1_ADDHLD_MASK | GMC_BWTR1_DATAST_MASK |
                             GMC_BWTR1_BUSTURN_MASK | GMC_BWTR1_ACCMOD_MASK));
    } else if (Init->NSBank == GMC_NORSRAM_BANK3) {
        tmpr = gmcx->BWTR2;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BWTR2_ADDSET_MASK  | GMC_BWTR2_ADDHLD_MASK | GMC_BWTR2_DATAST_MASK |
                             GMC_BWTR2_BUSTURN_MASK | GMC_BWTR2_ACCMOD_MASK));
    } else if (Init->NSBank == GMC_NORSRAM_BANK4) {
        tmpr = gmcx->BWTR3;
        /* clear all flag bits of the register */
        tmpr &= ((uint32_t)~(GMC_BWTR3_ADDSET_MASK  | GMC_BWTR3_ADDHLD_MASK | GMC_BWTR3_DATAST_MASK |
                             GMC_BWTR3_BUSTURN_MASK | GMC_BWTR3_ACCMOD_MASK));
    } 
    
    if ((ExtendedMode == GMC_BCR0_EXTMOD_ENABLE) 
     || (ExtendedMode == GMC_BCR1_EXTMOD_ENABLE) 
     || (ExtendedMode == GMC_BCR2_EXTMOD_ENABLE)
     || (ExtendedMode == GMC_BCR3_EXTMOD_ENABLE)) {        
        /* Initialize according to the value of timing structure */
        tmpr |= (uint32_t)(Timing->AddressSetupTime      |                        Timing->AddressHoldTime          |                        Timing->DataSetupTime            |                        Timing->BusTurnAroundDuration    |                        Timing->AccessMode);

        /* assign a avlue to the corresponding register according to the selected bank */
        if (Init->NSBank == GMC_NORSRAM_BANK1) {
            gmcx->BWTR0 = tmpr;
        }  else if (Init->NSBank == GMC_NORSRAM_BANK2) {
            gmcx->BWTR1 = tmpr;
        } else if (Init->NSBank == GMC_NORSRAM_BANK3) {
            gmcx->BWTR2 = tmpr;
        } else if (Init->NSBank == GMC_NORSRAM_BANK4) {
            gmcx->BWTR3 = tmpr;
        }            
    } else {
        if (Init->NSBank == GMC_NORSRAM_BANK1) {
            gmcx->BWTR0 = 0x0FFFFFFF;
        } else if (Init->NSBank == GMC_NORSRAM_BANK2) {
            gmcx->BWTR1 = 0x0FFFFFFF;
        } else if (Init->NSBank == GMC_NORSRAM_BANK3) {
            gmcx->BWTR2 = 0x0FFFFFFF;
        } else if (Init->NSBank == GMC_NORSRAM_BANK4) {
            gmcx->BWTR3 = 0x0FFFFFFF;
        }        
    }
}

/**
  * \brief  Initialize GMC SDRAM parameter.
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Init the struct of GMC_SDRAM_InitTypeDef
  */
void GMC_SDRAMInit(GMC_TypeDef *gmcx, GMC_SDRAM_InitTypeDef *Init)
{
    uint32_t tmpr = 0;  

    tmpr = gmcx->SDCR0; 

     /* Clear NC, NR, MWID, NB, WE, SDCLK bits */
    tmpr &= ((uint32_t)~(GMC_SDCR0_NC_MASK | GMC_SDCR0_NR_MASK | GMC_SDCR0_MWID_MASK |                         GMC_SDCR0_NB | GMC_SDCR0_SDCLK_MASK));
    /* Initialize according to the value of Init structure */
    tmpr |= (uint32_t)(Init->ColumnBitsNumber    |                        Init->RowBitsNumber      |                        Init->MemoryDataWidth    |                        Init->InternalBankNumber |                        Init->SDClockPeriod);

    if (Init->WriteAccess == GMC_SDCR0_WE_ENABLED) {
        tmpr &= ~GMC_SDCR0_WE_ENABLED;
    } else {
        tmpr |= GMC_SDCR0_WE_IGNORED;
    }
    
    gmcx->SDCR0 = tmpr; 
}
/**
  * \brief  Initialize GMC SDRAM parameter.
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Init the struct of GMC_SDRAM_InitTypeDef
  * \param  Timing the struct of GMC_SDRAM_TimingTypeDef
  */
void GMC_SDRAM_TimingInit(GMC_TypeDef *gmcx, GMC_SDRAM_InitTypeDef *Init, GMC_SDRAM_TimingTypeDef *Timing)
{
    uint32_t tmpr = 0;

    tmpr = gmcx->SDTR0;
    /* Clear TMRD, TXSR, TRAS, TRC, TWR, TRP and TRCD ,TPWRUP bits */
    tmpr &= ((uint32_t)~(GMC_SDTR0_TMRD_MASK | GMC_SDTR0_TXSR_MASK | GMC_SDTR0_TRAS_MASK |                          GMC_SDTR0_TRC_MASK | GMC_SDTR0_TWR_MASK | GMC_SDTR0_TRP_MASK |                          GMC_SDTR0_TRCD_MASK | GMC_SDTR0_TPWRUP_MASK));
    /* Initialize according to the value of Timing structure */
    tmpr |= (uint32_t)((Timing->LoadToActiveDelay)    |                      (Timing->ExitSelfRefreshDelay)  |                      (Timing->SelfRefreshTime)       |                      (Timing->RowCycleDelay)         |                      (Timing->WriteRecoveryTime)     |                      (Timing->RowPrechargeDelay)     |                      (Timing->RCDDelay)              |                      (Timing->CKEAssertAfterTime));
    
    gmcx->SDTR0 = tmpr;     
}
/**
  * \brief  Configure the mode register of SDRAM
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Command the struct of GMC_SDRAM_CommandTypeDef
  */
void GMC_SDRAM_SendCommand(GMC_TypeDef *gmcx, GMC_SDRAM_CommandTypeDef *Command)
{
    uint32_t tmpr = 0;

    /* Set command register */
    tmpr = (uint32_t)((Command->CommandMode)            |                    (Command->CommandTarget)            |                    (Command->AutoRefreshNumber)        |                    (Command->ModeRegisterDefinition));

    gmcx->SDCMR = tmpr;
}

/**
  * \brief  Configure the refresh rate of SDRAM
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  RefreshRate the value of SDRAM refreshrate
  */
void GMC_SDRAM_ProgramRefreshRate(GMC_TypeDef *gmcx, uint32_t RefreshRate)
{
    uint32_t tmpr = 0;

    /* Set the refresh rate in command register */
    tmpr &= ((uint32_t)~GMC_SDRTR_TREF_MASK);

    gmcx->SDRTR |= RefreshRate;
}
/**
  * \brief  Configure the misc register of SDRAM
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  MiscInit the struct of GMC_SDRAM_MISCTypeDef
  */
void GMC_SDRAM_MISCInit(GMC_TypeDef *gmcx, GMC_SDRAM_MISCTypeDef *MiscInit)
{
    uint32_t tmpr = 0;

    tmpr &= ((uint32_t)~(GMC_MISC_AREF_REQ_MASK | GMC_MISC_PWD_ENT_MASK | GMC_MISC_MAP_MODE));

    tmpr |= (uint32_t) ((MiscInit->MapMode)                 |                        (MiscInit->PowerDownTime)           |                        (MiscInit->AutoRefreshBeforeTime));
    gmcx->MISC = tmpr;
}
/**
  * \brief  Start SDRAM initialization
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Status SDRAM initialization enable flag
  */
void GMC_SDRAM_StartInitConfig(GMC_TypeDef *gmcx, ControlStatus Status)
{
    if (Status) {
        gmcx->SDEN |= GMC_SDEN_INIT_EN_START_INIT;
    } else {
        gmcx->SDEN &= ~GMC_SDEN_INIT_EN_START_INIT;
    }
}

/**
  * \brief  Get GMC status
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  SDRAM_FLAG status to get
  *     \arg GMC_SDSR_INIT_STAT : Initial done status. 
  *     \arg GMC_SDSR_MODES0_NORMAL : normal operation. 
  *     \arg GMC_SDSR_MODES0_SELF_REFRESH : self-refresh mode. 
  *     \arg GMC_SDSR_MODES0_SOFTWARE_POWER_DOWN : software power-down mode. 
  *     \arg GMC_SDSR_MODES0_HARDWARE_POWER_DOWN : hardware power-down mode. 
  * \retval SET The specified flag is setted
  * \retval RESET The specified flag is cleared
  */
FlagStatus GMC_SDRAM_GetFlag(GMC_TypeDef *gmcx, uint32_t SDRAM_FLAG)
{
    if (gmcx->SDSR & SDRAM_FLAG) {
        return SET;
    } else {
        return RESET;
    }
}
/**
  * \brief  Enable GMC
  *
  * \param  gmcx the struct of GMC_TypeDef
  * \param  Status ENABLE or DISABLE
  */
void GMC_Config(GMC_TypeDef *gmcx, ControlStatus Status)
{
    if (Status) {
        gmcx->BCR0 |= GMC_BCR0_EN_ENABLE;
    } else {
        gmcx->BCR0 &= ~GMC_BCR0_EN_ENABLE;
    }
}

/**
  * \brief Get version of GMC 
  *
  * \param gmcx GMC handle structure pointer containing related reg
  *
  * \return version val
  */
uint32_t GMC_GetVersion(GMC_TypeDef *gmcx)
{
    return (gmcx->VER);
}
