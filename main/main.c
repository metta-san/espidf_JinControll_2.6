

#include "JinControll.h"

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "esp_log.h"

#include "main.h"

const char* TAG = "main";



void app_main(void)
{
    jcInit();



    while (true)
    {
        jcUpdate();

        int a = int12toval(jc_get_adc(0), 200, 1900, 10,  4000);
        int b = int12toval(jc_get_adc(1), 200, 1975, 200, 4000);
        int c = int12toval(jc_get_adc(2), 200, 2045, 30,  4000);
        int d = int12toval(jc_get_adc(3), 200, 1978, 300, 4000);
        
        ESP_LOGI(TAG, "%d %d %d %d" "", a, b, c, d);

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

