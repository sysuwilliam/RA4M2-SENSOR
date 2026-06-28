#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>

#define SLEEP_TIME_MS 200

#define USER_LED0_NODE DT_NODELABEL(user_led0)
#define USER_LED1_NODE DT_NODELABEL(user_led1)
#define USER_LED2_NODE DT_NODELABEL(user_led2)

static const struct gpio_dt_spec leds[] = {
	GPIO_DT_SPEC_GET(USER_LED0_NODE, gpios),
	GPIO_DT_SPEC_GET(USER_LED1_NODE, gpios),
	GPIO_DT_SPEC_GET(USER_LED2_NODE, gpios),
};

int main(void)
{
	int ret;

	for (size_t i = 0; i < ARRAY_SIZE(leds); ++i) {
		if (!gpio_is_ready_dt(&leds[i])) {
			return -ENODEV;
		}

		ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
		if (ret < 0) {
			return ret;
		}
	}

	while (1) {
		for (size_t i = 0; i < ARRAY_SIZE(leds); ++i) {
			gpio_pin_toggle_dt(&leds[i]);
		}

		k_msleep(SLEEP_TIME_MS);
	}

	return 0;
}
