#ifndef OFK_DEVICE_INDICATOR_H
#define OFK_DEVICE_INDICATOR_H

#include <stdbool.h>
#include "ofk/status.h"

/* Logical on/off, safe to repeat after an I/O failure. */
typedef struct {
    void *ctx;
    ofk_status (*set)(void *ctx, bool on);
} ofk_indicator;

#endif
