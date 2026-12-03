#include <zephyr/kernel.h>
#include <zephyr/drivers/uart.h>
#include <string.h>

const struct device *uart_dev = DEVICE_DT_GET(DT_NODELABEL(uart0));

int main(void)
{
    unsigned char ch;
    char buffer[100];
    int index = 0;

    printk("Type something...\r\n");

    while (1) {
        if (uart_poll_in(uart_dev, &ch) == 0) {

            if (ch == '\r' || ch == '\n') {
                buffer[index] = '\0';

                if (index > 0) {
                    printk("Received string: %s\r\n", buffer);
                }

                index = 0;
            }
            else if (index < sizeof(buffer) - 1) {
                buffer[index++] = ch;
            }
        }

        k_msleep(1);
    }

    return 0;
}