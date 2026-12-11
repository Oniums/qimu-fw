/**
 * @file include/qimu/drivers/tmp102.h
 *
 * 接入 I²C 总线上的 TMP102.
 * BSP 提供地址、供电和总线，驱动提供温度读取句柄。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_DRIVERS_TMP102_H__
#define __QIMU_DRIVERS_TMP102_H__

/* 框架与板级接口 */
#include "qimu/device/temperature.h"
#include "qimu/hal/i2c.h"

/**
 * TMP102 的板级配置.
 * ADD0 接线决定地址。BSP 须在上电并完成首次转换后使用。
 */
typedef struct
{
    QimuI2c bus;     /**< 负责本器件事务的 I²C 主机。 */
    uint8_t address; /**< ADD0 接线决定的 7 位地址，取值 0x48 至 0x4B。 */
} QimuTmp102;

/**
 * 取得 TMP102 的温度读取句柄.
 * 实际读取发生在 read_uc 回调中。使用期间须保持 sensor 和 I²C 总线上下文有效。
 *
 * @param[in] sensor 含 write_read 回调的器件配置。使用句柄期间，sensor 和总线上下文须有效。
 * @return 通过 read_uc 读取微摄氏度的句柄。
 */
QimuTemperature qimuTmp102Temperature(QimuTmp102 *sensor);

#endif /* __QIMU_DRIVERS_TMP102_H__ */
