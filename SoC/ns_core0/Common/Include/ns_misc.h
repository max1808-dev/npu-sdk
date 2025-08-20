#ifndef _NS_MISC_H
#define _NS_MISC_H
/*!
 * \file     ns_misc.h
 * \brief    This file contains all the functions prototypes for the MISC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns.h"
        
/* ========== Register List ========== */
#define RESET_CTRL0_OFS                        0x0UL 
#define RESET_CTRL1_OFS                        0x4UL 
#define RESET_CTRL2_OFS                        0x8UL 
#define RESET_CTRL3_OFS                        0xcUL 
#define SUBM_RESET_CTRL0_OFS                   0x20UL 
#define SUBM_RESET_CTRL1_OFS                   0x24UL 
#define SUBM_RESET_CTRL2_OFS                   0x28UL 
#define SUBM_RESET_CTRL3_OFS                   0x2cUL 
#define SUBM_RESET_CTRL4_OFS                   0x30UL 
#define SUBM_RESET_CTRL5_OFS                   0x34UL 
#define SUBM_RESET_CTRL6_OFS                   0x38UL 
#define SUBM_RESET_CTRL7_OFS                   0x3cUL 
#define SUBM_CLK_CTRL0_OFS                     0x40UL 
#define SUBM_CLK_CTRL1_OFS                     0x44UL 
#define SUBM_CLK_CTRL2_OFS                     0x48UL 
#define SUBM_CLK_CTRL3_OFS                     0x4cUL 
#define SUBM_CLK_CTRL4_OFS                     0x50UL 
#define SUBM_CLK_CTRL5_OFS                     0x54UL 
#define SUBM_CLK_CTRL6_OFS                     0x58UL 
#define SUBM_CLK_CTRL7_OFS                     0x5cUL 
#define CLK_CTRL0_MAIN_FAB_CLK_OFS           0x100UL 
#define CLK_CTRL1_TEST_FAB_CLK_OFS           0x104UL 
#define CLK_CTRL2_UDMA0_CLK_OFS              0x108UL 
#define CLK_CTRL3_USART0_CLK_OFS             0x10cUL 
#define CLK_CTRL42C0_CLK_OFS               0x110UL 
#define CLK_CTRL52C1_CLK_OFS               0x114UL 
#define CLK_CTRL6_QSPI_XIP0_CLK_OFS          0x118UL 
#define CLK_CTRL7_RTC0_CFG_CLK_OFS           0x11cUL 
#define CLK_CTRL8_SDIO0_CFG_CLK_OFS          0x120UL 
#define CLK_CTRL9_DISP0_CFG_CLK_OFS          0x124UL 
#define CLK_CTRL10_DCMI0_CFG_CLK_OFS         0x128UL 
#define CLK_CTRL11_G2D0_CLK_OFS              0x12cUL 
#define CLK_CTRL12_SAI0_CLK_OFS              0x130UL 
#define CLK_CTRL13_SAI0_S0_CLK_OFS           0x134UL 
#define CLK_CTRL14_DCMI_CAM_CLK_OFS            0x138UL 
#define CLK_CTRL15_DISP_PIX_CLK_OFS            0x13cUL 
#define CLK_CTRL16_SDIOTF_CLK_OFS           0x140UL        
#define XTL_CTRL0_SYS_CLK_OFS               0xa0UL        
#define XTL_CTRL1_RTC_CLK_OFS                  0xa4UL 
#define PLL_CTRL0_SYS_CLK_PLL_OFS              0x78UL 
#define PLL_CTRL1_SYS_ACLK_PLL_OFS             0x7cUL 
#define MISC_CTRL1_OFS                         0xc84UL 
#define MISC_CTRL2_OFS                         0xc88UL 
#define MISC_CTRL3_OFS                         0xc8cUL 
#define MISC_CTRL5_OFS                         0xc94UL 
            
/* ==========reset_ctrl0========== */
                
#define RESET_CTRL0_SOC_MISC_CPU0_RST_N                 BIT(3)                /*!< soc_misc_cpu0_rst */ 
                
#define RESET_CTRL0_CORE0_SYSRSTREQ                     BIT(2)                    /*!< core0 */ 
                
#define RESET_CTRL0_POR_RST_N                           BIT(1)                          /*!< por_rst */ 
                
#define RESET_CTRL0_SYS_RST_N_IN                        BIT(0)                       /*!< sys_rst_n */ 
            
