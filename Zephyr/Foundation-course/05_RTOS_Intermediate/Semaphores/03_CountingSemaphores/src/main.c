#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>

#define MAX_SLOT 2

#define LED1 DT_ALIAS(my_led1)
#define LED2 DT_ALIAS(my_led2)

#define BUTTON1 DT_ALIAS(my_button1)
#define BUTTON2 DT_ALIAS(my_button2)

#define TENS DT_NODELABEL(pcf_20)
#define UNIT DT_NODELABEL(pcf_21)

static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1, gpios);
static const struct gpio_dt_spec led2 = GPIO_DT_SPEC_GET(LED2, gpios);
static const struct gpio_dt_spec button1 = GPIO_DT_SPEC_GET(BUTTON1, gpios);
static const struct gpio_dt_spec button2 = GPIO_DT_SPEC_GET(BUTTON2, gpios);

static const struct i2c_dt_spec tens = I2C_DT_SPEC_GET(TENS);
static const struct i2c_dt_spec unit = I2C_DT_SPEC_GET(UNIT);

static const uint8_t seg[10] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7c, 0x07, 0x7f, 0x67};

K_SEM_DEFINE(mysem, MAX_SLOT, MAX_SLOT);

/* Helper to update the 2 LEDs and 7-segment displays based on free slots */
void update_display(void)
{
    unsigned int free_slots = k_sem_count_get(&mysem);

    /* LEDs glow to show free spaces */
    gpio_pin_set_dt(&led1, (free_slots >= 1) ? 1 : 0);
    gpio_pin_set_dt(&led2, (free_slots >= 2) ? 1 : 0);

    /* Update 7-segment displays (Tens and Units) */
    uint8_t tens_digit = seg[free_slots / 10];
    uint8_t unit_digit = seg[free_slots % 10];

    i2c_write_dt(&tens, &tens_digit, 1);
    i2c_write_dt(&unit, &unit_digit, 1);
}

/* Thread 1: Handles Incoming Cars (Button 1) */
void incoming_thread(void *p1, void *p2, void *p3)
{
    while (true) {
        /* Wait until Button 1 is pressed */
        if (gpio_pin_get_dt(&button1) == 1) {
            
            /* Take 1 free slot (blocks here if 0 slots are free!) */
            k_sem_take(&mysem, K_FOREVER);
            
            printk("Car Entered! Free slots left: %u\n", k_sem_count_get(&mysem));
            update_display();

            /* Wait until button is released so 1 press = 1 car */
            while (gpio_pin_get_dt(&button1) == 1) {
                k_msleep(50);
            }
        }
        k_msleep(50); /* Simple polling delay */
    }
}

/* Thread 2: Handles Outgoing Cars (Button 2) */
void outgoing_thread(void *p1, void *p2, void *p3)
{
    while (true) {
        /* Wait until Button 2 is pressed */
        if (gpio_pin_get_dt(&button2) == 1) {
            
            /* Give back 1 free slot (caps automatically at MAX_SLOT) */
            k_sem_give(&mysem);
            
            printk("Car Exited! Free slots left: %u\n", k_sem_count_get(&mysem));
            update_display();

            /* Wait until button is released so 1 press = 1 car */
            while (gpio_pin_get_dt(&button2) == 1) {
                k_msleep(50);
            }
        }
        k_msleep(50); /* Simple polling delay */
    }
}

/* Automatically create and start both threads at boot */
K_THREAD_DEFINE(in_tid, 1024, incoming_thread, NULL, NULL, NULL, 7, 0, 200);
K_THREAD_DEFINE(out_tid, 1024, outgoing_thread, NULL, NULL, NULL, 7, 0, 200);

int main(void)
{
    gpio_pin_configure_dt(&led1, GPIO_OUTPUT);
    gpio_pin_configure_dt(&led2, GPIO_OUTPUT);

    gpio_pin_configure_dt(&button1, GPIO_INPUT);
    gpio_pin_configure_dt(&button2, GPIO_INPUT);

    /* Fixed: i2c_is_ready_dt() requires pointers (&tens, &unit) */
    if (!i2c_is_ready_dt(&tens) || !i2c_is_ready_dt(&unit)) {
        printk("7 Segment Initiation Failed\n");
        return 0;
    }

    printk("Smart Parking System Initiated (%d Slots)\n", MAX_SLOT);

    /* Show initial 2 free slots on LEDs and 7-segment */
    update_display();

    while (true) {
        k_msleep(1000);
    }

    return 0;
}