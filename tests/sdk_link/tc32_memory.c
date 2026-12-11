/**
 * @file tests/sdk_link/tc32_memory.c
 *
 * 为 TC32 链接探针提供内存复制.
 * 编译器返回结构体时可能调用 memcpy。该文件只编入测试探针。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* C 标准库 */
#include <stddef.h>

/**
 * 复制 TC32 链接探针需要的结构体数据.
 * 按字节复制 size 个字节，源和目标区域不得重叠。
 *
 * @param[out] destination 至少有 size 个可写字节的目标区域。
 * @param[in] source 至少含 size 个可读字节的源区域。
 * @param[in] size 本次传输的字节数。
 * @return 原始目标指针。
 */
void *memcpy(void *destination, const void *source, size_t size)
{
    unsigned char *output = destination;
    const unsigned char *input = source;
    for (size_t i = 0; i < size; ++i)
    {
        output[i] = input[i];
    }
    return destination;
}
