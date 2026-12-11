/**
 * @file ports/b91/b91_i2c.c
 *
 * Telink B91 的 I²C 主机事务.
 * 适配器把独立读、独立写和组合写读映射到同一个控制器。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu_b91.h"

/*
 * 在同一笔 I²C 事务内先写后读.
 * 两段均非空，写阶段结束后用重复 START 切换到读方向。
 *
 * @param[in] ctx 此平台共用一个控制器，允许传 NULL。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[in] tx 写阶段的数据。
 * @param[in] tx_size 写阶段字节数。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus writeRead(void *ctx, uint8_t address, const uint8_t *tx, size_t tx_size, uint8_t *rx, size_t rx_size)
{
    (void)ctx;
    if (address > 0x7f || !tx || !rx || !tx_size || !rx_size || tx_size > UINT8_MAX || rx_size > UINT8_MAX)
    {
        return QIMU_INVALID;
    }
    /* B91 SDK 共用一个 STOP 开关。写阶段暂时关闭它，让读地址紧跟重复 START。
     * SDK 组合调用在读阶段发 STOP。退出时无论成功或失败，都要恢复后续单次传输的设置。 */
    i2c_master_send_stop(0);
    unsigned char ok =
        i2c_master_write_read((uint8_t)(address << 1), (uint8_t *)tx, (uint8_t)tx_size, rx, (uint8_t)rx_size);
    i2c_master_send_stop(1);
    return ok ? QIMU_OK : QIMU_IO;
}

/*
 * 发起一次独立的 I²C 写事务.
 * 发送至少一个字节，完成后释放总线。
 *
 * @param[in] ctx 此平台共用一个控制器，允许传 NULL。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[in] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus writeBus(void *ctx, uint8_t address, const uint8_t *data, size_t size)
{
    (void)ctx;
    if (!data || !size || size > UINT8_MAX || address > 0x7f)
    {
        return QIMU_INVALID;
    }
    i2c_master_send_stop(1);
    return i2c_master_write((uint8_t)(address << 1), (uint8_t *)data, (uint8_t)size) ? QIMU_OK : QIMU_IO;
}

/*
 * 发起一次独立的 I²C 读事务.
 * 请求至少一个字节，失败时丢弃本次读到的数据。
 *
 * @param[in] ctx 此平台共用一个控制器，允许传 NULL。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[out] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readBus(void *ctx, uint8_t address, uint8_t *data, size_t size)
{
    (void)ctx;
    if (!data || !size || size > UINT8_MAX || address > 0x7f)
    {
        return QIMU_INVALID;
    }
    i2c_master_send_stop(1);
    return i2c_master_read((uint8_t)(address << 1), data, (uint8_t)size) ? QIMU_OK : QIMU_IO;
}

QimuI2c qimuB91I2cBus(void)
{
    return (QimuI2c){.ctx = NULL, .write_read = writeRead, .write = writeBus, .read = readBus};
}
