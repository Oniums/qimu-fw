# 原生 MCU SDK 接入

适配器位置分别为 [B91](../ports/b91/)、[B85](../ports/b85/) 和 [MG22](../ports/mg22/)。它们向同一组 [HAL 头文件](../include/qimu/hal/) 提供实现。框架核心和设备驱动可以直接留在已有固件工程中。各 Port 借用 BSP 创建的描述符，仅在调用期间访问硬件。实例、引脚配置和同步策略由宿主持有。

| 能力 | B91 / Telink Zigbee SDK 3.7.2.0 | B85 / TLSR8656 / 同版 SDK | EFR32MG22 / Gecko SDK Suite 3.2.3 |
|---|---|---|---|
| GPIO 输入、输出 | `gpio_get_level/set_level` | `gpio_read/write` | EMLIB `GPIO_PinInGet/PinOutSet/PinOutClear` |
| I²C 主机 | 单次读、写、组合写读，每段 1–255 字节 | 通过 chip_8258 的命令、状态寄存器逐段传输，可检查地址及写入字节的 NACK | `I2C_TransferInit/Transfer`，每段 1–65535 字节 |
| SPI 主机 | 标准单比特 SPI 模式，硬件 CS，每段最多 2²⁴ 字节 | SDK `spi_write/spi_read`，描述符指定 CS，每段最多 `INT_MAX` 字节 | 同步 USART，软件 GPIO CS，命令和回读位于同一个 CS 窗口 |
| UART | 单字节轮询 UART0/1 FIFO | 单 UART，非 DMA 模式，TX 使用 SDK 轮转索引，RX 索引由描述符保存 | 异步 USART，检查 TXBL/RXDATAV 后收发 |

SPI 提供连续写入和“发命令 → 读响应”。[串行 Flash ID 驱动](../src/drivers/spi_id.c) 演示只读查询。UART 的 [分段收发函数](../include/qimu/drivers/uart_stream.h) 返回已成功传输的字节数，FIFO 满或空时返回 `QIMU_AGAIN`，让调度器决定重试时间。GPIO 始终表示物理电平。I²C 地址使用未左移的 7 位值，组合操作在两段之间使用重复起始，结束发送 STOP。

## 在已有工程中链接

在宿主工程选定 SDK、工具链和芯片后，将下列配置放在调用 `add_subdirectory` 之前。一个构建目录对应一个目标。第三方库由宿主提供，链接时使用同一套 ABI，包括枚举宽度、结构体布局、指令集和浮点约定。

```cmake
set(QIMU_SDK_PORT b91 CACHE STRING "")
set(QIMU_SDK_ROOT "/path/to/tl_zigbee_sdk" CACHE PATH "")
add_subdirectory(third_party/qimu-fw)
target_link_libraries(firmware PRIVATE qimu::port)
```

- B91 使用 D25F V5F 的 `riscv32-elf-gcc` 和 SDK 的 `platform/lib/libdrivers_b91.a`。B85 使用 TC32 和 `libdrivers_8258.a`，芯片宏为 `MCU_CORE_8258`。两个目标的 SDK 根目录都应直接包含 `platform/` 与 `proj/`。
- MG22 使用 ARM Cortex-M33 工具链。SDK 根目录应直接包含 `platform/emlib/` 和 `platform/Device/`。默认器件是 `EFR32MG22C224F512IM32`，可用 `QIMU_MG22_PART` 选择同系列实际料号。宿主需提供 EMLIB 的 I²C 和 USART 实现以及本板启动文件。

BSP 初始化完成后，可将 `qimuB91I2cBus()`、`qimuB85I2cBus()` 或 `qimuMg22I2cBus(&bus)` 赋给 TMP102 实例的 `bus` 字段。MG22 的 `bus.instance` 由 BSP 指向已初始化的 I²C 控制器。LED 驱动同样接收各 Port 创建的 `QimuGpioOutput`。

## 上电前需要由 BSP 完成的配置

| 项目 | 集成条件 |
|---|---|
| GPIO | 打开时钟、选择 GPIO 功能、设置输入使能、上下拉、输出方向和初始电平。 |
| I²C | 配置 SCL/SDA 复用、上拉、主机速率。B91 在独占总线上切换 SDK 全局 STOP 模式，返回时恢复为发 STOP。SDK 能报告地址 NACK，写数据阶段的 NACK 检测受厂商驱动限制。 |
| SPI | 配置模式、频率、位序和引脚。B91 采用 normal 模式，关闭独立命令、地址和 dummy 阶段。B85/MG22 的 CS 配为推挽输出，空闲时为高。MG22 关闭 USART 自动 CS。 |
| UART | 配置速率、帧格式和路由，由一个读者和一个写者独占相应 FIFO。B85 在复位或 FIFO 重置后将描述符的 `rx_index` 置零，并调用 SDK 的 `uart_ndma_clear_tx_index()` 同步 TX 索引。DMA、ISR 与轮询不得争用同一 FIFO。 |
| 调度与异常 | I²C 和 SPI 是同步调用，等待硬件完成；当前没有事务截止时间。宿主在可阻塞的上下文中串行化总线，负责卡总线时的恢复和低功耗唤醒后的外设重配。UART 写成功只表示 FIFO 接受字节。 |

## 重现目标链接验证

从仓库根目录开始，将对应编译器放在 PATH，`SDK_ROOT` 指向目标 SDK。B91、B85、MG22 分别使用 `b91`、`b85`、`mg22`。MG22 也可以通过 `-DCMAKE_C_COMPILER=/absolute/path/to/arm-zephyr-eabi-gcc` 指定已安装的 ARM GCC。

```sh
port=b91
cmake -S tests/sdk_link -B "build/check-$port" \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchains/$port.cmake" \
  -DCMAKE_BUILD_TYPE=MinSizeRel -DQIMU_SDK_PORT="$port" -DQIMU_SDK_ROOT="$SDK_ROOT"
cmake --build "build/check-$port"
```

链接目标 `sdk_link` 从公开头文件构造各外设句柄，将驱动调用和厂商实现链接进同一个 ELF。该 ELF 仅用于接口和链接验证。实板验收应使用正常 BSP 启动镜像，分别核对 GPIO 电平、I²C 重复起始及 NACK、SPI 的 CS 窗口和响应、UART 双向数据及满空恢复。
