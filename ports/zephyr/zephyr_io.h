/**
 * @file ports/zephyr/zephyr_io.h
 *
 * 声明 Zephyr 温度和 GPIO 的适配入口.
 * 设备树提供控制器与引脚，使用句柄期间描述符须保持有效。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_ZEPHYR_ZEPHYR_IO_H__
#define __QIMU_ZEPHYR_ZEPHYR_IO_H__

/* 平台 SDK */
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>

/* 框架与板级接口 */
#include "qimu/device/temperature.h"
#include "qimu/hal/gpio.h"

/**
 * Zephyr 温度通道绑定.
 * 设备必须以摄氏度报告所选通道的采样值。
 */
typedef struct
{
    const struct device *device; /**< 已就绪的 Zephyr 传感器设备。 */
    enum sensor_channel channel; /**< 以摄氏度为单位的温度通道。 */
} QimuZephyrSensor;

/**
 * 从 Zephyr 温度通道读取样本.
 * 每次读取都重新采样，须在允许等待设备的上下文中使用。
 *
 * @param[in] sensor 调用方持有的温度设备配置。
 * @return 通过 read_uc 读取微摄氏度的句柄。
 */
QimuTemperature qimuZephyrTemperature(QimuZephyrSensor *sensor);

/**
 * 通过设备树描述符读取引脚.
 * 读取物理电平，GPIO_ACTIVE_LOW 由上层设备驱动解释。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 读取物理电平的输入句柄。
 */
QimuGpioInput qimuZephyrInput(struct gpio_dt_spec *pin);

/**
 * 通过设备树描述符设置引脚.
 * 描述符须持续有效，且引脚已经配置为输出。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 写入物理电平的输出句柄。
 */
QimuGpioOutput qimuZephyrGpio(struct gpio_dt_spec *pin);

#endif /* __QIMU_ZEPHYR_ZEPHYR_IO_H__ */
