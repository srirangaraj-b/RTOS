#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>

#define LED1 DT_ALIAS(myled1)
#define LED2 DT_ALIAS(myled2)

static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1, gpios);
static const struct gpio_dt_spec led2 = GPIO_DT_SPEC_GET(LED2, gpios);
    
K_MUTEX_DEFINE(led_mutex); //defining mutex

void led_on(void *p1, void *p2, void *p3)
{
    while(true)
    {
        k_mutex_lock(&led_mutex, K_FOREVER);
        
        gpio_pin_set_dt(&led1, 1);
        gpio_pin_set_dt(&led2, 1);
        printk("LED ON Inside Mutex \n");
        k_msleep(1000);

        k_mutex_unlock(&led_mutex);
        k_msleep(10);
    }
}

void led_off(void *p1, void *p2, void *p3)
{

    while(true)
    {
        k_mutex_lock(&led_mutex, K_FOREVER);
        gpio_pin_set_dt(&led1, 0);
        gpio_pin_set_dt(&led2, 0);
        printk("LED OFF Inside Mutex \n");
        k_msleep(1000);

        k_mutex_unlock(&led_mutex);
        k_msleep(10);
    }
}

K_THREAD_DEFINE(LED_ON, 1024, led_on, NULL, NULL, NULL, 5, 0, 100);
K_THREAD_DEFINE(LED_OFF, 1024, led_off, NULL, NULL, NULL, 5, 0, 100);

int main(void){

    gpio_pin_configure_dt(&led1, GPIO_OUTPUT);
    gpio_pin_configure_dt(&led2, GPIO_OUTPUT);

    while(true)
    {
        k_msleep(500);
    }

    return 0;
}