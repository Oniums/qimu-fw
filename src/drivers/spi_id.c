/**
 * @file src/drivers/spi_id.c
 *
 * 读取 SPI Flash 的识别码.
 * 命令和响应共用一次片选，传输成功后才更新输出对象。
 *
 * @author Oniums and contributors
 * @date 2026-12-11
 * @copyright Copyright (c) 2026 Oniums and contributors. MIT License.
 */

/* 框架与板级接口 */
#include "qimu/drivers/spi_id.h"

QimuStatus qimuSpiReadId(QimuSpiDevice device, QimuSpiId *id)
{
    if (!id || !device.command_read)
    {
        return QIMU_INVALID;
    }
    const uint8_t READ_JEDEC_ID = 0x9f;
    uint8_t reply[3];
    QimuStatus status = device.command_read(device.ctx, &READ_JEDEC_ID, 1, reply, sizeof(reply));
    if (status == QIMU_OK)
    {
        *id = (QimuSpiId){reply[0], reply[1], reply[2]};
    }
    return status;
}
