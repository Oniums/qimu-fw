/**
 * @file tests/ports/test_b85_sdk.h
 *
 * TLSR8656 主机测试用的 SDK 接口.
 * 仅模拟测试会访问的寄存器、类型与函数，交叉链接时使用真实 SDK。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_TPORT_TEST_B85_SDK_H__
#define __QIMU_TPORT_TEST_B85_SDK_H__

/* C 标准库 */
#include <stdint.h>

/** 测试使用的 GPIO_PinTypeDef 类型. */
typedef unsigned GPIO_PinTypeDef;

/** 主机测试所需的 SDK 常量.
 * 取值供同一测试程序中的适配器和模拟控制器使用。
 */
enum
{
    FLD_I2C_CMD_BUSY = 1,     /**< 控制阶段尚未完成。 */
    FLD_I2C_NAK = 4,          /**< 从机未应答。 */
    FLD_I2C_CMD_ID = 1,       /**< 发送地址字节。 */
    FLD_I2C_CMD_DI = 8,       /**< 发送或接收数据字节。 */
    FLD_I2C_CMD_START = 16,   /**< 发出 START。 */
    FLD_I2C_CMD_STOP = 32,    /**< 发出 STOP。 */
    FLD_I2C_CMD_READ_ID = 64, /**< 选择读方向。 */
    FLD_I2C_CMD_ACK = 128     /**< 最后一个读字节回复 NACK。 */
};

/**
 * 取得模拟控制寄存器的写地址.
 * 下一次读取状态时将该控制字计入命令轨迹。
 *
 * @return 模拟控制寄存器的地址。
 */
uint8_t *testControl(void);

/**
 * 推进模拟控制器并读取状态.
 * 指定注入故障的步骤返回 NACK，其余步骤正常完成。
 *
 * @return 模拟控制器的状态字节。
 */
uint8_t testStatus(void);

/** 模拟 I²C 数据寄存器. */
extern uint8_t test_data;

/**
 * 记录本次发送的 I²C 地址字节.
 * 模拟芯片地址寄存器，供测试核对读写方向。本函数无返回值。
 *
 * @param[in] address SDK 接口使用的线上地址字节。
 */
void i2c_set_id(uint8_t address);

/** 模拟 I²C 的收发数据寄存器. */
#define reg_i2c_di test_data

/** 写命令时记录一次控制寄存器访问. */
#define reg_i2c_ctrl (*testControl())

/** 读取状态时推进模拟事务. */
#define reg_i2c_status testStatus()

/** 收发 FIFO 的模拟占用量. */
extern uint8_t test_uart_count;

/** 模拟四个 UART 数据窗口. */
extern uint8_t test_uart_data[4];

/** 低半字节表示 RX 数量，高半字节表示 TX 数量. */
#define reg_uart_buf_cnt test_uart_count

/** 访问四个 UART 数据窗口之一. */
#define reg_uart_data_buf(index) test_uart_data[(index)]

/** 提取模拟 FIFO 计数中的 RX 半字节. */
#define FLD_UART_RX_BUF_CNT 0x0f

/**
 * 记录模拟 FIFO 接收的发送字节.
 * B85 测试用该值判断 FIFO 满时驱动是否仍尝试发送。本函数无返回值。
 *
 * @param[in] byte 要放入发送 FIFO 的字节。
 */
void uart_ndma_send_byte(uint8_t byte);

/**
 * 读取模拟引脚.
 * 只有测试约定的引脚有效，返回最近写入的电平。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @return 引脚为高电平时返回非零值。
 */
unsigned gpio_read(GPIO_PinTypeDef pin);

/**
 * 设置模拟引脚.
 * 将本次电平留给随后的 GPIO 输入检查。本函数无返回值。
 *
 * @param[in] pin 已按所需方向配置的引脚描述符。
 * @param[in] high 物理电平，真表示高电平。
 */
void gpio_write(GPIO_PinTypeDef pin, unsigned high);

/**
 * 检查 B85 传给 SDK 的写事务.
 * 断言命令长度与片选正确，并记录一次成功调用。本函数无返回值。
 *
 * @param[in] command 先行发送的命令字节。
 * @param[in] command_size 命令长度，单位为字节。
 * @param[in] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @param[in] cs 当前从设备的低有效片选。
 */
void spi_write(uint8_t *command, int command_size, uint8_t *data, int size, GPIO_PinTypeDef cs);

/**
 * 检查 B85 传给 SDK 的读事务.
 * 核对命令和片选后，在接收缓冲区写入已知字节。本函数无返回值。
 *
 * @param[in] command 先行发送的命令字节。
 * @param[in] command_size 命令长度，单位为字节。
 * @param[out] data 本次传输的缓冲区。
 * @param[in] size 本次传输的字节数。
 * @param[in] cs 当前从设备的低有效片选。
 */
void spi_read(uint8_t *command, int command_size, uint8_t *data, int size, GPIO_PinTypeDef cs);
#endif /* __QIMU_TPORT_TEST_B85_SDK_H__ */
