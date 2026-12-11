/**
 * @file tests/ports/test_mg22_sdk.h
 *
 * EFR32MG22 主机测试用的 SDK 接口.
 * 仅模拟测试会访问的寄存器、类型与函数，交叉链接时使用真实 SDK。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_TPORT_TEST_MG22_SDK_H__
#define __QIMU_TPORT_TEST_MG22_SDK_H__

/* C 标准库 */
#include <stdint.h>

/** 测试使用的 GPIO_Port_TypeDef 类型. */
typedef unsigned GPIO_Port_TypeDef;

/** 测试使用的 USART_TypeDef 类型. */
typedef unsigned USART_TypeDef;

/** 测试使用的 I2C_TypeDef 类型. */
typedef unsigned I2C_TypeDef;

/** 模拟 EMLIB 的传输状态.
 * 测试分别覆盖轮询、完成和 NACK。
 */
typedef enum
{
    i2cTransferDone,       /**< 事务完成。 */
    i2cTransferInProgress, /**< 需要继续轮询。 */
    i2cTransferNack        /**< 从机未应答。 */
} I2C_TransferReturn_TypeDef;

/** 主机测试所需的 SDK 常量.
 * 取值供同一测试程序中的适配器和模拟控制器使用。
 */
enum
{
    I2C_FLAG_WRITE_READ, /**< 组合写读。 */
    I2C_FLAG_WRITE,      /**< 独立写。 */
    I2C_FLAG_READ        /**< 独立读。 */
};

/** 模拟 EMLIB 的事务描述符.
 * buf 的两个元素分别承载第一段和第二段传输。
 */
typedef struct
{
    uint16_t addr;  /**< 已左移的总线地址。 */
    uint16_t flags; /**< EMLIB 的事务标志。 */
    struct
    {
        uint8_t *data; /**< 当前阶段的数据缓冲区。 */
        uint16_t len;  /**< 当前阶段的字节数。 */
    } buf[2];          /**< 第一段和第二段传输的缓冲区。 */
} I2C_TransferSeq_TypeDef;

/**
 * 接收 MG22 模拟传输的首个请求.
 * 检查缓冲区和控制标志，随后要求调用方继续轮询。
 *
 * @param[in] bus 已配置的 I²C 主机描述符。
 * @param[in] sequence 待检查的传输序列及缓冲区。
 * @return 模拟 EMLIB 返回的传输进度或终止状态。
 */
I2C_TransferReturn_TypeDef I2C_TransferInit(I2C_TypeDef *bus, I2C_TransferSeq_TypeDef *sequence);

/**
 * 推进 MG22 模拟传输.
 * 返回测试预设的终止状态，供适配层转换为框架错误码。
 *
 * @param[in] bus 已配置的 I²C 主机描述符。
 * @return 模拟 EMLIB 返回的传输进度或终止状态。
 */
I2C_TransferReturn_TypeDef I2C_Transfer(I2C_TypeDef *bus);
#endif /* __QIMU_TPORT_TEST_MG22_SDK_H__ */