/* ==========reset_ctrl1========== */
            
/* ==========reset_ctrl2========== */
            
/* ==========reset_ctrl3========== */
                
#define RESET_CTRL3_CLEAR_RESET_STATUS                  BIT(31)                 /*!< clear_reset */ 
            
/* ==========subm_reset_ctrl0========== */
                
#define SUBM_RESET_CTRL0_IOMUX_14                            BIT(14)                           /*!< iomux */ 
                
#define SUBM_RESET_CTRL0_IDU_13                              BIT(13)                             /*!< idu */ 
                
#define SUBM_RESET_CTRL0_SRAM0_12                            BIT(12)                           /*!< sram0 */ 
                
#define SUBM_RESET_CTRL0_NACC0_11                            BIT(11)                           /*!< nacc0 */ 
                
#define SUBM_RESET_CTRL0_XIL_DDR4_10                         BIT(10)                        /*!< xil_ddr4 */ 
                
#define SUBM_RESET_CTRL0_SAI0_9                              BIT(9)                             /*!< sai0 */ 
                
#define SUBM_RESET_CTRL0_G2D0_8                              BIT(8)                             /*!< g2d0 */ 
                
#define SUBM_RESET_CTRL0_DCMI0_7                             BIT(7)                            /*!< dcmi0 */ 
                
#define SUBM_RESET_CTRL0_DISP0_6                             BIT(6)                            /*!< disp0 */ 
                
#define SUBM_RESET_CTRL0_SDIO0_5                             BIT(5)                            /*!< sdio0 */ 
                
#define SUBM_RESET_CTRL0_QSPI_XIP0_4                         BIT(4)                        /*!< qspi_xip0 */ 
                
#define SUBM_RESET_CTRL0_I2C1_3                              BIT(3)                             /*!< i2c1 */ 
                
#define SUBM_RESET_CTRL0_I2C0_2                              BIT(2)                             /*!< i2c0 */ 
                
#define SUBM_RESET_CTRL0_USART0_1                            BIT(1)                           /*!< usart0 */ 
                
#define SUBM_RESET_CTRL0_UDMA0_0                             BIT(0)                            /*!< udma0 */ 
            
/* ==========subm_reset_ctrl1========== */
            
/* ==========subm_reset_ctrl2========== */
            
/* ==========subm_reset_ctrl3========== */
            
/* ==========subm_reset_ctrl4========== */
            
/* ==========subm_reset_ctrl5========== */
            
/* ==========subm_reset_ctrl6========== */
            
/* ==========subm_reset_ctrl7========== */
            
/* ==========subm_clk_ctrl0========== */
                
#define SUBM_CLK_CTRL0_IOMUX_14                            BIT(14)                           /*!< iomux */ 
                
#define SUBM_CLK_CTRL0_IDU_13                              BIT(13)                             /*!< idu */ 
                
#define SUBM_CLK_CTRL0_SRAM0_12                            BIT(12)                           /*!< sram0 */ 
                
#define SUBM_CLK_CTRL0_NACC0_11                            BIT(11)                           /*!< nacc0 */ 
                
#define SUBM_CLK_CTRL0_XIL_DDR4_10                         BIT(10)                        /*!< xil_ddr4 */ 
                
#define SUBM_CLK_CTRL0_SAI0_9                              BIT(9)                             /*!< sai0 */ 
                
#define SUBM_CLK_CTRL0_G2D0_8                              BIT(8)                             /*!< g2d0 */ 
                
#define SUBM_CLK_CTRL0_DCMI0_7                             BIT(7)                            /*!< dcmi0 */ 
                
#define SUBM_CLK_CTRL0_DISP0_6                             BIT(6)                            /*!< disp0 */ 
                
#define SUBM_CLK_CTRL0_SDIO0_5                             BIT(5)                            /*!< sdio0 */ 
                
#define SUBM_CLK_CTRL0_QSPI_XIP0_4                         BIT(4)                        /*!< qspi_xip0 */ 
                
#define SUBM_CLK_CTRL0_I2C1_3                              BIT(3)                             /*!< i2c1 */ 
                
#define SUBM_CLK_CTRL0_I2C0_2                              BIT(2)                             /*!< i2c0 */ 
                
#define SUBM_CLK_CTRL0_USART0_1                            BIT(1)                           /*!< usart0 */ 
                
#define SUBM_CLK_CTRL0_UDMA0_0                             BIT(0)                            /*!< udma0 */ 
            
