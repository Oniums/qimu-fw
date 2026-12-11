/**
 * @file boards/nrf52840dk/main.c
 *
 * 在 nRF52840 DK 上驱动温度指示灯.
 * 设备树决定使用片内温度通道还是外接 TMP102，主循环每 500 ms 采样一次。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 平台 SDK */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* 框架与板级接口 */
#include "qimu/drivers/gpio_led.h"
#include "thermal_indicator.h"
#include "zephyr_io.h"
#if DT_NODE_EXISTS(DT_ALIAS(kit_temperature))
/* 框架与板级接口 */
#include "qimu/drivers/tmp102.h"
#include "zephyr_i2c.h"
#endif

/**
 * 在 nRF52840 DK 上驱动温度指示灯.
 * 设备树决定使用片内温度通道还是外接 TMP102，主循环每 500 ms 采样一次。
 *
 * @return 初始化失败时返回 1，初始化成功后持续采样。
 */
int main(void)
{
    struct gpio_dt_spec pin = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

    /* 有 kit_temperature 别名的板型使用外接 TMP102，其余配置读取芯片自身温度。 */
#if DT_NODE_EXISTS(DT_ALIAS(kit_temperature))
    QimuZephyrI2c bus = {
        .controller = DEVICE_DT_GET(DT_BUS(DT_ALIAS(kit_temperature))),
    };
    if (!device_is_ready(bus.controller))
    {
        return 1;
    }
    QimuTmp102 sensor = {.bus = qimuZephyrI2cBus(&bus), .address = DT_REG_ADDR(DT_ALIAS(kit_temperature))};
    QimuTemperature temperature = qimuTmp102Temperature(&sensor);
#else
    QimuZephyrSensor sensor = {
        .device = DEVICE_DT_GET(DT_NODELABEL(temp)),
        .channel = SENSOR_CHAN_DIE_TEMP,
    };
    if (!device_is_ready(sensor.device))
    {
        return 1;
    }
    QimuTemperature temperature = qimuZephyrTemperature(&sensor);
#endif
    if (!gpio_is_ready_dt(&pin) || gpio_pin_configure_dt(&pin, GPIO_OUTPUT_INACTIVE) < 0)
    {
        printk("Indicator unavailable\n");
        return 1;
    }
    QimuGpioLed led = {.pin = qimuZephyrGpio(&pin), .active_low = (pin.dt_flags & GPIO_ACTIVE_LOW) != 0};
    ThermalIndicator app;
    if (thermalIndicatorInit(&app, temperature, qimuGpioLedIndicator(&led), 25000000, 27000000) != QIMU_OK)
    {
        return 1;
    }
    for (;;)
    {
        if (thermalIndicatorStep(&app) != QIMU_OK)
        {
            printk("Temperature indicator I/O failure\n");
        }
        k_sleep(K_MSEC(500));
    }
}
