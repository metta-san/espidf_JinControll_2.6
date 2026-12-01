
#include "GPIOPINconf.h"
#include "JinControll.h"

#include "driver/gpio.h"
#include "driver/ledc.h"

#include "esp_adc/adc_oneshot.h"




int clamp_int(int val, int min, int max) {
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

int map_int(int x, int in_min, int in_max, int out_min, int out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}








// JC_SW

void jc_sw_handler_init(jc_sw_handler_config_t *sw_config)
{
    uint64_t mask = 0ULL;
    for (uint8_t i = 0; i < sw_config->len; i++) mask |= (1ULL << sw_config->sw_states->pin);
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
        bool lv = !gpio_get_level(sw_config->sw_states[i].pin);
        if (sw_config->sw_states[i].bf != lv) {
            sw_config->sw_states[i].bf = lv;
            // ボタン押下時コード
        }
        sw_config->sw_states[i].state = lv;
        //if (sw_config->sw_states->led) gpio_set_level(sw_config->sw_states->led, sw_config->sw_states->state);
    }
}



void jc_led_init(jc_ledc_handler_config_t *ledc_config) {
    uint64_t mask = 0ULL;
    for (uint8_t i = 0; i < ledc_config->len; i++) mask |= (1ULL << ledc_config->ledc_states[i].pin);
    gpio_config_t gpio_cfg = {
        .pin_bit_mask = mask,
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    
    gpio_config(&gpio_cfg);
}



// JC_ADC

adc_oneshot_unit_handle_t adc_handle;

void jc_adc_init(jc_adc_handler_config_t *adc_config, int adc_unit, int adc_atten)
{
    adc_oneshot_unit_init_cfg_t unit_config = {
        .unit_id = adc_unit,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT
    };

    adc_oneshot_new_unit(&unit_config, &adc_config->adc_handle);

    adc_oneshot_chan_cfg_t config = {
        .bitwidth   = ADC_BITWIDTH_12,
        .atten      = adc_atten
    };
    for (int i = 0; i < adc_config->len; i++)
    {
        adc_oneshot_config_channel(adc_config->adc_handle, adc_config->adc_states[i].adc_chan, &config);
    }
}


void jc_adc_read(jc_adc_handler_config_t *adc_config)
{
    for (int i = 0; i < adc_config->len; i++)
    {
        adc_oneshot_read(adc_config->adc_handle, adc_config->adc_states[i].adc_chan, &adc_config->adc_states[i].adc_val);
    }
}


// JC_LEDC

void jc_ledc_config(jc_ledc_handler_config_t *ledc_handler_cgf, int ledc_chan, int ledc_reso, int ledc_timer, int ledc_freq, int ledc_clk)
{

    ledc_handler_cgf->clk_cfg.speed_mode = LEDC_LOW_SPEED_MODE;
    ledc_handler_cgf->clk_cfg.duty_resolution = ledc_reso;
    ledc_handler_cgf->clk_cfg.timer_num = ledc_timer;
    ledc_handler_cgf->clk_cfg.freq_hz = ledc_freq;
    ledc_handler_cgf->clk_cfg.clk_cfg = ledc_clk;

    ESP_ERROR_CHECK(ledc_timer_config(&ledc_handler_cgf->clk_cfg));

    ledc_handler_cgf->chan_cfg_default.gpio_num = LED_PIN_DEFOULT;
    ledc_handler_cgf->chan_cfg_default.speed_mode = LEDC_LOW_SPEED_MODE;
    ledc_handler_cgf->chan_cfg_default.channel = ledc_chan;
    ledc_handler_cgf->chan_cfg_default.intr_type = LEDC_INTR_DISABLE;
    ledc_handler_cgf->chan_cfg_default.timer_sel = ledc_timer;
    ledc_handler_cgf->chan_cfg_default.duty = 0;
    ledc_handler_cgf->chan_cfg_default.hpoint = 0;

    for (short i = 0; i < ledc_handler_cgf->len; i++)
    {
        ledc_handler_cgf->ledc_states[i].chan_cfg = ledc_handler_cgf->chan_cfg_default;
        ledc_handler_cgf->ledc_states[i].chan_cfg.gpio_num = ledc_handler_cgf->ledc_states[i].pin;
        ledc_handler_cgf->ledc_states[i].chan_cfg.channel = ledc_handler_cgf->ledc_states[i].chan;
        ESP_ERROR_CHECK(ledc_channel_config(&ledc_handler_cgf->ledc_states[i].chan_cfg));
        
    }
}



void jc_ledc_write(jc_ledc_handler_config_t* ledc_handler_cgf, int ledc_num, int duty)
{
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, ledc_handler_cgf->ledc_states[ledc_num].chan, duty));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, ledc_handler_cgf->ledc_states[ledc_num].chan));
}







// ============================================================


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




void jcInit()
{
    jc_sw_handler_init(&sw_handler_cfg);
    jc_adc_init(&adc_handler_cfg, ADC_UNIT, ADC_ATTEN);
    jc_ledc_config(&ledc_handler_cfg, LEDC_CH, LEDC_RESOLUTION, LEDC_TIMER, LEDC_FREQ_HZ, LEDC_AUTO_CLK);
}

void jcUpdate()
{
    jc_sw_read(&sw_handler_cfg);

    jc_adc_read(&adc_handler_cfg);
}



int jc_get_sw(short num)
{
    return sw_handler_cfg.sw_states[num].state;
}

int int12toval(int a, short clim, short c, short min, short max) {
    if (a>c) {
        a = clamp_int(map_int(abs(a), c + clim, max, 0, 127), 0, 127);
    }
    else {
        a = clamp_int(map_int(abs(a), min, c - clim, -128, 0), -128, 0);
    }
    return a;
}


int jc_get_adc(short num)
{
    return adc_handler_cfg.adc_states[num].adc_val;
    // int12toval(adc_handler_cfg.adc_states[num].adc_val, ADC_OFFSET_CENTER_LIMIT, ADC_OFFSET_CENTER, ADC_OFFSET_MIN, ADC_OFFSET_MAX);
}