/* ==========subm_clk_ctrl1========== */
            
/* ==========subm_clk_ctrl2========== */
            
/* ==========subm_clk_ctrl3========== */
            
/* ==========subm_clk_ctrl4========== */
            
/* ==========subm_clk_ctrl5========== */
            
/* ==========subm_clk_ctrl6========== */
            
/* ==========subm_clk_ctrl7========== */
            
/* ==========clk_ctrl_main_fab_clk_i========== */
                
#define CLK_CTRL_MAIN_FAB_CLK_I_MAIN_FAB_CLK_I_DIV                  BITS(0,19)                 /*!< main_fab_clk_i */
            
/* ==========clk_ctrl_test_fab_clk_i========== */
                
#define CLK_CTRL_TEST_FAB_CLK_I_TEST_FAB_CLK_I_DIV                  BITS(0,19)                 /*!< test_fab_clk_i */
            
/* ==========clk_ctrl_udma0_clk_i========== */
                
#define CLK_CTRL_UDMA0_CLK_I_UDMA0_CLK_I_DIV                     BITS(0,19)                    /*!< udma0_clk_i */
            
/* ==========clk_ctrl_usart0_clk_i========== */
                
#define CLK_CTRL_USART0_CLK_I_USART0_CLK_I_DIV                    BITS(0,19)                   /*!< usart0_clk_i */
            
/* ==========clk_ctrl_i2c0_clk_i========== */
                
#define CLK_CTRL_I2C0_CLK_I_I2C0_CLK_I_DIV                      BITS(0,19)                     /*!< i2c0_clk_i */
            
/* ==========clk_ctrl_i2c1_clk_i========== */
                
#define CLK_CTRL_I2C1_CLK_I_I2C1_CLK_I_DIV                      BITS(0,19)                     /*!< i2c1_clk_i */
            
/* ==========clk_ctrl_qspi_xip0_clk_i========== */
                
#define CLK_CTRL_QSPI_XIP0_CLK_I_QSPI_XIP0_CLK_I_DIV                 BITS(0,19)                /*!< qspi_xip0_clk_i */
            
/* ==========clk_ctrl_rtc0_cfg_clk_i========== */
                
#define CLK_CTRL_RTC0_CFG_CLK_I_RTC0_CFG_CLK_I_DIV                  BITS(0,19)                 /*!< rtc0_cfg_clk_i */
            
/* ==========clk_ctrl_sdio0_cfg_clk_i========== */
                
#define CLK_CTRL_SDIO0_CFG_CLK_I_SDIO0_CFG_CLK_I_DIV                 BITS(0,19)                /*!< sdio0_cfg_clk_i */
            
/* ==========clk_ctrl_disp0_cfg_clk_i========== */
                
#define CLK_CTRL_DISP0_CFG_CLK_I_DISP0_CFG_CLK_I_DIV                 BITS(0,19)                /*!< disp0_cfg_clk_i */
            
/* ==========clk_ctrl_dcmi0_cfg_clk_i========== */
                
#define CLK_CTRL_DCMI0_CFG_CLK_I_DCMI0_CFG_CLK_I_DIV                 BITS(0,19)                /*!< dcmi0_cfg_clk_i */
            
/* ==========clk_ctrl_g2d0_clk_i========== */
                
#define CLK_CTRL_G2D0_CLK_I_G2D0_CLK_I_DIV                      BITS(0,19)                     /*!< g2d0_clk_i */
            
/* ==========clk_ctrl_sai0_clk_i========== */
                
#define CLK_CTRL_SAI0_CLK_I_SAI0_CLK_I_DIV                      BITS(0,19)                     /*!< sai0_clk_i */
            
/* ==========clk_ctrl_sai0_s0_clk_i========== */
                
#define CLK_CTRL_SAI0_S0_CLK_I_SAI0_S0_CLK_I_DIV                   BITS(0,19)                  /*!< sai0_s0_clk_i */
            
/* ==========clk_ctrl_dcmi_cam_clk========== */
                
#define CLK_CTRL_DCMI_CAM_CLK_DCMI_CAM_CLK_DIV                    BITS(0,19)                   /*!< dcmi_cam_clk */
            
/* ==========clk_ctrl_disp_pix_clk========== */
                
#define CLK_CTRL_DISP_PIX_CLK_DISP_PIX_CLK_DIV                    BITS(0,19)                   /*!< disp_pix_clk */
            
