#ifndef HOST_IO_H
#define HOST_IO_H

#include "ofk/hal/gpio.h"
#include "ofk/hal/i2c.h"

/* Desktop fixture for a single read-only 16-bit register and a GPIO output. */
typedef struct {
    uint8_t address;
    uint16_t register_word;
    bool pin_high;
} host_io;

ofk_i2c host_i2c(host_io *io);
ofk_gpio_output host_gpio(host_io *io);

#endif
