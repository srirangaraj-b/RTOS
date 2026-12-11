#include <zephyr/kernel.h>
#include <zephyr/drivers/uart.h>

const struct device *uart_dev = DEVICE_DT_GET(DT_NODELABEL(uart0));

static const char message[] = "Hello World\r\n";
static volatile int position = 0;

static void uart_callback(const struct device *dev, void *user_data)
{
    uart_irq_update(dev);

    if (!uart_irq_tx_ready(dev)) {
        return;
    }

    if (message[position] != '\0') {
        uart_fifo_fill(dev, (const uint8_t *)&message[position], 1);
        position++;
    } else {
        uart_irq_tx_disable(dev);
    }
}

int main(void)
{
    uart_irq_callback_set(uart_dev, uart_callback);

    while (1) {
        position = 0;
        uart_irq_tx_enable(uart_dev);
        k_msleep(1000);
    }

    return 0;
}


