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
#include "ns_disp.h"

/*****************************************************************************************************************************/

/*!
 * \file     ns_disp.c
 * \brief    This file contains all the functions prototypes for the DISP firmware
 */

/**
  * \brief Initial DISP
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  */
void DISP_Init(DISP_HandleTypeDef *hdisp)
{
    uint32_t tmp = 0,tmp1 = 0;

    /* Configures the HS, VS, DE and PC polarity */
    hdisp->Instance->GCR &= ~(DISP_GCR_HSPOL | DISP_GCR_VSPOL | DISP_GCR_DEPOL | DISP_GCR_PCPOL);
    hdisp->Instance->GCR |=  (uint32_t)(hdisp->Init.HSPolarity | hdisp->Init.VSPolarity |                                         hdisp->Init.DEPolarity | hdisp->Init.PCPolarity);

    /* Sets Synchronization size */
    hdisp->Instance->SSCR &= ~(DISP_SSCR_VSH_MASK | DISP_SSCR_HSW_MASK);
    tmp = (hdisp->Init.HorizontalSync << DISP_SSCR_HSW_OFS);
    hdisp->Instance->SSCR |= (tmp | hdisp->Init.VerticalSync);

    /* Sets Accumulated Back porch */
    hdisp->Instance->BPCR &= ~(DISP_BPCR_AVBP_MASK | DISP_BPCR_AHBP_MASK);
    tmp = (hdisp->Init.AccumulatedHBP << DISP_BPCR_AHBP_OFS);
    hdisp->Instance->BPCR |= (tmp | hdisp->Init.AccumulatedVBP);

    /* Sets Accumulated Active Width */
    hdisp->Instance->AWCR &= ~(DISP_AWCR_AAH_MASK | DISP_AWCR_AAW_MASK);
    tmp = (hdisp->Init.AccumulatedActiveW << DISP_AWCR_AAW_OFS);
    hdisp->Instance->AWCR |= (tmp | hdisp->Init.AccumulatedActiveH);

    /* Sets Total Width */
    hdisp->Instance->TWCR &= ~(DISP_TWCR_TOTALH_MASK | DISP_TWCR_TOTALW_MASK);
    tmp = (hdisp->Init.TotalWidth << DISP_TWCR_TOTALW_OFS);
    hdisp->Instance->TWCR |= (tmp | hdisp->Init.TotalHeigh);

    /* Sets the background color value */
    tmp = ((uint32_t)(hdisp->Init.Backcolor.Green) << DISP_BCCR_BCGREEN_OFS);
    tmp1 = ((uint32_t)(hdisp->Init.Backcolor.Red) << DISP_BCCR_BCRED_OFS);
    hdisp->Instance->BCCR &= ~(DISP_BCCR_BCBLUE_MASK | DISP_BCCR_BCGREEN_MASK | DISP_BCCR_BCRED_MASK);
    hdisp->Instance->BCCR |= (tmp1 | tmp | hdisp->Init.Backcolor.Blue);

    __HAL_DISP_ENABLE_IT(hdisp, DISP_IER_FUIE);
}

/**
  * \brief Configure DISP layer 0 window
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param pLayerCfg Layer handle structure pointer containing initial configure informations about layer
  */
