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
#include "ns_g2d.h"

/*!
 * \file     ns_g2d.c
 * \brief    This file contains all the functions prototypes for the G2D firmware
 */

/**
  * \brief G2D Transfer configuration
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  * \param pdata Source data address. 
  * \param DstAddress the address of store transfered data.
  * \param Width line number 
  * \param Height number pixels of line
  */
static void G2D_SetTransConfig(G2D_HandleTypeDef *hg2d, uint32_t pdata, uint32_t DstAddress, uint32_t Width, uint32_t Height)
{
    uint32_t tmp = 0;
    uint32_t tmp1 = 0;
    uint32_t tmp2 = 0;
    uint32_t tmp3 = 0;
    uint32_t tmp4 = 0;

    tmp = Width << 16;

    /* Configure G2D image size */
    hg2d->Instance->IMS = (Height | tmp);

    /* Configure G2D destination address */
    hg2d->Instance->DMADDR = DstAddress;

    /* Register to memory G2D mode selected */
    if (hg2d->Init.Mode == G2D_CTL_PFCM_R2M) {
        hg2d->Instance->DPV = pdata;
    } else {    /* G2D_M2M, G2D_M2M_PFC or G2D_M2M_BLEND G2D Mode */
        /* Configure G2D source address */
        hg2d->Instance->FMADDR = pdata;
    }
}

/**
  * \brief Initial G2D
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other used initial configure informations: G2D mode, destination cloromode, destination line offset
  */
void G2D_Init(G2D_HandleTypeDef *hg2d)
{
    uint32_t tmp = 0;
/* G2D CTL register configuration -------------------------------------------*/
    /* Get the CTL register value */
    tmp = hg2d->Instance->CTL;
    /* Clear Mode bits */
    tmp &= (uint32_t)~G2D_CTL_PFCM_MASK;
    /* Prepare the value to be wrote to the CTL register to configure modes of pixel format conversion*/
    tmp |= hg2d->Init.Mode;
    /* Write to G2D CTL register */
    hg2d->Instance->CTL = tmp;

/* G2D DPCTL register configuration ---------------------------------------*/
    /* Get the DPCTL register value */
    tmp = hg2d->Instance->DPCTL;
    /* Clear Color Mode bits */
    tmp &= (uint32_t)~G2D_DPCTL_DPF_MASK;
    /* Prepare the value to be wrote to the DPCTL register to configure the color format of the output image*/
    tmp |= hg2d->Init.ColorMode;
    /* Write to G2D DPCTL register */
    hg2d->Instance->DPCTL = tmp;

/* G2D DLOFF register configuration ------------------------------------------*/
    /* Get the DLOFF register value */
    tmp = hg2d->Instance->DLOFF;
    /* Clear Offset bits */
    tmp &= (uint32_t)~G2D_DLOFF_DLOFF_MASK;
    /* Prepare the value to be wrote to the DLOFF register to configure the Line offset used for the output*/
    tmp |= hg2d->Init.OutputOffset;
    /* Write to G2D DLOFF register */
    hg2d->Instance->DLOFF = tmp;

/* G2D RGB register configuration ------------------------------------------*/
    /* Get the RGB register value */
    tmp = hg2d->Instance->RGB;
    /* Clear Offset bits */
    tmp &= (uint32_t)~(G2D_RGB_OUT_RGB | G2D_RGB_IN_RGB);
    /* Prepare the value to be wrote to the RGB register to configure pixel order for input and output*/
    tmp |= (hg2d->Init.in_rgb | hg2d->Init.out_rgb);
    /* Write to G2D RGB register */
    hg2d->Instance->RGB = tmp;
}

/**
  * \brief G2D CLUT configuration
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  * \param CLUTCfg G2D CLUT config structure pointer containing initial configure informations:
  *                           CLUT size, CLUT color mode, the CLUT data address loaded to hardware CLUT address
  * \param LayerIdx Select layer
  *     \arg G2D_FORE: Foreground layer
  *     \arg G2D_BACK: Background layer
  */
