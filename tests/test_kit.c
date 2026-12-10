#include <stdio.h>
#include <stdlib.h>
#include "host_io.h"
#include "ofk/drivers/gpio_led.h"
#include "ofk/drivers/tmp102.h"
#include "thermal_indicator.h"

/* Keep checks enabled in Release builds. */
#define CHECK(expression) do { if (!(expression)) { \
    fprintf(stderr, "line %d: %s\n", __LINE__, #expression); exit(1); \
} } while (0)

static void temperature_registers(void)
{
    host_io io = { .address = 0x49 };
    ofk_tmp102 chip = { .bus = host_i2c(&io), .address = 0x49 };
    ofk_temperature sensor = ofk_tmp102_temperature(&chip);
    const struct {
        uint16_t word;
        int32_t expected_uc;
    } samples[] = {
        {0x1900, 25000000}, {0xfff0, -62500}, {0x0000, 0},
        {0x4b01, 150000000}, {0xfff9, -62500}, {0xe481, -55000000},
    };

    int32_t value = 0;
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        io.register_word = samples[i].word;
        CHECK(sensor.read_uc(sensor.ctx, &value) == OFK_OK);
        CHECK(value == samples[i].expected_uc);
    }
    value = 42;
    chip.address = 0x48;
    CHECK(sensor.read_uc(sensor.ctx, &value) == OFK_IO);
    CHECK(value == 42);
    chip.address = 0x80;
    CHECK(sensor.read_uc(sensor.ctx, &value) == OFK_INVALID);
    CHECK(value == 42);
}

static void independent_boards(void)
{
    host_io pins[2] = {0};
    ofk_gpio_led leds[2] = {
        { .pin = host_gpio(&pins[0]), .active_low = false },
        { .pin = host_gpio(&pins[1]), .active_low = true },
    };
    ofk_indicator a = ofk_gpio_led_indicator(&leds[0]);
    ofk_indicator b = ofk_gpio_led_indicator(&leds[1]);
    CHECK(a.set(a.ctx, true) == OFK_OK);
    CHECK(b.set(b.ctx, false) == OFK_OK);
    CHECK(pins[0].pin_high && pins[1].pin_high);
    CHECK(b.set(b.ctx, true) == OFK_OK);
    CHECK(pins[0].pin_high && !pins[1].pin_high);
}

typedef struct {
    bool fail;
    bool on;
} test_lamp;

static ofk_status set_lamp(void *ctx, bool on)
{
    test_lamp *lamp = ctx;
    if (lamp->fail) {
        return OFK_IO;
    }
    lamp->on = on;
    return OFK_OK;
}

static void application_contract(void)
{
    host_io io = { .address = 0x48 };
    ofk_tmp102 chip = { .bus = host_i2c(&io), .address = 0x48 };
    ofk_temperature sensor = ofk_tmp102_temperature(&chip);
    test_lamp lamp = { .on = true };
    ofk_indicator indicator = { .ctx = &lamp, .set = set_lamp };
    thermal_indicator app = { .high_uc = -1 };
    CHECK(thermal_indicator_init(&app, sensor, indicator, 0, 0) == OFK_INVALID);
    CHECK(lamp.on && app.high_uc == -1);
    lamp.fail = true;
    CHECK(thermal_indicator_init(&app, sensor, indicator, 25000000, 27000000) == OFK_IO);
    CHECK(app.high_uc == -1);
    lamp.fail = false;
    CHECK(thermal_indicator_init(&app, sensor, indicator, 25000000, 27000000) == OFK_OK);
    CHECK(!lamp.on);
    io.register_word = 0x1a00;
    CHECK(thermal_indicator_step(&app) == OFK_OK && !lamp.on);
    io.register_word = 0x1b00;
    lamp.fail = true;
    CHECK(thermal_indicator_step(&app) == OFK_IO && !app.on);
    lamp.fail = false;
    CHECK(thermal_indicator_step(&app) == OFK_OK && lamp.on && app.on);
    io.register_word = 0x1a00;
    CHECK(thermal_indicator_step(&app) == OFK_OK && lamp.on);
    io.register_word = 0x1900;
    chip.address = 0x49;
    CHECK(thermal_indicator_step(&app) == OFK_IO && lamp.on && app.on);
    chip.address = 0x48;
    CHECK(thermal_indicator_step(&app) == OFK_OK && !lamp.on && !app.on);
}

int main(void)
{
    temperature_registers();
    independent_boards();
    application_contract();
    return 0;
}