void DISP_Layer0WindowConfig(DISP_HandleTypeDef *hdisp, DISP_LayerCfgTypeDef *pLayerCfg)
{
    uint32_t tmp = 0;
    uint32_t tmp1 = 0;
    uint32_t tmp2 = 0;

    /* Configures the horizontal start and stop position */
    tmp = (pLayerCfg->WindowX1 << 16); 
    hdisp->Instance->L0WHPCR &= ~(DISP_L0WHPCR_ACTIVE_WHSTPOS | DISP_L0WHPCR_ACTIVE_WHSPPOS);
    hdisp->Instance->L0WHPCR = (pLayerCfg->WindowX0 | tmp); 

    /* Configures the vertical start and stop position */
    tmp = (pLayerCfg->WindowY1 << 16);
    hdisp->Instance->L0WVPCR &= ~(DISP_L0WVPCR_ACTIVE_WVSTPOS | DISP_L0WVPCR_ACTIVE_WVSPPOS);
    hdisp->Instance->L0WVPCR = (pLayerCfg->WindowY0 | tmp);

    /* Specifies the pixel format */
    hdisp->Instance->L0PFCR &= ~(DISP_L0PFCR_PF_MASK);
    hdisp->Instance->L0PFCR = (pLayerCfg->PixelFormat);

    /* Configures the default color values */
    tmp = ((uint32_t)(pLayerCfg->Backcolor.Green) << 8);
    tmp1 = ((uint32_t)(pLayerCfg->Backcolor.Red) << 16);
    tmp2 = (pLayerCfg->Alpha0 << 24);
    hdisp->Instance->L0DCCR &= ~(DISP_L0DCCR_DCBLUE_MASK | DISP_L0DCCR_DCGREEN_MASK | DISP_L0DCCR_DCRED_MASK | DISP_L0DCCR_DCALPHA_MASK);
    hdisp->Instance->L0DCCR = (pLayerCfg->Backcolor.Blue | tmp | tmp1 | tmp2);

    /* Specifies the constant alpha value */
    hdisp->Instance->L0CACR &= ~(DISP_L0CACR_ACTIVE_CONSTA);
    hdisp->Instance->L0CACR = (pLayerCfg->Alpha);

    /* Specifies the blending factors */
    hdisp->Instance->L0BFCR &= ~(DISP_L0BFCR_ACTIVE_BF2 | DISP_L0BFCR_ACTIVE_BF1);
    hdisp->Instance->L0BFCR = (pLayerCfg->BlendingFactor1 | pLayerCfg->BlendingFactor2);

    /* Configures the color frame buffer start address */
    hdisp->Instance->L0CFBAR &= ~(DISP_L0CFBAR_ACTIVE_CFBADD);
    hdisp->Instance->L0CFBAR = (pLayerCfg->FBStartAddress);

    /* Configures the color for no alpha channel input format*/
    hdisp->Instance->L0PIX_ALPHA &= ~(DISP_L0PIX_ALPHA_ACTIVE_ALPHA);
    hdisp->Instance->L0PIX_ALPHA = (pLayerCfg->AlphaConfig);

    if (pLayerCfg->PixelFormat == DISP_L0PFCR_PF_ARGB8888) {
        tmp = 4;
    } else if (pLayerCfg->PixelFormat == DISP_L0PFCR_PF_RGB888) {
        tmp = 3;
    } else if ((pLayerCfg->PixelFormat == DISP_L0PFCR_PF_ARGB4444) ||                (pLayerCfg->PixelFormat == DISP_L0PFCR_PF_RGB565)    ||                (pLayerCfg->PixelFormat == DISP_L0PFCR_PF_ARGB1555)  ||                (pLayerCfg->PixelFormat == DISP_L0PFCR_PF_AL88)) {
        tmp = 2;
    } else {
        tmp = 1;
    }

    /* Configures the color frame buffer pitch in byte */
    hdisp->Instance->L0CFBLR  &= ~(DISP_L0CFBLR_CFBLL_MASK | DISP_L0CFBLR_CFBP_MASK);
    hdisp->Instance->L0CFBLR  = (((pLayerCfg->ImageWidth * tmp) << 16) | ((pLayerCfg->ImageWidth * tmp)  + 3));

    /* Configures the frame buffer line number */
    hdisp->Instance->L0CFBLNR  &= ~(DISP_L0CFBLNR_CFBLNBR_MASK);
    hdisp->Instance->L0CFBLNR  = (pLayerCfg->ImageHeight);

    if ((pLayerCfg->PixelFormat == DISP_L0PFCR_PF_L8)   ||         (pLayerCfg->PixelFormat == DISP_L0PFCR_PF_AL44) ||         (pLayerCfg->PixelFormat == DISP_L0PFCR_PF_AL88)) {
        hdisp->Instance->L0CR |= (uint32_t)DISP_L0CR_ACTIVE_CLUTEN;
    }

    /* Enable DISP_Layer by setting LEN bit */
    hdisp->Instance->L0CR |= (uint32_t)DISP_L0CR_ACTIVE_LEN;
}

/**
  * \brief Configure DISP layer 1 window
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param pLayerCfg Layer handle structure pointer containing initial configure informations about layer
  */
