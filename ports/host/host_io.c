#include "host_io.h"

static ofk_status read_register(void *ctx, uint8_t address, const uint8_t *tx,
                                size_t tx_size, uint8_t *rx, size_t rx_size)
{
    const host_io *io = ctx;
    if (address != io->address || tx_size != 1 || rx_size != 2 || tx[0] != 0) {
        return OFK_IO;
    }
    rx[0] = (uint8_t)(io->register_word >> 8);
    rx[1] = (uint8_t)io->register_word;
    return OFK_OK;
}

static ofk_status write_pin(void *ctx, bool high)
{
    host_io *io = ctx;
    io->pin_high = high;
    return OFK_OK;
}

ofk_i2c host_i2c(host_io *io)
{
    return (ofk_i2c){ .ctx = io, .write_read = read_register };
}

ofk_gpio_output host_gpio(host_io *io)
{
    return (ofk_gpio_output){ .ctx = io, .write = write_pin };
}
