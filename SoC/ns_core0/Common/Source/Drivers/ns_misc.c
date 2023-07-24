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
#include "ns_misc.h"

/**
  * \brief       This function is going to be scrapped and do not use.
  * \param[in]   MISC_BASE: This function is going to be scrapped and do not use.
  * \param[in]   Status: This function is going to be scrapped and do not use.
  *              This parameter can be: ENABLE or DISABLE.
  */
uint32_t misc_reset_flag(addr_xlen MISC_BASE)
{
    
}

/**
  * \brief       This function is going to be scrapped and do not use.
  * \param[in]   MISC_BASE: This function is going to be scrapped and do not use.
  * \param[in]   Status: This function is going to be scrapped and do not use.
  *              This parameter can be: ENABLE or DISABLE.
  */
void misc_clk_cfg(addr_xlen MISC_BASE, uint32_t rcc_bit,  ControlStatus status) 
{
    if(status == ENABLE)
        REG32(MISC_BASE + SUBM_CLK_CTRL0_OFS + (rcc_bit/32)*4 ) |= BIT((rcc_bit%32));
    else
        REG32(MISC_BASE + SUBM_CLK_CTRL0_OFS + (rcc_bit/32)*4 )  &= ~BIT((rcc_bit%32));
}

/**
  * \brief       Enables or disables the clock.
  * \param[in]   reg_base: mis control based adress.
  * \param[in]   reg_base: mis control offset adress.
  * \param[in]   status: new state of the the specified peripheral clock.
  *              This parameter can be: ENABLE or DISABLE.
  */
static inline void misc_clk_cfg1(addr_xlen reg_base, uint32_t offset, uint32_t bit, ControlStatus status) 
{
    if(status == ENABLE)
        REG32(reg_base + offset) |= BIT(bit);
    else
        REG32(reg_base + offset) &= ~BIT(bit);
}

/**
  * \brief     Configurates the frequency division of clock.
  * \param[in]  misc_base: mis control based adress.
  * \param[in]  clk_ctrlx_ofs: reg offset addr.
  * \param[in]  div_val: frequency division coefficient.
  */
void  misc_clk_div(addr_xlen misc_base, uint32_t clk_ctrlx_ofs ,uint8_t div_val)
{
    REG32(misc_base + clk_ctrlx_ofs  ) = div_val;
}

/**
  * \brief       Enables or disables the clock.
  * \param[in]   reg_base: mis control based adress.
  * \param[in]   offset: mis control clock control offset adress.
  * \param[in]   start: control register start bit.
  * \param[in]   end: control register end bit.
  */
 static inline  void misc_clk_div1(addr_xlen reg_base, uint32_t offset ,uint8_t div_val ,uint32_t start,uint32_t end) 
{
    REG32(reg_base + offset  ) &= ~BITS(start,end);
    REG32(reg_base + offset  ) = div_val<<start;
}

/**
  * \brief      Configurates the specified peripheral Reset.
  * \param[in]  reg_base: mis control based adress.
  * \param[in]  offset: reg offset addr.
  * \param[in]  bit: Configurates the new state of the peripheral.   
  * \param[in]  Status: frequency division coefficient.
  *             This parameter can be: ENABLE or DISABLE.
  */
 static inline  void misc_reset_cfg(addr_xlen reg_base, uint32_t offset, uint32_t bit, ControlStatus Status)
{
    if(Status == ENABLE)
        REG32(reg_base + offset) |= BIT(bit);
    else
        REG32(reg_base + offset) &= ~BIT(bit);
}

/**
  * \brief      Get the status_ of core0_sysrstreq.
  * \retval     The status_ of core0_sysrstreq.
  */
uint32_t get_status_core0_sysrstreq(void)
{
    return REG32(0x18100000+0x0) & BIT(2);
}

/**
  * \brief      Get the status_ of core0_sysrstreq.
  * \retval     The status_ of core0_sysrstreq.
  */
uint32_t Get_status_core0_sysrstreq(void)
{
    return REG32(0x18100000+0x0) & BIT(2);
}

/**
  * \brief      Get the status_ of por_rst_n.
  * \retval     The status_ of por_rst_n.
  */
uint32_t get_status_por_rst_n(void)
{
    return REG32(0x18100000+0x0) & BIT(1);
}

/**
  * \brief      Get the status_ of por_rst_n.
  * \retval     The status_ of por_rst_n.
  */
uint32_t Get_status_por_rst_n(void)
{
    return REG32(0x18100000+0x0) & BIT(1);
}

/**
  * \brief      Get the status_ of sys_rst_n_in.
  * \retval     The status_ of sys_rst_n_in.
  */
