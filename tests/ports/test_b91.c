/**
 * @file tests/ports/test_b91.c
 *
 * 验证 B91 I²C 组合读写.
 * 监测 STOP 开关和地址，检查成功及失败后的控制器状态。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 测试接口 */
#include "test_check.h"

/* 框架与板级接口 */
#include "qimu_b91.h"

static bool stop_enabled = true;
static bool address_ack;
static unsigned calls;
void i2c_master_send_stop(unsigned char enabled)
{
    stop_enabled = enabled != 0;
}
unsigned char i2c_master_write_read(unsigned char address, unsigned char *tx, unsigned char tx_size, unsigned char *rx,
                                    unsigned char rx_size)
{
    CHECK(!stop_enabled && address == 0x90 && tx_size == 1 && tx[0] == 4 && rx_size == 2);
    ++calls;
    rx[0] = 0x55;
    return address_ack;
}
unsigned char i2c_master_write(unsigned char address, unsigned char *data, unsigned char size)
{
    CHECK(stop_enabled && address == 0x90 && data[0] == 4 && size == 1);
    ++calls;
    return address_ack;
}
unsigned char i2c_master_read(unsigned char address, unsigned char *data, unsigned char size)
{
    CHECK(stop_enabled && address == 0x90 && data && size == 2);
    ++calls;
    return address_ack;
}
/**
 * 验证 B91 I²C 组合读写.
 * 监测 STOP 开关和地址，检查成功及失败后的控制器状态。
 *
 * @return 所有断言通过时返回 0，断言失败时结束测试进程。
 */
int main(void)
{
    QimuI2c bus = qimuB91I2cBus();
    uint8_t command = 4;
    uint8_t rx[2];
    CHECK(bus.write_read(bus.ctx, 0x48, &command, 1, rx, 2) == QIMU_IO && stop_enabled);
    address_ack = true;
    CHECK(bus.write_read(bus.ctx, 0x48, &command, 1, rx, 2) == QIMU_OK && stop_enabled);
    CHECK(rx[0] == 0x55);
    CHECK(bus.write(bus.ctx, 0x48, &command, 1) == QIMU_OK);
    CHECK(bus.read(bus.ctx, 0x48, rx, 2) == QIMU_OK);
    CHECK(bus.read(bus.ctx, 0x48, rx, 256) == QIMU_INVALID);
    CHECK(bus.write_read(bus.ctx, 0x80, &command, 1, rx, 2) == QIMU_INVALID);
    CHECK(calls == 4);
    return 0;
}
