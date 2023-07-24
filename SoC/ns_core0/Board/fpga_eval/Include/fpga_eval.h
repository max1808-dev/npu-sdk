
#ifndef _BOARD_FPGA_EVAL_H_
#define _BOARD_FPGA_EVAL_H_

#ifdef __cplusplus
 extern "C" {
#endif

#include "ns_sdk_soc.h"

/* exported types */
typedef enum 
{
    LED1 = 0,
    LED2 = 1,
    LED3 = 2,
} led_typedef_enum;

typedef enum 
{
    KEY_A = 0,
    KEY_B = 1,
    KEY_C = 2,
    KEY_D = 3,
    KEY_CET = 4
} key_typedef_enum;

typedef enum 
{
    KEY_MODE_GPIO = 0,
    KEY_MODE_EXTI = 1
} keymode_typedef_enum;

#define SOC_BUTTON_1_IRQn           SOC_INT49_IRQn
#define SOC_BUTTON_2_IRQn           SOC_INT50_IRQn

#define SOC_BUTTON_1_HANDLER        eclic_irq49_handler
#define SOC_BUTTON_2_HANDLER        eclic_irq50_handler

#define SOC_LED_RED_GPIO_OFS        19
#define SOC_LED_GREEN_GPIO_OFS      21
#define SOC_LED_BLUE_GPIO_OFS       22
#define SOC_BUTTON_1_GPIO_OFS       30
#define SOC_BUTTON_2_GPIO_OFS       31

#define SOC_LED_RED_GPIO_MASK       (1<<SOC_LED_RED_GPIO_OFS)
#define SOC_LED_GREEN_GPIO_MASK     (1<<SOC_LED_GREEN_GPIO_OFS)
#define SOC_LED_BLUE_GPIO_MASK      (1<<SOC_LED_BLUE_GPIO_OFS)
#define SOC_BUTTON_1_GPIO_MASK      (1<<SOC_BUTTON_1_GPIO_OFS)
#define SOC_BUTTON_2_GPIO_MASK      (1<<SOC_BUTTON_2_GPIO_OFS)
#define SOC_BUTTON_GPIO_MASK        (SOC_BUTTON_1_GPIO_MASK | SOC_BUTTON_2_GPIO_MASK)
#define SOC_LED_GPIO_MASK           (SOC_LED_RED_GPIO_MASK | SOC_LED_GREEN_GPIO_MASK | SOC_LED_BLUE_GPIO_MASK)

#define ADVANCED_TIMER0_TIM_ETR_PAD_SEL      PAD15
                
#define ADVANCED_TIMER0_TIM_BKIN_PAD_SEL      PAD16
                
#define ADVANCED_TIMER0_TIM_CH1_PAD_SEL      PAD17
                
#define ADVANCED_TIMER0_TIM_CH2_PAD_SEL      PAD18
                
#define ADVANCED_TIMER0_TIM_CH3_PAD_SEL      PAD19
                
#define ADVANCED_TIMER0_TIM_CH4_PAD_SEL      PAD20
                
#define ADVANCED_TIMER0_TIM_CH1N_PAD_SEL      PAD21
                
#define ADVANCED_TIMER0_TIM_CH2N_PAD_SEL      PAD22
                
#define ADVANCED_TIMER0_TIM_CH3N_PAD_SEL      PAD23
                
#define ADVANCED_TIMER0_TIM_CH4N_PAD_SEL      PAD24
                
#define LGPIO0_IO_PORT_PINS_0_PAD_SEL      PAD13
                
#define LGPIO0_IO_PORT_PINS_1_PAD_SEL      PAD14
                
#define LGPIO0_IO_PORT_PINS_2_PAD_SEL      PAD15
                
#define LGPIO0_IO_PORT_PINS_3_PAD_SEL      PAD16
                
#define LGPIO0_IO_PORT_PINS_4_PAD_SEL      PAD14
                
#define LGPIO0_IO_PORT_PINS_5_PAD_SEL      PAD15
                
#define LGPIO0_IO_PORT_PINS_6_PAD_SEL      PAD16
                
#define LGPIO0_IO_PORT_PINS_7_PAD_SEL      PAD17
                
#define LGPIO0_IO_PORT_PINS_8_PAD_SEL      PAD18
                
#define LGPIO0_IO_PORT_PINS_9_PAD_SEL      PAD19
                
#define LGPIO0_IO_PORT_PINS_10_PAD_SEL      PAD20
                
#define LGPIO0_IO_PORT_PINS_11_PAD_SEL      PAD21
                
#define LGPIO0_IO_PORT_PINS_12_PAD_SEL      PAD22
                
#define LGPIO0_IO_PORT_PINS_13_PAD_SEL      PAD23
                
#define LGPIO0_IO_PORT_PINS_14_PAD_SEL      PAD24
                
#define LGPIO0_IO_PORT_PINS_15_PAD_SEL      PAD25
                
#define LGPIO0_IO_PORT_PINS_16_PAD_SEL      PAD26
                
#define LGPIO0_IO_PORT_PINS_17_PAD_SEL      PAD27
                
#define LGPIO0_IO_PORT_PINS_18_PAD_SEL      PAD28
                
#define LGPIO0_IO_PORT_PINS_19_PAD_SEL      PAD29
                
#define LGPIO0_IO_PORT_PINS_20_PAD_SEL      PAD30
                
#define LGPIO0_IO_PORT_PINS_21_PAD_SEL      PAD31
                
#define LGPIO0_IO_PORT_PINS_22_PAD_SEL      PAD32
                
#define LGPIO0_IO_PORT_PINS_23_PAD_SEL      PAD33
                
#define LGPIO0_IO_PORT_PINS_24_PAD_SEL      PAD34
                
#define LGPIO0_IO_PORT_PINS_25_PAD_SEL      PAD35
                
#define LGPIO0_IO_PORT_PINS_26_PAD_SEL      PAD36
                
#define LGPIO0_IO_PORT_PINS_27_PAD_SEL      PAD37
                
#define LGPIO0_IO_PORT_PINS_28_PAD_SEL      PAD38
                
#define LGPIO0_IO_PORT_PINS_29_PAD_SEL      PAD39
                
#define LGPIO0_IO_PORT_PINS_30_PAD_SEL      PAD40
                
#define LGPIO0_IO_PORT_PINS_31_PAD_SEL      PAD41

#define I2C1_SCL_PAD_SEL      PAD11
                
#define I2C1_SDA_PAD_SEL      PAD12
                
#define QSPI1_SCK_PAD_SEL      PAD0
                
#define QSPI1_CS_0_PAD_SEL      PAD1
                
#define QSPI1_DQ_0_PAD_SEL      PAD2
                
#define QSPI1_DQ_1_PAD_SEL      PAD3
                
#define QSPI1_DQ_2_PAD_SEL      PAD4
                
#define QSPI1_DQ_3_PAD_SEL      PAD5
                
#define QSPI1_DQ_4_PAD_SEL      PAD41
                
#define QSPI1_DQ_5_PAD_SEL      PAD42
                
#define QSPI1_DQ_6_PAD_SEL      PAD43
                
#define QSPI1_DQ_7_PAD_SEL      PAD44
                
#define QSPI2_SCK_PAD_SEL      PAD22
                
#define QSPI2_CS_0_PAD_SEL      PAD23
                
#define QSPI2_DQ_0_PAD_SEL      PAD24
                
#define QSPI2_DQ_1_PAD_SEL      PAD25
                
#define QSPI2_DQ_2_PAD_SEL      PAD26
                
#define QSPI2_DQ_3_PAD_SEL      PAD27
                
#define QSPI2_DQ_4_PAD_SEL      PAD45
                
#define QSPI2_DQ_5_PAD_SEL      PAD46
                
#define QSPI2_DQ_6_PAD_SEL      PAD47
                
#define QSPI2_DQ_7_PAD_SEL      PAD48

void Nuclei_EvalLedInit(led_typedef_enum lednum);
void Nuclei_EvalLedOn(led_typedef_enum lednum);
void Nuclei_EvalLedOff(led_typedef_enum lednum);
void Nuclei_EvalLedToggle(led_typedef_enum lednum);

#ifdef __cplusplus
}
#endif
#endif
