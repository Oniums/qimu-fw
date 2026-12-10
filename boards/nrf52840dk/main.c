#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "ofk/drivers/gpio_led.h"
#include "thermal_indicator.h"
#include "zephyr_io.h"
#if DT_NODE_EXISTS(DT_ALIAS(kit_temperature))
#include "ofk/drivers/tmp102.h"
#include "zephyr_i2c.h"
#endif

int main(void)
{
    struct gpio_dt_spec pin = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
#if DT_NODE_EXISTS(DT_ALIAS(kit_temperature))
    ofk_zephyr_i2c bus = {
        .controller = DEVICE_DT_GET(DT_BUS(DT_ALIAS(kit_temperature))),
    };
    if (!device_is_ready(bus.controller)) {
        return 1;
    }
    ofk_tmp102 sensor = { .bus = ofk_zephyr_i2c_bus(&bus),
                          .address = DT_REG_ADDR(DT_ALIAS(kit_temperature)) };
    ofk_temperature temperature = ofk_tmp102_temperature(&sensor);
#else
    ofk_zephyr_sensor sensor = {
        .device = DEVICE_DT_GET(DT_NODELABEL(temp)),
        .channel = SENSOR_CHAN_DIE_TEMP,
    };
    if (!device_is_ready(sensor.device)) {
        return 1;
    }
    ofk_temperature temperature = ofk_zephyr_temperature(&sensor);
#endif
    if (!gpio_is_ready_dt(&pin) ||
        gpio_pin_configure_dt(&pin, GPIO_OUTPUT_INACTIVE) < 0) {
        printk("Indicator unavailable\n");
        return 1;
    }
    ofk_gpio_led led = { .pin = ofk_zephyr_gpio(&pin),
                         .active_low = (pin.dt_flags & GPIO_ACTIVE_LOW) != 0 };
    thermal_indicator app;
    if (thermal_indicator_init(&app, temperature,
                               ofk_gpio_led_indicator(&led), 25000000, 27000000) != OFK_OK) {
        return 1;
    }
    for (;;) {
        if (thermal_indicator_step(&app) != OFK_OK) {
            printk("Temperature indicator I/O failure\n");
        }
        k_sleep(K_MSEC(500));
    }
}
