#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>

#define LED1 DT_ALIAS(myled1)
#define LED2 DT_ALIAS(myled2)
#define BUTTON1 DT_ALIAS(mybut1)
#define BUTTON2 DT_ALIAS(mybut2)

static const struct gpio_dt_spec my_led1 = GPIO_DT_SPEC_GET(LED1, gpios);
static const struct gpio_dt_spec my_led2 = GPIO_DT_SPEC_GET(LED2, gpios);
static const struct gpio_dt_spec my_button1 = GPIO_DT_SPEC_GET(BUTTON1, gpios);
static const struct gpio_dt_spec my_button2 = GPIO_DT_SPEC_GET(BUTTON2, gpios);

static struct gpio_callback button_cb_data;

void button_pressed(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    printk("Button Pressed \n");
}

int main(){
    
    gpio_pin_configure_dt(&my_led1, GPIO_OUTPUT);
    gpio_pin_configure_dt(&my_led2, GPIO_OUTPUT);

    gpio_pin_configure_dt(&my_button1, GPIO_INPUT);
    gpio_pin_configure_dt(&my_button2, GPIO_INPUT);

    gpio_pin_interrupt_configure_dt(&my_button1, GPIO_INT_EDGE_BOTH);
    gpio_init_callback(&button_cb_data, button_pressed, BIT(my_button1.pin));
    gpio_add_callback(my_button1.port, &button_cb_data);

    while(1){
        int value = gpio_pin_get_dt(&my_button2);
        gpio_pin_set_dt(&my_led1, value);
        gpio_pin_set_dt(&my_led2, value);
        k_msleep(500);
    }
}