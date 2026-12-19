#include "main.h"
#include "oled.h"
#include "oledfont.h"
#include <stdio.h>
#include <stdarg.h>

extern I2C_HandleTypeDef hi2c1;

// 控制字节 0x00 发送命令，0x40 发送显示数据
static void Write(uint8_t control, uint8_t *data, uint16_t size)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_ADDR, control, I2C_MEMADD_SIZE_8BIT,
                      data, size, 100);
}

static void WritePage(uint8_t page, uint8_t *pixels)
{
    uint8_t pos[] = {(uint8_t)(0xB0U + page), 0x00, 0x10};
    Write(0x00, pos, sizeof(pos));
    Write(0x40, pixels, 128);
}

void OLED_Clear(void)
{
    uint8_t page;
    uint8_t empty[128] = {0};
    for (page = 0; page < 8; page++)
        WritePage(page, empty);
}

// SSD1306，128x64，页寻址，内部电荷泵
void OLED_Init(void)
{
    uint8_t init[] = {
        0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40,
        0x8D, 0x14, 0x20, 0x02, 0xA1, 0xC8, 0xDA, 0x12,
        0x81, 0x7F, 0xD9, 0xF1, 0xDB, 0x30, 0xA4, 0xA6
    };
    uint8_t on = 0xAF;
    HAL_Delay(100);
    Write(0x00, init, sizeof(init));
    OLED_Clear();
    Write(0x00, &on, 1);
}

// 行号 0~3，每行 16 个 ASCII 字符，空白处自动擦除
void OLED_ShowLine(uint8_t row, const char *text)
{
    uint8_t half, i, col, ch;
    uint8_t pixels[128];
    if (row >= 4) return;

    for (half = 0; half < 2; half++)
    {
        for (i = 0; i < 128; i++) pixels[i] = 0;
        for (i = 0; i < 16 && text[i]; i++)
        {
            ch = (uint8_t)text[i];
            if (ch < 32 || ch > 126) ch = '?';
            for (col = 0; col < 8; col++)
                pixels[i * 8 + col] = font[ch - 32][half * 8 + col];
        }
        WritePage(row * 2 + half, pixels);
    }
}

void OLED_Printf(uint8_t row, const char *format, ...)
{
    char line[17];
    va_list args;

    va_start(args, format);
    vsnprintf(line, sizeof(line), format, args);
    va_end(args);

    OLED_ShowLine(row, line);
}
