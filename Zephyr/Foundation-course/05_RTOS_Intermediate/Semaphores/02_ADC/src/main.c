#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/adc.h>

#define LED      DT_ALIAS(my_led)
#define ADC_NODE DT_ALIAS(myadc)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED, gpios);
static const struct adc_dt_spec  adc = ADC_DT_SPEC_GET_BY_NAME(ADC_NODE, a2 );

static int16_t raw_a1;

static struct adc_sequence seq = {
    .buffer = &raw_a1,
    .buffer_size = sizeof(raw_a1),
};

K_SEM_DEFINE(my_sem, 0, 1);

void led_task(void *p1, void *p2, void *p3)
{
    while (true) {
        k_sem_take(&my_sem, K_FOREVER);
        gpio_pin_set_dt(&led, raw_a1 > 2000);
    }
}

void adc_task(void *p1, void *p2, void *p3)
{
    bool was_high = false;

    while (true) {
        if (adc_read_dt(&adc, &seq) == 0) {
            bool is_high = raw_a1 > 2000;

            if (is_high != was_high) {
                was_high = is_high;
                k_sem_give(&my_sem);
            }
        }
        k_msleep(50);
    }
}

K_THREAD_DEFINE(adc_thd, 1024, adc_task, NULL, NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(led_thd, 1024, led_task, NULL, NULL, NULL, 5, 0, 0);

int main(void)
{
    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

    if (!adc_is_ready_dt(&adc)) {
        return 0;
    }
    adc_channel_setup_dt(&adc);
    adc_sequence_init_dt(&adc, &seq);

    while (true) {
        k_msleep(500);
    }
    return 0;
}