/* ==========clk_ctrl_sdio_intf_clk========== */
                
#define CLK_CTRL_SDIO_INTF_CLK_SDIO_INTF_CLK_DIV                   BITS(0,19)                  /*!< sdio_intf_clk */
            
/* ==========xtl_ctrl_sys_clk_in========== */
                
#define XTL_CTRL_SYS_CLK_IN_RESTART                             BIT(0)                            /*!< restart */ 
            
/* ==========xtl_ctrl_rtc_clk========== */
                
#define XTL_CTRL_RTC_CLK_RESTART                             BIT(0)                            /*!< restart */ 
            
/* ==========pll_ctrl_sys_clk_pll========== */
                
#define PLL_CTRL_SYS_CLK_PLL_N                                   BITS(0,7)                                  /*!< N */
                
#define PLL_CTRL_SYS_CLK_PLL_M                                   BITS(8,17)                                  /*!< M */
                
#define PLL_CTRL_SYS_CLK_PLL_OD                                  BITS(18,23)                                 /*!< od */
                
#define PLL_CTRL_SYS_CLK_PLL_BP                                  BIT(24)                                 /*!< bp */ 
                
#define PLL_CTRL_SYS_CLK_PLL_LOCK                                BIT(25)                               /*!< lock */ 
            
/* ==========pll_ctrl_sys_aclk_pll========== */
                
#define PLL_CTRL_SYS_ACLK_PLL_N                                   BITS(0,7)                                  /*!< N */
                
#define PLL_CTRL_SYS_ACLK_PLL_M                                   BITS(8,17)                                  /*!< M */
                
#define PLL_CTRL_SYS_ACLK_PLL_OD                                  BITS(18,23)                                 /*!< od */
                
#define PLL_CTRL_SYS_ACLK_PLL_BP                                  BIT(24)                                 /*!< bp */ 
                
#define PLL_CTRL_SYS_ACLK_PLL_LOCK                                BIT(25)                               /*!< lock */ 
            
/* ==========misc_ctrl1========== */
                
#define MISC_CTRL1_DBG_JTAG_DWBYPASS                   BIT(1)                  /*!< dbg_jtag */ 
                
#define MISC_CTRL1_DBG_JTAG_DWEN                       BIT(0)                      /*!< dbg_jtag */ 
            
/* ==========misc_ctrl2========== */
                
#define MISC_CTRL2_CORE0_DBG_PD_D                      BIT(0)                     /*!< core0bg_pd */ 
            
/* ==========misc_ctrl3========== */
                
#define MISC_CTRL3_SOC_MISC_CPU0_RST_N                 BIT(0)                /*!< soc_misc_cpu0_rst */ 
            
/* ==========misc_ctrl5========== */
                
#define MISC_CTRL5_CORE0_STOP_ON_RESET                 BIT(0)                /*!< core0_stop_on */ 

/* ==========reset_ctrl0========== */
                
/* ==========reset_ctrl1========== */
            
/* ==========reset_ctrl2========== */
            
/* ==========reset_ctrl3========== */
                
/* ==========subm_reset_ctrl0========== */
                
#define MISC_HAS_IOMUX_RST
                
#define MISC_HAS_IDU_RST
                
#define MISC_HAS_SRAM0_RST
                
#define MISC_HAS_NACC0_RST
                
#define MISC_HAS_XIL_DDR4_RST
                
#define MISC_HAS_SAI0_RST
                
#define MISC_HAS_G2D0_RST
                
#define MISC_HAS_DCMI0_RST
                
#define MISC_HAS_DISP0_RST
                
#define MISC_HAS_SDIO0_RST
                
#define MISC_HAS_QSPI_XIP0_RST
                
#define MISC_HAS_I2C1_RST
                
#define MISC_HAS_I2C0_RST
                
#define MISC_HAS_USART0_RST
                
#define MISC_HAS_UDMA0_RST
            
/* ==========subm_reset_ctrl1========== */
            
/* ==========subm_reset_ctrl2========== */
            
/* ==========subm_reset_ctrl3========== */
            
/* ==========subm_reset_ctrl4========== */
            
/* ==========subm_reset_ctrl5========== */
            
/* ==========subm_reset_ctrl6========== */
            
/* ==========subm_reset_ctrl7========== */
            
/* ==========subm_clk_ctrl0========== */
                
#define MISC_HAS_IOMUX_HAS_CLK
                
#define MISC_HAS_IDU_HAS_CLK
                
