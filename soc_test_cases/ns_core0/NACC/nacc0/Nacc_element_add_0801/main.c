#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"

NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;
volatile uint8_t full_trans_done_flg = 0;

#include "sigmoid_table.h"
#include "simple_conv_bias_data_store.h"
#include "simple_conv_input_data_store.h"
#include "simple_conv_kernel_data_store.h"
#include "simple_conv_output_data_store.h"
#include "simple_conv_quant_mul_data_store.h"
#include "simple_conv_quant_shift_data_store.h"

#include "riscv_nnfunctions.h"
#define USENACC

uint32_t element_add_layer_num = 1;

#define DEBUG 1
#define LAYER_NUM 1

#ifdef USENACC
void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}
#endif

int main(void)
{
#ifdef USENACC
    #ifdef MISC_HAS_NACC0_HAS_CLK
    nacc0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_NACC0_RST
    nacc0_set_rst(DISABLE);
    nacc0_set_rst(ENABLE);
    #endif

    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
     MFlushInvalDCache();
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
     DisableDCache();
    #endif

    /* enable global interrupt */
    __enable_irq();
    /* register interrupt NACC_IRQn */
    ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                         ECLIC_LEVEL_TRIGGER, 1, 1,
                                         NACC0_IRQHandler);

    int32_t hard_start =0;
    int32_t hard_end =0;
    int32_t hard_time =0;
    srand(__get_rv_cycle()  | __get_rv_instret() | __RV_CSR_READ(CSR_MCYCLE));

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_ELEMENT_ADD;
    /* Input feature image configuration */
    nacc_hdl.InFm.addr = ADDR32(basic_input);
    nacc_hdl.InFm.dims.h = BASIC_INPUT_H;
    nacc_hdl.InFm.dims.w = BASIC_INPUT_W;
    nacc_hdl.InFm.dims.c = BASIC_IN_CH;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addr = ADDR32(output);
    nacc_hdl.OutFm.dims.h = BASIC_OUTPUT_H;
    nacc_hdl.OutFm.dims.w = BASIC_OUTPUT_W;
    nacc_hdl.OutFm.dims.c = BASIC_OUT_CH;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addr = ADDR32(basic_weights);
    nacc_hdl.Kernel.dims.h = BASIC_FILTER_Y;
    nacc_hdl.Kernel.dims.w = BASIC_FILTER_X;
    nacc_hdl.Kernel.dims.c = BASIC_OUT_CH;
    nacc_hdl.Kernel.dilation.w = BASIC_DILATION_X;
    nacc_hdl.Kernel.dilation.h = BASIC_DILATION_Y;
    nacc_hdl.Kernel.stride.w = BASIC_STRIDE_X;
    nacc_hdl.Kernel.stride.h = BASIC_STRIDE_Y;

    nacc_hdl.ConParams.element.input_1_offset = BASIC_INPUT_OFFSET1;
    nacc_hdl.ConParams.element.input_1_mult = BASIC_INPUT_MULT1;
    nacc_hdl.ConParams.element.input_1_shift = BASIC_INPUT_SHIFT1;
    nacc_hdl.ConParams.element.input_2_offset = BASIC_INPUT_OFFSET2;
    nacc_hdl.ConParams.element.input_2_mult = BASIC_INPUT_MULT2;
    nacc_hdl.ConParams.element.input_2_shift = BASIC_INPUT_SHIFT2;
    nacc_hdl.ConParams.element.left_shift = LEFT_SHIFT;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = 0;
    nacc_hdl.ConParams.output_offset = BASIC_OUTPUT_OFFSET;
    nacc_hdl.ConParams.padding.w = BASIC_PAD_X;
    nacc_hdl.ConParams.padding.h = BASIC_PAD_Y;

    nacc_hdl.Broadcast.nacc_num = 0;
    nacc_hdl.Broadcast.nacc_mode = 0;
    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    NACC_HandleTypeDef *hnacc = &nacc_hdl;