uint32_t get_status_sys_rst_n_in(void)
{
    return REG32(0x18100000+0x0) & BIT(0);
}

/**
  * \brief      Get the status_ of sys_rst_n_in.
  * \retval     The status_ of sys_rst_n_in.
  */
uint32_t Get_status_sys_rst_n_in(void)
{
    return REG32(0x18100000+0x0) & BIT(0);
}

/**
  * \brief      clear_reset_status.
  */
void clear_reset_status(void)
{
    REG32(0x18100000+0xc) |=BIT(31);
}

/*******************************subm_reset_ctrl0 rst ctrl******************************************/

/**
  * \brief      Enables or disables iomux reset.
  * \param[in]  status: new state of the iomux reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,18,Status);
        
}

/**
  * \brief      Enables or disables idu reset.
  * \param[in]  status: new state of the idu reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void idu_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,17,Status);
        
}

/**
  * \brief      Enables or disables sram0 reset.
  * \param[in]  status: new state of the sram0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sram0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,16,Status);
        
}

/**
  * \brief      Enables or disables g2d0 reset.
  * \param[in]  status: new state of the g2d0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void g2d0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,15,Status);
        
}

/**
  * \brief      Enables or disables dcmi0 reset.
  * \param[in]  status: new state of the dcmi0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dcmi0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,14,Status);
        
}

/**
  * \brief      Enables or disables disp0 reset.
  * \param[in]  status: new state of the disp0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void disp0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,13,Status);
        
}

/**
  * \brief      Enables or disables gmc0 reset.
  * \param[in]  status: new state of the gmc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void gmc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,12,Status);
        
}

/**
  * \brief      Enables or disables sai0 reset.
  * \param[in]  status: new state of the sai0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sai0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,11,Status);
        
}

/**
  * \brief      Enables or disables sdio0_dma reset.
  * \param[in]  status: new state of the sdio0_dma reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_dma_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,10,Status);
        
}

/**
  * \brief      Enables or disables sdio0 reset.
  * \param[in]  status: new state of the sdio0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,9,Status);
        
}

/**
  * \brief      Enables or disables lgpio0 reset.
  * \param[in]  status: new state of the lgpio0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lgpio0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,8,Status);
        
}

/**
  * \brief      Enables or disables advanced_timer0 reset.
  * \param[in]  status: new state of the advanced_timer0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,7,Status);
        
}

/**
  * \brief      Enables or disables qspi2 reset.
  * \param[in]  status: new state of the qspi2 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi2_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,6,Status);
        
}

/**
  * \brief      Enables or disables qspi1 reset.
  * \param[in]  status: new state of the qspi1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,5,Status);
        
}

/**
  * \brief      Enables or disables qspi_xip0 reset.
  * \param[in]  status: new state of the qspi_xip0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,4,Status);
        
}

/**
  * \brief      Enables or disables i2c1 reset.
  * \param[in]  status: new state of the i2c1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,3,Status);
        
}

/**
  * \brief      Enables or disables i2c0 reset.
  * \param[in]  status: new state of the i2c0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,2,Status);
        
}

/**
  * \brief      Enables or disables usart0 reset.
  * \param[in]  status: new state of the usart0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,1,Status);
        
}

/**
  * \brief      Enables or disables udma0 reset.
  * \param[in]  status: new state of the udma0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void udma0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,0,Status);
        
}

/*******************************subm_reset_ctrl1 rst ctrl******************************************/

/*******************************subm_reset_ctrl2 rst ctrl******************************************/

/*******************************subm_reset_ctrl3 rst ctrl******************************************/

/*******************************subm_reset_ctrl4 rst ctrl******************************************/

/*******************************subm_reset_ctrl5 rst ctrl******************************************/

/*******************************subm_reset_ctrl6 rst ctrl******************************************/

/*******************************subm_reset_ctrl7 rst ctrl******************************************/

/*******************************subm_clk_ctrl0 clk ctrl******************************************/