void G2D_CLUTLoad(G2D_HandleTypeDef *hg2d, G2D_CLUTCfgTypeDef CLUTCfg, uint32_t LayerIdx)
{
    /* Configure the CLUT of the background DMA2D layer */
    if (LayerIdx == G2D_BACK) {
        /* Write background CLUT memory address */
        hg2d->Instance->BLMADDR = ADDR32(CLUTCfg.pCLUT);

        /* Write background CLUT size and CLUT color mode */
        hg2d->Instance->BPCTL |= CLUTCfg.CLUTColorMode;
        hg2d->Instance->BPCTL |= G2D_BPCTL_BCNP(255);         

        /* Enable the CLUT loading for the background */
        hg2d->Instance->BPCTL |= G2D_BPCTL_BLLEN;
    } else if (LayerIdx == G2D_FORE) {    /* Configure the CLUT of the foreground DMA2D layer */
        /* Write foreground CLUT memory address */
        hg2d->Instance->FLMADDR = ADDR32(CLUTCfg.pCLUT);

        /* Write foreground CLUT size and CLUT color mode */
        hg2d->Instance->FPCTL |= CLUTCfg.CLUTColorMode;
        hg2d->Instance->FPCTL |= G2D_FPCTL_FCNP(255);

        /* Enable the CLUT loading for the foreground */
        hg2d->Instance->FPCTL |= G2D_FPCTL_FLLEN;
    }
}

/**
  * \brief Set LineMark number
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  * \param LineNum LineMark number
  * \note LineNum greater than 0, and less than or equal to transfer WIDTH is meaningful, if not no work. 
  */
int32_t G2D_SetLineMark(G2D_HandleTypeDef *hg2d, uint32_t LineNum)
{
    hg2d->Instance->LM = LineNum;
    return 0;
}

/**
  * \brief Start G2D transformation
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  * \param pdata Source data address. 
  * \param DstAddress the address of store transfered data.
  * \param Width line number 
  * \param Height number pixels of line
  */
void G2D_Start(G2D_HandleTypeDef *hg2d, uint32_t pdata, uint32_t DstAddress, uint32_t Width, uint32_t Height)
{
    /* Disable the Peripheral */
    __HAL_G2D_DISABLE(hg2d);

    /* Configure the source, destination address and the data size */
    G2D_SetTransConfig(hg2d, pdata, DstAddress, Width, Height);

    /* Enable the Peripheral */
    __HAL_G2D_ENABLE(hg2d);
}

/**
  * \brief Start G2D Transfer with blending
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  * \param SrcAddress1 foreground data address.
  * \param SrcAddress2 background data address.  
  * \param DstAddress the address of store transfered data.
  * \param Width line number 
  * \param Height number pixels of line
  */
void G2D_BlendingStart(G2D_HandleTypeDef *hg2d, uint32_t SrcAddress1, uint32_t SrcAddress2, uint32_t DstAddress, uint32_t Width, uint32_t Height)
{
    /* Disable the Peripheral */
    __HAL_G2D_DISABLE(hg2d);

    /* Configure G2D Stream source2 address */
    hg2d->Instance->BMADDR = SrcAddress2;

    /* Configure the source, destination address and the data size */
    G2D_SetTransConfig(hg2d, SrcAddress1, DstAddress, Width, Height);

    /* Enable the Peripheral */
    __HAL_G2D_ENABLE(hg2d);
}

/**
  * \brief Resume G2D Transfer
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  */
void G2D_Resume(G2D_HandleTypeDef *hg2d)
{
    /* Resume the G2D transfer */
    hg2d->Instance->CTL &= ~G2D_CTL_THU_ENABLE;
}

/**
  * \brief Suspend G2D Transfer
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  */
void G2D_Suspend(G2D_HandleTypeDef *hg2d)
{
    /* Resume the G2D transfer */
    hg2d->Instance->CTL |= G2D_CTL_THU_ENABLE;
}

/**
  * \brief Abort G2D Transfer
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *             and other initial configure informations
  */
void G2D_Abort(G2D_HandleTypeDef *hg2d)
{
    /* Resume the G2D transfer */
    hg2d->Instance->CTL |= G2D_CTL_TST_ENABLE;
}

/**
  * \brief Config G2D forground or background layer
  *
  * \param hg2d G2D handle structure pointer containing used related register 
  *              and other initial configure informations
  * \param LayerIdx Select layer
  *     \arg G2D_FORE: Foreground layer
  *     \arg G2D_BACK: Background layer
  */
