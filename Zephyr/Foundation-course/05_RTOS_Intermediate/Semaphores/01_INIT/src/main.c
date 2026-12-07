#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>

#define LED DT_ALIAS(my_led)
#define BUTTON DT_ALIAS(my_button)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED, gpios);
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(BUTTON, gpios);

K_SEM_DEFINE(my_sem, 0, 1); // (semaphore_name, initial_value, limit) 

//Creating 2 Threads

//1-button thread get the button state

void button_task(void *p1, void *p2, void *p3)
{
    int previous_state = 0;

    while (true)
    {
        int present_state = gpio_pin_get_dt(&button);
        if (previous_state != present_state)
        {
            previous_state = present_state;
            k_sem_give(&my_sem);
        }
    }
}

void led_task(void *p1, void *p2, void *p3)
{
    while(true)
    {
        k_sem_take(&my_sem, K_FOREVER);
        gpio_pin_toggle_dt(&led);
        
    }
}

//creating 2 threads and starting it

K_THREAD_DEFINE(button_thd, 1024, button_task, NULL, NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(led_thd, 1024, led_task, NULL, NULL, NULL, 5, 0, 0);

int main(void)
{
    gpio_pin_configure_dt(&led, GPIO_OUTPUT);
    gpio_pin_configure_dt(&button, GPIO_INPUT);

    while(true){
        k_msleep(500);
    }

    return 0;
}