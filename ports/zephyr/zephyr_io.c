/**
 * @file ports/zephyr/zephyr_io.c
 *
 * 通过 Zephyr 读取温度和访问 GPIO.
 * 温度换算成微摄氏度，引脚通过 raw 接口读写物理电平。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "zephyr_io.h"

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
    QimuZephyrSensor *sensor = ctx;
    struct sensor_value value;
    if (!sensor || !sensor->device || !temperature_uc)
    {
        return QIMU_INVALID;
    }
    if (sensor_sample_fetch(sensor->device) < 0 || sensor_channel_get(sensor->device, sensor->channel, &value) < 0)
    {
        return QIMU_IO;
    }
    int64_t microdegrees = sensor_value_to_micro(&value);
    if (microdegrees < INT32_MIN || microdegrees > INT32_MAX)
    {
        return QIMU_IO;
    }
    *temperature_uc = (int32_t)microdegrees;
    return QIMU_OK;
}

/* GPIO HAL 使用物理电平。读写都走 raw 接口，避免设备树极性和 LED 驱动各反相一次。 */
/*
 * 设置引脚的物理电平.
 * 调用前须已将引脚配置为输出；high 为真时输出高电平。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] high 物理电平，真表示高电平。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus writePin(void *ctx, bool high)
{
    const struct gpio_dt_spec *pin = ctx;
    if (!pin)
    {
        return QIMU_INVALID;
    }
    return gpio_pin_set_raw(pin->port, pin->pin, high) < 0 ? QIMU_IO : QIMU_OK;
}

/*
 * 读取引脚的物理电平.
 * 只有读取成功才写入 high，逻辑极性由设备驱动解释。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[out] high 物理电平，真表示高电平。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readPin(void *ctx, bool *high)
{
    const struct gpio_dt_spec *pin = ctx;
    if (!pin || !high)
    {
        return QIMU_INVALID;
    }
    int level = gpio_pin_get_raw(pin->port, pin->pin);
    if (level < 0)
    {
        return QIMU_IO;
    }
    *high = level != 0;
    return QIMU_OK;
}

QimuGpioInput qimuZephyrInput(struct gpio_dt_spec *pin)
{
    return (QimuGpioInput){.ctx = pin, .read = readPin};
}

QimuTemperature qimuZephyrTemperature(QimuZephyrSensor *sensor)
{
    return (QimuTemperature){.ctx = sensor, .read_uc = readTemperature};
}

QimuGpioOutput qimuZephyrGpio(struct gpio_dt_spec *pin)
{
    return (QimuGpioOutput){.ctx = pin, .write = writePin};
}