void G2D_ConfigLayer(G2D_HandleTypeDef *hg2d, uint32_t LayerIdx)
{
    G2D_LayerCfgTypeDef *pLayerCfg = &hg2d->LayerCfg[LayerIdx];

    uint32_t tmp = 0;

    /* Configure the background G2D layer */
    if (LayerIdx == G2D_BACK) {
        /* G2D BPCTL register configuration -----------------------------------*/
        /* Get the BPCTL register value */
        tmp = hg2d->Instance->BPCTL;

        /* Clear Input color mode, alpha value and alpha mode bits */
        tmp &= (uint32_t)~(G2D_BPCTL_BPF_MASK | G2D_BPCTL_BAVCA_MASK | G2D_BPCTL_BPDAV_MASK);

        /* Prepare the value to be wrote to the BPCTL register */
        tmp |= (pLayerCfg->InputColorMode | pLayerCfg->AlphaMode | ((pLayerCfg->InputAlpha) & 0xFF000000));

        /* Write to G2D BPCTL register */
        hg2d->Instance->BPCTL = tmp;

        /* G2D BLOFF register configuration -------------------------------------*/
        /* Get the BLOFF register value */
        tmp = hg2d->Instance->BLOFF;

        /* Clear colors bits */
        tmp &= (uint32_t)~G2D_BLOFF_BLOFF_MASK;

        /* Prepare the value to be wrote to the BLOFF register */
        tmp |= pLayerCfg->InputOffset;

        /* Write to G2D BLOFF register */
        hg2d->Instance->BLOFF = tmp;

        if ((pLayerCfg->InputColorMode == G2D_BPCTL_BPF_A4) || (pLayerCfg->InputColorMode == G2D_BPCTL_BPF_A8)) {
            /* Prepare the value to be wrote to the BPV register */
            tmp = ((pLayerCfg->InputAlpha) & 0x00FFFFFF);

            /* Write to G2D BPV register */
            hg2d->Instance->BPV = tmp;
        }
    } else if (LayerIdx == G2D_FORE) {    /* Configure the foreground G2D layer */
        /* G2D FPCTL register configuration -----------------------------------*/
        /* Get the FPCTL register value */
        tmp = hg2d->Instance->FPCTL;

        /* Clear Input color mode, alpha value and alpha mode bits */
        tmp &= (uint32_t)~(G2D_FPCTL_FPF_MASK | G2D_FPCTL_FAVCA_MASK | G2D_FPCTL_FPDAV_MASK);

        /* Prepare the value to be wrote to the FPCTL register */
        tmp |= (pLayerCfg->InputColorMode | pLayerCfg->AlphaMode | ((pLayerCfg->InputAlpha) & 0xFF000000));

        /* Write to G2D FPCTL register */
        hg2d->Instance->FPCTL = tmp;

        /* G2D FLOFF register configuration -------------------------------------*/
        /* Get the FLOFF register value */
        tmp = hg2d->Instance->FLOFF;

        /* Clear colors bits */
        tmp &= (uint32_t)~G2D_FLOFF_FLOFF_MASK;

        /* Prepare the value to be wrote to the FLOFF register */
        tmp |= pLayerCfg->InputOffset;

        /* Write to G2D FLOFF register */
        hg2d->Instance->FLOFF = tmp;

        if ((pLayerCfg->InputColorMode == G2D_FPCTL_FPF_A4) || (pLayerCfg->InputColorMode == G2D_FPCTL_FPF_A8)) {
            /* Prepare the value to be wrote to the FPV register */
            tmp = ((pLayerCfg->InputAlpha) & 0x00FFFFFF);

            /* Write to G2D FPV register */
            hg2d->Instance->FPV = tmp;
        }
    }
}

/**
  * \brief Get G2D interrupt flag status 
  *
  * \param hg2d G2D handle structure pointer containing related register 
  *             and other initial configure informations
  * \param G2D_IT which interrupt status
  *     only one parameter can be selected which is shown as below:
  *     \arg G2D_INTF_WCFIF: configuration error interrupt flag
  *     \arg G2D_INTF_LLFIF: CLUT transfer complete interrupt flag
  *     \arg G2D_INTF_LACIF: CLUT access error interrupt flag
  *     \arg G2D_INTF_TLMIF: Transfer watermark interrupt flag
  *     \arg G2D_INTF_FTFIF: Transfer complete interrupt flag
  *     \arg G2D_INTF_TAEIF: Transfer error interrupt flag
  *
  * \retval SET The specified interrupt has occurred
  * \retval RESET The specified interrupt has not occurred
  */
