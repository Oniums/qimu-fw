#ifndef OFK_HAL_I2C_H
#define OFK_HAL_I2C_H

#include <stddef.h>
#include <stdint.h>
#include "ofk/status.h"

/* Synchronous combined transaction, unshifted 7-bit address, repeated START.
 * Buffers are borrowed for this call. The caller serializes shared buses. */
typedef struct {
    void *ctx;
    ofk_status (*write_read)(void *ctx, uint8_t address,
                             const uint8_t *tx, size_t tx_size,
                             uint8_t *rx, size_t rx_size);
} ofk_i2c;

#endif
