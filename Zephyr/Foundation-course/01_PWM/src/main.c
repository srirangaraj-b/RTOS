#include <zephyr/kernel.h>
#include <zephyr/drivers/pwm.h>

static const struct pwm_dt_spec pwm_out = PWM_DT_SPEC_GET(DT_ALIAS(pwm2));

int main(void)
{
    if (!pwm_is_ready_dt(&pwm_out)) {
        printk("PWM not ready\n");
        return 0;
    }

    while (1) {
        pwm_set_dt(&pwm_out, pwm_out.period, pwm_out.period / 4);
        k_msleep(1000);

        pwm_set_dt(&pwm_out, pwm_out.period, pwm_out.period / 2);
        k_msleep(1000);

        pwm_set_dt(&pwm_out, pwm_out.period, (pwm_out.period * 3) / 4);
        k_msleep(1000);
    }
}