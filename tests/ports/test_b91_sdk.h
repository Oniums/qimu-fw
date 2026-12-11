/**
 * @file tests/ports/test_b91_sdk.h
 *
 * Telink B91 主机测试用的 SDK 接口.
 * 仅模拟测试会访问的寄存器、类型与函数，交叉链接时使用真实 SDK。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_TPORT_TEST_B91_SDK_H__
#define __QIMU_TPORT_TEST_B91_SDK_H__

/** 测试使用的 gpio_pin_e 类型. */
typedef unsigned gpio_pin_e;

/** 测试使用的 uart_num_e 类型. */
typedef unsigned uart_num_e;

/** 测试使用的 spi_sel_e 类型. */
typedef unsigned spi_sel_e;

/**
 * 设置模拟 B91 的 STOP 模式.
 * 测试观察独立传输或组合读写开始前的模式。本函数无返回值。
 *
 * @param[in] enabled 是否在本次传输结束时发送 STOP。
 */
void i2c_master_send_stop(unsigned char enabled);

/**
 * 模拟 B91 的独立写事务.
 * 检查 STOP 模式和线上地址，再返回预设的应答结果。
 *
 * @param[in] address SDK 接口使用的线上地址字节。
 * @param[in] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 地址得到应答时返回非零值，收到 NACK 时返回零。
 */
unsigned char i2c_master_write(unsigned char address, unsigned char *data, unsigned char size);

/**
 * 模拟 B91 的独立读事务.
 * 检查 STOP 模式和读缓冲区，再返回预设的应答结果。
 *
 * @param[in] address SDK 接口使用的线上地址字节。
 * @param[out] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @return 地址得到应答时返回非零值，收到 NACK 时返回零。
 */
unsigned char i2c_master_read(unsigned char address, unsigned char *data, unsigned char size);

/**
 * 模拟 B91 的组合读写.
 * 检查发送缓冲区与接收长度，并注入地址应答结果。
 *
 * @param[in] address SDK 接口使用的线上地址字节。
 * @param[in] tx 写阶段的数据。
 * @param[in] tx_size 写阶段字节数。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 地址得到应答时返回非零值，收到 NACK 时返回零。
 */
unsigned char i2c_master_write_read(unsigned char address, unsigned char *tx, unsigned char tx_size, unsigned char *rx,
                                    unsigned char rx_size);
#endif /* __QIMU_TPORT_TEST_B91_SDK_H__ */
