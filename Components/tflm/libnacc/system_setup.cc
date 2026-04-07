/**
 *  @ingroup Public
 */

/**
 * @addtogroup Pooling
 * @{
 */
#ifdef USE_NACC

#include "tensorflow/lite/micro/system_setup.h"
#include "nuclei_sdk_hal.h"

NACC_HandleTypeDef nacc_hdl;
volatile uint8_t full_trans_done_flg = 0;

namespace tflite {
  void NACC0_IRQHandler(void)
  {
      /* NACC calculates finish interrupt */
      // printf("Enter Interrupt\r\n");
      if (NACC_GetITStatus(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
          NACC_ClearITPendingBit(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
          full_trans_done_flg = 1;
      } else if (NACC_GetITStatus(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR) == SET) {
          printf("Error: BUS_WR_ERR happened!\r\n");
      } else if (NACC_GetITStatus(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR) == SET) {
          printf("Error: BUS_RD_ERR happened!\r\n");
      }
  }

  void register_nacc_irq(void)
  {
  #ifdef MISC_HAS_NACC0_HAS_CLK
    nacc0_clk_en(ENABLE);
  #endif
  #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
  #endif

    /* enable global interrupt */
    __enable_irq();
    /* register interrupt NACC_IRQn */
    ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                        ECLIC_LEVEL_TRIGGER, 1, 1,
                                        NACC0_IRQHandler);
  }

}


#endif /* #ifdef USE_NACC */
/**
 * @} end of Pooling group
 */

