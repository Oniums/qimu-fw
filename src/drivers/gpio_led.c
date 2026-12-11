/**
 * @file src/drivers/gpio_led.c
 *
 * 用 GPIO 实现指示灯.
 * 写引脚时根据接线极性转换逻辑亮灭状态。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu/drivers/gpio_led.h"

/*
 * 按接线极性控制指示灯.
 * 将逻辑亮灭转换为物理电平，再交给板级 GPIO 输出回调。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] on 请求的逻辑亮灭状态。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus setLed(void *ctx, bool on)
{
    const QimuGpioLed *led = ctx;
    if (!led || !led->pin.write)
    {
        return QIMU_INVALID;
    }
    return led->pin.write(led->pin.ctx, on != led->active_low);
}

QimuIndicator qimuGpioLedIndicator(QimuGpioLed *led)
{
    return (QimuIndicator){.ctx = led, .set = setLed};
}
