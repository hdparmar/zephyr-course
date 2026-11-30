#ifndef OUR_DRIVERS_LED_SENSOR_H_
#define OUR_DRIVERS_LED_SENSOR_H_

#include <stdint.h>

#include <zephyr/device.h>

/*
 * Set the offset applied during subsequent sample fetches.
 *
 * Valid range: -1000 to 1000.
 * Returns 0 on success, or a negative error code.
 */
int our_led_sensor_set_offset(const struct device *dev, int32_t offset);

#endif /* OUR_DRIVERS_LED_SENSOR_H_ */
