/**
 * @file tests/test_kit.c
 *
 * 验证温度驱动和指示灯应用.
 * 覆盖温度编码、独立实例、阈值边界和写灯失败后的恢复。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* C 标准库 */
#include <stdio.h>
#include <stdlib.h>

/* 框架与板级接口 */
#include "host_io.h"
#include "qimu/drivers/gpio_led.h"
#include "qimu/drivers/tmp102.h"
#include "thermal_indicator.h"

/** 断言失败时打印源码位置并终止当前测试. */
#define CHECK(expression)                                                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(expression))                                                                                             \
        {                                                                                                              \
            fprintf(stderr, "line %d: %s\n", __LINE__, #expression);                                                   \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)

/*
 * 验证 TMP102 温度寄存器换算.
 * 覆盖正温、负温、扩展模式和读失败后的输出。本函数无返回值。
 */
static void temperatureRegisters(void)
{
    HostIo io = {.address = 0x49};
    QimuTmp102 chip = {.bus = hostI2c(&io), .address = 0x49};
    QimuTemperature sensor = qimuTmp102Temperature(&chip);
    const struct
    {
        uint16_t word;
        int32_t expected_uc;
    } samples[] = {
        {0x1900, 25000000}, {0xfff0, -62500}, {0x0000, 0}, {0x4b01, 150000000}, {0xfff9, -62500}, {0xe481, -55000000},
    };

    int32_t value = 0;
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        io.register_word = samples[i].word;
        CHECK(sensor.read_uc(sensor.ctx, &value) == QIMU_OK);
        CHECK(value == samples[i].expected_uc);
    }
    value = 42;
    chip.address = 0x48;
    CHECK(sensor.read_uc(sensor.ctx, &value) == QIMU_IO);
    CHECK(value == 42);
    chip.address = 0x80;
    CHECK(sensor.read_uc(sensor.ctx, &value) == QIMU_INVALID);
    CHECK(value == 42);
}

/*
 * 验证两个板级实例互不影响.
 * 用相反的 LED 极性检查上下文绑定和物理电平。本函数无返回值。
 */
static void independentBoards(void)
{
    HostIo pins[2] = {0};
    QimuGpioLed leds[2] = {
        {.pin = hostGpio(&pins[0]), .active_low = false},
        {.pin = hostGpio(&pins[1]), .active_low = true},
    };
    QimuIndicator a = qimuGpioLedIndicator(&leds[0]);
    QimuIndicator b = qimuGpioLedIndicator(&leds[1]);
    CHECK(a.set(a.ctx, true) == QIMU_OK);
    CHECK(b.set(b.ctx, false) == QIMU_OK);
    CHECK(pins[0].pin_high && pins[1].pin_high);
    CHECK(b.set(b.ctx, true) == QIMU_OK);
    CHECK(pins[0].pin_high && !pins[1].pin_high);
}

/**
 * 可注入写故障的测试灯.
 * 写入成功才更新亮灭状态。
 */
typedef struct
{
    bool fail; /**< 为真时模拟一次写灯失败。 */
    bool on;   /**< 最近一次成功写入的亮灭状态。 */
} TestLamp;

/*
 * 模拟指示灯及写入故障.
 * 注入错误时保留原先的灯状态，供应用重试测试。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] on 请求的逻辑亮灭状态。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus setLamp(void *ctx, bool on)
{
    TestLamp *lamp = ctx;
    if (lamp->fail)
    {
        return QIMU_IO;
    }
    lamp->on = on;
    return QIMU_OK;
}

/*
 * 验证采样、滞回和失败重试.
 * 检查初始化失败、采样失败和写灯失败之后应用保存的状态。本函数无返回值。
 */
static void applicationContract(void)
{
    HostIo io = {.address = 0x48};
    QimuTmp102 chip = {.bus = hostI2c(&io), .address = 0x48};
    QimuTemperature sensor = qimuTmp102Temperature(&chip);
    TestLamp lamp = {.on = true};
    QimuIndicator indicator = {.ctx = &lamp, .set = setLamp};
    ThermalIndicator app = {.high_uc = -1};
    CHECK(thermalIndicatorInit(&app, sensor, indicator, 0, 0) == QIMU_INVALID);
    CHECK(lamp.on && app.high_uc == -1);
    lamp.fail = true;
    CHECK(thermalIndicatorInit(&app, sensor, indicator, 25000000, 27000000) == QIMU_IO);
    CHECK(app.high_uc == -1);
    lamp.fail = false;
    CHECK(thermalIndicatorInit(&app, sensor, indicator, 25000000, 27000000) == QIMU_OK);
    CHECK(!lamp.on);
    io.register_word = 0x1a00;
    CHECK(thermalIndicatorStep(&app) == QIMU_OK && !lamp.on);
    io.register_word = 0x1b00;
    lamp.fail = true;
    CHECK(thermalIndicatorStep(&app) == QIMU_IO && !app.on);
    lamp.fail = false;
    CHECK(thermalIndicatorStep(&app) == QIMU_OK && lamp.on && app.on);
    io.register_word = 0x1a00;
    CHECK(thermalIndicatorStep(&app) == QIMU_OK && lamp.on);
    io.register_word = 0x1900;
    chip.address = 0x49;
    CHECK(thermalIndicatorStep(&app) == QIMU_IO && lamp.on && app.on);
    chip.address = 0x48;
    CHECK(thermalIndicatorStep(&app) == QIMU_OK && !lamp.on && !app.on);
}

/**
 * 验证温度驱动和指示灯应用.
 * 覆盖温度编码、独立实例、阈值边界和写灯失败后的恢复。
 *
 * @return 所有断言通过时返回 0，断言失败时结束测试进程。
 */
int main(void)
{
    temperatureRegisters();
    independentBoards();
    applicationContract();
    return 0;
}
