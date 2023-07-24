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
#include "ns_dcmi.h"

/*****************************************************************************************************************************/

/**
 * \file     ns_dcmi.c
 * \brief    This file contains all the functions prototypes for the DCMI firmware
 */

/**
  * \brief Initial DCMI
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  */
void DCMI_Init(DCMI_HandleTypeDef *hdcmi)
{
    uint32_t tmp = 0;

    /* first clear related config bit:  */
    hdcmi->Instance->CTL &= ~(DCMI_CTL_CKS | DCMI_CTL_HPS | DCMI_CTL_VPS | DCMI_CTL_FR_MASK | DCMI_CTL_DCMIF_MASK |                               DCMI_CTL_SNAP | DCMI_CTL_HISTEN);

    /* then config related config bit:  */
    hdcmi->Instance->CTL |= (uint32_t) (hdcmi->Init.SynchroMode | hdcmi->Init.CaptureRate | hdcmi->Init.VSPolarity  | hdcmi->Init.HSPolarity  |                                        hdcmi->Init.PCKPolarity | hdcmi->Init.ExtendedDataMode);

    hdcmi->Instance->CTL &= ~(DCMI_CTL_TO422888 | DCMI_CTL_TO565888 | DCMI_CTL_RAWM | DCMI_CTL_JM |                               DCMI_CTL_FMT422_MASK | DCMI_CTL_FMT565_MASK | DCMI_CTL_OFMT);
    
    hdcmi->Instance->CTL |= (uint32_t) (hdcmi->Init.InputMode | hdcmi->Init.InputFmt | hdcmi->Init.OutputFmt);
    
    if(hdcmi->Init.SynchroMode == DCMI_CTL_ESM_ENABLE) {
        hdcmi->Instance->SC = (((uint32_t)hdcmi->Init.SyncroCode.FrameStartCode)  |                             ((uint32_t)hdcmi->Init.SyncroCode.LineStartCode << DCMI_SC_LS_OFS)|                             ((uint32_t)hdcmi->Init.SyncroCode.LineEndCode << DCMI_SC_LE_OFS)  |                             ((uint32_t)hdcmi->Init.SyncroCode.FrameEndCode << DCMI_SC_FE_OFS));
    }  

    /* max byte output per frame,default value */
    hdcmi->Instance->LENTH = 0xffffffff;    

    hdcmi->Instance->OUT_CTL &= ~(DCMI_OUT_CTL_ALL);
    tmp = (uint32_t) (hdcmi->OutCrl.HistEN | hdcmi->OutCrl.GrayscaEN | hdcmi->OutCrl.RGB565EN | hdcmi->OutCrl.RGB888EN |                       hdcmi->OutCrl.BchEN | hdcmi->OutCrl.GchEN | hdcmi->OutCrl.RchEN | hdcmi->OutCrl.JpgEN | hdcmi->OutCrl.RawEN |                       hdcmi->OutCrl.HistABEN | hdcmi->OutCrl.GrayscaABEN | hdcmi->OutCrl.RGB565ABEN | hdcmi->OutCrl.RGB888ABEN |                       hdcmi->OutCrl.BchABEN | hdcmi->OutCrl.GchABEN | hdcmi->OutCrl.RchABEN | hdcmi->OutCrl.JpgABEN | hdcmi->OutCrl.RawABEN);
    hdcmi->Instance->OUT_CTL |= tmp;

    /* set stored address for Frame Output Channel */ 
    for (uint8_t i = 0; i < DCMI_OUT_CTL_NUM; i++) {
        switch(tmp & BIT(i)) {
            case DCMI_OUT_CTL_HISTEN_ENABLE :
                hdcmi->Instance->ADDR_HISTRLA = hdcmi->OutLowAddr.HistRLowAAddr;
                hdcmi->Instance->ADDR_HISTGLA = hdcmi->OutLowAddr.HistGLowAAddr;
                hdcmi->Instance->ADDR_HISTBLA = hdcmi->OutLowAddr.HistBLowAAddr;
                break;

            case DCMI_OUT_CTL_GRAYSCAEN_ENABLE :
                hdcmi->Instance->ADDR_GRAYLA = hdcmi->OutLowAddr.GrayLowAAddr;
                break;   

            case DCMI_OUT_CTL_RGB565EN_ENABLE :
                hdcmi->Instance->ADDR_RGB565LA = hdcmi->OutLowAddr.RGB565LowAAddr;
                break;   

            case DCMI_OUT_CTL_RGB888EN_ENABLE :
                hdcmi->Instance->ADDR_ARGBLA = hdcmi->OutLowAddr.ARGBLowAAddr;
                break;

            case DCMI_OUT_CTL_BCHEN_ENABLE :
                hdcmi->Instance->ADDR_BCHLA = hdcmi->OutLowAddr.BChannelLowAAddr;
                break;

            case DCMI_OUT_CTL_GCHEN_ENABLE :
                hdcmi->Instance->ADDR_GCHLA = hdcmi->OutLowAddr.GChannelLowAAddr;
                break;        

            case DCMI_OUT_CTL_RCHEN_ENABLE :
                hdcmi->Instance->ADDR_RCHLA = hdcmi->OutLowAddr.RChannelLowAAddr;
                break;

            case DCMI_OUT_CTL_JEGEN_ENABLE :
                hdcmi->Instance->ADDR_JPGLA = hdcmi->OutLowAddr.JpgLowAAddr;
                break;

            case DCMI_OUT_CTL_RAWEN_ENABLE :
                hdcmi->Instance->ADDR_RAWLA = hdcmi->OutLowAddr.RawLowAAddr;
                break;

            case DCMI_OUT_CTL_HISTABEN_ENABLE :
                hdcmi->Instance->ADDR_HISTRLB = hdcmi->OutLowAddr.HistRLowBAddr;
                hdcmi->Instance->ADDR_HISTGLB = hdcmi->OutLowAddr.HistGLowBAddr;
                hdcmi->Instance->ADDR_HISTBLB = hdcmi->OutLowAddr.HistBLowBAddr;
                break;

            case DCMI_OUT_CTL_GRAYSCAABEN_ENABLE :
                hdcmi->Instance->ADDR_GRAYLB = hdcmi->OutLowAddr.GrayLowBAddr;
                break;   

            case DCMI_OUT_CTL_RGB565ABEN_ENABLE :
                hdcmi->Instance->ADDR_RGB565LB = hdcmi->OutLowAddr.RGB565LowBAddr;
                break;   

            case DCMI_OUT_CTL_RGB888ABEN_ENABLE :
                hdcmi->Instance->ADDR_ARGBLB = hdcmi->OutLowAddr.ARGBLowBAddr;
                break;

            case DCMI_OUT_CTL_BCHABEN_ENABLE :
                hdcmi->Instance->ADDR_BCHLB = hdcmi->OutLowAddr.BChannelLowBAddr;
                break;

            case DCMI_OUT_CTL_GCHABEN_ENABLE :
                hdcmi->Instance->ADDR_GCHLB = hdcmi->OutLowAddr.GChannelLowBAddr;
                break;        

            case DCMI_OUT_CTL_RCHABEN_ENABLE :
                hdcmi->Instance->ADDR_RCHLB = hdcmi->OutLowAddr.RChannelLowBAddr;
                break;

            case DCMI_OUT_CTL_JEGABEN_ENABLE :
                hdcmi->Instance->ADDR_JPGLB = hdcmi->OutLowAddr.JpgLowBAddr;
                break;

            case DCMI_OUT_CTL_RAWABEN_ENABLE :
                hdcmi->Instance->ADDR_RAWLB = hdcmi->OutLowAddr.RawLowBAddr;
                break;

            default :
                break;
         }
    }

}