#define MISC_HAS_SRAM0_HAS_CLK
                
#define MISC_HAS_NACC0_HAS_CLK
                
#define MISC_HAS_XIL_DDR4_HAS_CLK
                
#define MISC_HAS_SAI0_HAS_CLK
                
#define MISC_HAS_G2D0_HAS_CLK
                
#define MISC_HAS_DCMI0_HAS_CLK
                
#define MISC_HAS_DISP0_HAS_CLK
                
#define MISC_HAS_SDIO0_HAS_CLK
                
#define MISC_HAS_QSPI_XIP0_HAS_CLK
                
#define MISC_HAS_I2C1_HAS_CLK
                
#define MISC_HAS_I2C0_HAS_CLK
                
#define MISC_HAS_USART0_HAS_CLK
                
#define MISC_HAS_UDMA0_HAS_CLK
            
/* ==========subm_clk_ctrl1========== */
            
/* ==========subm_clk_ctrl2========== */
            
/* ==========subm_clk_ctrl3========== */
            
/* ==========subm_clk_ctrl4========== */
            
/* ==========subm_clk_ctrl5========== */
            
/* ==========subm_clk_ctrl6========== */
            
/* ==========subm_clk_ctrl7========== */
            
/* ==========clk_ctrl_main_fab_clk_i========== */
                
#define MISC_HAS_MAIN_FAB_CLK_DIV
            
/* ==========clk_ctrl_test_fab_clk_i========== */
                
#define MISC_HAS_TEST_FAB_CLK_DIV
            
/* ==========clk_ctrl_udma0_clk_i========== */
                
#define MISC_HAS_UDMA0_CLK_DIV
            
/* ==========clk_ctrl_usart0_clk_i========== */
                
#define MISC_HAS_USART0_CLK_DIV
            
/* ==========clk_ctrl_i2c0_clk_i========== */
                
#define MISC_HAS_I2C0_CLK_DIV
            
/* ==========clk_ctrl_i2c1_clk_i========== */
                
#define MISC_HAS_I2C1_CLK_DIV
            
/* ==========clk_ctrl_qspi_xip0_clk_i========== */
                
#define MISC_HAS_QSPI_XIP0_CLK_DIV
            
/* ==========clk_ctrl_rtc0_cfg_clk_i========== */
                
#define MISC_HAS_RTC0_CFG_CLK_DIV
            
/* ==========clk_ctrl_sdio0_cfg_clk_i========== */
                
#define MISC_HAS_SDIO0_CFG_CLK_DIV
            
/* ==========clk_ctrl_disp0_cfg_clk_i========== */
                
#define MISC_HAS_DISP0_CFG_CLK_DIV
            
/* ==========clk_ctrl_dcmi0_cfg_clk_i========== */
                
#define MISC_HAS_DCMI0_CFG_CLK_DIV
            
/* ==========clk_ctrl_g2d0_clk_i========== */
                
#define MISC_HAS_G2D0_CLK_DIV
            
/* ==========clk_ctrl_sai0_clk_i========== */
                
#define MISC_HAS_SAI0_CLK_DIV
            
/* ==========clk_ctrl_sai0_s0_clk_i========== */
                
#define MISC_HAS_SAI0_S0_CLK_DIV
            
/* ==========clk_ctrl_dcmi_cam_clk========== */
                
#define MISC_HAS_DCMI_CAM_CLK_DIV
            
/* ==========clk_ctrl_disp_pix_clk========== */
                
#define MISC_HAS_DISP_PIX_CLK_DIV
            
/* ==========clk_ctrl_sdio_intf_clk========== */
                
#define MISC_HAS_SDIO_INTF_CLK_DIV
            
/* ==========xtl_ctrl_sys_clk_in========== */
                
/* ==========xtl_ctrl_rtc_clk========== */
                
/* ==========pll_ctrl_sys_clk_pll========== */
                
/* ==========pll_ctrl_sys_aclk_pll========== */
                
/* ==========misc_ctrl1========== */
                
/* ==========misc_ctrl2========== */
                
/* ==========misc_ctrl3========== */
                
/* ==========misc_ctrl5========== */
                
void iomux_set_rst(ControlStatus status);
                
void idu_set_rst(ControlStatus status);
                
void sram0_set_rst(ControlStatus status);
                
void nacc0_set_rst(ControlStatus status);
                
void xil_ddr4_set_rst(ControlStatus status);
                
