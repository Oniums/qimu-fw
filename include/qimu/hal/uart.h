/**
 * @file include/qimu/hal/uart.h
 *
 * 轮询 UART 的单字节接口.
 * 每次立即返回，由调用方决定何时重试。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_HAL_UART_H__
#define __QIMU_HAL_UART_H__

/* C 标准库 */
#include <stdint.h>

/* 框架与板级接口 */
#include "qimu/status.h"

/**
 * 非阻塞的单字节串口.
 * 每个方向由一个读者或写者独占。DMA 和中断不能同时消费同一 FIFO。
 */
typedef struct
{
    void *ctx; /**< 调用回调时原样传入的上下文。 */

    /**
     * 尝试从 RX FIFO 取一个字节.
     * 没有数据时立即返回。下次轮询仍可使用同一接收缓冲区。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[out] byte 仅在取到字节时更新。
     * @retval QIMU_OK 已取出一个字节。
     * @retval QIMU_AGAIN RX FIFO 为空。
     * @return 参数无效时返回 QIMU_INVALID。
     */
    QimuStatus (*try_read)(void *ctx, uint8_t *byte);

    /**
     * 尝试向 TX FIFO 写入一个字节.
     * FIFO 接受字节后即可返回，此时最后一个停止位可能仍在发送。
     *
     * @param[in] ctx 创建句柄时绑定的上下文。
     * @param[in] byte 本次要发送的字节。
     * @retval QIMU_OK FIFO 已接受该字节。
     * @retval QIMU_AGAIN FIFO 已满，稍后重试该字节。
     * @return 参数无效时返回 QIMU_INVALID。
     */
    QimuStatus (*try_write)(void *ctx, uint8_t byte);
} QimuUart;

#endif /* __QIMU_HAL_UART_H__ */
