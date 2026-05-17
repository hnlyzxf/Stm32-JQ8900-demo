# STM32 与 JQ8900 语音模块连接测试

作者主页：[https://github.com/hnlyzxf](https://github.com/hnlyzxf)

## 项目说明

本工程基于 `STM32F103C8T6`，用于验证 STM32 与 JQ8900/JQ8X00 语音模块的串口连接是否正常。

程序上电后会初始化系统、延时模块和 USART3，然后设置语音模块音量，并发送按文件名播放命令，播放模块中的 `CAIDAN` 音频文件。

当前项目只保留最小验证逻辑，不包含按键、显示、联网等其他业务功能。

## 当前功能

- STM32 基础系统初始化
- USART3 串口初始化
- JQ8900/JQ8X00 上电等待
- 设置语音模块音量
- 按短文件名播放 `CAIDAN`

## 硬件连接

目标单片机：`STM32F103C8T6`。

| 功能 | STM32 引脚 | JQ8900/JQ8X00 | 说明 |
| --- | --- | --- | --- |
| USART3_TX | PB10 | RX | STM32 向语音模块发送控制命令 |
| USART3_RX | PB11 | TX | 可选，用于接收语音模块返回数据 |
| GND | GND | GND | 共地 |
| 供电 | 3.3V/5V | VCC | 按模块要求接入合适电源 |
| 喇叭 | - | SPK+/SPK- | 连接扬声器输出 |

注意：

- STM32 和语音模块必须共地。
- 串口波特率默认为 `9600`。
- 当前 USART3 使用默认引脚映射：`PB10` 为 `USART3_TX`，`PB11` 为 `USART3_RX`。
- 当前程序只发送播放命令，不解析模块返回数据；因此 `PB11/USART3_RX` 可不接，若后续需要读取模块状态再连接到模块 `TX`。
- 如果模块使用独立供电，需要确认供电电压和电流满足模块要求。
- `CAIDAN.mp3` 需要提前放入语音模块可识别的存储介质中，并保证文件名可被模块按 `CAIDAN` 识别。

## 播放流程

入口文件为 `User/main.c`，主要流程如下：

1. `SystemInit()`：初始化系统时钟。
2. `delay_init()`：初始化延时。
3. `sys_configure_nvic()`：配置中断优先级分组。
4. `usart3_init(9600)`：初始化 USART3。
5. `jq8x00_init()`：等待语音模块上电稳定。
6. `jq8x00_set_volume(25)`：设置音量。
7. `jq8x00_play_by_name("CAIDAN")`：播放 `CAIDAN`。
8. 进入空循环，保持程序运行。

## 目录结构

| 路径 | 说明 |
| --- | --- |
| `Project.uvprojx` | Keil 工程文件 |
| `Start/` | STM32 启动文件和系统文件 |
| `Library/` | STM32F10x 标准外设库 |
| `User/main.c` | 主程序入口，上电后播放 `CAIDAN` |
| `User/System/delay/` | 延时模块 |
| `User/System/sys/` | 系统辅助配置 |
| `User/System/usart/` | USART3 串口驱动 |
| `User/Hardware/JQ8X00/` | JQ8900/JQ8X00 语音模块最小驱动 |
| `Objects/` | Keil 编译输出 |
| `Listings/` | Keil 列表和中间文件 |

## 关键配置

当前配置位于 `User/main.c`：

```c
#define JQ8X00_UART_BAUDRATE 9600U
#define JQ8X00_DEFAULT_VOLUME 25U
```

播放文件名位于 `User/Hardware/JQ8X00/jq8x00.h`：

```c
#define JQ8X00_NAME_MUSIC "CAIDAN"
```

如需播放其他文件，只需要修改 `JQ8X00_NAME_MUSIC`，并确保语音模块存储中存在对应文件。

## 编译与烧录

推荐使用 Keil MDK 编译：

1. 打开 `Project.uvprojx`。
2. 确认目标芯片型号和下载器配置。
3. 编译工程。
4. 通过 ST-Link 或其他下载器烧录到 STM32。
5. 上电后观察语音模块是否播放 `CAIDAN`。

## 调试检查

如果没有声音，可按以下顺序检查：

1. 检查 STM32 与 JQ8900/JQ8X00 是否共地。
2. 检查 STM32 USART3_TX 是否连接到模块 RX。
3. 检查模块供电是否正常。
4. 检查喇叭是否正确连接。
5. 检查 `CAIDAN.mp3` 是否已放入模块存储。
6. 检查文件名是否与代码中的 `CAIDAN` 一致。
7. 检查串口波特率是否为 `9600`。
8. 适当增大 `JQ8X00_DEFAULT_VOLUME` 后重新测试。

## 已知约束

- 当前工程只验证播放 `CAIDAN`，未加入播放状态反馈。
- 当前只使用 USART3 向语音模块发送命令。
- 当前驱动只保留初始化、设置音量、按文件名播放三个接口。
- `Objects/` 和 `Listings/` 是编译产物目录，可根据需要清理或忽略。