//    hnacc->reg->NACC_CTRL |= BIT(28);
 
    nacc_hdl.ConParams.out_act.min = BASIC_OUT_ACTIVATION_MIN;
    nacc_hdl.ConParams.out_act.max = BASIC_OUT_ACTIVATION_MAX;

    /* Convolution parameters configuration */
    nacc_hdl.ConParams.actmode.lut_addr = ADDR32(sigmoidTable_q7);
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addr = ADDR32(basic_bias);
    nacc_hdl.Bias.bias_en = NACC_CTRL_BIAS_DISABLE;

    nacc_hdl.QuantParams.mult_val = ADDR32(basic_output_mult);
    nacc_hdl.QuantParams.shift_val = ADDR32(basic_output_shift);
    nacc_hdl.QuantParams.quant_en = NACC_CTRL_QUANT_ENABLE;

    NACC_Init(&nacc_hdl);

    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    hard_start = __get_rv_cycle();
    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);

  //  for (int i = 0; i < 0xFF; i += 4) {
  //      printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
  //  }
  //  printf("\r\n");
    while(!full_trans_done_flg);

    hard_end = __get_rv_cycle();
    hard_time = hard_end - hard_start;
    printf("hard_time is %d\r\n",hard_time);
    for (int i = 0; i < CONV_DST_SIZE; i++) {
       if (basic_output_ref[i] != output[i]) {
            printf("error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], output[i]);
            state0 = 0;
           // break;
        }
    }
#else
    int32_t block_size = CONV_INPUT_SIZE;
    int32_t out_activation_min = BASIC_OUT_ACTIVATION_MIN;
    int32_t out_activation_max = BASIC_OUT_ACTIVATION_MAX;
    int32_t input_1_offset = BASIC_INPUT_OFFSET1;
    int32_t input_1_mult = BASIC_INPUT_MULT1;
    int32_t input_1_shift = BASIC_INPUT_SHIFT1;
    int32_t input_2_offset = BASIC_INPUT_OFFSET2;
    int32_t input_2_mult = BASIC_INPUT_MULT2;
    int32_t input_2_shift = BASIC_INPUT_SHIFT2;
    int32_t left_shift = LEFT_SHIFT;
    int32_t out_offset = BASIC_OUTPUT_OFFSET;
    int32_t out_mult = basic_output_mult[0];
    int32_t out_shift = basic_output_shift[0];

    int8_t *input_1_vect = basic_input;
    int8_t *input_2_vect = basic_weights;

    #define OUTPUT_DATA_ADDR  (0x30000000)
    uint8_t *output = ADDR8P(OUTPUT_DATA_ADDR);
#if DEBUG
    int8_t *pinput_1_vect = input_1_vect;
    int8_t *pinput_2_vect = input_2_vect;
    int8_t *poutput = output;
#endif
    riscv_elementwise_add_s8(input_1_vect,
               input_2_vect,
               input_1_offset,
               input_1_mult,
               input_1_shift,
               input_2_offset,
               input_2_mult,
               input_2_shift,
               left_shift,
               output,
               out_offset,
               out_mult,
               out_shift,
               out_activation_min,
               out_activation_max,
               block_size);

#if DEBUG
        printf("c element add layer = %d\r\n", element_add_layer_num);
        printf("block_size = %d\r\n", block_size);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d, input_1_mult = %d, input_1_shift = %d\r\n", input_1_offset, input_1_mult, input_1_shift);
        printf("input_2_offset = %d, input_2_mult = %d, input_2_shift = %d\r\n", input_2_offset, input_2_mult, input_2_shift);
        printf("left_shift = %d\r\n", left_shift);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = %d, out_shift = %d\r\n", out_mult, out_shift);

        if (element_add_layer_num == LAYER_NUM) {
    
            printf("input_1_vect(%d):\n", block_size);
            for (int i = 0; i < block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_1_vect[i]);
            }
            printf("\r\n");
            printf("input_2_vect(%d):\n", block_size);
            for (int i = 0; i < block_size; i++) {
                printf("0x%x,\n", (uint8_t)pinput_2_vect[i]);
            }
            printf("\r\n");
            printf("output(%d):\n", block_size);
            for (int i = 0; i < block_size; i++) {
                printf("0x%x,\n", (uint8_t)poutput[i]);
            }
            printf("\r\n");
        }
#endif

    for (int i = 0; i < CONV_DST_SIZE; i++) {
        if (basic_output_ref[i] != output[i]) {
                printf("c error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], output[i]);
                state0 = 0;
                break;
            }
        //  printf("0x%x,\n", (uint8_t)output[i]);
    }


#endif
    printf("Element add cmp complete!\r\n");
    delay_1ms(1);

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    return 0;
}