void DISP_Layer1WindowConfig(DISP_HandleTypeDef *hdisp, DISP_LayerCfgTypeDef *pLayerCfg)
{
    uint32_t tmp = 0;
    uint32_t tmp1 = 0;
    uint32_t tmp2 = 0;

    /* Configures the horizontal start and stop position */
    tmp = (pLayerCfg->WindowX1 << 16); 
    hdisp->Instance->L1WHPCR &= ~(DISP_L1WHPCR_ACTIVE_WHSTPOS | DISP_L1WHPCR_ACTIVE_WHSPPOS);
    hdisp->Instance->L1WHPCR = (pLayerCfg->WindowX0 | tmp); 

    /* Configures the vertical start and stop position */
    tmp = (pLayerCfg->WindowY1 << 16);
    hdisp->Instance->L1WVPCR &= ~(DISP_L1WVPCR_ACTIVE_WVSTPOS | DISP_L1WVPCR_ACTIVE_WVSPPOS);
    hdisp->Instance->L1WVPCR = (pLayerCfg->WindowY0 | tmp);

    /* Specifies the pixel format */
    hdisp->Instance->L1PFCR &= ~(DISP_L1PFCR_PF_MASK);
    hdisp->Instance->L1PFCR = (pLayerCfg->PixelFormat);

    /* Configures the default color values */
    tmp = ((uint32_t)(pLayerCfg->Backcolor.Green) << DISP_L1DCCR_DCGREEN_OFS);
    tmp1 = ((uint32_t)(pLayerCfg->Backcolor.Red) << DISP_L1DCCR_DCRED_OFS);
    tmp2 = (pLayerCfg->Alpha0 << 24);
    hdisp->Instance->L1DCCR &= ~(DISP_L1DCCR_DCBLUE_MASK | DISP_L1DCCR_DCGREEN_MASK | DISP_L1DCCR_DCRED_MASK | DISP_L1DCCR_DCALPHA_MASK);
    hdisp->Instance->L1DCCR = (pLayerCfg->Backcolor.Blue | tmp | tmp1 | tmp2);

    /* Specifies the constant alpha value */
    hdisp->Instance->L1CACR &= ~(DISP_L1CACR_ACTIVE_CONSTA);
    hdisp->Instance->L1CACR = (pLayerCfg->Alpha);

    /* Specifies the blending factors */
    hdisp->Instance->L1BFCR &= ~(DISP_L1BFCR_ACTIVE_BF2 | DISP_L1BFCR_ACTIVE_BF1);
    hdisp->Instance->L1BFCR = (pLayerCfg->BlendingFactor1 | pLayerCfg->BlendingFactor2);

    /* Configures the color frame buffer start address */
    hdisp->Instance->L1CFBAR &= ~(DISP_L1CFBAR_ACTIVE_CFBADD);
    hdisp->Instance->L1CFBAR = (pLayerCfg->FBStartAddress);

    /* Configures the color for no alpha channel input format*/
    hdisp->Instance->L1PIX_ALPHA &= ~(DISP_L1PIX_ALPHA_ACTIVE_ALPHA);
    hdisp->Instance->L1PIX_ALPHA = (pLayerCfg->AlphaConfig);

    if (pLayerCfg->PixelFormat == DISP_L1PFCR_PF_ARGB8888) {
        tmp = 4;
    } else if (pLayerCfg->PixelFormat == DISP_L1PFCR_PF_RGB888) {
        tmp = 3;
    } else if ((pLayerCfg->PixelFormat == DISP_L1PFCR_PF_ARGB4444) ||                (pLayerCfg->PixelFormat == DISP_L1PFCR_PF_RGB565)    ||                (pLayerCfg->PixelFormat == DISP_L1PFCR_PF_ARGB1555)  ||                (pLayerCfg->PixelFormat == DISP_L1PFCR_PF_AL88)) {
        tmp = 2;
    } else {
        tmp = 1;
    }

    /* Configures the color frame buffer pitch in byte */
    hdisp->Instance->L1CFBLR  &= ~(DISP_L1CFBLR_CFBLL_MASK | DISP_L1CFBLR_CFBP_MASK);
    hdisp->Instance->L1CFBLR  = (((pLayerCfg->ImageWidth * tmp) << 16) | ((pLayerCfg->ImageWidth * tmp)  + 3));

    /* Configures the frame buffer line number */
    hdisp->Instance->L1CFBLNR  &= ~(DISP_L1CFBLNR_CFBLNBR_MASK);
    hdisp->Instance->L1CFBLNR  = (pLayerCfg->ImageHeight);

    if ((pLayerCfg->PixelFormat == DISP_L1PFCR_PF_L8)   ||         (pLayerCfg->PixelFormat == DISP_L1PFCR_PF_AL44) ||         (pLayerCfg->PixelFormat == DISP_L1PFCR_PF_AL88)) {
        hdisp->Instance->L1CR |= (uint32_t)DISP_L1CR_ACTIVE_CLUTEN;
    }

    /* Enable DISP_Layer by setting LEN bit */
    hdisp->Instance->L1CR |= (uint32_t)DISP_L1CR_ACTIVE_LEN;
}

