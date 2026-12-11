/**
 * @file ports/mg22/qimu_mg22.c
 *
 * EFR32MG22 的 GPIO、SPI 和 UART 适配.
 * 在引脚上读写物理电平，通过板级描述符选择串口和 SPI 从设备。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu_mg22.h"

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
    QimuMg22Pin *pin = ctx;
    if (!pin || !high)
    {
        return QIMU_INVALID;
    }
    *high = GPIO_PinInGet(pin->port, pin->pin) != 0;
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
    QimuMg22Pin *pin = ctx;
    if (!pin)
    {
        return QIMU_INVALID;
    }
    if (high)
    {
        GPIO_PinOutSet(pin->port, pin->pin);
    }
    else
    {
        GPIO_PinOutClear(pin->port, pin->pin);
    }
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
    QimuMg22Uart *uart = ctx;
    if (!uart || !byte || !uart->instance)
    {
        return QIMU_INVALID;
    }
    if (!(USART_StatusGet(uart->instance) & USART_STATUS_RXDATAV))
    {
        return QIMU_AGAIN;
    }
    *byte = USART_Rx(uart->instance);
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
    QimuMg22Uart *uart = ctx;
    if (!uart || !uart->instance)
    {
        return QIMU_INVALID;
    }
    if (!(USART_StatusGet(uart->instance) & USART_STATUS_TXBL))
    {
        return QIMU_AGAIN;
    }
    USART_Tx(uart->instance, byte);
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
    QimuMg22Spi *spi = ctx;
    if (!spi || !data || !size || !spi->instance)
    {
        return QIMU_INVALID;
    }
    GPIO_PinOutClear(spi->cs.port, spi->cs.pin);
    for (size_t i = 0; i < size; ++i)
    {
        (void)USART_SpiTransfer(spi->instance, data[i]);
    }
    GPIO_PinOutSet(spi->cs.port, spi->cs.pin);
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
    QimuMg22Spi *spi = ctx;
    if (!spi || !command || !rx || !command_size || !rx_size || !spi->instance)
    {
        return QIMU_INVALID;
    }
    GPIO_PinOutClear(spi->cs.port, spi->cs.pin);
    for (size_t i = 0; i < command_size; ++i)
    {
        (void)USART_SpiTransfer(spi->instance, command[i]);
    }
    /* 命令与响应共用一次片选。逐字节发送 0xFF 产生接收时钟，从机才能移出响应。 */
    for (size_t i = 0; i < rx_size; ++i)
    {
        rx[i] = USART_SpiTransfer(spi->instance, 0xff);
    }
    GPIO_PinOutSet(spi->cs.port, spi->cs.pin);
    return QIMU_OK;
}

QimuGpioInput qimuMg22Input(QimuMg22Pin *pin)
{
    return (QimuGpioInput){.ctx = pin, .read = readPin};
}

QimuGpioOutput qimuMg22Output(QimuMg22Pin *pin)
{
    return (QimuGpioOutput){.ctx = pin, .write = writePin};
}

QimuUart qimuMg22Serial(QimuMg22Uart *uart)
{
    return (QimuUart){.ctx = uart, .try_read = tryReadByte, .try_write = tryWriteByte};
}

QimuSpiDevice qimuMg22SpiDevice(QimuMg22Spi *spi)
{
    return (QimuSpiDevice){.ctx = spi, .command_read = commandRead, .write = writeSpi};
}
