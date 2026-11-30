#include <errno.h>
#include <stdint.h>
#include <stdlib.h>



#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>

#include <our_drivers/led_sensor.h>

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

static int cmd_sensor_set(const struct shell *sh,
			  size_t argc, char **argv)
{
	char *end;
	long offset;
	int ret;

	if (argc != 2) {
		shell_error(sh,
			    "Usage: sensor set <value> (-1000 to 1000)");
		return -EINVAL;
	}

	errno = 0;
	offset = strtol(argv[1], &end, 10);

	if (end == argv[1] || *end != '\0') {
		shell_error(sh, "Invalid integer: '%s'", argv[1]);
		return -EINVAL;
	}

	if (errno == ERANGE || offset < -1000 || offset > 1000) {
		shell_error(sh, "Offset must be between -1000 and 1000");
		return -ERANGE;
	}

	ret = check_sensor_ready(sh);
	if (ret < 0) {
		return ret;
	}

	ret = our_led_sensor_set_offset(led_sensor, (int32_t)offset);
	if (ret < 0) {
		shell_error(sh, "Setting offset failed: %d", ret);
		return ret;
	}

	shell_print(sh, "Offset set to %d; fetch a new sample to apply",
		    (int)offset);

	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensor,
	SHELL_CMD_ARG(fetch, NULL, "Fetch a sample and turn the LED on",
		      cmd_sensor_fetch, 1, 0),
	SHELL_CMD_ARG(info, NULL, "Show device name and readiness",
		      cmd_sensor_info, 1, 0),
	SHELL_CMD_ARG(read, NULL, "Read the cached sample and turn the LED off",
		      cmd_sensor_read, 1, 0),
    SHELL_CMD_ARG(set, NULL, "Set sample offset: sensor set <value>",
    		  cmd_sensor_set, 1, 1),
	SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sub_sensor,
		   "LED sensor commands", NULL);
