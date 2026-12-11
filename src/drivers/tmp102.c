/**
 * @file src/drivers/tmp102.c
 *
 * 解析 TMP102 的温度寄存器.
 * 普通模式和扩展模式使用不同位宽，转换后的单位均为微摄氏度。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu/drivers/tmp102.h"

/*
 * 采样并换算为微摄氏度.
 * 仅在采样和换算成功后写入输出。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[out] temperature_uc 温度输出，单位为微摄氏度，失败时保留原值。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readTemperature(void *ctx, int32_t *temperature_uc)
{
    const QimuTmp102 *sensor = ctx;
    if (!sensor || !sensor->bus.write_read || !temperature_uc || sensor->address < 0x48 || sensor->address > 0x4b)
    {
        return QIMU_INVALID;
    }

    const uint8_t TEMPERATURE_REGISTER = 0;
    uint8_t data[2];
    QimuStatus status =
        sensor->bus.write_read(sensor->bus.ctx, sensor->address, &TEMPERATURE_REGISTER, 1, data, sizeof(data));
    if (status != QIMU_OK)
    {
        return status;
    }

    const uint16_t word = (uint16_t)((uint16_t)data[0] << 8 | data[1]);

    /* 温度寄存器的最低位区分普通和扩展格式。温度值左对齐，有效位数分别为 12 和 13。 */
    const unsigned bits = (word & 1u) ? 13u : 12u;
    int32_t counts = word >> (16u - bits);

    /* 用有效位宽还原补码负数，避免依赖 C99 对负数右移的具体实现。 */
    if (word & 0x8000u)
    {
        counts -= (int32_t)(1u << bits);
    }
    /* 两种格式的每一计数都对应 0.0625 °C。 */
    *temperature_uc = counts * 62500;
    return QIMU_OK;
}

QimuTemperature qimuTmp102Temperature(QimuTmp102 *sensor)
{
    return (QimuTemperature){.ctx = sensor, .read_uc = readTemperature};
}
