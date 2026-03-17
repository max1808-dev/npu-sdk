#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"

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
uint8_t basic_output_nacc[CONV_DST_SIZE];
uint8_t basic_output_ref[CONV_DST_SIZE];

#define DEBUG_NACC_LOG 0
#define DEBUG_REF_LOG 0
#define LAYER_NUM 0

int main(void)
{
   int8_t *src = basic_input;
   int8_t *dst = basic_output_nacc;

   for (int test_num = 0; test_num < TEST_LOOPNUM; test_num++) {
    srand(test_num);
    generate_rand_uint8(basic_input, CONV_INPUT_SIZE);

    int32_t input_y = generate_rand_1_int32(BASIC_INPUT_H_MIN, BASIC_INPUT_H_MAX);
    int32_t input_x = generate_rand_1_int32(BASIC_INPUT_W_MIN, BASIC_INPUT_W_MAX);

    int32_t stride_y = generate_rand_1_int32(BASIC_STRIDE_Y_MIN, BASIC_STRIDE_Y_MAX);
    int32_t stride_x = generate_rand_1_int32(BASIC_STRIDE_X_MIN, BASIC_STRIDE_X_MAX);

    int32_t kernel_y = 2;   /* The average pooling only support 2x2 */
    int32_t kernel_x = 2;   /* The average pooling only support 2x2 */

    int32_t pad_y = generate_rand_1_int32(BASIC_PAD_Y_MIN, BASIC_PAD_Y_MAX);
    int32_t pad_x = generate_rand_1_int32(BASIC_PAD_X_MIN, BASIC_PAD_X_MAX);

    int32_t output_y = (input_y - kernel_y + 2 * pad_y) / stride_y + 1;
    int32_t output_x = (input_x - kernel_x + 2 * pad_x) / stride_x + 1;

    int32_t act_min = BASIC_OUT_ACTIVATION_MIN;
    int32_t act_max = BASIC_OUT_ACTIVATION_MAX;
    int32_t ch_src = generate_rand_1_int32(BASIC_OUT_CH_MIN, BASIC_OUT_CH_MAX);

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
        nacc_hdl.FcnOps = NACC_POOLING_AVG;
        /* Input feature image configuration */
        nacc_hdl.InFm.addrL = src;
        nacc_hdl.InFm.dims.h = input_y;
        nacc_hdl.InFm.dims.w = input_x;
        nacc_hdl.InFm.dims.c = ch_src;
        /* Output feature image configuration */
        nacc_hdl.OutFm.addrL = dst;
        nacc_hdl.OutFm.dims.h = output_y;
        nacc_hdl.OutFm.dims.w = output_x;
        nacc_hdl.OutFm.dims.c = ch_src;
        /* kernel configuration */
        nacc_hdl.Kernel.dims.h = kernel_y;
        nacc_hdl.Kernel.dims.w = kernel_x;
        nacc_hdl.Kernel.stride.h = stride_y;
        nacc_hdl.Kernel.stride.w = stride_x;
        nacc_hdl.Kernel.dilation.h = 1;
        nacc_hdl.Kernel.dilation.w = 1;

        /* Conv params configuration */
        nacc_hdl.ConParams.input_offset = 0;
        nacc_hdl.ConParams.output_offset = 0;
        nacc_hdl.ConParams.padding.h = pad_y;
        nacc_hdl.ConParams.padding.w = pad_x;

        nacc_hdl.ConParams.out_act.min = act_min;
        nacc_hdl.ConParams.out_act.max = act_max;

        /* Broadcast configuration */
        nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
        if (nacc_hdl.Broadcast.nacc_num == 0) {
            nacc_hdl.Broadcast.nacc_mode = 0;
        } else {
            nacc_hdl.Broadcast.nacc_mode = 2;
        }

        nacc_hdl.Broadcast.data_in_type = 0;
        nacc_hdl.Broadcast.data_out_type = 0;

        nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
        nacc_hdl.ConParams.actmode.para = 0;

        nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_DISABLE;

        nacc_hdl.QuantParams.quant_en = NACC_REG_NACC_CTRL_QUANT_EN_DISABLE;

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
        printf("nacc avg pool layer = %d\r\n", test_num);
        printf("input(%dx%dx%d):\n", input_y, input_x, ch_src);
        printf("kernel(%dx%d):\n",  kernel_y, kernel_x);
        printf("output(%dx%dx%d)\r\n", output_y, output_x, ch_src);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("act_min = %d, act_max = %d\r\n", act_min, act_max);

        printf("input(%dx%dx%d):\n", input_y, input_x, ch_src);
        for (int i = 0; i < input_y * input_x * ch_src; i++) {
            printf("0x%x,\n", (uint8_t)src[i]);
        }
        printf("\r\n");
        printf("output(%dx%dx%d):\n", output_y, output_x, ch_src);
        for (int i = 0; i < output_y * output_x * ch_src; i++) {
            printf("0x%x,\n", (uint8_t)dst[i]);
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
        int8_t *src = basic_input;
        int8_t *dst = basic_output_ref;
        for (int i_y = 0; i_y < output_y; i_y++)
        {
            for (int i_x = 0; i_x < output_x; i_x++)
            {
                for (int i_ch_in = 0; i_ch_in < ch_src; i_ch_in++)
                {
                    int sum = 0;
                    int count = 0;
                    for (int k_y = i_y * stride_y - pad_y; k_y < i_y * stride_y - pad_y + kernel_y; k_y++)
                    {
                        for (int k_x = i_x * stride_x - pad_x; k_x < i_x * stride_x - pad_x + kernel_x; k_x++)
                        {
                            if (k_y >= 0 && k_x >= 0 && k_y < input_y && k_x < input_x)
                            {
                                sum += src[i_ch_in + ch_src * (k_x + k_y * input_x)];
                                count++;
                            }
                        }
                    }

                    // Prevent static code issue DIVIDE_BY_ZERO.
                    if (count == 0)
                    {
                        printf("error arg!\r\n");
                        return -1;
                    }

                    sum = sum > 0 ? (sum + count / 2) / count : (sum - count / 2) / count;
                    sum = MAX(sum, act_min);
                    sum = MIN(sum, act_max);

                    dst[i_ch_in + ch_src * (i_x + i_y * output_x)] = sum;
                }
            }
        }
#if DEBUG_REF_LOG
    if (test_num == LAYER_NUM) {
        printf("c avg pool layer = %d\r\n", test_num);
        printf("input(%dx%dx%d):\n", input_y, input_x, ch_src);
        printf("kernel(%dx%d):\n",  kernel_y, kernel_x);
        printf("output(%dx%dx%d)\r\n", output_y, output_x, ch_src);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("act_min = %d, act_max = %d\r\n", act_min, act_max);

        printf("input(%dx%dx%d):\n", input_y, input_x, ch_src);
        for (int i = 0; i < input_y * input_x * ch_src; i++) {
            printf("0x%x,\n", (uint8_t)src[i]);
        }
        printf("\r\n");
        printf("output(%dx%dx%d):\n", output_y, output_x, ch_src);
        for (int i = 0; i < output_y * output_x * ch_src; i++) {
            printf("0x%x,\n", (uint8_t)dst[i]);
        }
        printf("\r\n");
    }
    #endif
  }

    // compare
    for (int i = 0; i < output_y * output_x * ch_src; i++) {
    if (basic_output_ref[i] != basic_output_nacc[i]) {
                printf("error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], basic_output_nacc[i]);
                state0 = 0;
                break;
        }   
    }
    if (state0) {
        printf("loop%d avg pool cmp complete!\r\n", test_num);
    } else {
        printf("loop%d avg pool cmp error!\r\n", test_num);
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
