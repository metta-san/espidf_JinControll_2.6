
#include "JinControll.h"

#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "esp_log.h"
#include "esp_err.h"

#include "main.h"
#include "GPIOPINconf.h"

const char* TAG = "main";



sw_state_t sws[SW_LEN] = {
    {.pin = SW_PIN_A},                      // , .led = LED_PIN_A 
    {.pin = SW_PIN_B},                      // , .led = LED_PIN_B 
    {.pin = SW_PIN_C},                      // , .led = LED_PIN_C
    {.pin = SW_PIN_D},                      // , .led = LED_PIN_D
    {.pin = SW_PIN_E},                      // , .led = LED_PIN_E
    {.pin = SW_PIN_F},                      // , .led = LED_PIN_F
    {.pin = SW_PIN_1},
    {.pin = SW_PIN_2}
};

jc_sw_handler_config_t sw_handler_cfg = {
    .sw_states = sws,
    .len = SW_LEN,
};



adc_state_t adcs[ADC_LEN] = {
    {.adc_chan = ADC_CHAN_1X},
    {.adc_chan = ADC_CHAN_1Y},
    {.adc_chan = ADC_CHAN_2X},
    {.adc_chan = ADC_CHAN_2Y},
};


jc_adc_handler_config_t adc_handler_cfg = {
    .adc_states = adcs,
    .len = ADC_LEN,
};



ledc_state_t leds[LED_LEN] = {
    {.pin = LED_PIN_A, .chan = LEDC_CH_A, .duty = 0},
    {.pin = LED_PIN_B, .chan = LEDC_CH_B, .duty = 0},
    {.pin = LED_PIN_C, .chan = LEDC_CH_C, .duty = 0},
    {.pin = LED_PIN_D, .chan = LEDC_CH_D, .duty = 0},
    {.pin = LED_PIN_E, .chan = LEDC_CH_E, .duty = 0},
    {.pin = LED_PIN_F, .chan = LEDC_CH_F, .duty = 0}
};

jc_ledc_handler_config_t ledc_handler_cfg = {
    .ledc_states = leds,
    .len = LED_LEN,
};




void app_main(void)
{
    jc_sw_handler_init(&sw_handler_cfg);
    jc_adc_init(&adc_handler_cfg, ADC_UNIT, ADC_ATTEN);
    jc_ledc_config(&ledc_handler_cfg, LEDC_CH, LEDC_RESOLUTION, LEDC_TIMER, LEDC_FREQ_HZ, LEDC_AUTO_CLK);


    while (true)
    {

        jc_sw_read(&sw_handler_cfg);

        jc_adc_read(&adc_handler_cfg);

        int a = adc_handler_cfg.adc_states->adc_val % 1024;

        jc_ledc_write(&ledc_handler_cfg, 0, a);

        //ESP_LOGI(TAG, "%d", sw_handler_cfg.sw_states->state);
        ESP_LOGI(TAG, "%d", a);
        

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
