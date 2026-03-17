#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"

#include "config_data.h"
NACC_HandleTypeDef nacc_hdl;
volatile uint8_t state0 = 1;
volatile uint8_t full_trans_done_flg = 0;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

int32_t generate_rand_1_int32(int32_t min, int32_t max)
{
    return rand() % (max - min + 1) + min;
}
void generate_rand_uint8(uint8_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = (uint8_t)(rand() % UINT8_MAX - UINT8_MAX / 2);
    }
}

void generate_rand_uint32(uint32_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = (uint32_t)(rand() % UINT32_MAX - UINT32_MAX / 2);
    }
}

void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    printf("Enter Interrupt\r\n");
    if (NACC_GetITStatus(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        NACC_ClearITPendingBit(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    }
}

uint8_t basic_input[CONV_INPUT_SIZE];
uint8_t basic_weights[CONV_FILTER_SIZE];

uint8_t basic_output_nacc[CONV_DST_SIZE];
uint8_t basic_output_ref[CONV_DST_SIZE];

#define DEBUG_NACC_LOG 0
#define DEBUG_REF_LOG 0
#define LAYER_NUM 0

int main(void)
{
   int32_t input_batches = BASIC_INPUT_BATCHES;
   int32_t broadcast_flag = -1;
   for (int test_num = 0; test_num < TEST_LOOPNUM; test_num++) {
    srand(test_num);

    generate_rand_uint8(basic_input, CONV_INPUT_SIZE);
    generate_rand_uint8(basic_weights, CONV_FILTER_SIZE);
    uint16_t input1_h = generate_rand_1_int32(BASIC_INPUT_H_MIN, BASIC_INPUT_H_MAX);
    uint16_t input1_w = generate_rand_1_int32(BASIC_INPUT_W_MIN, BASIC_INPUT_W_MAX);
    uint16_t input1_c = generate_rand_1_int32(BASIC_IN_CH_MIN, BASIC_IN_CH_MAX);
    int32_t input1_block_size = input1_h * input1_w * input1_c;
    int32_t block_size = input1_h * input1_w * input1_c;

    uint16_t input2_h = input1_h;
    uint16_t input2_w = input1_w;
    uint16_t input2_c = input1_c;
    int32_t input2_block_size = input2_h * input2_w * input2_c;

    int32_t out_activation_min = BASIC_OUT_ACTIVATION_MIN;
    int32_t out_activation_max = BASIC_OUT_ACTIVATION_MAX;

    int32_t input_1_offset = generate_rand_1_int32(BASIC_INPUT1_OFFSET_MIN, BASIC_INPUT1_OFFSET_MAX);
    int32_t input_1_mult = generate_rand_1_int32(BASIC_INPUT1_MULT_MIN, BASIC_INPUT1_MULT_MAX);
    int32_t input_1_shift = generate_rand_1_int32(BASIC_INPUT1_SHIFT_MIN, BASIC_INPUT1_SHIFT_MAX);

    int32_t input_2_offset = generate_rand_1_int32(BASIC_INPUT2_OFFSET_MIN, BASIC_INPUT2_OFFSET_MAX);
    int32_t input_2_mult = generate_rand_1_int32(BASIC_INPUT2_MULT_MIN, BASIC_INPUT2_MULT_MAX);
    int32_t input_2_shift = generate_rand_1_int32(BASIC_INPUT2_SHIFT_MIN, BASIC_INPUT2_SHIFT_MAX);

    int32_t left_shift = LEFT_SHIFT_VAL;
    int32_t out_offset = generate_rand_1_int32(BASIC_OUTPUT_OFFSET_MIN, BASIC_OUTPUT_OFFSET_MAX);

    int32_t out_mult = generate_rand_1_int32(BASIC_OUTPUT_MULT_MIN, BASIC_OUTPUT_MULT_MAX);
    int32_t out_shift = generate_rand_1_int32(BASIC_OUTPUT_SHIFT_MIN, BASIC_OUTPUT_SHIFT_MAX);
    int8_t *input_1_vect = basic_input;
    int8_t *input_2_vect = basic_weights;
    int8_t *output = basic_output_nacc;

    {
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
    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_ELEMENT_ADD;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = input_1_vect;
    nacc_hdl.InFm.dims.h = input1_h;
    nacc_hdl.InFm.dims.w = input1_w;
    nacc_hdl.InFm.dims.c = input1_c;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = output;
    nacc_hdl.OutFm.dims.h = input2_h;
    nacc_hdl.OutFm.dims.w = input2_w;
    nacc_hdl.OutFm.dims.c = input2_c;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addrL = input_2_vect;
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;

    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = 1;

    nacc_hdl.Kernel.stride.h = 1;
    nacc_hdl.Kernel.stride.w = 1;


    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    /* Note: when nacc_num = 1, 3, 7.., only support no broadcast or broadcast fm_ch */
    if (broadcast_flag > 0) {
        nacc_hdl.Broadcast.nacc_num = 0;
    } else {
        nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    }
    if (nacc_hdl.Broadcast.nacc_num == 0 || input1_h <= BASIC_BROADCAST_NUM) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }

    nacc_hdl.ConParams.element.input_1_offset = input_1_offset;
    nacc_hdl.ConParams.element.input_1_mult = input_1_mult;
    nacc_hdl.ConParams.element.input_1_shift = input_1_shift;
    nacc_hdl.ConParams.element.input_2_offset = input_2_offset;
    nacc_hdl.ConParams.element.input_2_mult = input_2_mult;
    nacc_hdl.ConParams.element.input_2_shift = input_2_shift;
    nacc_hdl.ConParams.element.left_shift = left_shift;
    nacc_hdl.ConParams.element.element_broadcast_mode = broadcast_flag;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = 0;
    nacc_hdl.ConParams.output_offset = out_offset;
    nacc_hdl.ConParams.padding.h = 0;
    nacc_hdl.ConParams.padding.w = 0;

    nacc_hdl.ConParams.out_act.min = out_activation_min;
    nacc_hdl.ConParams.out_act.max = out_activation_max;

    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_DISABLE;

    nacc_hdl.QuantParams.mult_val = out_mult;
    nacc_hdl.QuantParams.shift_val = out_shift;

    nacc_hdl.QuantParams.quant_en = NACC_REG_NACC_CTRL_QUANT_EN_ENABLE;

    MFlushInvalDCache();
    DisableDCache();

    int8_t ret = NACC_Init(&nacc_hdl);
    if (ret != 0) {
        printf("goto scalar handler!\r\n");
        goto scalar_handler;
    }

    /* Enable calculation done interrupt */
    NACC_ITConfig(&nacc_hdl, ENABLE, NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    /* Update kernel & feature imgae data, and enable NACC */
    NACC_FcnStart(&nacc_hdl);
    while(!full_trans_done_flg);
    full_trans_done_flg = 0;

    EnableDCache();

#if DEBUG_NACC_LOG
    if (test_num == LAYER_NUM) {
        printf("nacc element add layer = %d broadcast_flag = %d\r\n", test_num, broadcast_flag);
        printf("input1_block_size = %d, input2_block_size = %d\r\n", input1_block_size, input2_block_size);
        printf("input1_h = %d, input1_w = %d, input1_c = %d\r\n", input1_h, input1_w, input1_c);
        printf("input2_h = %d, input2_w = %d, input2_c = %d\r\n",  input2_h, input2_w, input2_c);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d, input_1_mult = %d, input_1_shift = %d\r\n", input_1_offset, input_1_mult, input_1_shift);
        printf("input_2_offset = %d, input_2_mult = %d, input_2_shift = %d\r\n", input_2_offset, input_2_mult, input_2_shift);
        printf("left_shift = %d\r\n", left_shift);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = 0x%x, out_shift = 0x%x\r\n", out_mult, out_shift);

        printf("input_1_vect(%d):\n", input1_block_size);
        for (int i = 0; i < input1_block_size; i++) {
            printf("0x%x,\n", (uint8_t)input_1_vect[i]);
        }
        printf("\r\n");
        printf("input_2_vect(%d):\n", input2_block_size);
        for (int i = 0; i < input2_block_size; i++) {
            printf("0x%x,\n", (uint8_t)input_2_vect[i]);
        }
        printf("\r\n");
        printf("output(%d):\n", input1_block_size);
        for (int i = 0; i < input1_block_size; i++) {
            printf("0x%x,\n", (uint8_t)output[i]);
        }
        printf("\r\n");
        printf("Nacc regs:\r\n");
        for (int i = 0; i < 0xFF; i += 4) {
            printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
        }
    }
#endif
}
{
scalar_handler:
    output = basic_output_ref;
#if DEBUG_REF_LOG
        int8_t *pinput_1_vect = input_1_vect;
        int8_t *pinput_2_vect = input_2_vect;
        int8_t *poutput = output;
#endif

    if (broadcast_flag != -1) { // broadcast add
        int n1 = input_batches;
        int h1 = input1_h;
        int w1 = input1_w;
        int c1 = input1_c;

        int n2 = input_batches;
        int h2 = input1_h;
        int w2 = input1_w;
        int c2 = input1_c;
        int32_t sum = 0;
        for (int n = 0; n < n1; n++) {
            for (int h = 0; h < h1; h++) {
                for (int w = 0; w < w1; w++) {
                    for (int c = 0; c < c1; c++) {
                        int idx1 = ((n) * h1 + h) * w1 * c1 + (w) * c1 + c;

                        int n2_idx = (n2 == 1) ? 0 : n;
                        int h2_idx = (h2 == 1) ? 0 : h;
                        int w2_idx = (w2 == 1) ? 0 : w;
                        int c2_idx = (c2 == 1) ? 0 : c;

                        int idx2 = ((n2_idx) * h2 + h2_idx) * w2 * c2 + (w2_idx) * c2 + c2_idx;
                        int32_t input_1 = (input_1_vect[idx1] + input_1_offset) << left_shift;
                        int32_t input_2 = (input_2_vect[idx2] + input_2_offset) << left_shift;
                        input_1 = riscv_nn_requantize(input_1, input_1_mult, input_1_shift);
                        input_2 = riscv_nn_requantize(input_2, input_2_mult, input_2_shift);

                        sum = input_1 + input_2;
                        sum = riscv_nn_requantize(sum, out_mult, out_shift);
                        sum += out_offset;

                        sum = MAX(sum, out_activation_min);
                        sum = MIN(sum, out_activation_max);

                        *output++ = (q7_t)sum;
                    }
                }
            }
        }
  } else {
    int32_t loop_count;
    int32_t input_1;
    int32_t input_2;
    int32_t sum;

    loop_count = block_size;

    while (loop_count > 0)
    {
        /* C = A + B */

        input_1 = (*input_1_vect++ + input_1_offset) << left_shift;
        input_2 = (*input_2_vect++ + input_2_offset) << left_shift;

        input_1 = riscv_nn_requantize(input_1, input_1_mult, input_1_shift);
        input_2 = riscv_nn_requantize(input_2, input_2_mult, input_2_shift);

        sum = input_1 + input_2;
        sum = riscv_nn_requantize(sum, out_mult, out_shift);
        sum += out_offset;

        sum = MAX(sum, out_activation_min);
        sum = MIN(sum, out_activation_max);

        *output++ = (q7_t)sum;

        /* Decrement loop counter */
        loop_count--;
    }
  }

#if DEBUG_REF_LOG
    if (test_num == LAYER_NUM) {
        printf("c element add layer = %d broadcast_flag = %d\r\n", test_num, broadcast_flag);
        printf("input1_block_size = %d, input2_block_size = %d\r\n", input1_block_size, input2_block_size);
        printf("input1_h = %d, input1_w = %d, input1_c = %d\r\n", input1_h, input1_w, input1_c);
        printf("input2_h = %d, input2_w = %d, input2_c = %d\r\n",  input2_h, input2_w, input2_c);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("input_1_offset = %d, input_1_mult = %d, input_1_shift = %d\r\n", input_1_offset, input_1_mult, input_1_shift);
        printf("input_2_offset = %d, input_2_mult = %d, input_2_shift = %d\r\n", input_2_offset, input_2_mult, input_2_shift);
        printf("left_shift = %d\r\n", left_shift);
        printf("out_offset = %d\r\n", out_offset);
        printf("out_mult = 0x%x, out_shift = 0x%x\r\n", out_mult, out_shift);

        printf("input_1_vect(%d):\n", input1_block_size);
        for (int i = 0; i < input1_block_size; i++) {
            printf("0x%x,\n", (uint8_t)pinput_1_vect[i]);
        }
        printf("\r\n");
        printf("input_2_vect(%d):\n", input2_block_size);
        for (int i = 0; i < input2_block_size; i++) {
            printf("0x%x,\n", (uint8_t)pinput_2_vect[i]);
        }
        printf("\r\n");
        printf("output(%d):\n", input1_block_size);
        for (int i = 0; i < input1_block_size; i++) {
            printf("0x%x,\n", (uint8_t)poutput[i]);
        }
        printf("\r\n");
    }
#endif
  }
    // compare
    for (int i = 0; i < block_size; i++) {
        if (basic_output_ref[i] != basic_output_nacc[i]) {
                printf("error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], basic_output_nacc[i]);
                state0 = 0;
                break;
        }   
    }
    if (state0) {
        printf("loop%d element add cmp complete!\r\n", test_num);
    } else {
        printf("loop%d element add cmp error!\r\n", test_num);
        break;
    }
    delay_1ms(1); 

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }
  }
  return 0;
}