/**
  * \brief Initial DISP layer
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param pLayerCfg Layer handle structure pointer containing initial configure informations about layer
  * \param LayerIdx the value is 0 or 1
  */
void DISP_LayerInit(DISP_HandleTypeDef *hdisp, DISP_LayerCfgTypeDef *pLayerCfg, uint32_t LayerIdx)
{
    /* Copy new layer configuration into handle structure */
    hdisp->LayerCfg[LayerIdx] = *pLayerCfg;

    /* Configure the DISP Layer */
    if (LayerIdx == 1) {
        DISP_Layer1WindowConfig(hdisp, pLayerCfg);
    } else {
        DISP_Layer0WindowConfig(hdisp, pLayerCfg);
    }
    
    /* Sets the Reload type */
    hdisp->Instance->SRCR = DISP_SRCR_IMR_IM_RELOAD;
}

/**
  * \brief Configure Color Key
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param RGBValue Color Key RGB value
  * \param LayerIdx Select layer
  *     \arg 0: Bottom layer 0
  *     \arg 1: Up layer 1
  */
void DISP_ColorKeyingConfig(DISP_HandleTypeDef *hdisp, uint32_t RGBValue, uint32_t LayerIdx)
{
    if (LayerIdx == 1) {
        /* Configures the default color values */
        hdisp->Instance->L0CKCR &=  ~(DISP_L0CKCR_ACTIVE_CKBLUE | DISP_L0CKCR_ACTIVE_CKGREEN | DISP_L0CKCR_ACTIVE_CKRED);
        hdisp->Instance->L0CKCR  = RGBValue;    
    } else {
        /* Configures the default color values */
        hdisp->Instance->L1CKCR &=  ~(DISP_L1CKCR_ACTIVE_CKBLUE | DISP_L1CKCR_ACTIVE_CKGREEN | DISP_L1CKCR_ACTIVE_CKRED);
        hdisp->Instance->L1CKCR  = RGBValue;
    }
    /* Sets the Reload type */
    hdisp->Instance->SRCR = DISP_SRCR_IMR_IM_RELOAD;
}

/**
  * \brief Configure layer 0 function: CLUT or color key
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param LayerFunction Select CLUT or Color Key
  *     \arg DISP_L0CR_COLKEN: Color key
  *     \arg DISP_L0CR_CLUTEN: Color look-up table
  * \param status ENABLE or DISABLE
  */
void DISP_Layer0Config(DISP_HandleTypeDef *hdisp, uint32_t LayerFunction, ControlStatus status)
{
    switch (LayerFunction) {
        case (DISP_L0CR_COLKEN):
            if (status) {
                /* Enable DISP color keying by setting COLKEN bit */
                hdisp->Instance->L0CR |= (uint32_t)DISP_L0CR_COLKEN_ENABLE;
            } else {
                /* Disable DISP color keying by setting COLKEN bit */
                hdisp->Instance->L0CR &= ~(uint32_t)DISP_L0CR_COLKEN_ENABLE;
            }
            break;
        case (DISP_L0CR_CLUTEN):
            if (status) {
                /* Disable DISP color lookup table by setting CLUTEN bit */
                hdisp->Instance->L0CR |= (uint32_t)DISP_L0CR_CLUTEN_ENABLE;
            } else {
                /* Disable DISP color lookup table by setting CLUTEN bit */
                hdisp->Instance->L0CR &= ~(uint32_t)DISP_L0CR_CLUTEN_ENABLE;
            }
            break;
        default:
            break;
    }
    /* Sets the Reload type */
    hdisp->Instance->SRCR = DISP_SRCR_IMR_IM_RELOAD;
}

