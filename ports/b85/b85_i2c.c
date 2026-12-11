/**
 * @file ports/b85/b85_i2c.c
 *
 * TLSR8656 的 I²C 主机事务.
 * 适配器把独立读、独立写和组合写读映射到同一个控制器。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 平台 SDK */
#include "i2c.h"

/* 框架与板级接口 */
#include "qimu_b85.h"

/*
 * 提交一个 B85 I²C 控制字.
 * 等待 BUSY 清零后返回，供调用方读取应答或启动下一阶段。本函数无返回值。
 *
 * @param[in] command 写入控制寄存器的阶段命令。
 */
static void runCommand(uint8_t command)
{
    reg_i2c_ctrl = command;
    while (reg_i2c_status & FLD_I2C_CMD_BUSY)
    {
        /* 等待本阶段结束，再读取应答或发出下一条命令。 */
    }
}

/*
 * 发 START 并发送含方向位的地址.
 * 控制器结束地址阶段后读取 NACK 标志。
 *
 * @param[in] wire_address 包含方向位的线上地址字节。
 * @return 从机应答时返回 true，收到 NACK 时返回 false。
 */
static bool sendAddress(uint8_t wire_address)
{
    i2c_set_id(wire_address);
    runCommand(FLD_I2C_CMD_START | FLD_I2C_CMD_ID);
    return !(reg_i2c_status & FLD_I2C_NAK);
}

/*
 * 执行一笔 I²C 主机传输.
 * 两个长度决定传输方向。组合写读在两段之间保留总线。
 *
 * @param[in] ctx 此平台共用一个控制器，允许传 NULL。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[in] tx 写阶段的数据。
 * @param[in] tx_size 写阶段字节数。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus transfer(void *ctx, uint8_t address, const uint8_t *tx, size_t tx_size, uint8_t *rx, size_t rx_size)
{
    (void)ctx;
    if (address > 0x7f || (tx_size && !tx) || (rx_size && !rx))
    {
        return QIMU_INVALID;
    }
    uint8_t wire_address = (uint8_t)(address << 1);
    bool ack = !tx_size || sendAddress(wire_address);
    for (size_t i = 0; ack && i < tx_size; ++i)
    {
        reg_i2c_di = tx[i];
        runCommand(FLD_I2C_CMD_DI);
        ack = !(reg_i2c_status & FLD_I2C_NAK);
    }
    if (rx_size && ack)
    {
        ack = sendAddress(wire_address | 1u);
    }
    if (ack)
    {
        for (size_t i = 0; i < rx_size; ++i)
        {
            uint8_t command = FLD_I2C_CMD_DI | FLD_I2C_CMD_READ_ID;

            /* B85 的 ACK 控制位置 1 表示主机回 NACK，通知从机本字节是最后一个。 */
            if (i == rx_size - 1)
            {
                command |= FLD_I2C_CMD_ACK;
            }
            runCommand(command);
            rx[i] = reg_i2c_di;
        }
    }
    /* 从机拒绝地址或写入字节时也要发 STOP，释放总线后再向上层报错。 */
    runCommand(FLD_I2C_CMD_STOP);
    return ack ? QIMU_OK : QIMU_IO;
}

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
 * @param[in] ctx 此平台共用一个控制器，允许传 NULL。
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
 * @param[in] ctx 此平台共用一个控制器，允许传 NULL。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[out] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readBus(void *ctx, uint8_t address, uint8_t *data, size_t size)
{
    return size ? transfer(ctx, address, NULL, 0, data, size) : QIMU_INVALID;
}

QimuI2c qimuB85I2cBus(void)
{
    return (QimuI2c){.ctx = NULL, .write_read = writeRead, .write = writeBus, .read = readBus};
}
