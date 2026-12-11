/**
 * @file boards/host/main.c
 *
 * 在主机上运行温度指示灯示例.
 * 依次送入四组温度，打印应用状态与模拟引脚电平。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* C 标准库 */
#include <stdio.h>

/* 框架与板级接口 */
#include "host_io.h"
#include "qimu/drivers/tmp102.h"
#include "qimu/drivers/gpio_led.h"
#include "thermal_indicator.h"

/**
 * 在主机上运行温度指示灯示例.
 * 依次送入四组温度，打印应用状态与模拟引脚电平。
 *
 * @return 成功返回 0，失败返回非零值。
 */
int main(void)
{
    HostIo io = {.address = 0x48};
    QimuTmp102 sensor = {.bus = hostI2c(&io), .address = io.address};
    QimuGpioLed led = {.pin = hostGpio(&io), .active_low = true};
    ThermalIndicator app;
    QimuStatus status =
        thermalIndicatorInit(&app, qimuTmp102Temperature(&sensor), qimuGpioLedIndicator(&led), 25000000, 27000000);
    if (status != QIMU_OK)
    {
        return 1;
    }

    const int SAMPLES_C[] = {24, 27, 26, 25};
    for (size_t i = 0; i < sizeof(SAMPLES_C) / sizeof(SAMPLES_C[0]); ++i)
    {
        /* TMP102 普通格式把 12 位温度左对齐，因此每 1 °C 在寄存器中对应 0x0100。 */
        io.register_word = (uint16_t)(SAMPLES_C[i] * 256);
        if (thermalIndicatorStep(&app) != QIMU_OK)
        {
            return 1;
        }
        printf("%d C  indicator=%s  pin=%s\n", SAMPLES_C[i], app.on ? "on" : "off", io.pin_high ? "high" : "low");
    }
    return 0;
}
