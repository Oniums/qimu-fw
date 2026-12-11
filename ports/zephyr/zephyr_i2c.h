/**
 * @file ports/zephyr/zephyr_i2c.h
 *
 * 将 Zephyr I²C 控制器接入框架.
 * 调用方负责检查设备是否就绪，并持有适配器。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_ZEPHYR_ZEPHYR_I2C_H__
#define __QIMU_ZEPHYR_ZEPHYR_I2C_H__

/* 平台 SDK */
#include <zephyr/device.h>

/* 框架与板级接口 */
#include "qimu/hal/i2c.h"

/**
 * Zephyr I²C 控制器绑定.
 * 宿主负责检查设备已就绪，并保持控制器有效。
 */
typedef struct
{
    const struct device *controller; /**< 已就绪的 Zephyr I²C 控制器。 */
} QimuZephyrI2c;

/**
 * 取得 Zephyr 的同步 I²C 句柄.
 * 适配器和已就绪的控制器须在使用句柄期间保持有效。
 *
 * @param[in] adapter 已就绪的控制器及其适配器。
 * @return 同步 I²C 主机句柄。
 */
QimuI2c qimuZephyrI2cBus(QimuZephyrI2c *adapter);

#endif /* __QIMU_ZEPHYR_ZEPHYR_I2C_H__ */
