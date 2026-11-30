
#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "esp_err.h"


#include "JinControll.h"


#include "main.h"
#include "GPIOPINconf.h"


int adc_input[4];


sw_state sws[SW_LEN] = {
    {.pin = SW_PIN_A},                      // , .led = LED_PIN_A 
    {.pin = SW_PIN_B},                      // , .led = LED_PIN_B 
    {.pin = SW_PIN_C},                      // , .led = LED_PIN_C
    {.pin = SW_PIN_D},                      // , .led = LED_PIN_D
    {.pin = SW_PIN_E},                      // , .led = LED_PIN_E
    {.pin = SW_PIN_F},                      // , .led = LED_PIN_F
    {.pin = SW_PIN_1},
    {.pin = SW_PIN_2}
};

led_state leds[LED_LEN] = {
    {.pin = LED_PIN_A, .ledc_chan = LEDC_CH_A, .duty = 0},
    {.pin = LED_PIN_B, .ledc_chan = LEDC_CH_B, .duty = 0},
    {.pin = LED_PIN_C, .ledc_chan = LEDC_CH_C, .duty = 0},
    {.pin = LED_PIN_D, .ledc_chan = LEDC_CH_D, .duty = 0},
    {.pin = LED_PIN_E, .ledc_chan = LEDC_CH_E, .duty = 0},
    {.pin = LED_PIN_F, .ledc_chan = LEDC_CH_F, .duty = 0}
};

ledc_channel_config_t ledc_channels[6];


void sw_init() {
    uint64_t mask = 0ULL;
    for (uint8_t i = 0; i < SW_LEN; i++) mask |= (1ULL << sws[i].pin);
    gpio_config_t sw_conf = {
        .pin_bit_mask = mask,
        .mode = GPIO_MODE_INPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&sw_conf);
    printf("btnInitSuccess.\n");
}

void led_init() {
    uint64_t mask = 0ULL;
    for (uint8_t i = 0; i < LED_LEN; i++) mask |= (1ULL << leds[i].pin);
    gpio_config_t led_conf = {
        .pin_bit_mask = mask,
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&led_conf);
}

adc_oneshot_unit_handle_t adc_handle;

void adc_init() {
    adc_oneshot_unit_init_cfg_t unit_config = {
        .unit_id = ADC_UNIT,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT
    };

    adc_oneshot_new_unit(&unit_config, &adc_handle);

    adc_oneshot_chan_cfg_t config = {
        .bitwidth   = ADC_BITWIDTH_12,
        .atten      = ADC_ATTEN
    };
    adc_oneshot_config_channel(adc_handle, ADC_CHAN_1X, &config);
    adc_oneshot_config_channel(adc_handle, ADC_CHAN_1Y, &config);
    adc_oneshot_config_channel(adc_handle, ADC_CHAN_2X, &config);
    adc_oneshot_config_channel(adc_handle, ADC_CHAN_2Y, &config);
}
// leds[i].duty

void sw_read(sw_state* ss) {
    for (int i = 0; i < SW_LEN; i++) {
        bool lv = !gpio_get_level(ss->pin);
        if (ss->bf != lv) {
            ss->bf = lv;
            if (lv) {
                leds[i].duty = 1000;
            }
        }
        ss->state = lv;
        if (ss->led) gpio_set_level(ss->led, ss->state);
        ss++;
    }
}

void adc_read(int* adc_p) {
    adc_oneshot_read(adc_handle, ADC_CHAN_1X, adc_p++);
    adc_oneshot_read(adc_handle, ADC_CHAN_1Y, adc_p++);
    adc_oneshot_read(adc_handle, ADC_CHAN_2X, adc_p++);
    adc_oneshot_read(adc_handle, ADC_CHAN_2Y, adc_p++);
}

ledc_channel_config_t chan_conf;

void ledc_init() {
    ledc_timer_config_t timer_conf = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_RESOLUTION,
        .timer_num = LEDC_TIMER,
        .freq_hz = LEDC_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_conf));

    const ledc_channel_config_t chan_conf = {
        .gpio_num = LED_PIN_A,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CH,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LEDC_TIMER,
        .duty = 0,
        .hpoint = 0
    };
}

void ledc_chan_init(ledc_channel_config_t* conf, int gpio, int chan) {
    *conf = chan_conf;
    conf->gpio_num = gpio;
    conf->channel  = chan;
    ESP_ERROR_CHECK(ledc_channel_config(conf));
}

void ledc_write(int ledc_ch, int duty) {
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, ledc_ch, duty));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, ledc_ch));
}

void app_main(void)
{
    sw_init();
    adc_init();
    led_init();
    ledc_init();

    for (int i = 0; i < LED_LEN; i++) {
        ledc_chan_init(&(ledc_channels[i]), leds[i].pin, leds[i].ledc_chan);
    }

    unsigned int duty = 0;

    while (true)
    {
        duty += 32;
        if (duty > 1023) duty = 0;

        adc_read(adc_input);
        sw_read(sws);

        for (int i = 0; i < LED_LEN; i++) {
            // leds[i].duty = ((duty-(i*(1024/6))) % 1024);
            leds[i].duty *= 0.9f;
            ledc_write(leds[i].ledc_chan, leds[i].duty);
        }
        
        //ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CH, duty));
        //ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CH));
        printf("%4d", duty);

        // adc_log_out
        printf("adcinput: %4d %4d %4d %4d  ", adc_input[0], adc_input[1], adc_input[2], adc_input[3]);
        // sw_log_out
        printf("btna: ");

        for (uint8_t i = 0; i < SW_LEN; i++) {
            printf(" btn%d: %d", i, sws[i].state);
        }
        printf("\n");

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
