/**
 * @file ports/b85/qimu_b85.c
 *
 * TLSR8656 的 GPIO、SPI 和 UART 适配.
 * 在引脚上读写物理电平，通过板级描述符选择串口和 SPI 从设备。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* C 标准库 */
#include <limits.h>

/* 框架与板级接口 */
#include "qimu_b85.h"

/*
 * 读取引脚的物理电平.
 * 只有读取成功才写入 high，逻辑极性由设备驱动解释。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[out] high 物理电平，真表示高电平。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readPin(void *ctx, bool *high)
{
    QimuB85Pin *pin = ctx;
    if (!pin || !high)
    {
        return QIMU_INVALID;
    }
    *high = gpio_read(pin->pin) != 0;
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
    QimuB85Pin *pin = ctx;
    if (!pin)
    {
        return QIMU_INVALID;
    }
    gpio_write(pin->pin, high);
    return QIMU_OK;
}

/*
 * 尝试从 RX FIFO 取一个字节.
 * FIFO 为空时立即返回，byte 保留原值。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[out] byte 读到的字节，失败时保留原值。
 * @return 成功返回 QIMU_OK，FIFO 暂不可用时返回 QIMU_AGAIN。
 */
static QimuStatus tryReadByte(void *ctx, uint8_t *byte)
{
    QimuB85Uart *uart = ctx;
    if (!uart || !byte || uart->rx_index > 3u)
    {
        return QIMU_INVALID;
    }
    if ((reg_uart_buf_cnt & FLD_UART_RX_BUF_CNT) == 0)
    {
        return QIMU_AGAIN;
    }
    /* RX FIFO 容纳 8 字节，但只有 4 个数据寄存器地址。只在实际取走字节后轮换地址。 */
    *byte = reg_uart_data_buf(uart->rx_index);
    uart->rx_index = (uart->rx_index + 1u) & 3u;
    return QIMU_OK;
}

/*
 * 尝试向 TX FIFO 放入一个字节.
 * FIFO 已满时立即返回，宿主稍后可再次发送同一字节。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] byte 要放入发送 FIFO 的字节。
 * @return 成功返回 QIMU_OK，FIFO 暂不可用时返回 QIMU_AGAIN。
 */
static QimuStatus tryWriteByte(void *ctx, uint8_t byte)
{
    QimuB85Uart *uart = ctx;
    if (!uart)
    {
        return QIMU_INVALID;
    }
    /* SDK 的发送函数会等到 FIFO 有空位。先检查高半字节的占用量，保持轮询接口立即返回。 */
    if ((reg_uart_buf_cnt >> 4) >= 8)
    {
        return QIMU_AGAIN;
    }
    uart_ndma_send_byte(byte);
    return QIMU_OK;
}

/*
 * 在一次片选内写入数据.
 * BSP 预先设置传输模式和时钟，调用期间总线由当前设备独占。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus writeSpi(void *ctx, const uint8_t *data, size_t size)
{
    QimuB85Spi *spi = ctx;
    if (!spi || !data || !size || size > INT_MAX)
    {
        return QIMU_INVALID;
    }
    spi_write((uint8_t *)data, (int)size, NULL, 0, spi->cs_pin);
    return QIMU_OK;
}

/*
 * 发送命令后读取 SPI 响应.
 * 整个事务保持片选有效。底层出错时丢弃接收缓冲区。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] command 先行发送的命令字节。
 * @param[in] command_size 命令长度，单位为字节。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus commandRead(void *ctx, const uint8_t *command, size_t command_size, uint8_t *rx, size_t rx_size)
{
    QimuB85Spi *spi = ctx;
    if (!spi || !command || !rx || !command_size || !rx_size)
    {
        return QIMU_INVALID;
    }
    if (command_size > INT_MAX || rx_size > INT_MAX)
    {
        return QIMU_INVALID;
    }
    spi_read((uint8_t *)command, (int)command_size, rx, (int)rx_size, spi->cs_pin);
    return QIMU_OK;
}

QimuGpioInput qimuB85Input(QimuB85Pin *pin)
{
    return (QimuGpioInput){.ctx = pin, .read = readPin};
}

QimuGpioOutput qimuB85Output(QimuB85Pin *pin)
{
    return (QimuGpioOutput){.ctx = pin, .write = writePin};
}

QimuUart qimuB85Serial(QimuB85Uart *uart)
{
    return (QimuUart){.ctx = uart, .try_read = tryReadByte, .try_write = tryWriteByte};
}

QimuSpiDevice qimuB85SpiDevice(QimuB85Spi *spi)
{
    return (QimuSpiDevice){.ctx = spi, .command_read = commandRead, .write = writeSpi};
}
