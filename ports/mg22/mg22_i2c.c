/**
 * @file ports/mg22/mg22_i2c.c
 *
 * EFR32MG22 的 I²C 主机事务.
 * 适配器把独立读、独立写和组合写读映射到同一个控制器。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu_mg22.h"

/*
 * 执行一笔 I²C 主机传输.
 * 两个长度决定传输方向。组合写读在两段之间保留总线。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[in] tx 写阶段的数据。
 * @param[in] tx_size 写阶段字节数。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus transfer(void *ctx, uint8_t address, const uint8_t *tx, size_t tx_size, uint8_t *rx, size_t rx_size)
{
    QimuMg22I2c *bus = ctx;
    if (!bus || !bus->instance || address > 0x7f || (tx_size && !tx) || (rx_size && !rx) || tx_size > UINT16_MAX
        || rx_size > UINT16_MAX)
    {
        return QIMU_INVALID;
    }
    I2C_TransferSeq_TypeDef sequence = {
        .addr = (uint16_t)(address << 1),
        .flags = I2C_FLAG_WRITE_READ,
        .buf = {{.data = (uint8_t *)tx, .len = (uint16_t)tx_size}, {.data = rx, .len = (uint16_t)rx_size}},
    };
    if (!rx_size)
    {
        sequence.flags = I2C_FLAG_WRITE;
    }
    else if (!tx_size)
    {
        sequence.flags = I2C_FLAG_READ;

        /* EMLIB 用 buf[0] 收单独读的响应，只有组合写读才把响应放在 buf[1]。 */
        sequence.buf[0] = sequence.buf[1];
    }
    I2C_TransferReturn_TypeDef result = I2C_TransferInit(bus->instance, &sequence);

    /* EMLIB 会在后续轮询中继续使用栈上的 sequence 和调用方的缓冲区，须等到事务结束。 */
    while (result == i2cTransferInProgress)
    {
        result = I2C_Transfer(bus->instance);
    }
    return result == i2cTransferDone ? QIMU_OK : QIMU_IO;
}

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
    if (!tx_size || !rx_size)
    {
        return QIMU_INVALID;
    }
    return transfer(ctx, address, tx, tx_size, rx, rx_size);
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
    return size ? transfer(ctx, address, data, size, NULL, 0) : QIMU_INVALID;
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
    return size ? transfer(ctx, address, NULL, 0, data, size) : QIMU_INVALID;
}

QimuI2c qimuMg22I2cBus(QimuMg22I2c *bus)
{
    return (QimuI2c){.ctx = bus, .write_read = writeRead, .write = writeBus, .read = readBus};
}
