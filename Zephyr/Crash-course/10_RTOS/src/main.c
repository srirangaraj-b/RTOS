#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>

#define LED1   DT_ALIAS(led1)
#define LED2   DT_ALIAS(led2)
#define BUZZER DT_ALIAS(buzzer)

static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1, gpios);
static const struct gpio_dt_spec led2 = GPIO_DT_SPEC_GET(LED2, gpios);
static const struct gpio_dt_spec buzzer = GPIO_DT_SPEC_GET(BUZZER, gpios);

struct k_thread led1_thread_data;
struct k_thread led2_thread_data;
struct k_thread buzzer_thread_data;

K_THREAD_STACK_DEFINE(led1_stack, 1024);
K_THREAD_STACK_DEFINE(led2_stack, 1024);
K_THREAD_STACK_DEFINE(buzzer_stack, 1024);


void led1_thread(void *p1, void *p2, void *p3)
{
    gpio_pin_configure_dt(&led1, GPIO_OUTPUT_INACTIVE);

    while (1) {
        gpio_pin_toggle_dt(&led1);

        printk("Thread 1: LED1 toggled\n");

        k_msleep(500);
    }
}

void led2_thread(void *p1, void *p2, void *p3)
{
    gpio_pin_configure_dt(&led2, GPIO_OUTPUT_INACTIVE);

    while (1) {
        gpio_pin_toggle_dt(&led2);

        printk("Thread 2: LED2 toggled\n");

        k_msleep(1000);
    }
}

void buzzer_thread(void *p1, void *p2, void *p3)
{
    gpio_pin_configure_dt(&buzzer, GPIO_OUTPUT_INACTIVE);

    while (1) {
        k_msleep(3000);

        printk("Thread 3: BEEP!\n");

        gpio_pin_set_dt(&buzzer, 1);

        k_msleep(100);

        gpio_pin_set_dt(&buzzer, 0);
    }
}

int main(void)
{
k_thread_create(&led1_thread_data, led1_stack, 1024, led1_thread, NULL, NULL, NULL, 5, 0, K_NO_WAIT);
k_thread_create(&led2_thread_data, led2_stack, 1024, led2_thread, NULL, NULL, NULL, 5, 0, K_NO_WAIT);
k_thread_create(&buzzer_thread_data, buzzer_stack, 1024, buzzer_thread, NULL, NULL, NULL, 5, 0, K_NO_WAIT);

// k_thread_create(
//     &buzzer_thread_data,                   1. Thread control block
//     buzzer_stack,                          2. Thread stack
//     K_THREAD_STACK_SIZEOF(buzzer_stack),   3. Stack size
//     buzzer_thread,                         4. Thread function
//     NULL,                                  5. Argument 1
//     NULL,                                  6. Argument 2
//     NULL,                                  7. Argument 3
//     5,                                     8. Priority
//     0,                                     9. Thread options
//     K_NO_WAIT                              10. Start immediately
// );

    return 0;
}