STM32F103C8T6 | HAL I2C1 | SSD1306 128x64

接线与工程
GND 接 GND，VCC 接 3.3V，SCL 接 PB6，SDA 接 PB7。
CubeMX 开启 I2C1，100 kHz，7 位寻址。默认地址 0x3C，若屏幕使用 0x3D，在 oled.h 中调整。
oled.c 放 Core/Src，两个头文件放 Core/Inc。Keil 工程只编译一份 oled.c。
已有上一版工程时，用本包文件覆盖同名文件，将原 OLED_ShowTemp 调用换成下方示例。
main.c 的 USER CODE BEGIN Includes 中加入
#include "oled.h"

显示测试
在 MX_I2C1_Init() 之后的 USER CODE BEGIN 2 中调用
OLED_Init();
OLED_ShowLine(0, "CAN + LM75A");
OLED_Printf(1, "Temp: %.3f C", 25.625f);
OLED_Printf(2, "RPM: %d", 3500);
OLED_Printf(3, "ID: 0x%03X", 0x201U);

每行独立覆盖。行号 0~3，超过 16 个可打印 ASCII 字符的部分截断。不支持中文、度数符号或自动换行。
固定文本用 OLED_ShowLine。格式化时 %d 对应 int，%u 和 %X 对应 unsigned int，%.3f 保留三位小数，%% 显示百分号。
OLED_Printf 使用标准库 vsnprintf。浮点格式需要工具链支持，并可能增加固件大小。

CAN 温度作业
沿用原接收程序，温度标准数据帧 ID 为 0x201，DLC 为 2，高字节在前，单位 0.125 摄氏度。
保留原有 CAN 配置、FIFO0 中断回调、volatile int16_t temp_raw 和 volatile uint8_t rx_flag。
在初始化阶段执行 OLED_Init() 一次，并在第 1 行显示 Waiting...。不需要反复清屏。
在主循环中使用
if (rx_flag)
{
    rx_flag = 0;
    OLED_Printf(1, "Temp: %.3f C", temp_raw / 8.0f);
}
若收到的变量已经是实际摄氏温度，直接传入该变量，不再除以 8。
测试值 01 25 对应 36.625 C，FF AC 对应 -10.500 C。

若工具链不支持浮点格式化，可在主循环中使用下面的整数方案
if (rx_flag)
{
    int raw;
    unsigned int n;
    rx_flag = 0;
    raw = temp_raw;
    n = raw < 0 ? -raw : raw;
    OLED_Printf(1, "Temp: %s%u.%03u C", raw < 0 ? "-" : "", n / 8U, n % 8U * 125U);
}
