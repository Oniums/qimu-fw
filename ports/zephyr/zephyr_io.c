#include "zephyr_io.h"

static ofk_status read_temperature(void *ctx, int32_t *temperature_uc)
{
    ofk_zephyr_sensor *sensor = ctx;
    struct sensor_value value;
    if (!sensor || !sensor->device || !temperature_uc) {
        return OFK_INVALID;
    }
    if (sensor_sample_fetch(sensor->device) < 0 ||
        sensor_channel_get(sensor->device, sensor->channel, &value) < 0) {
        return OFK_IO;
    }
    int64_t microdegrees = sensor_value_to_micro(&value);
    if (microdegrees < INT32_MIN || microdegrees > INT32_MAX) {
        return OFK_IO;
    }
    *temperature_uc = (int32_t)microdegrees;
    return OFK_OK;
}

static ofk_status write_pin(void *ctx, bool high)
{
    const struct gpio_dt_spec *pin = ctx;
    return gpio_pin_set_raw(pin->port, pin->pin, high) < 0 ? OFK_IO : OFK_OK;
}

ofk_temperature ofk_zephyr_temperature(ofk_zephyr_sensor *sensor)
{
    return (ofk_temperature){ .ctx = sensor, .read_uc = read_temperature };
}

ofk_gpio_output ofk_zephyr_gpio(struct gpio_dt_spec *pin)
{
    return (ofk_gpio_output){ .ctx = pin, .write = write_pin };
}
