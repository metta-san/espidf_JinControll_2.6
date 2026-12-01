#ifndef GPIOPINCONF_H
#define GPIOPINCONF_H

#include "driver/gpio.h"
#include "driver/ledc.h"

#include "esp_adc/adc_oneshot.h"

#define LED_PIN_A GPIO_NUM_7
#define LED_PIN_B GPIO_NUM_17
#define LED_PIN_C GPIO_NUM_46
#define LED_PIN_D GPIO_NUM_45
#define LED_PIN_E GPIO_NUM_47
#define LED_PIN_F GPIO_NUM_41



#define SW_LEN 8
#define LED_LEN 6
#define ADC_LEN 4

// スイッチピン
#define SW_PIN_A GPIO_NUM_15
#define SW_PIN_B GPIO_NUM_16
#define SW_PIN_C GPIO_NUM_3
#define SW_PIN_D GPIO_NUM_48
#define SW_PIN_E GPIO_NUM_21
#define SW_PIN_F GPIO_NUM_40

#define SW_PIN_1 GPIO_NUM_6
#define SW_PIN_2 GPIO_NUM_42

#define LED_PIN_A GPIO_NUM_7
#define LED_PIN_B GPIO_NUM_17
#define LED_PIN_C GPIO_NUM_46
#define LED_PIN_D GPIO_NUM_45
#define LED_PIN_E GPIO_NUM_47
#define LED_PIN_F GPIO_NUM_41




#define ADC_CHAN_1X     ADC_CHANNEL_3
#define ADC_CHAN_1Y     ADC_CHANNEL_4
#define ADC_CHAN_2X     ADC_CHANNEL_0
#define ADC_CHAN_2Y     ADC_CHANNEL_1




// ledc

#define LEDC_CH_A LEDC_CHANNEL_0
#define LEDC_CH_B LEDC_CHANNEL_1
#define LEDC_CH_C LEDC_CHANNEL_2
#define LEDC_CH_D LEDC_CHANNEL_3
#define LEDC_CH_E LEDC_CHANNEL_4
#define LEDC_CH_F LEDC_CHANNEL_5






#define ADC_UNIT        ADC_UNIT_1          // ADC1
#define ADC_BITWIDTH    ADC_BITWIDTH_12     // 12-bit resolution (0-4095)
#define ADC_ATTEN       ADC_ATTEN_DB_12     // ~3.3V full-scale voltage

#define LEDC_FREQ_HZ 2000
#define LEDC_RESOLUTION LEDC_TIMER_10_BIT
#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_CH LEDC_CHANNEL_0

#endif

