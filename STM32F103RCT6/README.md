# STM32F103RCT6 裸机工程（VS Code 一条龙）

从零搭建的 **纯裸机** 工程模板，不依赖 CubeMX / HAL，直接操作寄存器，编译产物极小。配套开源工具链（xpack）和 VS Code 配置，开箱即用。

## 1. 芯片参数

| 项目 | 参数 |
|------|------|
| 型号 | STM32F103RCT6（LQFP64） |
| 内核 | ARM Cortex-M3 |
| 主频 | 72 MHz（HSE 8 MHz → PLL ×9） |
| Flash | 256 KB（高密度系列） |
| SRAM | 48 KB |

## 2. 工程结构

```
STM32/                              <- 工作区根目录
├── STM32F103RCT6.code-workspace    <- VS Code 工作区（含源码 + tools 两个文件夹）
├── tools/                          <- xpack 工具链（已 gitignore，需自行下载）
│   ├── xpack-arm-none-eabi-gcc-15.2.1-1.1/
│   ├── xpack-openocd-0.12.0-7/
│   └── xpack-windows-build-tools-4.4.1-3/
└── STM32F103RCT6/                  <- 工程目录
    ├── Core/Src/
    │   ├── main.c                  <- 时钟初始化 + SysTick + PC13 LED 闪烁
    │   └── syscalls.c              <- nano.specs 最小系统调用桩
    ├── Drivers/CMSIS/              <- CMSIS 官方头文件 + 启动文件
    ├── .vscode/                    <- tasks / launch / c_cpp_properties 等
    ├── STM32F103RCT6.ld            <- 链接脚本
    ├── Makefile
    └── build/                      <- 编译产物（gitignore）
```

## 3. 环境准备

### 3.1 工具链

工具链统一放在上级目录 `tools/`，由 [xpack-dev-tools](https://github.com/xpack-dev-tools) 提供（开源免费、Windows 解压即用）：

- `xpack-arm-none-eabi-gcc-15.2.1-1.1` — ARM GCC 编译器
- `xpack-openocd-0.12.0-7` — OpenOCD 调试 / 烧录
- `xpack-windows-build-tools-4.4.1-3` — GNU make 4.4.1

> 下载慢可用 `curl -C -` 断点续传。Makefile 用相对路径 `../tools` 引用工具链，整个工作区目录改名后无需改配置。

### 3.2 VS Code 插件

首次打开工作区会提示安装推荐插件（见 `.vscode/extensions.json`）：

- `ms-vscode.cpptools` — C/C++ 智能提示
- `marus25.cortex-debug` — Cortex-M 调试界面

## 4. 日常操作

用 VS Code 打开 `STM32F103RCT6.code-workspace`，终端在工程目录 `STM32F103RCT6/` 下执行：

| 操作 | 命令 / 快捷键 | 说明 |
|------|--------------|------|
| 编译 | `Ctrl+Shift+B` 或 `make -j4` | 生成 elf / hex / bin |
| 查看体积 | `make size` | 显示 text / data / bss |
| 清理 | `make clean` | 删除 build/ |
| 烧录 | `make flash` | 需接好 ST-Link |
| 全片擦除 | `make erase` | — |
| GDB 服务 | `make debug` | 另开终端运行，配合 VS Code F5 |
| 调试 | `F5` | Cortex-Debug + OpenOCD，自动先编译 |

编译产物在 `build/`：`stm32f103rct6.elf` / `.hex` / `.bin`。参考体积：text 976 B / data 12 B / bss 1572 B。

> Windows 的 Git Bash 里 `make` 的 PATH 冒号分隔会有问题，直接用绝对路径调用；VS Code 的 PowerShell 终端里用分号分隔正常，`Ctrl+Shift+B` 实测可跑通。

## 5. 当前功能

- **系统时钟**：HSE 8 MHz 经 PLL ×9 倍频到 72 MHz，AHB/APB 分频按默认配置
- **SysTick**：1 kHz 时基
- **LED**：PC13 板载 LED 每 500 ms 翻转一次

## 6. 扩展指南

- **加外设驱动**：在 `Core/Src/` 新建 `.c`，把文件名追加到 Makefile 的 `SOURCES` 变量
- **改晶振**：修改 Makefile `DEFS` 里的 `HSE_VALUE`，以及 `main.c` 的 `SystemClock_72MHz()` 中 PLL 倍频系数
- **OTA / bootloader**：本芯片 3 个 USART + 256 KB Flash，向量表可通过 **VTOR** 重映射，做 IAP 比 STM8L 宽松得多

## 7. 踩坑记录（均已解决）

1. **设备宏**：新版 CMSIS 用 `STM32F103xE`（不是老的 `STM32F103xC` + `STM32F10X_HD`），且必须额外包含 `stm32f103xe.h` 寄存器定义头；`c_cpp_properties.json` 也要同步改。
2. **启动文件**：cmsis_device_f1 仓库没有 `startup_stm32f103rc.s`，实际用的是 `startup_stm32f103xe.s`（同属高密度系列，兼容）改名而来。
3. **链接脚本**：`.ARM.attributes 0 : { ... }` 段在新版 ld 下报语法错误，已删除（非必需段）。
4. **链接告警**：`LOAD segment with RWX permissions` 告警无害，不影响烧录。
5. **Git 推送**：本仓库未配置全局 git 身份，commit 需带 `-c user.name=WorkBuddy -c user.email=workbuddy@local`；若 push 报 `schannel handshake` 错误，用 `git -c http.sslBackend=openssl push`。

## 8. Git

- 仓库地址：https://github.com/chengchuanal/STM32F103RCT6
- 默认分支：`main`
- `.gitignore` 已排除 `tools/`、`downloads/`、`build/`、`.workbuddy/`
