#ifndef JINCONTROLL_H
#define JINCONTROLL_H


#ifdef _cplusplus
extern "C" {
#endif





typedef struct {
    uint8_t pin;
    uint8_t led;
    bool bf;
    bool state;
}sw_state;

typedef struct {
    uint8_t pin;
    int8_t ledc_chan;
    int duty;
}led_state;




#ifdef _cplusplus
}
#endif

#endif
