# Qimu（栖木）

一套面向多板型固件的 C99 框架。同一个应用可以使用 I²C 温度芯片，也可以读取 MCU 内置传感器。应用接收一个能读温度的设备和一个能点亮指示灯的设备，板级入口负责把它们接到真实硬件。

框架核心可以作为一个静态库嵌入已有工程，实例和内存由调用方持有。采样周期、主循环、线程和低功耗策略由宿主决定。仓库包含一个可以在普通电脑运行的示例和两套面向 nRF52840 DK 的构建配置。

## 在电脑上运行

需要 C99 编译器和 CMake 3.16 或更高版本。在仓库根目录运行：

```sh
cmake -S . -B build
cmake --build build
(cd build && ctest --output-on-failure)
./build/qimu_demo
```

示例模拟一颗 TMP102 和一个低电平点亮的 LED。温度升到 27 °C 时点亮，降到 25 °C 时熄灭；中间的 26 °C 会保留上一次的状态。

```text
24 C  indicator=off  pin=high
27 C  indicator=on  pin=low
26 C  indicator=on  pin=low
25 C  indicator=off  pin=high
```

## 从哪一层开始

B91、B85（TLSR8656）和 EFR32MG22 可以使用原生 SDK 接入 GPIO、I²C、SPI 和 UART。接口能力、构建参数及每块板的初始化责任见 [原生 SDK 接入指南](docs/firmware-native-sdk-guide.md)。新增函数、变量、接口注释和排版遵循 [C 编码规范](docs/firmware-coding-style-guide.md)。

| 想完成的事 | 入口 |
|---|---|
| 为另一款 MCU 接入 GPIO 或 I²C | [HAL 契约](include/qimu/hal/) 和 [平台适配](ports/) |
| 让应用支持另一颗温度芯片 | [设备能力](include/qimu/device/) 和 [TMP102 驱动](src/drivers/tmp102.c) |
| 在现有板子上换引脚、有效电平或器件 | [板级装配](boards/) |
| 复用与硬件无关的算法 | [滞回服务](src/services/hysteresis.c) |
| 修改报警阈值之外的业务行为 | [温度指示应用](examples/thermal_indicator/) |
| 了解实例生命周期、错误处理和目录边界 | [架构与移植指南](docs/firmware-architecture-guide.md) |

## 在开发板上构建

在已配置的 Zephyr 工作区执行。将 `QIMU_ROOT` 设置为本仓库的绝对路径。第一条构建使用片内温度传感器，每 500 ms 采样一次，通过板载 LED 显示阈值状态。第二条使用 Arduino I²C 接口上地址为 `0x48` 的外接 TMP102。两个构建共用同一份应用代码。

```sh
QIMU_ROOT=/absolute/path/to/qimu-fw
west build -b nrf52840dk/nrf52840 -s "$QIMU_ROOT/boards/nrf52840dk" -d build/qimu-die
west build -b nrf52840dk/nrf52840 -s "$QIMU_ROOT/boards/nrf52840dk" -d build/qimu-tmp102 -- \
  -DEXTRA_DTC_OVERLAY_FILE=tmp102.overlay -DEXTRA_CONF_FILE=tmp102.conf
```

片内传感器测量的是芯片温度。外接芯片由应用板供电，板级代码应在首次有效转换完成后使用测量值。示例中的主机路径已运行，两套开发板配置已在 Zephyr 4.1 工具环境交叉编译，实板采集和 LED 行为待验证。[开发板说明](https://docs.zephyrproject.org/latest/boards/nordic/nrf52840dk/doc/index.html) · [TMP102 数据手册](https://www.ti.com/lit/ds/symlink/tmp102.pdf)

## 接入已有工程

从 Onium Firmware Kit 迁移时，将头文件路径从 `ofk/` 改为 `qimu/`，例如用 `QimuUart` 和 `qimuUartWriteSome()` 替换 `OfkUart` 和 `ofkUartWriteSome()`。CMake 核心目标为 `qimu::qimu`，原生 SDK 适配目标为 `qimu::port`。更新调用方后重新编译。

在仓库根目录执行 `doxygen Doxyfile`，即可从 `build/doxygen/html/index.html` 查看参数方向、返回值和各 Port 的使用条件。

```cmake
add_subdirectory(third_party/qimu-fw)
target_link_libraries(my_app PRIVATE qimu::qimu)
```

作为子工程使用时，默认只创建核心库。示例应用、桌面适配和测试可以按需选取。仓库中的原创代码使用 [MIT 许可证](LICENSE)。
