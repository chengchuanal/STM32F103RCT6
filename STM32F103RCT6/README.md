# STM32F103RCT6 裸机工程模板（VS Code 一条龙）

## 芯片参数
- STM32F103RCT6：Cortex-M3，72MHz，256KB Flash，48KB RAM，LQFP64
- 本模板从零搭建，不依赖 CubeMX / HAL，纯寄存器操作，编译产物小

## 工具链位置
工具链统一放在上级目录 `tools/`，由 xpack 提供（开源免费、免安装解压即用）：
- `tools/xpack-arm-none-eabi-gcc-15.2.1-1.1/` — ARM GCC 编译器
- `tools/xpack-openocd-0.12.0-7/` — OpenOCD 调试/烧录
- `tools/xpack-windows-build-tools-4.4.1-3/` — make

## VS Code 插件
首次打开会提示安装推荐插件（见 `.vscode/extensions.json`）：
- C/C++（ms-vscode.cpptools）— 智能提示
- Cortex-Debug（marus25.cortex-debug）— 调试界面

## 常用操作
| 操作 | 方法 |
|------|------|
| 编译 | `Ctrl+Shift+B`，或终端 `make` |
| 清理 | 终端 `make clean` |
| 烧录 | 终端 `make flash`（ST-Link 接好） |
| 擦除 | 终端 `make erase` |
| 调试 | `F5`（Cortex-Debug + OpenOCD） |

编译产物在 `build/`：`stm32f103rct6.elf`、`hex`、`bin`。

## 当前功能
`main.c` 里系统时钟配到 72MHz（HSE 8MHz → PLL x9），SysTick 1kHz，PC13 板载 LED 500ms 闪烁。

## 后续扩展
- 加外设驱动：在 `Core/Src/` 新建 `.c`，在 Makefile 的 `SOURCES` 里追加
- 换晶振：改 `HSE_VALUE` 定义（Makefile 的 DEFS）和 `SystemClock_72MHz()`
- 接串口 OTA：本芯片有 3 个 USART，Flash 256KB，比 STM8L 做 bootloader 宽松得多，向量表可通过 VTOR 重映射
