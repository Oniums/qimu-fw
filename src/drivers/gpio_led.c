#include "ofk/drivers/gpio_led.h"

static ofk_status set_led(void *ctx, bool on)
{
    const ofk_gpio_led *led = ctx;
    if (!led || !led->pin.write) {
        return OFK_INVALID;
    }
    return led->pin.write(led->pin.ctx, on != led->active_low);
}

ofk_indicator ofk_gpio_led_indicator(ofk_gpio_led *led)
{
    return (ofk_indicator){ .ctx = led, .set = set_led };
}