/**
  * \brief Enable or Disable camera clk output
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param status the value is ENABLE or DISABLE
  */
void DCMI_XCLK_Config(DCMI_HandleTypeDef *hdcmi, ControlStatus status)
{  
    if (status) {
        /* Enable Camera clk */
        hdcmi->Instance->CTL |= DCMI_CTL_CAMCLKEN_ENABLE;
    } else {
        /* Disable Camera clk */
        hdcmi->Instance->CTL &= ~DCMI_CTL_CAMCLKEN_ENABLE;
    }
}

/**
  * \brief Enable or Disable Histogram 
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param status the value is ENABLE or DISABLE
  */
void DCMI_HistConfig(DCMI_HandleTypeDef *hdcmi, ControlStatus status)
{
    if (status) {
        /* Enable Histogram */
        hdcmi->Instance->CTL |= DCMI_CTL_HISTEN_ENABLE;
    } else {
        /* Disable Histogram */
        hdcmi->Instance->CTL &= ~DCMI_CTL_HISTEN_ENABLE;
    } 
}

/**
  * \brief Enable or Disable Crop 
  *   
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param status the value is ENABLE or DISABLE
  * \param x0 horiziontal start pixel
  * \param y0 vertial start line
  * \note  (x0,y0) define the crop window start position
  * \param xSize pixel counter
  * \param ySize vertial line count
  * \note  xSize*ySize define the crop window size
  */
