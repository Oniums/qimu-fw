#ifndef OFK_HAL_GPIO_H
#define OFK_HAL_GPIO_H

#include <stdbool.h>
#include "ofk/status.h"

/* The board configures the output first. high denotes the physical pin level. */
typedef struct {
    void *ctx;
    ofk_status (*write)(void *ctx, bool high);
} ofk_gpio_output;

#endif
