#define DT_DRV_COMPAT custom_pcf8574_gpio

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gpio/gpio_utils.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/util.h>

#define PCF8574_NUM_PINS     8
#define PCF8574_ALL_RELEASED 0xFF

struct pcf8574_config
{
    struct gpio_driver_config common;
    struct i2c_dt_spec bus;
};

struct pcf8574_data
{
    struct gpio_driver_data common;
    struct k_mutex lock;
    uint8_t latch;
};

static int pcf8574_write_latch(const struct device *dev, uint8_t new_latch)
{
    const struct pcf8574_config *cfg = dev->config;
    struct pcf8574_data *data = dev->data
    int ret;

    ret = i2c_write_dt(&cfg->bus, &new_latch, 1);

    data->latch = new_latch;
    return 0;
}

static int pcf8574_pin_configure(const struct device *dev, gpio_pin_t pin, gpio_flag_t flag)
{
    struct pcf8574_data *data = dev->data;
    uint8_t latch;
    int ret;

    if(pin > PCF8574_NUM_PINS)
    {
        return -1;
    }

    if ((flag & GPIO_PULL_DOWN) != 0U)
    {
        return -1;
    }

    if (((flag & GPIO_SINGLE_ENDED) != 0U) && ((flag & GPIO_LINE_OPEN_DRAIN) == 0U))
    {
        return -1;
    }

    k_mutex_lock(&data->lock, K_FOREVER);

    latch = data->data;

    
}