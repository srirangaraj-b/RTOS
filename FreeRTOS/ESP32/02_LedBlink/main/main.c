#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED1 GPIO_NUM_2
#define LED2 GPIO_NUM_4

void app_main(void)
{
    gpio_reset_pin(LED1);
    gpio_set_direction(LED1, GPIO_MODE_OUTPUT);
    gpio_reset_pin(LED2);
    gpio_set_direction(LED2, GPIO_MODE_OUTPUT);

    while (1)
    {
        gpio_set_level(LED1, 1);
        gpio_set_level(LED2, 0);
        //vTaskDelay(500);
        vTaskDelay(pdMS_TO_TICKS(500)); //vTaskDelay always put delay in tick count not millisecond so pdMS_TO_TICK conver the milliesecond to ticks
        gpio_set_level(LED1, 0);
        gpio_set_level(LED2, 1);
        //vTaskDelay(500);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}