/**
  * \brief      Enables or disables iomux clock.
  * \param[in]  status: new state of the iomux clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,18,Status);
        
}

/**
  * \brief      Enables or disables idu clock.
  * \param[in]  status: new state of the idu clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void idu_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,17,Status);
        
}

/**
  * \brief      Enables or disables sram0 clock.
  * \param[in]  status: new state of the sram0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sram0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,16,Status);
        
}

/**
  * \brief      Enables or disables g2d0 clock.
  * \param[in]  status: new state of the g2d0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void g2d0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,15,Status);
        
}

/**
  * \brief      Enables or disables dcmi0 clock.
  * \param[in]  status: new state of the dcmi0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dcmi0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,14,Status);
        
}

/**
  * \brief      Enables or disables disp0 clock.
  * \param[in]  status: new state of the disp0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void disp0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,13,Status);
        
}

/**
  * \brief      Enables or disables gmc0 clock.
  * \param[in]  status: new state of the gmc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void gmc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,12,Status);
        
}

/**
  * \brief      Enables or disables sai0 clock.
  * \param[in]  status: new state of the sai0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sai0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,11,Status);
        
}

/**
  * \brief      Enables or disables sdio0_dma clock.
  * \param[in]  status: new state of the sdio0_dma clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_dma_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,10,Status);
        
}

/**
  * \brief      Enables or disables sdio0 clock.
  * \param[in]  status: new state of the sdio0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,9,Status);
        
}

/**
  * \brief      Enables or disables lgpio0 clock.
  * \param[in]  status: new state of the lgpio0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void lgpio0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,8,Status);
        
}

/**
  * \brief      Enables or disables advanced_timer0 clock.
  * \param[in]  status: new state of the advanced_timer0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void advanced_timer0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,7,Status);
        
}

/**
  * \brief      Enables or disables qspi2 clock.
  * \param[in]  status: new state of the qspi2 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi2_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,6,Status);
        
}

/**
  * \brief      Enables or disables qspi1 clock.
  * \param[in]  status: new state of the qspi1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,5,Status);
        
}

/**
  * \brief      Enables or disables qspi_xip0 clock.
  * \param[in]  status: new state of the qspi_xip0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,4,Status);
        
}

/**
  * \brief      Enables or disables i2c1 clock.
  * \param[in]  status: new state of the i2c1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,3,Status);
        
}

/**
  * \brief      Enables or disables i2c0 clock.
  * \param[in]  status: new state of the i2c0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,2,Status);
        
}

/**
  * \brief      Enables or disables usart0 clock.
  * \param[in]  status: new state of the usart0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,1,Status);
        
}

/**
  * \brief      Enables or disables udma0 clock.
  * \param[in]  status: new state of the udma0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void udma0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,0,Status);
        
}

/*******************************subm_clk_ctrl1 clk ctrl******************************************/

/*******************************subm_clk_ctrl2 clk ctrl******************************************/

/*******************************subm_clk_ctrl3 clk ctrl******************************************/

/*******************************subm_clk_ctrl4 clk ctrl******************************************/

/*******************************subm_clk_ctrl5 clk ctrl******************************************/

/*******************************subm_clk_ctrl6 clk ctrl******************************************/

/*******************************subm_clk_ctrl7 clk ctrl******************************************/

/**
  * \brief test fab clk i div configuration
  * \param div_val: clk div number
  */
void test_fab_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x100,div_val,0,19);
}

/**
  * \brief udma0 clk i div configuration
  * \param div_val: clk div number
  */
void udma0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x104,div_val,0,19);
}

/**
  * \brief usart0 clk i div configuration
  * \param div_val: clk div number
  */
void usart0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x108,div_val,0,19);
}

/**
  * \brief i2c0 clk i div configuration
  * \param div_val: clk div number
  */
void i2c0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x10c,div_val,0,19);
}

/**
  * \brief qspi1 clk i div configuration
  * \param div_val: clk div number
  */
void qspi1_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x110,div_val,0,19);
}

/**
  * \brief qspi xip0 clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x114,div_val,0,19);
}

/**
  * \brief advanced timer0 clk i div configuration
  * \param div_val: clk div number
  */
void advanced_timer0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x118,div_val,0,19);
}

/**
  * \brief lgpio0 clk i div configuration
  * \param div_val: clk div number
  */
void lgpio0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x11c,div_val,0,19);
}

/**
  * \brief sdio0 clk i div configuration
  * \param div_val: clk div number
  */
void sdio0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x120,div_val,0,19);
}

/**
  * \brief sai0 clk i div configuration
  * \param div_val: clk div number
  */
void sai0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x124,div_val,0,19);
}

/**
  * \brief gmc0 clk i div configuration
  * \param div_val: clk div number
  */
void gmc0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x128,div_val,0,19);
}

/**
  * \brief disp0 clk i div configuration
  * \param div_val: clk div number
  */
void disp0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x12c,div_val,0,19);
}

/**
  * \brief dcmi0 clk i div configuration
  * \param div_val: clk div number
  */
void dcmi0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x130,div_val,0,19);
}

/**
  * \brief g2d0 clk i div configuration
  * \param div_val: clk div number
  */
