/**
 * @file include/qimu/status.h
 *
 * 框架接口的公共返回码.
 * 各层用同一组值报告完成、参数错误、设备故障或稍后可重试。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_STATUS_H__
#define __QIMU_STATUS_H__

/**
 * 框架调用的返回码.
 * 调用失败后，哪些数据仍然有效由各接口约定。
 */
typedef enum
{
    QIMU_OK = 0,  /**< 已完成该接口承诺的操作。 */
    QIMU_INVALID, /**< 参数无效，或缺少这项操作依赖的回调。 */
    QIMU_IO,      /**< 设备访问失败，本次操作未正常完成。 */
    QIMU_AGAIN    /**< 当前无法继续收发，调用方可稍后重试。 */
} QimuStatus;

#endif /* __QIMU_STATUS_H__ */
