#ifndef OFK_ZEPHYR_IO_H
#define OFK_ZEPHYR_IO_H

#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include "ofk/device/temperature.h"
#include "ofk/hal/gpio.h"

typedef struct {
    const struct device *device;
    enum sensor_channel channel;
} ofk_zephyr_sensor;

ofk_temperature ofk_zephyr_temperature(ofk_zephyr_sensor *sensor);
ofk_gpio_output ofk_zephyr_gpio(struct gpio_dt_spec *pin);

#endif