void g2d0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x134,div_val,0,19);
}

/**
  * \brief sai0 s0 clk div configuration
  * \param div_val: clk div number
  */
void sai0_s0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x138,div_val,0,19);
}

/**
  * \brief disp pix clk div configuration
  * \param div_val: clk div number
  */
void disp_pix_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x13c,div_val,0,9);
}

/**
  * \brief dcmi cam clk div configuration
  * \param div_val: clk div number
  */
void dcmi_cam_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x140,div_val,0,9);
}

/**
  * \brief sdio data clk div configuration
  * \param div_val: clk div number
  */
void sdio_data_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x144,div_val,0,19);
}

/**
  * \brief sram0 clk i div configuration
  * \param div_val: clk div number
  */
void sram0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x148,div_val,0,19);
}

/**
  * \brief iomux clk i div configuration
  * \param div_val: clk div number
  */
void iomux_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x14c,div_val,0,19);
}

void all_clk_div(uint32_t div_val)
{

#ifdef MISC_HAS_UDMA0_CLK_DIV
 udma0_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C0_CLK_DIV
 i2c0_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI1_CLK_DIV
 qspi1_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP0_CLK_DIV
 qspi_xip0_clk_div(div_val);
#endif

#ifdef MISC_HAS_ADVANCED_TIMER0_CLK_DIV
 advanced_timer0_clk_div(div_val);
#endif

#ifdef MISC_HAS_LGPIO0_CLK_DIV
 lgpio0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SDIO0_CLK_DIV
 sdio0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_CLK_DIV
 sai0_clk_div(div_val);
#endif

#ifdef MISC_HAS_GMC0_CLK_DIV
 gmc0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DISP0_CLK_DIV
 disp0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DCMI0_CLK_DIV
 dcmi0_clk_div(div_val);
#endif

#ifdef MISC_HAS_G2D0_CLK_DIV
 g2d0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_S0_CLK_DIV
 sai0_s0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DISP_PIX_CLK_DIV
 disp_pix_clk_div(div_val);
#endif

#ifdef MISC_HAS_DCMI_CAM_CLK_DIV
 dcmi_cam_clk_div(div_val);
#endif

#ifdef MISC_HAS_SDIO_DATA_CLK_DIV
 sdio_data_clk_div(div_val);
#endif

#ifdef MISC_HAS_SRAM0_CLK_DIV
 sram0_clk_div(div_val);
#endif

#ifdef MISC_HAS_IOMUX_CLK_DIV
 iomux_clk_div(div_val);
#endif

}

/**
  * \brief      Enables or disables pll_ctrl0_sys_clk_pll.
  * \param[in]  status: new state of the pll_ctrl0_sys_clk_pll.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pll_ctrl0_sys_clk_pll(ControlStatus Status)
{
    if(Status == ENABLE)
    REG32(0x18100000 + 0x78) |= (1<<24);
    else
    REG32(0x18100000 + 0x78) &= ~(1<<24);
}

/**
  * \brief    Get pll_ctrl0_sys_clk_pll lock status.
  * \retval SET: the specified PLL is LOCK.
  * \retval RESET: the specified PLL is UNLOCK.
  */

uint32_t pll_ctrl0_sys_clk_pll_lock(void)
{
    return REG32(0x18100000 + 0x78) & (1<<25);
}

/**
  * \brief      Enables or disables pll_ctrl1_sys_aclk_pll.
  * \param[in]  status: new state of the pll_ctrl1_sys_aclk_pll.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pll_ctrl1_sys_aclk_pll(ControlStatus Status)
{
    if(Status == ENABLE)
    REG32(0x18100000 + 0x7c) |= (1<<24);
    else
    REG32(0x18100000 + 0x7c) &= ~(1<<24);
}

/**
  * \brief    Get pll_ctrl1_sys_aclk_pll lock status.
  * \retval SET: the specified PLL is LOCK.
  * \retval RESET: the specified PLL is UNLOCK.
  */

uint32_t pll_ctrl1_sys_aclk_pll_lock(void)
{
    return REG32(0x18100000 + 0x7c) & (1<<25);
}

/**
  * \brief  dbg_jtag_dwbypass configuration.
  * \param[in]  status: new state of the misc_ctrl1.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dbg_jtag_dwbypass(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0x18100000 + 0xc84) |= (1<<2);
     else
      REG32(0x18100000 + 0xc84) &= ~(1<<2);
}

/**
  * \brief get flag bit of dbg_jtag_dwen.
  */
uint32_t dbg_jtag_dwen(void)
{
    return REG32(0x18100000 + 0xc84) & BIT(1);
}
