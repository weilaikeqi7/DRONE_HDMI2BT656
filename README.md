# DRONE HDMI 转 BT.656 固件

用 VS Code 直接打开 `DRONE_HDMI2BT656` 仓库根目录，按 **Ctrl+Shift+B** 编译。目标是 HW32L003F8（Cortex-M0+，64 KiB Flash，4 KiB SRAM）。GCC 构建和原 Keil 工程共用源码，编译任务不会连接硬件。

## 环境

- 安装 Arm GNU Toolchain（`arm-none-eabi-gcc`、Binutils、Newlib Nano）、CMake 3.20 或更高版本、Ninja，并将命令行工具加入 `PATH`。
- 使用 clangd 补全时，安装 clangd 和 VS Code 推荐的 clangd 扩展。工作区只在本项目禁用 Microsoft C/C++ 的 IntelliSense，避免重复诊断。
- GCC 用到的 CMSIS 头文件随仓库提供。它们来自 Arm CMSIS 6.3.0 的 Cortex-M 部分，采用 Apache-2.0 许可，许可文本与头文件放在一起。

## VS Code 任务

从命令面板选择 **任务: 运行任务**。第一次打开工程时，先运行配置或编译，让 clangd 取得真实的宏、头文件路径和目标架构。

| 任务 | 行为 |
| --- | --- |
| GCC 配置 | 生成 Ninja 构建规则和 clangd 编译数据库 |
| GCC 编译固件 | 默认任务，先配置，再增量编译 |
| GCC 清理 | 仅清除 GCC 目标文件、SDK 构建副本、ELF、HEX、BIN 和 MAP，保留编译数据库、CMake 缓存和 Keil 输出 |
| GCC 清理并重新编译 | 清理后全量编译 |

## 命令行

在仓库根目录运行与上述任务对应的命令。

```sh
cmake -S . -B build -G Ninja
cmake --build build
```

单独清理或全量重建时，任选以下一条。

```sh
cmake --build build --target clean
cmake --build build --clean-first
```

```text
build/compile_commands.json   clangd 编译数据库，由 CMake 生成
build/drone-gcc.elf           调试映像
build/drone-gcc.hex           Intel HEX 固件
build/drone-gcc.bin           原始二进制固件，Flash 起始地址 0x00000000
build/drone-gcc.map           链接映射
```

## 维护与上板验证

- 新增 C 文件时同步维护 CMake 和 Keil 的源文件列表。TIM11 中断与主循环共享的 `g_u16_sys_timer` 必须保持 `volatile`，否则 GCC 优化后可能不会反复读取计数器。
- MS1824 使用原厂 ARMCC 静态库。构建时仅从副本移除旧调试段，保留库的机器码。编译参数 `-fshort-enums -fshort-wchar` 匹配其 ABI。部分 GCC 运行库的 `wchar_t` 是 4 字节，链接器可能提示与 2 字节的工程设置不同。当前使用的内存和浮点接口不传递宽字符。引入宽字符 API 前需重新核对。
- 本次验证覆盖编译、链接和映像比对。上板时还需确认复位、TIM11 时基、软件 I²C、HDMI 和红外切换、无信号休眠及恢复。
