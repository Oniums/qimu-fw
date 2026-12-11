/**
 * @file include/qimu/device/temperature.h
 *
 * 温度设备的读取接口.
 * 不同温度源统一返回带符号的微摄氏度。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_DEVICE_TEMPERATURE_H__
#define __QIMU_DEVICE_TEMPERATURE_H__

/* C 标准库 */
#include <stdint.h>

/* 框架与板级接口 */
#include "qimu/status.h"

/**
 * 带符号的温度读数接口.
 * 一次成功采样给出微摄氏度；一摄氏度等于一百万微摄氏度。
 */
typedef struct
{
    void *ctx; /**< 调用回调时原样传入的上下文。 */

    /**
     * 读取一次温度.
     * 温度可为负值；1 °C 对应 1000000 µ°C。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[out] temperature_uc 温度，单位为微摄氏度。失败时保留原值。
     * @return 成功返回 QIMU_OK，否则返回温度设备的错误码。
     */
    QimuStatus (*read_uc)(void *ctx, int32_t *temperature_uc);
} QimuTemperature;

#endif /* __QIMU_DEVICE_TEMPERATURE_H__ */
