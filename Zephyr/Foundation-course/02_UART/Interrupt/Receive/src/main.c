#include <zephyr/kernel.h>
#include <zephyr/drivers/uart.h>

const struct device *uart_dev = DEVICE_DT_GET(DT_NODELABEL(uart0));

static char buffer[100];
static int count = 0;

static void uart_callback(const struct device *dev, void *user_data)
{
    unsigned char ch;

    uart_irq_update(dev);

    if (!uart_irq_rx_ready(dev)) {
        return;
    }

    while (uart_fifo_read(dev, &ch, 1) == 1) {
        if (ch == '\r' || ch == '\n') {
            if (count > 0) {
                buffer[count] = '\0';
                printk("Received string: %s\r\n", buffer);
                count = 0;
            }
        } else{
            buffer[count] = ch;
            count++;
        }
    }
}

int main(void)
{
    uart_irq_callback_set(uart_dev, uart_callback);
    uart_irq_rx_enable(uart_dev);

    printk("UART interrupt receive ready\r\n");

    while (1) {
        k_msleep(1000);
    }

    return 0;
}