#include "main.h"

#define LM75A_ADDR (0x48 << 1) // 设备地址
#define LM75A_TEMP_REG 0x00    // 寄存器地址

void LM75A_ReadTemp(float *temperature);