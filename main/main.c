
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

        int a = jc_get_adc(0);
        int b = jc_get_adc(1);
        int c = jc_get_adc(2);
        int d = jc_get_adc(3);
        
        ESP_LOGI(TAG, "%d %d %d %d" "", a, b, c, d);

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

