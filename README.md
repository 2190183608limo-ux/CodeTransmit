# STM32F103 多功能智能终端

基于 STM32F103C8T6 + FreeRTOS V11.1 的低功耗多传感器物联网终端。

## 功能

| 功能 | 说明 |
|------|------|
| OLED 显示 | SSD1306 128×64 I2C，时钟/传感器/位图 |
| 语音控制 | SU-03T 模块，USART2，6 种模式切换 |
| 温湿度采集 | DHT11 单总线传感器 |
| 超声波测距 | HC-SR04，精度 ±1cm |
| RTC 时钟 | STM32 内部 RTC，日历+时间 |
| Modbus RTU | RS-485 从机，支持 FC01/03/04/05/06/10 |
| 低功耗 | FreeRTOS Tickless Idle + SLEEP 模式 + 外设时钟门控 |

## 硬件

- MCU: STM32F103C8T6 (Cortex-M3, 72MHz)
- OLED: SSD1306 I2C (PB6/PB7)
- 语音: USART2 (PA2/PA3) 9600bps
- Modbus: USART3 (PB10/PB11) + RS-485 (PA4 DE)
- DHT11: PA8 单总线
- HC-SR04: PB8 Trig / PB9 Echo
- RTC: 内部 LSI 40kHz
- 按键: PA12, PA15 / LED: PA0, PA1

## 软件架构

```
FreeRTOS (Tickless Idle 低功耗)
├── task1 (prio 3): 语音命令解析，20ms 响应
├── task2 (prio 2): 主界面/测距/温湿度/位图
├── task3 (prio 4): DHT11 采集 + LED 温控
├── task4 (prio 2): Modbus RTU 从机
└── 统一数据管理器 (Mutex + Read-Copy)
```

## Modbus 寄存器

| 地址 | 区 | 内容 |
|------|-----|------|
| 30001-30003 | 输入寄存器 | 温度(×10)、湿度(×10)、距离(cm) |
| 30005-30010 | 输入寄存器 | RTC 年月日时分秒 |
| 30011-30012 | 输入寄存器 | 当前模式、按键状态 |
| 40001 | 保持寄存器 | 模式切换 (0-5) |
| 40002-40003 | 保持寄存器 | LED0/LED1 控制 |
| 00001-00002 | 线圈 | LED0/LED1 位控制 |

## 编译

- IDE: Keil MDK V5.32
- 工具链: ARMCC V5.06
- 设备包: Keil.STM32F1xx_DFP.2.2.0
- 打开 `MDK-ARM/totle.uvprojx` → Rebuild all

## 语音命令

说 "mode0" ~ "mode5" 切换功能：
- mode0: 时钟日历
- mode1: 超声波测距
- mode4: 温湿度
- mode5: 表情位图
