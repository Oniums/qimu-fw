/**
 * @file include/qimu/hal/i2c.h
 *
 * I²C 主机事务接口.
 * 支持组合写读，适配器还可提供单独写或单独读。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_HAL_I2C_H__
#define __QIMU_HAL_I2C_H__

/* C 标准库 */
#include <stddef.h>
#include <stdint.h>

/* 框架与板级接口 */
#include "qimu/status.h"

/**
 * 同步 I²C 主机.
 * 调用方传入未左移的 7 位地址，并独占控制器直至事务结束。缓冲区只在调用期间使用。
 */
typedef struct
{
    void *ctx; /**< 调用回调时原样传入的上下文。 */

    /**
     * 在一笔 I²C 事务内先写后读.
     * 写阶段结束后发送重复 START，读完才发送 STOP。读取寄存器时，可在 tx 中放入寄存器地址。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] address 未左移的 7 位从设备地址。
     * @param[in] tx 写阶段的字节。
     * @param[in] tx_size 写入长度，须大于零。
     * @param[out] rx 接收缓冲区。失败时应丢弃本次数据。
     * @param[in] rx_size 读取长度，须大于零。
     * @retval QIMU_OK 传输完成。
     * @return 出错时返回适配器提供的错误码。
     */
    QimuStatus (*write_read)(void *ctx, uint8_t address, const uint8_t *tx, size_t tx_size, uint8_t *rx,
                             size_t rx_size);

    /**
     * 向从设备连续写入数据.
     * 这是可选回调，调用前须检查函数指针。传输结束后发送 STOP。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] address 未左移的 7 位从设备地址。
     * @param[in] data 等待写入的字节。
     * @param[in] size 本次传输的字节数，须大于零。
     * @retval QIMU_OK 传输完成。
     * @return 出错时返回适配器提供的错误码。
     */
    QimuStatus (*write)(void *ctx, uint8_t address, const uint8_t *data, size_t size);

    /**
     * 从从设备连续读取数据.
     * 这是可选回调，调用前须检查函数指针。传输结束后发送 STOP。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] address 未左移的 7 位从设备地址。
     * @param[out] data 接收缓冲区，失败时应丢弃本次数据。
     * @param[in] size 本次传输的字节数，须大于零。
     * @retval QIMU_OK 传输完成。
     * @return 出错时返回适配器提供的错误码。
     */
    QimuStatus (*read)(void *ctx, uint8_t address, uint8_t *data, size_t size);
} QimuI2c;

#endif /* __QIMU_HAL_I2C_H__ */
