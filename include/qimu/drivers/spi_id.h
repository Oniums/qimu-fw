/**
 * @file include/qimu/drivers/spi_id.h
 *
 * 读取串行 Flash 的 JEDEC 标识.
 * 驱动返回三个原始响应字节，供调用方匹配具体器件。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */
#ifndef __QIMU_DRIVERS_SPI_ID_H__
#define __QIMU_DRIVERS_SPI_ID_H__

/* 框架与板级接口 */
#include "qimu/hal/spi.h"

/**
 * JEDEC 标识的原始三个字节.
 * 保留线上返回的顺序，容量编码由调用方按器件手册解释。
 */
typedef struct
{
    uint8_t manufacturer;  /**< 器件返回的厂商代码。 */
    uint8_t memory_type;   /**< 厂商定义的存储器类型。 */
    uint8_t capacity_code; /**< 厂商定义的容量编码，需按器件手册换算为字节数。 */
} QimuSpiId;

/**
 * 读取串行 Flash 的 JEDEC ID.
 * 命令 0x9F 和三个响应字节共用一次片选。
 *
 * @param[in] device 对应 Flash 的 SPI 句柄，须提供 command_read。
 * @param[out] id 成功时写入原始响应，失败时保留原值。
 * @retval QIMU_OK 总线传输成功。全 0 或全 0xFF 也会原样返回，调用方自行识别器件。
 * @return 参数无效时返回 QIMU_INVALID，否则传递底层 SPI 的错误码。
 */
QimuStatus qimuSpiReadId(QimuSpiDevice device, QimuSpiId *id);

#endif /* __QIMU_DRIVERS_SPI_ID_H__ */
