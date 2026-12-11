/**
 * @file ports/mg22/qimu_mg22.h
 *
 * EFR32MG22 外设适配入口.
 * BSP 先配置时钟、引脚和外设，使用句柄期间须保持传入的描述符有效。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_MG22_QIMU_MG22_H__
#define __QIMU_MG22_QIMU_MG22_H__

/* 平台 SDK */
#include "em_gpio.h"
#include "em_i2c.h"
#include "em_usart.h"

/* 框架与板级接口 */
#include "qimu/hal/gpio.h"
#include "qimu/hal/i2c.h"
#include "qimu/hal/spi.h"
#include "qimu/hal/uart.h"

/**
 * EFR32MG22 的引脚.
 * 端口与方向由 BSP 配置，GPIO 回调使用物理电平。
 */
typedef struct
{
    GPIO_Port_TypeDef port; /**< GPIO 端口。 */
    unsigned int pin;       /**< 板级配置的引脚。 */
} QimuMg22Pin;

/**
 * EFR32MG22 的串口.
 * 接收和发送各自独占 FIFO，BSP 配置速率和帧格式。
 */
typedef struct
{
    USART_TypeDef *instance; /**< BSP 已初始化的外设实例。 */
} QimuMg22Uart;

/**
 * EFR32MG22 的 SPI 器件.
 * 在板级配置完成后组装句柄，命令与响应共用一次片选。
 */
typedef struct
{
    USART_TypeDef *instance; /**< BSP 已初始化的外设实例。 */
    QimuMg22Pin cs;          /**< 低有效的软件片选引脚。 */
} QimuMg22Spi;

/**
 * EFR32MG22 的 I²C 控制器.
 * BSP 负责时钟、路由和主机速率。
 */
typedef struct
{
    I2C_TypeDef *instance; /**< BSP 已初始化的外设实例。 */
} QimuMg22I2c;

/**
 * EFR32MG22 GPIO 输入句柄.
 * 借用 pin 读取物理电平，BSP 须已启用输入。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 读取物理电平的输入句柄。
 */
QimuGpioInput qimuMg22Input(QimuMg22Pin *pin);

/**
 * EFR32MG22 GPIO 输出句柄.
 * 借用 pin 驱动物理高低电平，BSP 须已配置输出方向。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 写入物理电平的输出句柄。
 */
QimuGpioOutput qimuMg22Output(QimuMg22Pin *pin);

/**
 * EFR32MG22 轮询串口.
 * 借用 uart 的异步 USART。收发各自独占对应 FIFO，可在暂不可用时重试。
 *
 * @param[in] uart 已配置且由调用方持有的串口。
 * @return 使用轮询方式收发的 UART 句柄。
 */
QimuUart qimuMg22Serial(QimuMg22Uart *uart);

/**
 * EFR32MG22 SPI 设备句柄.
 * 借用 spi。BSP 须关闭 USART 自动片选，并将 cs 配为输出、空闲置高。
 *
 * @param[in] spi 板级 SPI 描述符。
 * @return 片选已绑定到目标器件的 SPI 句柄。
 */
QimuSpiDevice qimuMg22SpiDevice(QimuMg22Spi *spi);

/**
 * EFR32MG22 I²C 主机句柄.
 * 借用 bus 的 I²C 控制器。每段最多 65535 字节，宿主须串行访问同一实例。
 *
 * @param[in] bus 已配置的 I²C 主机描述符。
 * @return 同步 I²C 主机句柄。
 */
QimuI2c qimuMg22I2cBus(QimuMg22I2c *bus);

#endif /* __QIMU_MG22_QIMU_MG22_H__ */