/**
  * \brief Configure layer 1 function: CLUT or color key
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param LayerFunction Select CLUT or Color Key
  *     \arg DISP_L1CR_COLKEN: Color key
  *     \arg DISP_L1CR_CLUTEN: Color look-up table
  * \param status ENABLE or DISABLE
  */
void DISP_Layer1Config(DISP_HandleTypeDef *hdisp, uint32_t LayerFunction, ControlStatus status)
{
    switch (LayerFunction) {
        case (DISP_L1CR_COLKEN):
            if (status) {
                /* Enable DISP color keying by setting COLKEN bit */
                hdisp->Instance->L1CR |= (uint32_t)DISP_L1CR_COLKEN_ENABLE;
            } else {
                /* Disable DISP color keying by setting COLKEN bit */
                hdisp->Instance->L1CR &= ~(uint32_t)DISP_L1CR_COLKEN_ENABLE;
            }
            break;
        case (DISP_L1CR_CLUTEN):
            if (status) {
                /* Disable DISP color lookup table by setting CLUTEN bit */
                hdisp->Instance->L1CR |= (uint32_t)DISP_L1CR_CLUTEN_ENABLE;
            } else {
                /* Disable DISP color lookup table by setting CLUTEN bit */
                hdisp->Instance->L1CR &= ~(uint32_t)DISP_L1CR_CLUTEN_ENABLE;
            }
            break;
        default:
            break;
    }
    /* Sets the Reload type */
    hdisp->Instance->SRCR = DISP_SRCR_IMR_IM_RELOAD;
}

/**
  * \brief Configure Dither
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param status ENABLE or DISABLE
  */
void DISP_DitherConfig(DISP_HandleTypeDef *hdisp, ControlStatus status)
{
    if (status) {
        /* Enable Dither by setting DTEN bit */
        hdisp->Instance->GCR |= (uint32_t)DISP_GCR_DEN_ENABLE;
    } else {
        /* Disable Dither by setting DTEN bit */
        hdisp->Instance->GCR &= ~(uint32_t)DISP_GCR_DEN_ENABLE;
    }
}

/**
  * \brief Dither data read out
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param dither Dither data type                
  *     \arg DISP_GCR_DRW: dither red width
  *     \arg DISP_GCR_DGW: dither green width
  *     \arg DISP_GCR_DBW: dither blue width
  *
  * \return dither width of R/G/B
  */
uint8_t DISP_DitherDataGet(DISP_HandleTypeDef *hdisp, uint32_t dither)
{
    if (dither == DISP_GCR_DRW) {
        return (hdisp->Instance->GCR & DISP_GCR_DRW) >> 12;
    } else if (dither == DISP_GCR_DGW) {
        return (hdisp->Instance->GCR & DISP_GCR_DGW) >> 8;
    } else {
        return (hdisp->Instance->GCR & DISP_GCR_DGW) >> 4;
    }
}

/**
  * \brief Configure BT1120 output
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param status ENABLE or DISABLE
  */
void DISP_BT1120Config(DISP_HandleTypeDef *hdisp, ControlStatus status)
{
    if (status) {
        /* Enable BT1120 by setting BT1120EN bit */
        hdisp->Instance->GCR |= (uint32_t)DISP_GCR_BT1120EN_ENABLE;
    } else {
        /* Disable BT1120 by setting BT1120EN bit */
        hdisp->Instance->GCR &= ~(uint32_t)DISP_GCR_BT1120EN_ENABLE;
    }
}

/**
  * \brief Configure layer0 Mirror function
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param layerMirrorFunction left right mirror or up down mirror
  *     \arg DISP_L0MIR_LRMR: left right mirror
  *     \arg DISP_L0MIR_UDMR: up down mirror
  * \param status ENABLE or DISABLE
  */
