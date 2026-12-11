/**
 * @file include/qimu/hal/spi.h
 *
 * 带片选的 SPI 主机传输接口.
 * 每次调用选择一个从设备，在同一片选窗口内完成请求。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_HAL_SPI_H__
#define __QIMU_HAL_SPI_H__

/* C 标准库 */
#include <stddef.h>
#include <stdint.h>

/* 框架与板级接口 */
#include "qimu/status.h"

/**
 * 独占一次片选窗口的 SPI 器件.
 * 主机同步传输，高位先行。宿主串行访问总线，并在允许等待硬件的上下文调用。
 */
typedef struct
{
    void *ctx; /**< 调用回调时原样传入的上下文。 */

    /**
     * 发送 SPI 命令并读回响应.
     * 从命令的第一个位到响应的最后一个位，CS 始终有效。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] command 先发送的命令字节。
     * @param[in] command_size 命令长度，须大于零。
     * @param[out] rx 接收响应的缓冲区。失败时丢弃本次内容。
     * @param[in] rx_size 响应长度，须大于零。
     * @return 传输完成时返回 QIMU_OK，响应内容由器件驱动解释。出错时返回适配器错误码。
     */
    QimuStatus (*command_read)(void *ctx, const uint8_t *command, size_t command_size, uint8_t *rx, size_t rx_size);

    /**
     * 在一次片选内连续写入数据.
     * 最后一个字节传输完毕后释放片选。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] data 待发送的字节。
     * @param[in] size 本次传输的字节数，须大于零。
     * @retval QIMU_OK 传输完成。
     * @return 出错时返回适配器提供的错误码。
     */
    QimuStatus (*write)(void *ctx, const uint8_t *data, size_t size);
} QimuSpiDevice;

#endif /* __QIMU_HAL_SPI_H__ */
