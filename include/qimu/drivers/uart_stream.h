/**
 * @file include/qimu/drivers/uart_stream.h
 *
 * 分段收发串口数据.
 * 每次返回实际处理的字节数，方便宿主在 FIFO 再次可用时续传。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_DRIVERS_UART_STREAM_H__
#define __QIMU_DRIVERS_UART_STREAM_H__

/* C 标准库 */
#include <stddef.h>

/* 框架与板级接口 */
#include "qimu/hal/uart.h"

/**
 * 将数据写入发送 FIFO，直到写完或 FIFO 已满.
 * 函数在 FIFO 已满或底层报错时结束本次发送，重试时只提交余下的数据。
 *
 * @param[in] uart 已提供 try_write 的串口句柄。
 * @param[in] data 待发送的字节。size 为零时可传 NULL。
 * @param[in] size 本次请求写入的字节数。
 * @param[out] count 必填。返回时记录 FIFO 已接收的字节数，包括只写入一部分的情况。
 * @retval QIMU_OK 已写入全部 size 个字节。
 * @retval QIMU_AGAIN FIFO 已满。下次从 `data + *count` 续写剩余的 `size - *count` 个字节。
 * @return 参数无效时返回 QIMU_INVALID，其余错误沿用 try_write 的返回值。
 */
QimuStatus qimuUartWriteSome(QimuUart uart, const uint8_t *data, size_t size, size_t *count);

/**
 * 取出接收 FIFO 中已有的字节.
 * FIFO 一旦读空就返回，调用方可先处理已经收到的字节。
 *
 * @param[in] uart 已提供 try_read 的串口句柄。
 * @param[out] data 接收缓冲区。size 为零时可传 NULL。
 * @param[in] size 缓冲区本次可写入的字节数。
 * @param[out] count 必填。即使中途出错，data 开头的 `*count` 个字节也已收到，可交给上层。
 * @retval QIMU_OK 已读满 size 个字节。
 * @retval QIMU_AGAIN FIFO 已空。若仍需读满，可从 `data + *count` 继续接收。
 * @return 参数无效时返回 QIMU_INVALID，其余错误沿用 try_read 的返回值。
 */
QimuStatus qimuUartReadSome(QimuUart uart, uint8_t *data, size_t size, size_t *count);

#endif /* __QIMU_DRIVERS_UART_STREAM_H__ */
