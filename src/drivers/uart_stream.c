/**
 * @file src/drivers/uart_stream.c
 *
 * 通过单字节回调分段收发数据.
 * 循环在 FIFO 暂不可用或出错时结束，保留本轮已完成的长度。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu/drivers/uart_stream.h"

QimuStatus qimuUartWriteSome(QimuUart uart, const uint8_t *data, size_t size, size_t *count)
{
    if (!count)
    {
        return QIMU_INVALID;
    }
    *count = 0;
    if (!uart.try_write || (!data && size))
    {
        return QIMU_INVALID;
    }
    while (*count < size)
    {
        QimuStatus status = uart.try_write(uart.ctx, data[*count]);
        if (status != QIMU_OK)
        {
            return status;
        }
        ++*count;
    }
    return QIMU_OK;
}

QimuStatus qimuUartReadSome(QimuUart uart, uint8_t *data, size_t size, size_t *count)
{
    if (!count)
    {
        return QIMU_INVALID;
    }
    *count = 0;
    if (!uart.try_read || (!data && size))
    {
        return QIMU_INVALID;
    }
    while (*count < size)
    {
        QimuStatus status = uart.try_read(uart.ctx, &data[*count]);
        if (status != QIMU_OK)
        {
            return status;
        }
        ++*count;
    }
    return QIMU_OK;
}
