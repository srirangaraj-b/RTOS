#include <zephyr/kernel.h>
#include <zephyr/drivers/uart.h>

const struct device *uart_dev = DEVICE_DT_GET(DT_NODELABEL(uart0));

int main(void)
{
    char *msg = "Hello World\r\n";

    while (1) {
        for (int i = 0; msg[i] != '\0'; i++) {
            uart_poll_out(uart_dev, msg[i]);
        }
        k_msleep(1000);
    }

    return 0;
}

