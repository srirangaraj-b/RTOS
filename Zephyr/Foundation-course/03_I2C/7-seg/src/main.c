#include <zephyr/kernel.h>
#include <zephyr/drivers/i2c.h>

static const struct i2c_dt_spec pcf_20 = I2C_DT_SPEC_GET(DT_NODELABEL(pcf_20)); /* tens  */
static const struct i2c_dt_spec pcf_21 = I2C_DT_SPEC_GET(DT_NODELABEL(pcf_21)); /* units */

static const uint8_t m[10] = {
	0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7c, 0x07, 0x7f, 0x67
};

static void show(uint8_t count)
{
	uint8_t tens  = m[count / 10];
	uint8_t units = m[count % 10];

	i2c_write_dt(&pcf_20, &tens, 1);
	i2c_write_dt(&pcf_21, &units, 1);
}

int main(void)
{
	while (1)
    {
		for (uint8_t count = 0; count <= 99; count++)
        {
			show(count);
			printk("%02u\n", count);
			k_msleep(500);
		}
	}

	return 0;
}