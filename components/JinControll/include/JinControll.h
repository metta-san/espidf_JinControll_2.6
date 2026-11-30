
#ifndef JINCONTROLL_H
#define JINCONTROLL_H



#include "driver/gpio.h"
#include "driver/ledc.h"

#include "esp_adc/adc_oneshot.h"



#define LED_PIN_DEFOULT GPIO_NUM_7



#ifdef _cplusplus
extern "C" {
#endif



typedef struct {
    uint8_t pin;
    uint8_t led;
    bool bf;
    bool state;
}sw_state_t;


typedef struct {
    sw_state_t *sw_state;
    short len;
}jc_sw_handler_config_t;

void jc_sw_handler_init(jc_sw_handler_config_t *sw_config);
void jc_sw_read(jc_sw_handler_config_t *sw_config);



typedef struct {
    int adc_chan;
    int adc_val;
}adc_state_t;

typedef struct {
    adc_state_t *adc_state;
    short len;
}jc_adc_handler_config_t;


void jc_adc_init(jc_adc_handler_config_t *adc_config, int adc_unit, int adc_atten);
void jc_adc_read(jc_adc_handler_config_t *adc_config);



typedef struct {
    uint8_t pin;
    int8_t ledc_chan;
    int duty;
}ledc_state_t;

typedef struct {
    ledc_state_t *led_state;
    short len;
}jc_ledc_handler_config_t;

ledc_channel_config_t* jc_ledc_config(int ledc_chan, int ledc_reso, int ledc_timer, int ledc_freq, int ledc_clk);





#ifdef _cplusplus
};
#endif

#endif
