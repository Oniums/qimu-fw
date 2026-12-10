#ifndef OFK_DRIVERS_TMP102_H
#define OFK_DRIVERS_TMP102_H

#include "ofk/device/temperature.h"
#include "ofk/hal/i2c.h"

typedef struct {
    ofk_i2c bus;
    uint8_t address;
} ofk_tmp102;

/* Borrows sensor and its bus context. The board owns power and conversion timing. */
ofk_temperature ofk_tmp102_temperature(ofk_tmp102 *sensor);

#endif
