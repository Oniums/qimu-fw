#ifndef OFK_DRIVERS_GPIO_LED_H
#define OFK_DRIVERS_GPIO_LED_H

#include "ofk/device/indicator.h"
#include "ofk/hal/gpio.h"

typedef struct {
    ofk_gpio_output pin;
    bool active_low;
} ofk_gpio_led;

/* Borrows led and its pin context. */
ofk_indicator ofk_gpio_led_indicator(ofk_gpio_led *led);

#endif
