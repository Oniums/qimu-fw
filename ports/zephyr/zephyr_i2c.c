#include <zephyr/drivers/i2c.h>
#include "zephyr_i2c.h"

static ofk_status write_read(void *ctx, uint8_t address, const uint8_t *tx,
                             size_t tx_size, uint8_t *rx, size_t rx_size)
{
    ofk_zephyr_i2c *adapter = ctx;
    int result = i2c_write_read(adapter->controller, address, tx, tx_size, rx, rx_size);
    return result == 0 ? OFK_OK : OFK_IO;
}

ofk_i2c ofk_zephyr_i2c_bus(ofk_zephyr_i2c *adapter)
{
    return (ofk_i2c){ .ctx = adapter, .write_read = write_read };
}
