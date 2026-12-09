#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/adc.h>

#define MYADC DT_ALIAS(myadc)
#define LED DT_ALIAS(myled1)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED, gpios);
static const struct                