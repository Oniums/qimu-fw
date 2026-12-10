#ifndef OFK_DEVICE_TEMPERATURE_H
#define OFK_DEVICE_TEMPERATURE_H

#include <stdint.h>
#include "ofk/status.h"

/* Signed microdegrees Celsius. A failed read leaves the output unchanged. */
typedef struct {
    void *ctx;
    ofk_status (*read_uc)(void *ctx, int32_t *temperature_uc);
} ofk_temperature;

#endif
