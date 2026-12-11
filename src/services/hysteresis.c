/**
 * @file src/services/hysteresis.c
 *
 * 计算滞回开关的下一状态.
 * 上下边界均包含在触发区间内，调用方持有上次状态。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu/services/hysteresis.h"

bool qimuHysteresisNext(int32_t value, int32_t low, int32_t high, bool previous)
{
    if (value >= high)
    {
        return true;
    }
    if (value <= low)
    {
        return false;
    }
    return previous;
}