void DISP_Layer0MirrorConfig(DISP_HandleTypeDef *hdisp, uint32_t layerMirrorFunction, ControlStatus status)
{
    switch (layerMirrorFunction) {
        case (DISP_L0MIR_LRMR):
            if (status) {
                hdisp->Instance->L0MIR |= (uint32_t)DISP_L0MIR_LRMR_ENABLE;
            } else {
                hdisp->Instance->L0MIR &= ~(uint32_t)DISP_L0MIR_LRMR_ENABLE;
            }
            break;
        case (DISP_L0MIR_UDMR):
            if (status) {
                hdisp->Instance->L0MIR |= (uint32_t)DISP_L0MIR_UDMR_ENABLE;
            } else {
                hdisp->Instance->L0MIR &= ~(uint32_t)DISP_L0MIR_UDMR_ENABLE;
            }
            break;
        default:
            break;
    }
    /* Sets the Reload type */
    hdisp->Instance->SRCR = DISP_SRCR_IMR_IM_RELOAD;
}

/**
  * \brief Configure layer1 Mirror function
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param layerMirrorFunction left right mirror or up down mirror
  *     \arg DISP_L1MIR_LRMR: left right mirror
  *     \arg DISP_L1MIR_UDMR: up down mirror
  * \param status ENABLE or DISABLE
  */
void DISP_Layer1MirrorConfig(DISP_HandleTypeDef *hdisp, uint32_t layerMirrorFunction, ControlStatus status)
{
    switch (layerMirrorFunction) {
        case (DISP_L1MIR_LRMR):
            if (status) {
                hdisp->Instance->L1MIR |= (uint32_t)DISP_L1MIR_LRMR_ENABLE;
            } else {
                hdisp->Instance->L1MIR &= ~(uint32_t)DISP_L1MIR_LRMR_ENABLE;
            }
            break;
        case (DISP_L1MIR_UDMR):
            if (status) {
                hdisp->Instance->L1MIR |= (uint32_t)DISP_L1MIR_UDMR_ENABLE;
            } else {
                hdisp->Instance->L1MIR &= ~(uint32_t)DISP_L1MIR_UDMR_ENABLE;
            }
            break;
        default:
            break;
    }
    /* Sets the Reload type */
    hdisp->Instance->SRCR = DISP_SRCR_IMR_IM_RELOAD;
}

/**
  * \brief Defines the position of the line interrupt
  *
  * \param hdisp DISP handle structure pointer containing used related register 
  *              and other used initial configure informations
  * \param Line range from 1 to max HEIGHT
  */
void DISP_ProgramLineEvent(DISP_HandleTypeDef *hdisp, uint32_t Line)
{
    /* Sets the Line Interrupt position */
    hdisp->Instance->LIPCR = (uint32_t)Line;
    /* Enable the Line interrupt */
    __HAL_DISP_ENABLE_IT(hdisp, DISP_IER_LIE);  
}

/**
  * \brief Get current X,Y position of DISP 
  *
  * \param hdisp DISP handle structure pointer containing related register 
  *              and other initial configure informations
  *
  * \return lower 16 bits is Y position, higher 16 bits is X position
  */
uint32_t DISP_GetCurPosition(DISP_HandleTypeDef *hdisp)
{
    return (hdisp->Instance->CPSR);
}

/**
  * \brief  Get DISP current display status.
  *
  * \param  hdisp DISP handle structure pointer containing related register 
  *               and other initial configure informations
  * \param flag specifies the DISP display status to get.
  *     This parameter can be one of the following values:
  *     \arg DISP_CDSR_HSYNCS_ACTIVE_HIGH:  horizontal synchronization display active high
  *     \arg DISP_CDSR_VSYNCS_ACTIVE_HIGH: vertical synchronization display active high
  *     \arg DISP_CDSR_HDES_ACTIVE_HIGH: horizontal data enable display active high
  *     \arg DISP_CDSR_VDES_ACTIVE_HIGH: vertival data enable display active high
  *
  * \retval SET active high
  * \retval RESET active low 
  */
FlagStatus DISP_GetCurDispStatus(DISP_HandleTypeDef *hdisp, uint32_t flag)
{
    if (hdisp->Instance->CDSR & flag) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * \brief Get version of DISP 
  *
  * \param hdisp DISP handle structure pointer containing related register 
  *              and other initial configure informations
  *
  * \return version val
  */
uint32_t DISP_GetVersion(DISP_HandleTypeDef *hdisp)
{
    return (hdisp->Instance->VERSION);
}
