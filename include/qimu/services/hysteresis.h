/**
 * @file include/qimu/services/hysteresis.h
 *
 * 带上下阈值的滞回判断.
 * 读数落在两个阈值之间时保留原状态。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_SERVICES_HYSTERESIS_H__
#define __QIMU_SERVICES_HYSTERESIS_H__

/* C 标准库 */
#include <stdbool.h>
#include <stdint.h>

/**
 * 根据两个阈值判断开关状态.
 * 三个数值须使用相同单位，low 小于 high。
 *
 * @param[in] value 本次采样值。
 * @param[in] low 包含边界的关闭阈值。
 * @param[in] high 包含边界的开启阈值。
 * @param[in] previous 上一次确认的开关状态。
 * @return value 达到 high 时为 true，降到 low 时为 false，两者之间沿用 previous。
 */
bool qimuHysteresisNext(int32_t value, int32_t low, int32_t high, bool previous);

#endif /* __QIMU_SERVICES_HYSTERESIS_H__ */
