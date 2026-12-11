/**
 * @file ports/zephyr/zephyr_i2c.c
 *
 * 通过 Zephyr 执行 I²C 事务.
 * 将 7 位地址交给系统驱动，把访问结果转换为框架返回码。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 平台 SDK */
#include <zephyr/drivers/i2c.h>

/* 框架与板级接口 */
#include "zephyr_i2c.h"

/*
 * 在同一笔 I²C 事务内先写后读.
 * 两段均非空，写阶段结束后用重复 START 切换到读方向。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[in] tx 写阶段的数据。
 * @param[in] tx_size 写阶段字节数。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus writeRead(void *ctx, uint8_t address, const uint8_t *tx, size_t tx_size, uint8_t *rx, size_t rx_size)
{
    QimuZephyrI2c *adapter = ctx;
    if (!adapter || !adapter->controller || address > 0x7f || !tx || !tx_size || !rx || !rx_size || tx_size > UINT32_MAX
        || rx_size > UINT32_MAX)
    {
        return QIMU_INVALID;
    }
    int result = i2c_write_read(adapter->controller, address, tx, tx_size, rx, rx_size);
    return result == 0 ? QIMU_OK : QIMU_IO;
}

/*
 * 发起一次独立的 I²C 写事务.
 * 发送至少一个字节，完成后释放总线。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[in] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus writeBus(void *ctx, uint8_t address, const uint8_t *data, size_t size)
{
    QimuZephyrI2c *bus = ctx;
    if (!bus || !bus->controller || !data || !size || size > UINT32_MAX || address > 0x7f)
    {
        return QIMU_INVALID;
    }
    return i2c_write(bus->controller, data, size, address) == 0 ? QIMU_OK : QIMU_IO;
}

/*
 * 发起一次独立的 I²C 读事务.
 * 请求至少一个字节，失败时丢弃本次读到的数据。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[out] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readBus(void *ctx, uint8_t address, uint8_t *data, size_t size)
{
    QimuZephyrI2c *bus = ctx;
    if (!bus || !bus->controller || !data || !size || size > UINT32_MAX || address > 0x7f)
    {
        return QIMU_INVALID;
    }
    return i2c_read(bus->controller, data, size, address) == 0 ? QIMU_OK : QIMU_IO;
}

QimuI2c qimuZephyrI2cBus(QimuZephyrI2c *adapter)
{
    return (QimuI2c){.ctx = adapter, .write_read = writeRead, .write = writeBus, .read = readBus};
}
