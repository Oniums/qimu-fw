/**
 * @file include/qimu/hal/gpio.h
 *
 * GPIO 物理电平的输入与输出.
 * 板级代码配置引脚方向，回调收发物理高低电平。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_HAL_GPIO_H__
#define __QIMU_HAL_GPIO_H__

/* C 标准库 */
#include <stdbool.h>

/* 框架与板级接口 */
#include "qimu/status.h"

/**
 * GPIO 物理输入.
 * BSP 先配置引脚。回调读取物理电平，极性由使用引脚的设备解释。
 */
typedef struct
{
    void *ctx; /**< 调用回调时原样传入的上下文。 */

    /**
     * 采样引脚当前的物理电平.
     * 高低电平的业务含义由器件驱动决定。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[out] high 高电平写入 true，低电平写入 false。失败时保留原值。
     * @return 采样成功返回 QIMU_OK，否则返回适配器的错误码。
     */
    QimuStatus (*read)(void *ctx, bool *high);
} QimuGpioInput;

/**
 * GPIO 物理输出.
 * BSP 先配置方向和空闲电平。使用句柄期间须保持引脚上下文有效。
 */
typedef struct
{
    void *ctx; /**< 调用回调时原样传入的上下文。 */

    /**
     * 驱动引脚输出指定电平.
     * BSP 须先配置输出方向和引脚复用功能。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] high true 输出高电平，false 输出低电平。
     * @return 写入成功返回 QIMU_OK，否则返回适配器的错误码。
     */
    QimuStatus (*write)(void *ctx, bool high);
} QimuGpioOutput;

#endif /* __QIMU_HAL_GPIO_H__ */