void sai0_set_rst(ControlStatus status);
                
void g2d0_set_rst(ControlStatus status);
                
void dcmi0_set_rst(ControlStatus status);
                
void disp0_set_rst(ControlStatus status);
                
void sdio0_set_rst(ControlStatus status);
                
void qspi_xip0_set_rst(ControlStatus status);
                
void i2c1_set_rst(ControlStatus status);
                
void i2c0_set_rst(ControlStatus status);
                
void usart0_set_rst(ControlStatus status);
                
void udma0_set_rst(ControlStatus status);
            
void iomux_clk_en(ControlStatus status);
                
void idu_clk_en(ControlStatus status);
                
void sram0_clk_en(ControlStatus status);
                
void nacc0_clk_en(ControlStatus status);
                
void xil_ddr4_clk_en(ControlStatus status);
                
void sai0_clk_en(ControlStatus status);
                
void g2d0_clk_en(ControlStatus status);
                
void dcmi0_clk_en(ControlStatus status);
                
void disp0_clk_en(ControlStatus status);
                
void sdio0_clk_en(ControlStatus status);
                
void qspi_xip0_clk_en(ControlStatus status);
                
void i2c1_clk_en(ControlStatus status);
                
void i2c0_clk_en(ControlStatus status);
                
void usart0_clk_en(ControlStatus status);
                
void udma0_clk_en(ControlStatus status);
            
void main_fab_clk_div(uint32_t div_val) ;
            
void test_fab_clk_div(uint32_t div_val) ;
            
void udma0_clk_div(uint32_t div_val) ;
            
void usart0_clk_div(uint32_t div_val) ;
            
void i2c0_clk_div(uint32_t div_val) ;
            
void i2c1_clk_div(uint32_t div_val) ;
            
void qspi_xip0_clk_div(uint32_t div_val) ;
            
void rtc0_cfg_clk_div(uint32_t div_val) ;
            
void sdio0_cfg_clk_div(uint32_t div_val) ;
            
void disp0_cfg_clk_div(uint32_t div_val) ;
            
void dcmi0_cfg_clk_div(uint32_t div_val) ;
            
void g2d0_clk_div(uint32_t div_val) ;
            
void sai0_clk_div(uint32_t div_val) ;
            
void sai0_s0_clk_div(uint32_t div_val) ;
            
void dcmi_cam_clk_div(uint32_t div_val) ;
            
void disp_pix_clk_div(uint32_t div_val) ;
            
void sdio_intf_clk_div(uint32_t div_val) ;
            
#define GET_STATUS_SOC_MISC_CPU0_RST_N
uint32_t get_status_soc_misc_cpu0_rst_n(void);
uint32_t Get_status_soc_misc_cpu0_rst_n(void);
#define GET_STATUS_CORE0_SYSRSTREQ
uint32_t get_status_core0_sysrstreq(void);
uint32_t Get_status_core0_sysrstreq(void);
#define GET_STATUS_POR_RST_N
uint32_t get_status_por_rst_n(void);
uint32_t Get_status_por_rst_n(void);
#define GET_STATUS_SYS_RST_N_IN
uint32_t get_status_sys_rst_n_in(void);
uint32_t Get_status_sys_rst_n_in(void);
            
#define CLEAR_RESET_STATUS
void clear_reset_status(void);
            
void pll_ctrl0_sys_clk_pll(ControlStatus status);
uint32_t pll_ctrl0_sys_clk_pll_lock(void);
void pll_ctrl0_sys_clk_pll_bp(ControlStatus Status);
            
void pll_ctrl1_sys_aclk_pll(ControlStatus status);
uint32_t pll_ctrl1_sys_aclk_pll_lock(void);
void pll_ctrl1_sys_aclk_pll_bp(ControlStatus Status);
            
#define DBG_JTAG_DWBYPASS
void dbg_jtag_dwbypass(ControlStatus status);
                    
#define DBG_JTAG_DWEN
uint32_t dbg_jtag_dwen(void);                        
            
#define CORE0_DBG_PD_D
void core0_dbg_pd_d(ControlStatus status);
            
#define SOC_MISC_CPU0_RST_N
void soc_misc_cpu0_rst_n(ControlStatus status);
            
#define CORE0_STOP_ON_RESET
void core0_stop_on_reset(ControlStatus status);

void all_clk_div(uint32_t div_val);

#ifdef __cplusplus
}
#endif

#endif

/* _NS_MISC_H */
