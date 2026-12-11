/**
 * @file tests/sdk_link/probe.c
 *
 * 交叉链接时引用各目标的外设接口.
 * 这个入口用于检查真实 SDK 符号，无启动代码和板级初始化。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu/drivers/spi_id.h"
#include "qimu/drivers/tmp102.h"
#include "qimu/drivers/uart_stream.h"

#if defined(QIMU_TEST_B91) && QIMU_TEST_B91
/* 框架与板级接口 */
#include "qimu_b91.h"
#elif defined(QIMU_TEST_B85) && QIMU_TEST_B85
/* 框架与板级接口 */
#include "qimu_b85.h"
#elif defined(QIMU_TEST_MG22) && QIMU_TEST_MG22
/* 框架与板级接口 */
#include "qimu_mg22.h"
#endif

/**
 * 引用目标 SDK 的全部外设接口.
 * 仅验证编译与链接。本入口依赖外部描述符，不能作为上电入口。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @param[in] bus 已配置的 I²C 主机描述符。
 * @param[in] spi 板级 SPI 描述符。
 * @param[in] uart 已配置且由调用方持有的串口。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
QimuStatus qimuLinkProbe(void *pin, void *bus, void *spi, void *uart)
{
#if defined(QIMU_TEST_B91) && QIMU_TEST_B91
    (void)bus;
    QimuGpioInput input = qimuB91Input(pin);
    QimuGpioOutput output = qimuB91Output(pin);
    QimuI2c i2c = qimuB91I2cBus();
    QimuSpiDevice flash = qimuB91SpiDevice(spi);
    QimuUart serial = qimuB91Serial(uart);
#elif defined(QIMU_TEST_B85) && QIMU_TEST_B85
    (void)bus;
    QimuGpioInput input = qimuB85Input(pin);
    QimuGpioOutput output = qimuB85Output(pin);
    QimuI2c i2c = qimuB85I2cBus();
    QimuSpiDevice flash = qimuB85SpiDevice(spi);
    QimuUart serial = qimuB85Serial(uart);
#elif defined(QIMU_TEST_MG22) && QIMU_TEST_MG22
    QimuGpioInput input = qimuMg22Input(pin);
    QimuGpioOutput output = qimuMg22Output(pin);
    QimuI2c i2c = qimuMg22I2cBus(bus);
    QimuSpiDevice flash = qimuMg22SpiDevice(spi);
    QimuUart serial = qimuMg22Serial(uart);
#endif
    bool high = false;
    QimuSpiId id;
    QimuTmp102 chip;
    chip.bus = i2c;
    chip.address = 0x48;
    QimuTemperature sensor = qimuTmp102Temperature(&chip);
    int32_t temperature_uc;
    uint8_t byte = 0;
    size_t count;
    if (input.read(input.ctx, &high) != QIMU_OK || output.write(output.ctx, high) != QIMU_OK
        || sensor.read_uc(sensor.ctx, &temperature_uc) != QIMU_OK
        || i2c.write(i2c.ctx, chip.address, &byte, 1) != QIMU_OK || i2c.read(i2c.ctx, chip.address, &byte, 1) != QIMU_OK
        || flash.write(flash.ctx, &byte, 1) != QIMU_OK || qimuSpiReadId(flash, &id) != QIMU_OK
        || qimuUartReadSome(serial, &byte, 1, &count) != QIMU_OK)
    {
        return QIMU_IO;
    }
    return qimuUartWriteSome(serial, &byte, 1, &count);
}
