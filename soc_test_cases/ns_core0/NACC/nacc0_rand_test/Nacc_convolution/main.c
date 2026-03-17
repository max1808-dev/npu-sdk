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

/* Note: output shift should be in [-31, 0) */
void generate_rand_shift_int32(int32_t *src, int length)
{
    for (int i = 0; i < length; i++) {
        src[i] = -(int32_t)(rand() % 32);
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

uint32_t basic_bias[BASIC_OUT_CH_MAX];
uint8_t basic_input[CONV_INPUT_SIZE];
uint8_t basic_weights[CONV_FILTER_SIZE];
uint32_t basic_output_mult[BASIC_OUT_CH_MAX];
uint32_t basic_output_shift[BASIC_OUT_CH_MAX];

uint8_t basic_output_nacc[CONV_DST_SIZE];
uint8_t basic_output_ref[CONV_DST_SIZE];

#define DEBUG_NACC_LOG 0
#define DEBUG_REF_LOG 0
#define LAYER_NUM 0

int main(void)
{
    int32_t input_batches = BASIC_INPUT_BATCHES;

   for (int test_num = 0; test_num < TEST_LOOPNUM; test_num++) {
    srand(test_num);

    generate_rand_uint8(basic_input, CONV_INPUT_SIZE);
    generate_rand_uint8(basic_weights, CONV_FILTER_SIZE);

    uint16_t input_y = generate_rand_1_int32(BASIC_INPUT_H_MIN, BASIC_INPUT_H_MAX);
    uint16_t input_x = generate_rand_1_int32(BASIC_INPUT_W_MIN, BASIC_INPUT_W_MAX);


    uint16_t input_ch = generate_rand_1_int32(BASIC_IN_CH_MIN, BASIC_IN_CH_MAX);
    uint16_t kernel_y = generate_rand_1_int32(BASIC_FILTER_Y_MIN, BASIC_FILTER_Y_MAX);
    uint16_t kernel_x = generate_rand_1_int32(BASIC_FILTER_X_MIN, BASIC_FILTER_X_MAX);

    uint16_t output_ch = generate_rand_1_int32(BASIC_OUT_CH_MIN, BASIC_OUT_CH_MAX);

    generate_rand_uint32(basic_bias, output_ch);
    generate_rand_uint32(basic_output_mult, output_ch);
    /* Note: output shift should be in [-31, 0) */
    generate_rand_shift_int32(basic_output_shift, output_ch);

    uint16_t pad_y = generate_rand_1_int32(BASIC_PAD_Y_MIN, BASIC_PAD_Y_MAX);
    uint16_t pad_x = generate_rand_1_int32(BASIC_PAD_X_MIN, BASIC_PAD_X_MAX);

    uint16_t stride_y = generate_rand_1_int32(BASIC_STRIDE_Y_MIN, BASIC_STRIDE_Y_MAX);
    uint16_t stride_x = generate_rand_1_int32(BASIC_STRIDE_X_MIN, BASIC_STRIDE_X_MAX);

    int32_t output_y = (input_y - kernel_y + 2 * pad_y) / stride_y + 1;
    int32_t output_x = (input_x - kernel_x + 2 * pad_x) / stride_x + 1;

    int32_t dilation_y = BASIC_DILATION_Y;
    int32_t dilation_x = BASIC_DILATION_X;

    int32_t out_offset = generate_rand_1_int32(BASIC_OUTPUT_OFFSET_MIN, BASIC_OUTPUT_OFFSET_MAX);

    int32_t out_activation_min = BASIC_OUT_ACTIVATION_MIN;
    int32_t out_activation_max = BASIC_OUT_ACTIVATION_MAX;

    int32_t input_offset = generate_rand_1_int32(BASIC_INPUT_OFFSET_MIN, BASIC_INPUT_OFFSET_MAX);

    int8_t *input_data = basic_input;
    int8_t *filter_data = basic_weights;
    int32_t *bias_data = basic_bias;
    int32_t *output_mult = basic_output_mult;
    int32_t *output_shift = basic_output_shift;
    int8_t *output_data = basic_output_nacc;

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

    /* if input_ch = 3, need pad before */
    int8_t *input_data_t = input_data;
    uint16_t input_y_t = input_y;
    uint16_t input_x_t = input_x;
    uint16_t pad_y_t = pad_y;
    uint16_t pad_x_t = pad_x;
    if ((input_ch == 3) && (pad_x != 0 || pad_y != 0)) {
      nmsis_nn_dims input_dims;
      input_dims.n = input_batches;
      input_dims.h = input_y;
      input_dims.w = input_x;
      input_dims.c = input_ch;

      const nmsis_nn_dims pre_pad = {0, pad_y, pad_x, 0};
      const nmsis_nn_dims post_pad = {0, pad_y, pad_x, 0};
      input_y_t += 2 * pad_y;
      input_x_t += 2 * pad_x;
      const int32_t batch_block_size = input_y_t * input_x_t * input_ch;
      input_data_t = (int8_t *)malloc(batch_block_size * sizeof(int8_t));
      if (input_data_t == NULL) {
         printf("%s malloc fail!\r\n", __func__);
         goto scalar_handler;
      }
      riscv_pad_s8(input_data, input_data_t, (int8_t)-(input_offset), &input_dims, &pre_pad, &post_pad);
      pad_x_t = 0;
      pad_y_t = 0;
    }
    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_CONVOLUTION;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = input_data_t;
    nacc_hdl.InFm.dims.h = input_y_t;
    nacc_hdl.InFm.dims.w = input_x_t;
    nacc_hdl.InFm.dims.c = input_ch;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = output_data;
    nacc_hdl.OutFm.dims.h = output_y;
    nacc_hdl.OutFm.dims.w = output_x;
    nacc_hdl.OutFm.dims.c = output_ch;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addrL = filter_data;
    nacc_hdl.Kernel.dims.h = kernel_y;
    nacc_hdl.Kernel.dims.w = kernel_x;
    nacc_hdl.Kernel.dims.c = output_ch;

    nacc_hdl.Kernel.dilation.h = dilation_y;
    nacc_hdl.Kernel.dilation.w = dilation_x;
    nacc_hdl.Kernel.stride.h = stride_y;
    nacc_hdl.Kernel.stride.w = stride_x;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = input_offset;
    nacc_hdl.ConParams.output_offset = out_offset;
    nacc_hdl.ConParams.padding.h = pad_y_t;
    nacc_hdl.ConParams.padding.w = pad_x_t;
    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    /* Broadcast configuration */
    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        if (output_y <= BASIC_BROADCAST_NUM) {
            nacc_hdl.Broadcast.nacc_mode  = 0;
        } else if ((output_ch) > 64 && (input_ch) != 3) {
            nacc_hdl.Broadcast.nacc_mode = 1;
        } else {
            nacc_hdl.Broadcast.nacc_mode = 2;
        }
    }

    nacc_hdl.ConParams.out_act.min = out_activation_min;
    nacc_hdl.ConParams.out_act.max = out_activation_max;

    // nacc_hdl.ConParams.actmode.lut_addr = ADDR32(sigmoidTable_q7);
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addrL = bias_data;
    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_ENABLE;

    nacc_hdl.QuantParams.mult_addrL = basic_output_mult;
    nacc_hdl.QuantParams.shift_addrL = basic_output_shift;
    nacc_hdl.QuantParams.quant_en = NACC_REG_NACC_CTRL_QUANT_EN_ENABLE;

    MFlushInvalDCache();
    DisableDCache();

    int8_t ret = NACC_Init(&nacc_hdl);
    if (ret != 0) {
        if (input_data_t != input_data) {
            free(input_data_t);
        }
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
        printf("nacc layer = %d\r\n", test_num);
        printf("input_dim = %dx%dx%d\r\n", input_y_t, input_x_t, input_ch);
        printf("filter_dims = %dx%dx%dx%d\r\n", output_ch, kernel_y, kernel_x, input_ch);
        printf("output_dims = %dx%dx%d\r\n", output_y, output_x, output_ch);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("origin pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x_t, pad_y_t);
        printf("input_offset = %d, out_offset = %d\r\n", input_offset, out_offset);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);

        printf("basic_input(%dx%dx%d):\n", input_y_t, input_x_t, input_ch);
        for (int i = 0; i < input_y_t * input_x_t * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)input_data_t[i]);
        }
        printf("\r\n");
        printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
        for (int i = 0; i < output_ch * kernel_y * kernel_x * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)filter_data[i]);
        }
        printf("\r\n");
        printf("basic_output_mult(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_mult[i]);
        }
        printf("\r\n");
        printf("basic_output_shift(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_shift[i]);
        }
        printf("\r\n");
        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", bias_data[i]);
        }
        printf("\r\n");
        printf("output(%dx%dx%d):\n", output_y, output_x, output_ch);
        for (int i = 0; i < output_y * output_x * output_ch; i++) {
            printf("0x%x,\n", (uint8_t)output_data[i]);
        }
        printf("\r\n");
        printf("Nacc regs:\r\n");
        for (int i = 0; i < 0xFF; i += 4) {
                printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
        }
    }
