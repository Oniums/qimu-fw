/**
 * @file tests/ports/test_b85_io.c
 *
 * 验证 B85 引脚、串口和片选行为.
 * 模拟 FIFO 计数和四个数据窗口，检查重试与索引回绕。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 测试接口 */
#include "test_check.h"

/* 框架与板级接口 */
#include "qimu_b85.h"

uint8_t test_uart_count;
uint8_t test_uart_data[4] = {10, 11, 12, 13};
static uint8_t last_byte;
static bool pin_high;
static unsigned spi_calls;

void uart_ndma_send_byte(uint8_t byte)
{
    last_byte = byte;
}

unsigned gpio_read(GPIO_PinTypeDef pin)
{
    CHECK(pin == 5);
    return pin_high;
}

void gpio_write(GPIO_PinTypeDef pin, unsigned high)
{
    CHECK(pin == 5);
    pin_high = high != 0;
}

void spi_write(uint8_t *command, int command_size, uint8_t *data, int size, GPIO_PinTypeDef cs)
{
    CHECK(cs == 3 && command_size == 1 && command[0] == 0x9f);
    CHECK(!data && size == 0);
    ++spi_calls;
}

void spi_read(uint8_t *command, int command_size, uint8_t *data, int size, GPIO_PinTypeDef cs)
{
    CHECK(cs == 3 && command_size == 1 && command[0] == 0x9f && size == 1);
    data[0] = 42;
    ++spi_calls;
}

/**
 * 验证 B85 引脚、串口和片选行为.
 * 模拟 FIFO 计数和四个数据窗口，检查重试与索引回绕。
 *
 * @return 所有断言通过时返回 0，断言失败时结束测试进程。
 */
int main(void)
{
    QimuB85Uart binding = {.rx_index = 3};
    QimuUart serial = qimuB85Serial(&binding);
    uint8_t byte = 0xff;
    CHECK(serial.try_read(serial.ctx, &byte) == QIMU_AGAIN && byte == 0xff && binding.rx_index == 3);
    test_uart_count = 0x81;
    CHECK(serial.try_write(serial.ctx, 42) == QIMU_AGAIN && last_byte == 0);
    CHECK(serial.try_read(serial.ctx, &byte) == QIMU_OK && byte == 13 && binding.rx_index == 0);
    test_uart_count = 0x71;
    CHECK(serial.try_read(serial.ctx, &byte) == QIMU_OK && byte == 10 && binding.rx_index == 1);
    CHECK(serial.try_write(serial.ctx, 42) == QIMU_OK && last_byte == 42);
    binding.rx_index = 4;
    CHECK(serial.try_read(serial.ctx, &byte) == QIMU_INVALID && byte == 10);

    QimuB85Pin pin = {.pin = 5};
    QimuGpioOutput output = qimuB85Output(&pin);
    QimuGpioInput input = qimuB85Input(&pin);
    bool high = false;
    CHECK(output.write(output.ctx, true) == QIMU_OK);
    CHECK(input.read(input.ctx, &high) == QIMU_OK && high);
    QimuB85Spi device = {.cs_pin = 3};
    QimuSpiDevice spi = qimuB85SpiDevice(&device);
    const uint8_t READ_JEDEC_ID = 0x9f;
    CHECK(spi.write(spi.ctx, &READ_JEDEC_ID, 1) == QIMU_OK);
    CHECK(spi.command_read(spi.ctx, &READ_JEDEC_ID, 1, &byte, 1) == QIMU_OK && byte == 42);
    CHECK(spi.command_read(spi.ctx, &READ_JEDEC_ID, 0, &byte, 1) == QIMU_INVALID && spi_calls == 2);
    return 0;
}
