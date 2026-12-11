/**
 * @file tests/test_peripherals.c
 *
 * 验证 UART 分段收发和 SPI 标识读取.
 * 限制模拟 FIFO 容量并注入传输错误，检查输出及重试位置。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* C 标准库 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 框架与板级接口 */
#include "qimu/drivers/spi_id.h"
#include "qimu/drivers/uart_stream.h"

/** 断言失败时打印源码位置并终止当前测试. */
#define CHECK(expr)                                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(expr))                                                                                                   \
        {                                                                                                              \
            fprintf(stderr, "failed at line %d\n", __LINE__);                                                          \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)

/**
 * 三字节串口测试缓冲区.
 * 以读写位置模拟满与空，供分段传输测试控制边界。
 */
typedef struct
{
    uint8_t fifo[3]; /**< 模拟 FIFO 的三字节存储区。 */
    size_t used;     /**< 本轮写入的字节数。 */
    size_t next;     /**< 下次读取的字节索引。 */
} SerialFifo;

/*
 * 向测试 FIFO 追加一个字节.
 * 三字节缓存满时返回 QIMU_AGAIN，可验证分段提交的长度。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[in] byte 要放入发送 FIFO 的字节。
 * @return 成功返回 QIMU_OK，FIFO 暂不可用时返回 QIMU_AGAIN。
 */
static QimuStatus tryWrite(void *ctx, uint8_t byte)
{
    SerialFifo *fifo = ctx;
    if (fifo->used == sizeof(fifo->fifo))
    {
        return QIMU_AGAIN;
    }
    fifo->fifo[fifo->used++] = byte;
    return QIMU_OK;
}

/*
 * 从测试 FIFO 取出一个字节.
 * 已读到写入位置时返回 QIMU_AGAIN，并保留输出原值。
 *
 * @param[in] ctx 调用方绑定的实例上下文。
 * @param[out] byte 读到的字节，失败时保留原值。
 * @return 成功返回 QIMU_OK，FIFO 暂不可用时返回 QIMU_AGAIN。
 */
static QimuStatus tryRead(void *ctx, uint8_t *byte)
{
    SerialFifo *fifo = ctx;
    if (fifo->next == fifo->used)
    {
        return QIMU_AGAIN;
    }
    *byte = fifo->fifo[fifo->next++];
    return QIMU_OK;
}

/*
 * 模拟串行 Flash 返回的识别码.
 * 先填入响应再返回预设状态，以覆盖缓冲区已改写的失败路径。
 *
 * @param[in] ctx 指向本次要模拟的返回码。
 * @param[in] command 先行发送的命令字节。
 * @param[in] command_size 命令长度，单位为字节。
 * @param[out] rx 读阶段的接收缓冲区，失败时丢弃。
 * @param[in] rx_size 读阶段字节数。
 * @return 成功返回 QIMU_OK，失败返回相应的框架错误码。
 */
static QimuStatus readIdentity(void *ctx, const uint8_t *command, size_t command_size, uint8_t *rx, size_t rx_size)
{
    CHECK(command_size == 1 && command[0] == 0x9f && rx_size == 3);

    /* 模拟底层已改写缓冲区才报错，验证驱动是否仍保留调用方原先的 ID。 */
    memcpy(rx, (uint8_t[]){1, 2, 3}, rx_size);
    return *(QimuStatus *)ctx;
}

/**
 * 验证 UART 分段收发和 SPI 标识读取.
 * 限制模拟 FIFO 容量并注入传输错误，检查输出及重试位置。
 *
 * @return 所有断言通过时返回 0，断言失败时结束测试进程。
 */
int main(void)
{
    SerialFifo fifo = {0};
    QimuUart uart = {.ctx = &fifo, .try_write = tryWrite, .try_read = tryRead};
    const uint8_t MESSAGE[] = {9, 8, 7, 6};
    size_t written;
    CHECK(qimuUartWriteSome(uart, MESSAGE, sizeof(MESSAGE), &written) == QIMU_AGAIN);
    CHECK(written == 3);
    uint8_t received[] = {0, 0, 0, 0xff};
    size_t count;
    CHECK(qimuUartReadSome(uart, received, sizeof(received), &count) == QIMU_AGAIN);
    CHECK(count == 3 && received[3] == 0xff && memcmp(MESSAGE, received, 3) == 0);
    fifo = (SerialFifo){0};
    CHECK(qimuUartWriteSome(uart, MESSAGE + written, 1, &count) == QIMU_OK);
    CHECK(count == 1 && fifo.fifo[0] == 6);
    CHECK(qimuUartReadSome(uart, NULL, 0, &count) == QIMU_OK && count == 0);
    CHECK(qimuUartWriteSome(uart, NULL, 1, &count) == QIMU_INVALID && count == 0);
    QimuStatus result = QIMU_IO;
    QimuSpiDevice flash = {.ctx = &result, .command_read = readIdentity};
    QimuSpiId id = {4, 5, 6};
    CHECK(qimuSpiReadId(flash, &id) == QIMU_IO);
    CHECK(id.manufacturer == 4 && id.memory_type == 5 && id.capacity_code == 6);
    result = QIMU_OK;
    CHECK(qimuSpiReadId(flash, &id) == QIMU_OK);
    CHECK(id.manufacturer == 1 && id.memory_type == 2 && id.capacity_code == 3);
    CHECK(qimuSpiReadId((QimuSpiDevice){0}, &id) == QIMU_INVALID);
    return 0;
}
