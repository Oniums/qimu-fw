/**
 * @file tests/ports/test_mg22.c
 *
 * 验证 MG22 的 I²C 传输描述符.
 * 检查 EMLIB 的缓冲区选择、地址移位和轮询结果。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 测试接口 */
#include "test_check.h"

/* 框架与板级接口 */
#include "qimu_mg22.h"

static unsigned expected_flags;
static uint8_t tx;
static uint8_t rx[2];
static unsigned polls;
static I2C_TransferReturn_TypeDef completion = i2cTransferDone;

I2C_TransferReturn_TypeDef I2C_TransferInit(I2C_TypeDef *bus, I2C_TransferSeq_TypeDef *sequence)
{
    CHECK(bus && sequence->addr == 0x90 && sequence->flags == expected_flags);
    if (expected_flags == I2C_FLAG_READ)
    {
        CHECK(sequence->buf[0].data == rx && sequence->buf[0].len == 2);
    }
    else
    {
        CHECK(sequence->buf[0].data == &tx && sequence->buf[0].len == 1);
    }
    if (expected_flags == I2C_FLAG_WRITE_READ)
    {
        CHECK(sequence->buf[1].data == rx && sequence->buf[1].len == 2);
    }
    return i2cTransferInProgress;
}
I2C_TransferReturn_TypeDef I2C_Transfer(I2C_TypeDef *bus)
{
    CHECK(bus);
    ++polls;
    return completion;
}
/**
 * 验证 MG22 的 I²C 传输描述符.
 * 检查 EMLIB 的缓冲区选择、地址移位和轮询结果。
 *
 * @return 所有断言通过时返回 0，断言失败时结束测试进程。
 */
int main(void)
{
    I2C_TypeDef controller = 0;
    QimuMg22I2c binding = {.instance = &controller};
    QimuI2c bus = qimuMg22I2cBus(&binding);
    expected_flags = I2C_FLAG_WRITE_READ;
    CHECK(bus.write_read(bus.ctx, 0x48, &tx, 1, rx, 2) == QIMU_OK);
    expected_flags = I2C_FLAG_READ;
    CHECK(bus.read(bus.ctx, 0x48, rx, 2) == QIMU_OK);
    expected_flags = I2C_FLAG_WRITE;
    completion = i2cTransferNack;
    CHECK(bus.write(bus.ctx, 0x48, &tx, 1) == QIMU_IO);
    CHECK(bus.read(bus.ctx, 0x48, rx, 65536) == QIMU_INVALID && polls == 3);
    return 0;
}
