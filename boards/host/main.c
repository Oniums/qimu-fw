#include <stdio.h>
#include "host_io.h"
#include "ofk/drivers/tmp102.h"
#include "ofk/drivers/gpio_led.h"
#include "thermal_indicator.h"

int main(void)
{
    host_io io = { .address = 0x48 };
    ofk_tmp102 sensor = { .bus = host_i2c(&io), .address = io.address };
    ofk_gpio_led led = { .pin = host_gpio(&io), .active_low = true };
    thermal_indicator app;
    ofk_status status = thermal_indicator_init(&app, ofk_tmp102_temperature(&sensor),
                            ofk_gpio_led_indicator(&led), 25000000, 27000000);
    if (status != OFK_OK) {
        return 1;
    }

    const int samples_c[] = {24, 27, 26, 25};
    for (size_t i = 0; i < sizeof(samples_c) / sizeof(samples_c[0]); ++i) {
        io.register_word = (uint16_t)(samples_c[i] * 256);
        if (thermal_indicator_step(&app) != OFK_OK) {
            return 1;
        }
        printf("%d C  indicator=%s  pin=%s\n", samples_c[i], app.on ? "on" : "off",
               io.pin_high ? "high" : "low");
    }
    return 0;
}
