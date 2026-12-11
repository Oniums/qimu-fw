/**
 * @file include/qimu/drivers/gpio_led.h
 *
 * 将 GPIO 输出映射为 LED 开关.
 * 板级代码提供引脚和有效极性，应用只操作指示灯。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_DRIVERS_GPIO_LED_H__
#define __QIMU_DRIVERS_GPIO_LED_H__

/* 框架与板级接口 */
#include "qimu/device/indicator.h"
#include "qimu/hal/gpio.h"

/**
 * GPIO 驱动的 LED.
 * 通过 active_low 指定板上的亮灯电平。
 */
typedef struct
{
    QimuGpioOutput pin; /**< 板级配置的引脚。 */
    bool active_low;    /**< 为 true 时，输出低电平点亮 LED。 */
} QimuGpioLed;

/**
 * 取得 LED 的逻辑开关句柄.
 * 创建句柄时不改变电平，使用期间须保持 LED 配置及其 GPIO 上下文有效。
 *
 * @param[in] led 板级代码持有的配置。使用句柄期间，led 和 pin.ctx 都须有效。
 * @return 按逻辑亮灭控制的指示灯句柄。
 */
QimuIndicator qimuGpioLedIndicator(QimuGpioLed *led);

#endif /* __QIMU_DRIVERS_GPIO_LED_H__ */
