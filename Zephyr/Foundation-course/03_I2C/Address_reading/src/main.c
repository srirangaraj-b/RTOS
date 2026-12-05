#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>

#define I2C_NODE DT_NODELABEL(i2c0)

int main(void)
{
	const struct device *i2c_dev = DEVICE_DT_GET(I2C_NODE);

	printk("Scanning I2C0 ...\n");

	int found = 0;
	for (uint8_t addr = 0x08; addr <= 0x77; addr++) {
		uint8_t dummy; //Reading dummy data

		if (i2c_read(i2c_dev, &dummy, 1, addr) == 0) {
			printk("Device found at 0x%02X\n", addr);
			found++;
		}
	}

	printk("Scan done, %d device(s) found\n", found);
	return 0;
}
