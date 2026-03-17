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

    uint16_t ch_mult_exponent = generate_rand_1_int32(DW_CH_MULT_EXPONENT_MIN, DW_CH_MULT_EXPONENT_MAX);

    uint16_t output_ch = input_ch * (1 << ch_mult_exponent);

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

    int32_t output_offset = generate_rand_1_int32(BASIC_OUTPUT_OFFSET_MIN, BASIC_OUTPUT_OFFSET_MAX);
    int32_t output_activation_min = BASIC_OUT_ACTIVATION_MIN;
    int32_t output_activation_max = BASIC_OUT_ACTIVATION_MAX;

    int32_t input_offset = generate_rand_1_int32(BASIC_INPUT_OFFSET_MIN, BASIC_INPUT_OFFSET_MAX);

    int8_t *input = basic_input;
    int8_t *filter = basic_weights;
    int32_t *bias = basic_bias;
    int32_t *output_mult = basic_output_mult;
    int32_t *output_shift = basic_output_shift;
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
    nacc_hdl.FcnOps = NACC_DEPTHWISE_CONV;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = input;
    nacc_hdl.InFm.dims.h = input_y;
    nacc_hdl.InFm.dims.w = input_x;
    nacc_hdl.InFm.dims.c = input_ch;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = output;
    nacc_hdl.OutFm.dims.h = output_y;
    nacc_hdl.OutFm.dims.w = output_x;
    nacc_hdl.OutFm.dims.c = output_ch;
    /* Convolution kernel configuration */
    nacc_hdl.Kernel.addrL = filter;
    nacc_hdl.Kernel.dims.h = kernel_y;
    nacc_hdl.Kernel.dims.w = kernel_x;
    nacc_hdl.Kernel.dims.c = output_ch;
    nacc_hdl.Kernel.dilation.h = dilation_y;
    nacc_hdl.Kernel.dilation.w = dilation_x;
    nacc_hdl.Kernel.stride.h = stride_y;
    nacc_hdl.Kernel.stride.w = stride_x;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = input_offset;
    nacc_hdl.ConParams.output_offset = output_offset;
    nacc_hdl.ConParams.padding.h = pad_y;
    nacc_hdl.ConParams.padding.w = pad_x;
    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    if (nacc_hdl.Broadcast.nacc_num == 0) {
        nacc_hdl.Broadcast.nacc_mode = 0;
    } else {
        nacc_hdl.Broadcast.nacc_mode = 2;
    }

    nacc_hdl.ConParams.out_act.min = output_activation_min;
    nacc_hdl.ConParams.out_act.max = output_activation_max;

    /* Convolution parameters configuration */
    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.addrL = bias;
    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_ENABLE;

    nacc_hdl.QuantParams.mult_addrL = output_mult;
    nacc_hdl.QuantParams.shift_addrL = output_shift;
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
        printf("nacc dwconv layer = %d\r\n", test_num);
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
        printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
        printf("output_activation_min = %d, output_activation_max = %d\r\n", output_activation_min, output_activation_max);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("input_offset = %d, output_offset = %d\r\n", input_offset, output_offset);
        printf("ch_mult = %d\r\n", (1 << ch_mult_exponent));
        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", bias[i]);
        }
        printf("\r\n");

        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        for (int i = 0; i < input_y * input_x * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)input[i]);
        }
        printf("\r\n");
        printf("basic_weights(%dx%dx%d):\n", kernel_y, kernel_x, output_ch);
        for (int i = 0; i < kernel_y * kernel_x * output_ch; i++) {
            printf("0x%x,\n", (uint8_t)filter[i]);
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
        printf("output(%dx%dx%d):\n", output_y, output_x, output_ch);
        for (int i = 0; i < output_y * output_x * output_ch; i++) {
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
    output = basic_output_ref;
    int32_t ch_mult = output_ch / input_ch;
#if DEBUG_REF_LOG
    int8_t *pinput = input;
#endif

scalar_handler:
    int i_out = 0;
    for (int i_batch = 0; i_batch < input_batches; i_batch++)
    {
        for (int i_out_y = 0; i_out_y < output_y; i_out_y++)
        {
            const int16_t base_idx_y = (i_out_y * stride_y) - pad_y;
            for (int i_out_x = 0; i_out_x < output_x; i_out_x++)
            {
                const int16_t base_idx_x = (i_out_x * stride_x) - pad_x;
                for (int i_input_ch = 0; i_input_ch < input_ch; i_input_ch++)
                {
                    for (int i_ch_mult = 0; i_ch_mult < ch_mult; i_ch_mult++)
                    {
                        const int idx_out_ch = i_ch_mult + i_input_ch * ch_mult;
                        int32_t acc_0 = 0;

                        int ker_y_start;
                        int ker_x_start;
                        int ker_y_end;
                        int ker_x_end;

                        if (dilation_x > 1)
                        {
                            const int32_t start_x_max = (-base_idx_x + dilation_x - 1) / dilation_x;
                            ker_x_start = MAX(0, start_x_max);
                            const int32_t end_min_x = (input_x - base_idx_x + dilation_x - 1) / dilation_x;
                            ker_x_end = MIN(kernel_x, end_min_x);
                        }
                        else
                        {
                            ker_x_start = MAX(0, -base_idx_x);
                            ker_x_end = MIN(kernel_x, input_x - base_idx_x);
                        }

                        if (dilation_y > 1)
                        {
                            const int32_t start_y_max = (-base_idx_y + dilation_y - 1) / dilation_y;
                            ker_y_start = MAX(0, start_y_max);
                            const int32_t end_min_y = (input_y - base_idx_y + dilation_y - 1) / dilation_y;
                            ker_y_end = MIN(kernel_y, end_min_y);
                        }
                        else
                        {
                            ker_y_start = MAX(0, -base_idx_y);
                            ker_y_end = MIN(kernel_y, input_y - base_idx_y);
                        }

                        if (bias)
                        {
                            acc_0 = bias[idx_out_ch];
                        }

                        for (int i_ker_y = ker_y_start; i_ker_y < ker_y_end; i_ker_y++)
                        {
                            const int32_t idx_y = base_idx_y + dilation_y * i_ker_y;
                            for (int i_ker_x = ker_x_start; i_ker_x < ker_x_end; i_ker_x++)
                            {
                                const int32_t idx_x = base_idx_x + dilation_x * i_ker_x;
                                int32_t idx_0 = (idx_y * input_x + idx_x) * input_ch + i_input_ch;
                                int32_t ker_idx_0 = (i_ker_y * kernel_x + i_ker_x) * (input_ch * ch_mult) + idx_out_ch;

                                acc_0 += (input[idx_0] + input_offset) * filter[ker_idx_0];
                            }
                        }

                        /* Requantize and clamp output to provided range */
                        acc_0 = riscv_nn_requantize(acc_0, output_mult[idx_out_ch], output_shift[idx_out_ch]);
                        acc_0 += output_offset;
                        acc_0 = MAX(acc_0, output_activation_min);
                        acc_0 = MIN(acc_0, output_activation_max);

                        output[i_out++] = acc_0;
                    }
                }
            }
        }
        /* Advance to the next batch */
        input += (input_x * input_y * input_ch);
    }

#if DEBUG_REF_LOG
    if (test_num == LAYER_NUM) {
        printf("c depthwise layer = %d\r\n", test_num);
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        printf("basic_weights(%dx%dx%dx%d):\n", output_ch, kernel_y, kernel_x, input_ch);
        printf("basic_output(%dx%dx%d):\n", output_y, output_x, output_ch);
        printf("stride_x = %d, stride_y = %d\r\n", stride_x, stride_y);
        printf("dilation_x = %d, dilation_y = %d\r\n", dilation_x, dilation_y);
        printf("output_activation_min = %d, output_activation_max = %d\r\n", output_activation_min, output_activation_max);
        printf("pad_x = %d, pad_y = %d\r\n", pad_x, pad_y);
        printf("input_offset = %d, output_offset = %d\r\n", input_offset, output_offset);
        printf("ch_mult = %d\r\n", (1 << ch_mult_exponent));

        printf("basic_bias(%d):\n", output_ch);
        for (int i = 0; i < output_ch; i++) {
            printf("0x%x,\n", bias[i]);
        }
        printf("\r\n");
        printf("basic_input(%dx%dx%d):\n", input_y, input_x, input_ch);
        for (int i = 0; i < input_y * input_x * input_ch; i++) {
            printf("0x%x,\n", (uint8_t)pinput[i]);
        }
        printf("\r\n");
        printf("basic_weights(%dx%dx%d):\n", kernel_y, kernel_x, output_ch);
        for (int i = 0; i < kernel_y * kernel_x * output_ch; i++) {
            printf("0x%x,\n", (uint8_t)filter[i]);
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

        printf("output(%dx%dx%d):\n", output_y, output_x, output_ch);
        for (int i = 0; i < output_y * output_x * output_ch; i++) {
            printf("0x%x,\n", (uint8_t)output[i]);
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
        printf("loop%d dwconv cmp complete!\r\n", test_num);
    } else {
        printf("loop%d dwconv cmp error!\r\n", test_num);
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
