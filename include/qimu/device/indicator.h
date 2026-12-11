/**
 * @file include/qimu/device/indicator.h
 *
 * 指示灯的逻辑开关接口.
 * 调用方使用亮灭状态，设备驱动负责处理引脚极性。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_DEVICE_INDICATOR_H__
#define __QIMU_DEVICE_INDICATOR_H__

/* C 标准库 */
#include <stdbool.h>

/* 框架与板级接口 */
#include "qimu/status.h"

/**
 * 可控制亮灭的指示器.
 * 由设备驱动处理实际引脚的有效极性。写失败后可以重试同一状态。
 */
typedef struct
{
    void *ctx; /**< 调用回调时原样传入的上下文。 */

    /**
     * 将指示灯设置为指定状态.
     * 失败后可以再次请求相同状态，调用方只在写入成功后更新自己的记录。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] on true 请求点亮，false 请求熄灭。
     * @return 成功返回 QIMU_OK，否则返回指示灯设备的错误码。
     */
    QimuStatus (*set)(void *ctx, bool on);
} QimuIndicator;

#endif /* __QIMU_DEVICE_INDICATOR_H__ */
