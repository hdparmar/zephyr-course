#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>

#define LED_SENSOR_NODE DT_NODELABEL(led_sensor0)

static const struct device *const led_sensor =
	DEVICE_DT_GET(LED_SENSOR_NODE);

static int check_sensor_ready(const struct shell *sh)
{
	if (!device_is_ready(led_sensor)) {
		shell_error(sh, "LED sensor is not ready");
		return -ENODEV;
	}

	return 0;
}

static int cmd_sensor_info(const struct shell *sh,
			   size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	shell_print(sh, "Device: %s", led_sensor->name);
	shell_print(sh, "Ready: %s",
		    device_is_ready(led_sensor) ? "yes" : "no");

	return 0;
}

static int cmd_sensor_fetch(const struct shell *sh,
			    size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	int ret = check_sensor_ready(sh);

	if (ret < 0) {
		return ret;
	}

	ret = sensor_sample_fetch(led_sensor);
	if (ret < 0) {
		shell_error(sh, "Sample fetch failed: %d", ret);
		return ret;
	}

	shell_print(sh, "Sample fetched; LED ON");

	return 0;
}

static int cmd_sensor_read(const struct shell *sh,
			   size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	struct sensor_value value;
	int ret = check_sensor_ready(sh);

	if (ret < 0) {
		return ret;
	}

	ret = sensor_channel_get(led_sensor,
				 SENSOR_CHAN_PRIV_START,
				 &value);
	if (ret < 0) {
		shell_error(sh, "Channel get failed: %d", ret);
		return ret;
	}

	shell_print(sh, "Sample value: %d; LED OFF", (int)value.val1);

	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensor,
	SHELL_CMD_ARG(fetch, NULL, "Fetch a sample and turn the LED on",
		      cmd_sensor_fetch, 1, 0),
	SHELL_CMD_ARG(info, NULL, "Show device name and readiness",
		      cmd_sensor_info, 1, 0),
	SHELL_CMD_ARG(read, NULL, "Read the cached sample and turn the LED off",
		      cmd_sensor_read, 1, 0),
	SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sub_sensor,
		   "LED sensor commands", NULL);
