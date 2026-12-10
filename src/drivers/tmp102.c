#include "ofk/drivers/tmp102.h"

static ofk_status read_temperature(void *ctx, int32_t *temperature_uc)
{
    const ofk_tmp102 *sensor = ctx;
    if (!sensor || !sensor->bus.write_read || !temperature_uc ||
        sensor->address < 0x48 || sensor->address > 0x4b) {
        return OFK_INVALID;
    }

    const uint8_t temperature_register = 0;
    uint8_t data[2];
    ofk_status status = sensor->bus.write_read(sensor->bus.ctx, sensor->address,
                                               &temperature_register, 1, data, sizeof(data));
    if (status != OFK_OK) {
        return status;
    }

    const uint16_t word = (uint16_t)((uint16_t)data[0] << 8 | data[1]);
    const unsigned bits = (word & 1u) ? 13u : 12u;
    int32_t counts = word >> (16u - bits);
    /* Sign-extend explicitly so negative readings are portable in C99. */
    if (word & 0x8000u) {
        counts -= (int32_t)(1u << bits);
    }
    *temperature_uc = counts * 62500;
    return OFK_OK;
}

ofk_temperature ofk_tmp102_temperature(ofk_tmp102 *sensor)
{
    return (ofk_temperature){ .ctx = sensor, .read_uc = read_temperature };
}
