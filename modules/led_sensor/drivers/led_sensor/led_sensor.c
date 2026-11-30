#include <errno.h>
#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>

#include <our_drivers/led_sensor.h>

#define DT_DRV_COMPAT our_led_sensor

struct our_led_sensor_config {
	struct gpio_dt_spec led;
};

struct our_led_sensor_data {
	int32_t last_sample;
	int32_t sample_offset;
};

int our_led_sensor_set_offset(const struct device *dev, int32_t offset)
{
	struct our_led_sensor_data *data;

	if (dev == NULL) {
		return -EINVAL;
	}

	if (!device_is_ready(dev)) {
		return -ENODEV;
	}

	if (offset < -1000 || offset > 1000) {
		return -ERANGE;
	}

	data = dev->data;
	data->sample_offset = offset;

	return 0;
}


static int our_led_sensor_init(const struct device *dev)
{
	const struct our_led_sensor_config *config = dev->config;

	if (!gpio_is_ready_dt(&config->led)) {
		return -ENODEV;
	}

	return gpio_pin_configure_dt(&config->led, GPIO_OUTPUT_INACTIVE);
}

static int our_led_sensor_sample_fetch(const struct device *dev,
				      enum sensor_channel chan)
{
	const struct our_led_sensor_config *config = dev->config;
	struct our_led_sensor_data *data = dev->data;
	int ret;

	if (chan != SENSOR_CHAN_ALL && chan != SENSOR_CHAN_PRIV_START) {
		return -ENOTSUP;
	}

	ret = gpio_pin_set_dt(&config->led, 1);
	if (ret < 0) {
		return ret;
	}

	data->last_sample = 1 + data->sample_offset;

	return 0;
}

static int our_led_sensor_channel_get(const struct device *dev,
				     enum sensor_channel chan,
				     struct sensor_value *val)
{
	const struct our_led_sensor_config *config = dev->config;
	struct our_led_sensor_data *data = dev->data;
	int ret;

	if (chan != SENSOR_CHAN_PRIV_START) {
		return -ENOTSUP;
	}

	if (val == NULL) {
		return -EINVAL;
	}

	ret = gpio_pin_set_dt(&config->led, 0);
	if (ret < 0) {
		return ret;
	}

	val->val1 = data->last_sample;
	val->val2 = 0;

	return 0;
}

static DEVICE_API(sensor, our_led_sensor_api) = {
	.sample_fetch = our_led_sensor_sample_fetch,
	.channel_get = our_led_sensor_channel_get,
};

#define OUR_LED_SENSOR_DEFINE(inst)                                    \
	static struct our_led_sensor_data data_##inst;                  \
	static const struct our_led_sensor_config config_##inst = {     \
		.led = GPIO_DT_SPEC_INST_GET(inst, gpios),               \
	};                                                              \
	DEVICE_DT_INST_DEFINE(inst, our_led_sensor_init, NULL,            \
			      &data_##inst, &config_##inst,              \
			      POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, \
			      &our_led_sensor_api);

DT_INST_FOREACH_STATUS_OKAY(OUR_LED_SENSOR_DEFINE)
