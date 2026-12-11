/**
 * @file tests/ports/test_check.h
 *
 * 主机外设测试的断言.
 * 断言失败时输出源码行号并结束进程，Release 构建也执行检查。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_TPORT_TEST_CHECK_H__
#define __QIMU_TPORT_TEST_CHECK_H__

/* C 标准库 */
#include <stdio.h>
#include <stdlib.h>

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
#endif /* __QIMU_TPORT_TEST_CHECK_H__ */
