#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/pwm.h>

#define   BUTTON1   DT_NODELABEL(mybutton1)
#define   BUTTON2   DT_NODELABEL(mybutton2)
#define   PWM_LED   DT_NODELABEL(pwm_led2)
#define   PCF_20    DT_NODELABEL(pcf_20)
#define   PCF_21    DT_NODELABEL(pcf_21)
#define   UART0     DT_NODELABEL(uart0)
#define   MYADC     DT_NODELABEL(myadcs)

static const struct device *uart_dev          =    DEVICE_DT_GET(UART0);
static const struct gpio_dt_spec button1   =    GPIO_DT_SPEC_GET(BUTTON1, gpios);
static const struct gpio_dt_spec button2   =    GPIO_DT_SPEC_GET(BUTTON2, gpios);
static const struct pwm_dt_spec pwm_led    =    PWM_DT_SPEC_GET(PWM_LED);
static const struct i2c_dt_spec pcf_20     =    I2C_DT_SPEC_GET(PCF_20);
static const struct i2c_dt_spec pcf_21     =    I2C_DT_SPEC_GET(PCF_21);
static const struct adc_dt_spec pot        =    ADC_DT_SPEC_GET_BY_NAME(MYADC, pot);


static const uint8_t pcf_seg_digit[10] = { 
                                   0x3f,      //  0
                                   0x06,      //  1
                                   0x5b,      //  2
                                   0x4f,      //  3
                                   0x66,      //  4
                                   0x6d,      //  5
                                   0x7c,      //  6
                                   0x07,      //  7
                                   0x7f,      //  8
                                   0x67       //  9
}; 

uint16_t adc_buffer[2];

static struct adc_sequence pot_seq = {
    .buffer = adc_buffer,
    .buffer_size = sizeof(adc_buffer),
};

K_MSGQ_DEFINE(myadc, sizeof(int), 10, 4);

K_MUTEX_DEFINE(myserial);

//helper function

static void show(int count)
{
    uint8_t tens = pcf_seg_digit[count / 10];
    uint8_t unit = pcf_seg_digit[count % 10];

    i2c_write_dt(&pcf_20, &tens, 1);
    i2c_write_dt(&pcf_21, &unit, 1);
}
static void send(char* msg)
{
    char *message = msg;
    for(int i = 0; message[i] != '\0'; i++)
    {
        uart_poll_out(uart_dev, message[i]);
    }
    k_msleep(50);
    
}
//Threads

void button_ctrl(void *p1, void *p2, void *p3)
{
    while(true)
    {
        int button_val1 = gpio_pin_get_dt(&button1);
        int button_val2 = gpio_pin_get_dt(&button2);

        k_mutex_lock(&myserial, K_NO_WAIT);

        if (button_val1 == 0)
        {
            printk("Button 1 is Pressed!!!! \n");
        }
        if (button_val2 == 0)
        {
            printk("Button 2 is Pressed!!! \n");
        }

        k_mutex_unlock(&myserial);

        k_msleep(50);
    }
}
void pwm_ctrl(void *p1, void *p2, void *p3)
{
    int duty;
    int pulse;
    while(true)
    {
        k_msgq_get(&myadc, &duty, K_NO_WAIT);
        pulse = (pwm_led.period * duty)/100;
        pwm_set_pulse_dt(&pwm_led, pulse);
        k_msleep(50);
    }
}
void uart_ctrl(void *p1, void *p2, void *p3)
{
    uint16_t value;
    char message[64];
    
    while(true)
    {
        k_msgq_get(&myadc, &value, K_FOREVER);
                    snprintf(message, sizeof(message),
                     "ADC Value: %u\r\n", value);
        send(message);
        k_msleep(50);
    }
}
void seg_ctrl(void *p1, void *p2, void *p3)
{
    uint16_t value;
    
    while(true)
    {
        k_msgq_get(&myadc, &value, K_FOREVER);
        show(value);
        k_msleep(50);
    }
}
void pot_ctrl(void *p1, void *p2, void *p3)
{
    uint16_t raw;
    int mapped_value;
    while(true)
    {
        adc_read_dt(&pot, &pot_seq);
        raw = adc_buffer[0];

        k_mutex_lock(&myserial, K_FOREVER);
        printk("The ADC Count: %d \n", (int) raw);
        k_mutex_unlock(&myserial);
        mapped_value = ((int)raw * 100) /4095;
        k_msgq_put(&myadc, &mapped_value, K_NO_WAIT);

        
        k_msleep(50);
    }
}


K_THREAD_DEFINE(
    button_id,          //thread_id
    1024,                  //stack size
    button_ctrl,            //entry function
    NULL,                  //ARG 1
    NULL,                  //ARG 2
    NULL,                  //ARG 3
    5,                     //PRIORITY
    0,              
    100                      //DELAY
);         
         
K_THREAD_DEFINE(         
    pwm_id,          //thread_id
    1024,                  //stack size
    pwm_ctrl,              //entry function
    NULL,                  //ARG 1
    NULL,                  //ARG 2
    NULL,                  //ARG 3
    5,                     //PRIORITY
    0,              
    100                      //DELAY
);         
         
K_THREAD_DEFINE(         
    uart_id,            //thread_id
    1024,                 //stack size
    uart_ctrl,            //entry function
    NULL,                 //ARG 1
    NULL,                 //ARG 2
    NULL,                 //ARG 3
    5,                    //PRIORITY
    0,            
    100                      //DELAY
);         
         
K_THREAD_DEFINE(         
    seg_id,              //thread_id
    1024,                  //stack size
    seg_ctrl,              //entry function
    NULL,                  //ARG 1
    NULL,                  //ARG 2
    NULL,                  //ARG 3
    5,                     //PRIORITY
    0,              
    100                      //DELAY
);         
         
K_THREAD_DEFINE(         
    pot_id,              //thread_id
    1024,                  //stack size
    pot_ctrl,              //entry function
    NULL,                  //ARG 1
    NULL,                  //ARG 2
    NULL,                  //ARG 3
    5,                     //PRIORITY
    0,              
    100                      //DELAY
);

int main()
{
    //Initializing Peripherals
    adc_channel_setup_dt(&pot);
    adc_sequence_init_dt(&pot, &pot_seq);
    gpio_pin_configure_dt(&button1, GPIO_INPUT);
    gpio_pin_configure_dt(&button2, GPIO_INPUT);

    while(true){

        k_msleep(500);
    }

    return 0;

}