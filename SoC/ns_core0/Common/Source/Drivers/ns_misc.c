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

#ifdef RESET_CTRL0_OFS
#define  RESET_CTRL0_BASE   RESET_CTRL0_OFS
#else
#define  RESET_CTRL0_BASE   SUBM_RESET_CTRL0_OFS
#endif

/**
  * \brief       Enables or disables the clock.
  * \param[in]   reg_base: mis control based adress.
  * \param[in]   offset  : mis control register offset .
  * \param[in]   bit     : mis control register bit offset.
  * \param[in]   status  : new state of the the specified peripheral clock.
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
  * \brief       Configurates the clock divider.
  * \param[in]   reg_base: mis control based adress.
  * \param[in]   offset: mis control clock control offset adress.
  * \param[in]   div_val: division coefficient.
  * \param[in]   start: control register start bit.
  * \param[in]   end: control register end bit.
  */
 static inline  void misc_clk_div1(addr_xlen reg_base, uint32_t offset ,uint32_t div_val ,uint32_t start,uint32_t end) 
{
    REG32(reg_base + offset  ) &= ~BITS(start,end);
    REG32(reg_base + offset  ) = div_val<<start;
}

/**
  * \brief      Configurates the specified peripheral Reset.
  * \param[in]  reg_base: mis control based adress.
  * \param[in]  offset: reg offset addr.
  * \param[in]  bit: mis control register bit offset.   
  * \param[in]  Status: the rst status of function.
  *             This parameter can be: ENABLE or DISABLE.
  */
 static inline  void misc_reset_cfg(addr_xlen reg_base, uint32_t offset, uint32_t bit, ControlStatus Status)
{
    if(Status == ENABLE)
        REG32(reg_base + offset) |= BIT(bit);
    else
        REG32(reg_base + offset) &= ~BIT(bit);
}

uint32_t get_status_reset_ctrl0(uint32_t flag)
{
    return REG32(0x18100000+0x0) & flag;
}

uint32_t get_status_reset_ctrl1(uint32_t flag)
{
    return REG32(0x18100000+0x4) & flag;
}

uint32_t get_status_reset_ctrl2(uint32_t flag)
{
    return REG32(0x18100000+0x8) & flag;
}

uint32_t get_status_reset_ctrl3(uint32_t flag)
{
    return REG32(0x18100000+0xc) & flag;
}

/**
  * \brief      Get the status_ of soc_misc_cpu0_rst_n.
  * \retval     The status_ of soc_misc_cpu0_rst_n.
  */
uint32_t get_status_soc_misc_cpu0_rst_n(void)
{
    return REG32(0x18100000+0x0) & BIT(3);
}

/**
  * \brief      Get the status_ of soc_misc_cpu0_rst_n.
  * \retval     The status_ of soc_misc_cpu0_rst_n.
  */
uint32_t Get_status_soc_misc_cpu0_rst_n(void)
{
    return REG32(0x18100000+0x0) & BIT(3);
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
  * \param[in]  Status: new state of the iomux reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,14,Status);
        
}

