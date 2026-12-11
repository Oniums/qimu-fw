# Qimu 工程协作约定

框架代码遵循《C/C++ 编程规范》V1.3。本仓的命名、排版、Javadoc 文件头和接口注释要求见 [C 编码规范](docs/firmware-coding-style-guide.md)。公共类型用大驼峰，函数用小驼峰，函数指针成员沿用变量命名。调整接口时同步更新调用方、示例、测试、链接入口和文档。

新增外设先定义 HAL 的调用条件、返回值和失败后有效的数据，再编写 Port。BSP 负责时钟、引脚和外设初始化。厂商 SDK 从外部路径引用。

改动公共声明后，运行格式检查、Doxygen、主机测试和受影响的目标构建。原生 MCU 按 [SDK 接入指南](docs/firmware-native-sdk-guide.md) 验证链接。构建、主机回归和实板验证分别记录。AGENTS.md 和 CLAUDE.md 同步维护。