FlagStatus G2D_GetITStatus(G2D_HandleTypeDef *hg2d, uint32_t G2D_IT)
{
    if (__HAL_G2D_GET_FLAG(hg2d,G2D_IT)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * \brief Clear G2D interrupt flag 
  *
  * \param hg2d G2D handle structure pointer containing related register 
  *             and other initial configure informations
  * \param G2D_IT which interrupt status
  *     only one parameter can be selected which is shown as below:
  *     \arg G2D_INTC_WCFIFC: configuration error interrupt clear
  *     \arg G2D_INTC_LLFIFC: CLUT transfer complete interrupt clear
  *     \arg G2D_INTC_LACIFC: CLUT access error interrupt clear
  *     \arg G2D_INTC_TLMIFC: Transfer watermark interrupt clear
  *     \arg G2D_INTC_FTFIFC: Transfer complete interrupt clear
  *     \arg G2D_INTC_TAEIFC: Transfer error interrupt clear
  */
void G2D_ClearITStatus(G2D_HandleTypeDef *hg2d, uint32_t G2D_IT)
{
    __HAL_G2D_CLEAR_FLAG(hg2d, G2D_IT);
}

/**
  * \brief Mirror Configure 
  *
  * \param hg2d G2D handle structure pointer containing related register 
  *             and other initial configure informations
  * \param MirrorMode which direction to mirror
  *     only one parameter can be selected which is shown as below:
  *     \arg G2D_MIRMOD_NO: no mirror
  *     \arg G2D_MIRMOD_X: horizontal direction mirror
  *     \arg G2D_MIRMOD_Y: vertical direction mirror
  *     \arg G2D_MIRMOD_XY: both direction mirror
  */
void G2D_MirrorConfig(G2D_HandleTypeDef *hg2d, uint32_t MirrorMode)
{
    hg2d->Instance->MIRMOD |= MirrorMode;
}

/**
  * \brief Set cut window 
  *
  * \param hg2d G2D handle structure pointer containing related register 
  *             and other initial configure informations
  * \param status the value is ENABLE or DISABLE
  * \param cw_x0 the X coordinate of the image upper right corner
  * \param cw_y0 the Y coordinate of the image upper right corner
  * \param cw_x1 the X coordinate of the image lower left corner
  * \param cw_y1 the Y coordinate of the image lower left corner
  */
void G2D_SetCutWindow(G2D_HandleTypeDef *hg2d, ControlStatus status, uint32_t cw_x0, uint32_t cw_y0, uint32_t cw_x1, uint32_t cw_y1)
{   
    if (status) {
        
        hg2d->Instance->CWCTL0 = G2D_CWCTL0_CW_X0(cw_x0) | G2D_CWCTL0_CW_Y0(cw_y0);

        hg2d->Instance->CWCTL1 = G2D_CWCTL1_CW_X1(cw_x1) | G2D_CWCTL1_CW_Y1(cw_y1) | G2D_CWCTL1_CWEN;

    } else {
        hg2d->Instance->CWCTL1 &= ~G2D_CWCTL1_CWEN;
    }

}

/**
  * \brief Set Sample Rate 
  *
  * \param hg2d G2D handle structure pointer containing related register 
  *             and other initial configure informations
  * \param status the value is ENABLE or DISABLE
  * \param per_num_lines capture 1 line every "per_num_lines" lines
  *     \arg G2D_SAMCTL_SAMY(0): capture every line
  *     \arg G2D_SAMCTL_SAMY(x): capture 1 line every 2^x lines, x range from 1 to 0xf
  * \param per_num_pixels capture 1 pixel every "per_num_lines" pixels
  *     \arg G2D_SAMCTL_SAMX(0): capture every pixel
  *     \arg G2D_SAMCTL_SAMX(x): capture 1 pixle every 2^x pixels, x range from 1 to 0xf
  */
void G2D_SetSampleRate(G2D_HandleTypeDef *hg2d, ControlStatus status, uint32_t per_num_lines, uint32_t per_num_pixels)
{
    if (status) {
        hg2d->Instance->SAMCTL = per_num_lines | per_num_pixels | G2D_SAMCTL_SAMEN_ENABLED;
    } else {
        hg2d->Instance->SAMCTL &= ~G2D_SAMCTL_SAMEN_ENABLED;
    }
}

/**
  * \brief Get version of G2D 
  *
  * \param hg2d G2D handle structure pointer containing related register 
  *             and other initial configure informations
  *
  * \return Version val
  */
uint32_t G2D_GetVersion(G2D_HandleTypeDef *hg2d)
{
    return (hg2d->Instance->VER);
}
