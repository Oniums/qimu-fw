/**
 * @file ports/b91/qimu_b91.h
 *
 * Telink B91 外设适配入口.
 * BSP 先配置时钟、引脚和外设，使用句柄期间须保持传入的描述符有效。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_B91_QIMU_B91_H__
#define __QIMU_B91_QIMU_B91_H__

/* 平台 SDK */
#include "gpio.h"
#include "i2c.h"
#include "spi.h"
#include "uart.h"

/* 框架与板级接口 */
#include "qimu/hal/gpio.h"
#include "qimu/hal/i2c.h"
#include "qimu/hal/spi.h"
#include "qimu/hal/uart.h"

/**
 * Telink B91 的引脚.
 * 端口与方向由 BSP 配置，GPIO 回调使用物理电平。
 */
typedef struct
{
    gpio_pin_e pin; /**< 板级配置的引脚。 */
} QimuB91Pin;

/**
 * Telink B91 的串口.
 * 接收和发送各自独占 FIFO，BSP 配置速率和帧格式。
 */
typedef struct
{
    uart_num_e instance; /**< BSP 已初始化的外设实例。 */
} QimuB91Uart;

/**
 * Telink B91 的 SPI 器件.
 * 在板级配置完成后组装句柄，命令与响应共用一次片选。
 */
typedef struct
{
    spi_sel_e instance; /**< BSP 已初始化的外设实例。 */
} QimuB91Spi;

/**
 * Telink B91 GPIO 输入句柄.
 * 借用 pin 读取物理电平，BSP 须已启用输入。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 读取物理电平的输入句柄。
 */
QimuGpioInput qimuB91Input(QimuB91Pin *pin);

/**
 * Telink B91 GPIO 输出句柄.
 * 借用 pin 驱动物理高低电平，BSP 须已配置输出方向。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 写入物理电平的输出句柄。
 */
QimuGpioOutput qimuB91Output(QimuB91Pin *pin);

/**
 * Telink B91 轮询串口.
 * 借用 uart 轮询 UART0 或 UART1。每个方向独占 FIFO，以便检查后直接读写。
 *
 * @param[in] uart 已配置且由调用方持有的串口。
 * @return 使用轮询方式收发的 UART 句柄。
 */
QimuUart qimuB91Serial(QimuB91Uart *uart);

/**
 * Telink B91 SPI 设备句柄.
 * 借用 spi。板级配置须关闭独立命令、地址和 dummy 阶段，命令字节由调用方传入。
 *
 * @param[in] spi 板级 SPI 描述符。
 * @return 片选已绑定到目标器件的 SPI 句柄。
 */
QimuSpiDevice qimuB91SpiDevice(QimuB91Spi *spi);

/**
 * Telink B91 I²C 主机句柄.
 * 取得芯片内置 I²C 主机的同步句柄。单段为 1 至 255 字节，整笔事务须独占控制器。
 *
 * @return 同步 I²C 主机句柄。
 */
QimuI2c qimuB91I2cBus(void);

#endif /* __QIMU_B91_QIMU_B91_H__ */
