/**
 * @file ports/host/host_io.h
 *
 * 桌面测试使用的虚拟板卡.
 * 用内存模拟一个只读的 16 位寄存器与一个输出引脚。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_HOST_HOST_IO_H__
#define __QIMU_HOST_HOST_IO_H__

/* 框架与板级接口 */
#include "qimu/hal/gpio.h"
#include "qimu/hal/i2c.h"

/**
 * 主机示例的板级状态.
 * 一个对象模拟一个温度寄存器和一路 GPIO 输出。
 */
typedef struct
{
    uint8_t address;        /**< 器件的 7 位地址。 */
    uint16_t register_word; /**< 模拟温度寄存器的 16 位值。 */
    bool pin_high;          /**< 最近写入引脚的物理电平。 */
} HostIo;

/**
 * 取得模拟温度寄存器的 I²C 句柄.
 * 写寄存器地址零后可读回两个字节，只实现组合写读。
 *
 * @param[in] io 主机示例持有的模拟板状态。
 * @return 同步 I²C 主机句柄。
 */
QimuI2c hostI2c(HostIo *io);

/**
 * 取得模拟 GPIO 输出.
 * 写入的物理电平保存在 io 中，主机示例和测试可直接观察。
 *
 * @param[in] io 主机示例持有的模拟板状态。
 * @return 写入物理电平的输出句柄。
 */
QimuGpioOutput hostGpio(HostIo *io);

#endif /* __QIMU_HOST_HOST_IO_H__ */
