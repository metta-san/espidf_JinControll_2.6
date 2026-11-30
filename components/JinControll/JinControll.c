
#include "JinControll.h"

#include "driver/gpio.h"
#include "driver/ledc.h"

#include "esp_adc/adc_oneshot.h"



void jc_sw_handler_init(jc_sw_handler_config_t *sw_config)
{
    uint64_t mask = 0ULL;
    for (uint8_t i = 0; i < sw_config->len; i++) mask |= (1ULL << sw_config->sw_state->pin);
    gpio_config_t sw_conf = {
        .pin_bit_mask = mask,
        .mode = GPIO_MODE_INPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&sw_conf);
}

void jc_sw_read(jc_sw_handler_config_t *sw_config)
{
    for (int i = 0; i < sw_config->len; i++) {
        bool lv = !gpio_get_level(sw_config->sw_state->pin);
        if (sw_config->sw_state->bf != lv) {
            sw_config->sw_state->bf = lv;
            // ボタン押下時コード
        }
        sw_config->sw_state->state = lv;
        if (sw_config->sw_state->led) gpio_set_level(sw_config->sw_state->led, sw_config->sw_state->state);
        sw_config->sw_state++;
    }
}



adc_oneshot_unit_handle_t adc_handle;



void jc_adc_init(jc_adc_handler_config_t *adc_config, int adc_unit, int adc_atten)
{
    adc_oneshot_unit_init_cfg_t unit_config = {
        .unit_id = adc_unit,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT
    };

    adc_oneshot_new_unit(&unit_config, &adc_handle);

    adc_oneshot_chan_cfg_t config = {
        .bitwidth   = ADC_BITWIDTH_12,
        .atten      = adc_atten
    };
    adc_oneshot_config_channel(adc_handle, adc_config->adc_state->adc_chan, &config);
}


void jc_adc_read(jc_adc_handler_config_t *adc_config)
{
    adc_oneshot_read(adc_handle, adc_config->adc_state->adc_chan, &adc_config->adc_state->adc_val);
}





#define ADC_UNIT        ADC_UNIT_1          // ADC1
#define ADC_BITWIDTH    ADC_BITWIDTH_12     // 12-bit resolution (0-4095)
#define ADC_ATTEN       ADC_ATTEN_DB_12     // ~3.3V full-scale voltage

#define LEDC_FREQ_HZ 2000
#define LEDC_RESOLUTION LEDC_TIMER_10_BIT
#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_CH LEDC_CHANNEL_0


ledc_channel_config_t chan_conf = {};

void ledc_init(int ledc_chan_default, ) {
    ledc_timer_config_t timer_conf = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_RESOLUTION,
        .timer_num = LEDC_TIMER,
        .freq_hz = LEDC_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_conf));

    const ledc_channel_config_t chan_conf = {
        .gpio_num = LED_PIN_DEFOULT,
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
