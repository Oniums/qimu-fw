/**
 * @file tests/ports/test_b85.c
 *
 * 验证 B85 I²C 命令顺序.
 * 记录地址和控制字，在不同阶段注入 NACK 并检查 STOP。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 测试接口 */
#include "test_check.h"

/* C 标准库 */
#include <string.h>

/* 框架与板级接口 */
#include "qimu_b85.h"

uint8_t test_data;
static uint8_t control;
static uint8_t commands[10];
static uint8_t addresses[2];
static unsigned steps;
static unsigned starts;
static unsigned nack_step;
static bool pending;

void i2c_set_id(uint8_t address)
{
    CHECK(starts < 2);
    addresses[starts++] = address;
}
uint8_t *testControl(void)
{
    pending = true;
    return &control;
}
uint8_t testStatus(void)
{
    if (pending)
    {
        pending = false;
        CHECK(steps < sizeof(commands));
        commands[steps++] = control;
        if (control & FLD_I2C_CMD_READ_ID)
        {
            test_data = (uint8_t)steps;
        }
    }
    return steps == nack_step ? FLD_I2C_NAK : 0;
}
/**
 * 验证 B85 I²C 命令顺序.
 * 记录地址和控制字，在不同阶段注入 NACK 并检查 STOP。
 *
 * @return 所有断言通过时返回 0，断言失败时结束测试进程。
 */
int main(void)
{
    QimuI2c bus = qimuB85I2cBus();
    uint8_t tx = 0;
    uint8_t rx[2];
    CHECK(bus.write_read(bus.ctx, 0x48, &tx, 1, rx, 2) == QIMU_OK);

    /* 依次为写地址、写数据、重复 START 发读地址、读并回 ACK、读并回 NACK、STOP。 */
    const uint8_t EXPECTED_COMMANDS[] = {0x11, 0x08, 0x11, 0x48, 0xc8, 0x20};
    CHECK(steps == sizeof(EXPECTED_COMMANDS) && memcmp(commands, EXPECTED_COMMANDS, steps) == 0);
    CHECK(starts == 2 && addresses[0] == 0x90 && addresses[1] == 0x91);
    CHECK(rx[0] == 4 && rx[1] == 5);
    for (nack_step = 1; nack_step <= 3; ++nack_step)
    {
        starts = steps = 0;
        CHECK(bus.write_read(bus.ctx, 0x48, &tx, 1, rx, 2) == QIMU_IO);
        CHECK(steps == nack_step + 1 && commands[steps - 1] == FLD_I2C_CMD_STOP);
    }
    nack_step = starts = steps = 0;
    CHECK(bus.read(bus.ctx, 0x48, rx, 1) == QIMU_OK && starts == 1 && addresses[0] == 0x91);
    starts = steps = 0;
    CHECK(bus.write(bus.ctx, 0x48, &tx, 1) == QIMU_OK && starts == 1 && addresses[0] == 0x90);
    return 0;
}