void DCMI_CropConfig(DCMI_HandleTypeDef *hdcmi, ControlStatus status, uint32_t x0, uint32_t y0, uint32_t xSize, uint32_t ySize)
{
    if (status) {
        /* Enable Corp */
        hdcmi->Instance->CTL |= DCMI_CTL_WDEN_ENABLE;
        hdcmi->Instance->CWSPOS = DCMI_CWSPOS_WHSP(x0 + 1) | DCMI_CWSPOS_WVSP(y0 + 1);
        hdcmi->Instance->CWSZ = DCMI_CWSZ_WHSZ(xSize) | DCMI_CWSZ_WVSZ(ySize);
    } else {
        /* Disable Corp */
        hdcmi->Instance->CTL &= ~DCMI_CTL_WDEN_ENABLE;
    } 
}

/**
  * \brief Enable or Disable down sample 
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param status the value is ENABLE or DISABLE
  * \param xSampleVal down sample rate for horizontal
  *     \arg DCMI_CTL_DSR_X_EVERY_PIXELS: sample every pixels
  *     \arg DCMI_CTL_DSR_X_ALTERNATE_2_PIXEL: sample one pixel every 2 pixels
  *     \arg DCMI_CTL_DSR_X_ALTERNATE_4_PIXEL: sample one pixel every 4 pixels
  *     \arg DCMI_CTL_DSR_X_ALTERNATE_8_PIXEL: sample one pixel every 8 pixels  
  * \param ySampleVal down sample rate for line
  *     \arg DCMI_CTL_DSR_Y_EVERY_LINES: sample every line
  *     \arg DCMI_CTL_DSR_Y_ALTERNATE_2_LINE: sample one line every 2 lines
  *     \arg DCMI_CTL_DSR_Y_ALTERNATE_4_LINE: sample one line every 4 lines
  *     \arg DCMI_CTL_DSR_Y_ALTERNATE_8_LINE: sample one line every 8 lines
  */
void DCMI_DsenConfig(DCMI_HandleTypeDef *hdcmi, ControlStatus status, uint32_t xSampleVal ,uint32_t ySampleVal)
{
    if (status) {
        /* Enable Dsen */
        hdcmi->Instance->CTL |= DCMI_CTL_DSEN_ENABLE | xSampleVal | ySampleVal;

    } else {
        /* Disable Dsen */
        hdcmi->Instance->CTL &= ~DCMI_CTL_DSEN_ENABLE;
    }    
}

/**
  * \brief Enable or Disable Interrupt 
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param DCMI_IE which interrupt want to enable
  *     only one parameter can be selected which is shown as below:
  *     \arg DCMI_INTEN_BUSRIE: response bus error interrupt
  *     \arg DCMI_INTEN_OVRIE: FIFO overflow interrupt
  *     \arg DCMI_INTEN_EFIE: Frame end interrupt
  *     \arg DCMI_INTEN_ESEIE: rmbedded code error interrupt
  *     \arg DCMI_INTEN_VSIE: vertical synchronization signal interrupt
  *     \arg DCMI_INTEN_ELIE: line end interrupt
  * \param Status ENABLE or DISABLE
  */
void DCMI_ITConfig(DCMI_HandleTypeDef *hdcmi, uint32_t DCMI_IE, ControlStatus Status)
{
    if (Status) {
        hdcmi->Instance->INTEN |= (DCMI_IE);
    } else {
        hdcmi->Instance->INTEN &= ~(DCMI_IE);
    }
}