/**
  * \brief      Enables or disables idu reset.
  * \param[in]  Status: new state of the idu reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void idu_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,13,Status);
        
}

/**
  * \brief      Enables or disables sram0 reset.
  * \param[in]  Status: new state of the sram0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sram0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,12,Status);
        
}

/**
  * \brief      Enables or disables nacc0 reset.
  * \param[in]  Status: new state of the nacc0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void nacc0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,2,Status);
        
}

/**
  * \brief      Enables or disables xil_ddr4 reset.
  * \param[in]  Status: new state of the xil_ddr4 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xil_ddr4_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,10,Status);
        
}

/**
  * \brief      Enables or disables sai0 reset.
  * \param[in]  Status: new state of the sai0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sai0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,9,Status);
        
}

/**
  * \brief      Enables or disables g2d0 reset.
  * \param[in]  Status: new state of the g2d0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void g2d0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,8,Status);
        
}

/**
  * \brief      Enables or disables dcmi0 reset.
  * \param[in]  Status: new state of the dcmi0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dcmi0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,7,Status);
        
}

/**
  * \brief      Enables or disables disp0 reset.
  * \param[in]  Status: new state of the disp0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void disp0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,6,Status);
        
}

/**
  * \brief      Enables or disables sdio0 reset.
  * \param[in]  Status: new state of the sdio0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,5,Status);
        
}

/**
  * \brief      Enables or disables qspi_xip0 reset.
  * \param[in]  Status: new state of the qspi_xip0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,4,Status);
        
}

/**
  * \brief      Enables or disables i2c1 reset.
  * \param[in]  Status: new state of the i2c1 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c1_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,3,Status);
        
}

/**
  * \brief      Enables or disables i2c0 reset.
  * \param[in]  Status: new state of the i2c0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,2,Status);
        
}

/**
  * \brief      Enables or disables usart0 reset.
  * \param[in]  Status: new state of the usart0 reset.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart0_set_rst(ControlStatus Status)
{
    misc_reset_cfg(0x18100000,0x20,1,Status);
        
}

/**
  * \brief      Enables or disables udma0 reset.
  * \param[in]  Status: new state of the udma0 reset.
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
  * \param[in]  Status: new state of the iomux clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void iomux_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,14,Status);
        
}

/**
  * \brief      Enables or disables idu clock.
  * \param[in]  Status: new state of the idu clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void idu_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,13,Status);
        
}

/**
  * \brief      Enables or disables sram0 clock.
  * \param[in]  Status: new state of the sram0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sram0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,12,Status);
        
}

/**
  * \brief      Enables or disables nacc0 clock.
  * \param[in]  Status: new state of the nacc0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void nacc0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,2,Status);
        
}

/**
  * \brief      Enables or disables xil_ddr4 clock.
  * \param[in]  Status: new state of the xil_ddr4 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void xil_ddr4_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,10,Status);
        
}

/**
  * \brief      Enables or disables sai0 clock.
  * \param[in]  Status: new state of the sai0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sai0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,9,Status);
        
}

/**
  * \brief      Enables or disables g2d0 clock.
  * \param[in]  Status: new state of the g2d0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void g2d0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,8,Status);
        
}

/**
  * \brief      Enables or disables dcmi0 clock.
  * \param[in]  Status: new state of the dcmi0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dcmi0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,7,Status);
        
}

/**
  * \brief      Enables or disables disp0 clock.
  * \param[in]  Status: new state of the disp0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void disp0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,6,Status);
        
}

/**
  * \brief      Enables or disables sdio0 clock.
  * \param[in]  Status: new state of the sdio0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void sdio0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,5,Status);
        
}

/**
  * \brief      Enables or disables qspi_xip0 clock.
  * \param[in]  Status: new state of the qspi_xip0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void qspi_xip0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,4,Status);
        
}

/**
  * \brief      Enables or disables i2c1 clock.
  * \param[in]  Status: new state of the i2c1 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c1_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,3,Status);
        
}

/**
  * \brief      Enables or disables i2c0 clock.
  * \param[in]  Status: new state of the i2c0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void i2c0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,2,Status);
        
}

/**
  * \brief      Enables or disables usart0 clock.
  * \param[in]  Status: new state of the usart0 clock.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void usart0_clk_en(ControlStatus Status)
{
    misc_clk_cfg1(0x18100000,0x40,1,Status);
        
}

/**
  * \brief      Enables or disables udma0 clock.
  * \param[in]  Status: new state of the udma0 clock.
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
  * \brief main fab clk i div configuration
  * \param div_val: clk div number
  */
void main_fab_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x100,div_val,0,19);
}

/**
  * \brief test fab clk i div configuration
  * \param div_val: clk div number
  */
void test_fab_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x104,div_val,0,19);
}

/**
  * \brief udma0 clk i div configuration
  * \param div_val: clk div number
  */
void udma0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x108,div_val,0,19);
}

/**
  * \brief usart0 clk i div configuration
  * \param div_val: clk div number
  */
void usart0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x10c,div_val,0,19);
}

/**
  * \brief i2c0 clk i div configuration
  * \param div_val: clk div number
  */
void i2c0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x110,div_val,0,19);
}

/**
  * \brief i2c1 clk i div configuration
  * \param div_val: clk div number
  */
void i2c1_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x114,div_val,0,19);
}

/**
  * \brief qspi xip0 clk i div configuration
  * \param div_val: clk div number
  */
void qspi_xip0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x118,div_val,0,19);
}

/**
  * \brief rtc0 cfg clk i div configuration
  * \param div_val: clk div number
  */
void rtc0_cfg_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x11c,div_val,0,19);
}

/**
  * \brief sdio0 cfg clk i div configuration
  * \param div_val: clk div number
  */
void sdio0_cfg_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x120,div_val,0,19);
}

/**
  * \brief disp0 cfg clk i div configuration
  * \param div_val: clk div number
  */
void disp0_cfg_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x124,div_val,0,19);
}

/**
  * \brief dcmi0 cfg clk i div configuration
  * \param div_val: clk div number
  */
void dcmi0_cfg_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x128,div_val,0,19);
}

