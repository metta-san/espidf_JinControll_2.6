
#ifndef JINCONTROLL_H
#define JINCONTROLL_H



#include "driver/gpio.h"
#include "driver/ledc.h"

#include "esp_adc/adc_oneshot.h"



#define LED_PIN_DEFOULT GPIO_NUM_7



#ifdef _cplusplus
extern "C" {
#endif


// JC_SW

typedef struct {
    uint8_t pin;
    uint8_t led;
    bool bf;
    bool state;
}sw_state_t;

typedef struct {
    sw_state_t *sw_states;
    short len;
}jc_sw_handler_config_t;

void jc_sw_handler_init(jc_sw_handler_config_t *sw_config);
void jc_sw_handler_init(jc_sw_handler_config_t *sw_config);
void jc_sw_read(jc_sw_handler_config_t *sw_config);


// JC_ADC

typedef struct {
    int adc_chan;
    int adc_val;
}adc_state_t;

typedef struct {
    adc_state_t *adc_states;
    adc_oneshot_unit_handle_t adc_handle;
    short len;
}jc_adc_handler_config_t;


void jc_adc_init(jc_adc_handler_config_t *adc_config, int adc_unit, int adc_atten);
void jc_adc_read(jc_adc_handler_config_t *adc_config);


// JC_LEDC

typedef struct {
    uint8_t pin;
    int8_t chan;
    ledc_channel_config_t chan_cfg;
    int duty;
}ledc_state_t;

typedef struct {
    ledc_state_t *ledc_states;
    short len;
    ledc_channel_config_t chan_cfg_default;
    ledc_timer_config_t clk_cfg;
}jc_ledc_handler_config_t;


void jc_ledc_config(jc_ledc_handler_config_t *ledc_handler_cgf, int ledc_chan, int ledc_reso, int ledc_timer, int ledc_freq, int ledc_clk);
void jc_ledc_write(jc_ledc_handler_config_t* ledc_handler_cgf, int ledc_num, int duty);


void jcInit();
void jcUpdate();
int jc_get_adc(short num);
int jc_get_sw(short num);




int int12toval(int a, short clim, short c, short min, short max);



#ifdef _cplusplus
};
#endif

#endif