/**
  * \brief Get DCMI interrupt flag status 
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param DCMI_IT which interrupt status
  *     only one parameter can be selected which is shown as below:
  *     \arg DCMI_INTF_BUSRMF: response bus error interrupt flag
  *     \arg DCMI_INTF_OVRMF: FIFO overflow interrupt flag
  *     \arg DCMI_INTF_EFMF: Frame end interrupt flag
  *     \arg DCMI_INTF_ESEMF: embedded code error interrupt flag
  *     \arg DCMI_INTF_VSMF: vertical synchronization signal interrupt flag
  *     \arg DCMI_INTF_ELMF: line end interrupt flag
  *
  * \retval SET The specified interrupt has occurred
  * \retval RESET The specified interrupt has not occurred
  */
FlagStatus DCMI_GetITStatus(DCMI_HandleTypeDef *hdcmi, uint32_t DCMI_IT)
{
    if (hdcmi->Instance->INTF & DCMI_IT) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * \brief Clear DCMI interrupt flag status 
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param DCMI_IT which interrupt want to clear
  *     only one parameter can be selected which is shown as below:
  *     \arg DCMI_INTC_BUSRFC: response bus error interrupt clear
  *     \arg DCMI_INTC_OVRFC: FIFO overflow interrupt clear
  *     \arg DCMI_INTC_EFFC: Frame end interrupt clear
  *     \arg DCMI_INTC_ESEFC: rmbedded code error interrupt clear
  *     \arg DCMI_INTC_VSFC: vertical synchronization signal interrupt clear
  *     \arg DCMI_INTC_ELFC: line end interrupt clear
  */
void DCMI_ClearITStatus(DCMI_HandleTypeDef *hdcmi, uint32_t DCMI_IT)
{
    hdcmi->Instance->INTC = DCMI_IT;
}

/**
  * \brief Set ALPHA channel data
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param val The value of ALPHA channel, range from 0 to 255
  */
void DCMI_SetAlphaChlVal(DCMI_HandleTypeDef *hdcmi, uint32_t val)
{
    hdcmi->Instance->DATA = (uint32_t)(val << 24);
}

/**
  * \brief Set camera clock division factor
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param factor Clock division factor
  */
void DCMI_SetCamClkDiv(DCMI_HandleTypeDef *hdcmi, uint32_t factor)
{
    hdcmi->Instance->CAMDIV = factor;
}

/**
  * \brief Synchronization code umask in embedded code synchronization mode
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \param fsm Frame start delimiter unmask, need to set corresponding bit
  * \param lsm Line start delimiter unmask, need to set corresponding bit
  * \param lem Line end delimiter unmask, need to set corresponding 
  * \param fem Frame end delimiter unmask, need to set corresponding bit
  */
void DCMI_ScUmaskConfig(DCMI_HandleTypeDef *hdcmi, uint32_t fsm, uint32_t lsm, uint32_t lem, uint32_t fem)
{
    hdcmi->Instance->SCUMSK = (((uint32_t)fsm)  |                               ((uint32_t)lsm << DCMI_SC_LS_OFS)  |                               ((uint32_t)lem << DCMI_SC_LE_OFS)  |                               ((uint32_t)fem << DCMI_SC_FE_OFS));
}

/**
  * \brief Get the pixel number of a frame transfered by DCMI
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *               and other initial configure informations
  * \return The pixel number of a frame
  */
uint32_t DCMI_GetPixelNums(DCMI_HandleTypeDef *hdcmi)
{
    return hdcmi->Instance->PIXNUM;
}

/**
  * \brief Get the line number of a frame transfered by DCMI
  *
  * \param hdcmi DCMI handle structure pointer containing related register 
  *              and other initial configure informations
  * \return The line number of a frame
  */
uint32_t DCMI_GetLineNums(DCMI_HandleTypeDef *hdcmi)
{
    return hdcmi->Instance->LINENUM;
}

/**
  * \brief Get version of DCMI 
  *
  * \param hdcmi  DCMI handle structure pointer containing related register 
  *               and other initial configure informations
  *
  * \return version val
  */
uint32_t DCMI_GetVersion(DCMI_HandleTypeDef *hdcmi)
{
    return (hdcmi->Instance->VERSION);
}