/**
  * \brief g2d0 clk i div configuration
  * \param div_val: clk div number
  */
void g2d0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x12c,div_val,0,19);
}

/**
  * \brief sai0 clk i div configuration
  * \param div_val: clk div number
  */
void sai0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x130,div_val,0,19);
}

/**
  * \brief sai0 s0 clk i div configuration
  * \param div_val: clk div number
  */
void sai0_s0_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x134,div_val,0,19);
}

/**
  * \brief dcmi cam clk div configuration
  * \param div_val: clk div number
  */
void dcmi_cam_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x138,div_val,0,19);
}

/**
  * \brief disp pix clk div configuration
  * \param div_val: clk div number
  */
void disp_pix_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x13c,div_val,0,19);
}

/**
  * \brief sdio intf clk div configuration
  * \param div_val: clk div number
  */
void sdio_intf_clk_div(uint32_t div_val) 
{
    misc_clk_div1(0x18100000, 0x140,div_val,0,19);
}

void all_clk_div(uint32_t div_val)
{

#ifdef MISC_HAS_UDMA0_CLK_DIV
 udma0_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C0_CLK_DIV
 i2c0_clk_div(div_val);
#endif

#ifdef MISC_HAS_I2C1_CLK_DIV
 i2c1_clk_div(div_val);
#endif

#ifdef MISC_HAS_QSPI_XIP0_CLK_DIV
 qspi_xip0_clk_div(div_val);
#endif

#ifdef MISC_HAS_RTC0_CFG_CLK_DIV
 rtc0_cfg_clk_div(div_val);
#endif

#ifdef MISC_HAS_SDIO0_CFG_CLK_DIV
 sdio0_cfg_clk_div(div_val);
#endif

#ifdef MISC_HAS_DISP0_CFG_CLK_DIV
 disp0_cfg_clk_div(div_val);
#endif

#ifdef MISC_HAS_DCMI0_CFG_CLK_DIV
 dcmi0_cfg_clk_div(div_val);
#endif

#ifdef MISC_HAS_G2D0_CLK_DIV
 g2d0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_CLK_DIV
 sai0_clk_div(div_val);
#endif

#ifdef MISC_HAS_SAI0_S0_CLK_DIV
 sai0_s0_clk_div(div_val);
#endif

#ifdef MISC_HAS_DCMI_CAM_CLK_DIV
 dcmi_cam_clk_div(div_val);
#endif

#ifdef MISC_HAS_DISP_PIX_CLK_DIV
 disp_pix_clk_div(div_val);
#endif

#ifdef MISC_HAS_SDIO_INTF_CLK_DIV
 sdio_intf_clk_div(div_val);
#endif

}

/**
  * \brief      Enables or disables pll_ctrl0_sys_clk_pll.
  * \param[in]  Status: new state of the pll_ctrl0_sys_clk_pll.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pll_ctrl0_sys_clk_pll_bp(ControlStatus Status)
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
  * \param[in]  Status: new state of the pll_ctrl1_sys_aclk_pll.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void pll_ctrl1_sys_aclk_pll_bp(ControlStatus Status)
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
  * \param[in]  Status: new state of the misc_ctrl1.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void dbg_jtag_dwbypass(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0x18100000 + 0xc84) |= (1<<1);
     else
      REG32(0x18100000 + 0xc84) &= ~(1<<1);
}

/**
  * \brief Get flag bit of dbg_jtag_dwen.
  */
uint32_t dbg_jtag_dwen(void)
{
    return REG32(0x18100000 + 0xc84) & BIT(0);
}

/**
  * \brief  core0_dbg_pd_d configuration.
  * \param[in]  Status: new state of the misc_ctrl2.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_dbg_pd_d(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0x18100000 + 0xc88) |= (1<<0);
     else
      REG32(0x18100000 + 0xc88) &= ~(1<<0);
}

/**
  * \brief  soc_misc_cpu0_rst_n configuration.
  * \param[in]  Status: new state of the misc_ctrl3.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void soc_misc_cpu0_rst_n(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0x18100000 + 0xc8c) |= (1<<0);
     else
      REG32(0x18100000 + 0xc8c) &= ~(1<<0);
}

/**
  * \brief  core0_stop_on_reset configuration.
  * \param[in]  Status: new state of the misc_ctrl5.
  *                     This parameter can be: ENABLE or DISABLE.
  */
void core0_stop_on_reset(ControlStatus Status)
{
    if(Status == ENABLE)
     REG32(0x18100000 + 0xc94) |= (1<<0);
     else
      REG32(0x18100000 + 0xc94) &= ~(1<<0);
}
