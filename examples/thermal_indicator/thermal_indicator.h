/**
 * @file examples/thermal_indicator/thermal_indicator.h
 *
 * 温度指示应用的配置与入口.
 * 宿主持有温度计和指示灯的上下文，通过两个阈值控制亮灭。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_EX_THERMAL_INDICATOR_H__
#define __QIMU_EX_THERMAL_INDICATOR_H__

/* 框架与板级接口 */
#include "qimu/device/temperature.h"
#include "qimu/device/indicator.h"

/**
 * 温度指示应用的状态.
 * 保存设备句柄和滞回阈值，宿主在各次采样之间持有此对象。
 */
typedef struct
{
    QimuTemperature sensor;  /**< 温度采样句柄。 */
    QimuIndicator indicator; /**< 指示灯控制句柄。 */
    int32_t low_uc;          /**< 灭灯阈值，单位为微摄氏度。 */
    int32_t high_uc;         /**< 亮灯阈值，单位为微摄氏度。 */
    bool on;                 /**< 上一次成功写入的亮灭状态，用于下一次滞回判断。 */
} ThermalIndicator;

/**
 * 关灯并初始化温度指示应用.
 * 只有首次关灯成功才写入 app。两个设备的上下文须在采样期间保持有效。
 *
 * @param[out] app 仅在关灯成功后写入。
 * @param[in] sensor 温度读取句柄，其上下文须在采样期间保持有效。
 * @param[in] indicator 亮灭控制句柄，其上下文同样由调用方持有。
 * @param[in] low_uc 灭灯阈值，单位 µ°C。
 * @param[in] high_uc 亮灯阈值，单位 µ°C，须大于 low_uc。
 * @return 初始化成功返回 QIMU_OK，参数无效返回 QIMU_INVALID，关灯失败返回指示器错误码。
 */
QimuStatus thermalIndicatorInit(ThermalIndicator *app, QimuTemperature sensor, QimuIndicator indicator, int32_t low_uc,
                                int32_t high_uc);

/**
 * 采样一次并按温度更新指示灯.
 * 采样失败时跳过写灯。写灯失败时保留上一次确认的状态，供下一次采样使用。
 *
 * @param[in,out] app 已初始化的应用，保存最近一次确认的亮灭状态。
 * @return 成功返回 QIMU_OK，参数无效返回 QIMU_INVALID，采样或写灯失败时传递设备错误码。
 */
QimuStatus thermalIndicatorStep(ThermalIndicator *app);

#endif /* __QIMU_EX_THERMAL_INDICATOR_H__ */
