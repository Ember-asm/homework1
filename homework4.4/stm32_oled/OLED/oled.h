#ifndef OLED_H
#define OLED_H
#include <stdint.h>

// HAL 使用左移一位的 I2C 地址
#define OLED_ADDR (0x3CU << 1)

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowLine(uint8_t row, const char *text);
// 按 printf 格式显示一行，最多 16 个 ASCII 字符
void OLED_Printf(uint8_t row, const char *format, ...);

#endif
