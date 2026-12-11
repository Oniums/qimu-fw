/**
 * @file examples/thermal_indicator/thermal_indicator.c
 *
 * 实现温度指示灯的采样与更新.
 * 写灯成功后才保存新状态，下一次采样沿用最近一次确认的状态。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "thermal_indicator.h"
#include "qimu/services/hysteresis.h"

QimuStatus thermalIndicatorInit(ThermalIndicator *app, QimuTemperature sensor, QimuIndicator indicator, int32_t low_uc,
                                int32_t high_uc)
{
    if (!app || !sensor.read_uc || !indicator.set || low_uc >= high_uc)
    {
        return QIMU_INVALID;
    }
    QimuStatus status = indicator.set(indicator.ctx, false);
    if (status == QIMU_OK)
    {
        *app = (ThermalIndicator){sensor, indicator, low_uc, high_uc, false};
    }
    return status;
}

QimuStatus thermalIndicatorStep(ThermalIndicator *app)
{
    if (!app || !app->sensor.read_uc || !app->indicator.set)
    {
        return QIMU_INVALID;
    }
    int32_t temperature_uc;
    QimuStatus status = app->sensor.read_uc(app->sensor.ctx, &temperature_uc);
    if (status != QIMU_OK)
    {
        return status;
    }
    bool next = qimuHysteresisNext(temperature_uc, app->low_uc, app->high_uc, app->on);

    /* 上一次写灯失败时，实际输出可能与缓存不同。即使目标值相同，也重新请求一次。 */
    status = app->indicator.set(app->indicator.ctx, next);
    if (status == QIMU_OK)
    {
        app->on = next;
    }
    return status;
}