#endif

    if (input_data_t != input_data) {
        free(input_data_t);
    }
  }
  {
    output_data = basic_output_ref;
#if DEBUG_REF_LOG
    int8_t *pinput_data = input_data;
    int8_t *poutput_data = output_data;
#endif

scalar_handler:
    int32_t sum = 0;
    for (int i_batch = 0; i_batch < input_batches; i_batch++)
    {
        int8_t *out = output_data;

        for (int i_out_ch = 0; i_out_ch < output_ch; i_out_ch++)
        {
            for (int i_out_y = 0; i_out_y < output_y; i_out_y++)
            {
                for (int i_out_x = 0; i_out_x < output_x; i_out_x++)
                {
                    if (bias_data)
                    {
                        sum = bias_data[i_out_ch];
                    }
                    for (int32_t i_ker_y = 0; i_ker_y < kernel_y; i_ker_y++)
                    {
                        for (int32_t i_ker_x = 0; i_ker_x < kernel_x; i_ker_x++)
                        {
                            const int32_t base_idx_x = stride_x * i_out_x - pad_x;
                            const int32_t base_idx_y = stride_y * i_out_y - pad_y;
                            const int32_t k_y = base_idx_y + dilation_y * i_ker_y;
                            const int32_t k_x = base_idx_x + dilation_x * i_ker_x;
                            if (k_y >= 0 && k_y < input_y && k_x >= 0 && k_x < input_x)
                            {
                                for (int l = 0; l < input_ch; l++)
                                {
                                    sum +=
                                    (input_data[(k_y * input_x + k_x) * input_ch +l] + input_offset) * filter_data[i_out_ch * input_ch * kernel_x * kernel_y + (i_ker_y * kernel_x + i_ker_x) * input_ch + l];
                                }

                            }
                        }
                    }
                    sum = riscv_nn_requantize(sum, output_mult[i_out_ch], output_shift[i_out_ch]);
                    sum += out_offset;
                    sum = MAX(sum, out_activation_min);
                    sum = MIN(sum, out_activation_max);
                    out[i_out_ch + (i_out_y * output_x + i_out_x) * output_ch] = (int8_t)sum;
                }
            }

        }
        /* Advance to the next batch */
        input_data += (input_x * input_y * input_ch);
        output_data += (output_x * output_y * output_ch);

    }
#if DEBUG_REF_LOG
    if (test_num == LAYER_NUM) {
        printf("c layer = %d\r\n", test_num);
        printf("input_dim = %dx%dx%d\r\n", input_y, input_x, input_ch);
        printf("filter_dims = %dx%dx%dx%d\r\n", output_ch, kernel_y, kernel_x, input_ch);
        printf("output_dims = %dx%dx%d\r\n", output_y, output_x, output_ch);
        printf("out_activation_min = %d, out_activation_max = %d\r\n", out_activation_min, out_activation_max);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("input_offset = %d, out_offset = %d\r\n", input_offset, out_offset);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);

        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        for (int i = 0; i < input_y * input_x * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)pinput_data[i]);
        }
        printf("\r\n");
        printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
        for (int i = 0; i < output_ch * kernel_y * kernel_x * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)filter_data[i]);
        }
        printf("\r\n");
        printf("basic_output_mult(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_mult[i]);
        }
        printf("\r\n");
        printf("basic_output_shift(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", output_shift[i]);
        }
        printf("\r\n");
        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", bias_data[i]);
        }
        printf("\r\n");

        printf("output(%dx%dx%d):\n", output_y, output_x, output_ch);
        for (int i = 0; i < output_y * output_x * output_ch; i++) {
            printf("0x%x,\n", (uint8_t)poutput_data[i]);
        }
        printf("\r\n");
    }
#endif
  }
    // compare
    for (int i = 0; i < output_y * output_x * output_ch; i++) {
        if (basic_output_ref[i] != basic_output_nacc[i]) {
                printf("error: index = %d ref = 0x%x nacc = 0x%x\r\n", i, basic_output_ref[i], basic_output_nacc[i]);
                state0 = 0;
                break;
        }   
    }
    if (state0) {
        printf("loop%d conv cmp complete!\r\n", test_num);
    } else {
        printf("loop%d conv cmp error!\r\n", test_num);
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
