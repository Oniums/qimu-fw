/**
 * @file ports/host/host_io.c
 *
 * 模拟桌面示例的 I²C 寄存器和 GPIO.
 * 同一对象保存设备地址、温度寄存器值和最近写入的电平。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "host_io.h"

/*
 * 模拟主机上的温度寄存器.
 * 仅接受寄存器零的组合写读，按高字节在前返回两个字节。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] address 未左移的 7 位从设备地址。
 * @param[in] tx 写阶段的数据。
 * @param[in] tx_size 写阶段字节数。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readRegister(void *ctx, uint8_t address, const uint8_t *tx, size_t tx_size, uint8_t *rx,
                               size_t rx_size)
{
    const HostIo *io = ctx;
    if (address != io->address || tx_size != 1 || rx_size != 2 || tx[0] != 0)
    {
        return QIMU_IO;
    }
    rx[0] = (uint8_t)(io->register_word >> 8);
    rx[1] = (uint8_t)io->register_word;
    return QIMU_OK;
}

/*
 * 设置引脚的物理电平.
 * 调用前须已将引脚配置为输出；high 为真时输出高电平。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] high 物理电平，真表示高电平。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus writePin(void *ctx, bool high)
{
    HostIo *io = ctx;
    io->pin_high = high;
    return QIMU_OK;
}

QimuI2c hostI2c(HostIo *io)
{
    return (QimuI2c){.ctx = io, .write_read = readRegister};
}

QimuGpioOutput hostGpio(HostIo *io)
{
    return (QimuGpioOutput){.ctx = io, .write = writePin};
}
