#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <our_drivers/led_sensor.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

#define LED_SENSOR_NODE DT_NODELABEL(led_sensor0)

static const struct device *const led_sensor =
	DEVICE_DT_GET(LED_SENSOR_NODE);

int main(void)
{
	struct sensor_value value;
	int32_t offset = 10;
	int ret;

	if (!device_is_ready(led_sensor)) {
		LOG_ERR("LED sensor is not ready");
		return 0;
	}

	LOG_INF("LED sensor is ready");

	while (1) {
		ret = our_led_sensor_set_offset(led_sensor, offset);
		if (ret < 0) {
			LOG_ERR("Setting offset failed: %d", ret);
			return 0;
		}

		LOG_INF("Offset set to %d", (int)offset);

		ret = sensor_sample_fetch(led_sensor);
		if (ret < 0) {
			LOG_ERR("Sample fetch failed: %d", ret);
			return 0;
		}

		LOG_INF("Fetch: LED ON");
		k_msleep(1000);

		ret = sensor_channel_get(led_sensor,
					 SENSOR_CHAN_PRIV_START,
					 &value);
		if (ret < 0) {
			LOG_ERR("Channel get failed: %d", ret);
			return 0;
		}

		LOG_INF("Get: LED OFF; sample value = %d",
			(int)value.val1);
		k_msleep(1000);

		offset = (offset == 10) ? 20 : 10;
	}

	return 0;
}
