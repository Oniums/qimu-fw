#ifndef OFK_ZEPHYR_I2C_H
#define OFK_ZEPHYR_I2C_H

#include <zephyr/device.h>
#include "ofk/hal/i2c.h"

typedef struct {
    const struct device *controller;
} ofk_zephyr_i2c;

ofk_i2c ofk_zephyr_i2c_bus(ofk_zephyr_i2c *adapter);

#endif
