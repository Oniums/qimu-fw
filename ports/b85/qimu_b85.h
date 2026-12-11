/**
 * @file ports/b85/qimu_b85.h
 *
 * TLSR8656 外设适配入口.
 * BSP 先配置时钟、引脚和外设，使用句柄期间须保持传入的描述符有效。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_B85_QIMU_B85_H__
#define __QIMU_B85_QIMU_B85_H__

/* 平台 SDK */
#include "gpio.h"
#include "spi.h"
#include "uart.h"

/* 框架与板级接口 */
#include "qimu/hal/gpio.h"
#include "qimu/hal/i2c.h"
#include "qimu/hal/spi.h"
#include "qimu/hal/uart.h"

/**
 * TLSR8656 的引脚.
 * 端口与方向由 BSP 配置，GPIO 回调使用物理电平。
 */
typedef struct
{
    GPIO_PinTypeDef pin; /**< 板级配置的引脚。 */
} QimuB85Pin;

/**
 * TLSR8656 的串口.
 * 接收和发送各自独占 FIFO，BSP 配置速率和帧格式。
 */
typedef struct
{
    uint8_t rx_index; /**< 下一个接收窗口的编号，范围为 0 至 3，FIFO 复位后从 0 开始。 */
} QimuB85Uart;

/**
 * TLSR8656 的 SPI 器件.
 * 在板级配置完成后组装句柄，命令与响应共用一次片选。
 */
typedef struct
{
    GPIO_PinTypeDef cs_pin; /**< 低有效的器件片选引脚。 */
} QimuB85Spi;

/**
 * TLSR8656 GPIO 输入句柄.
 * 借用 pin 读取物理电平，BSP 须已启用输入。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 读取物理电平的输入句柄。
 */
QimuGpioInput qimuB85Input(QimuB85Pin *pin);

/**
 * TLSR8656 GPIO 输出句柄.
 * 借用 pin 驱动物理高低电平，BSP 须已配置输出方向。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 写入物理电平的输出句柄。
 */
QimuGpioOutput qimuB85Output(QimuB85Pin *pin);

/**
 * TLSR8656 轮询串口.
 * 借用 uart 轮询收发。BSP 复位 FIFO 时须将 rx_index 和 SDK 的 TX 索引同步清零。
 *
 * @param[in] uart 已配置且由调用方持有的串口。
 * @return 使用轮询方式收发的 UART 句柄。
 */
QimuUart qimuB85Serial(QimuB85Uart *uart);

/**
 * TLSR8656 SPI 设备句柄.
 * 借用 spi 访问由 cs_pin 选中的器件。BSP 须将此引脚配为输出，空闲时置高。
 *
 * @param[in] spi 板级 SPI 描述符。
 * @return 片选已绑定到目标器件的 SPI 句柄。
 */
QimuSpiDevice qimuB85SpiDevice(QimuB85Spi *spi);

/**
 * TLSR8656 I²C 主机句柄.
 * 取得芯片内置 I²C 主机的同步句柄。多个句柄共享同一控制器，由宿主串行访问。
 *
 * @return 同步 I²C 主机句柄。
 */
QimuI2c qimuB85I2cBus(void);

#endif /* __QIMU_B85_QIMU_B85_H__ */
