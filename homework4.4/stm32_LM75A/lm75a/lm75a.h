#include "main.h"

#define LM75A_ADDR (0x48 << 1)
#define LM75A_TEMP_REG 0x00

void LM75A_ReadData(uint8_t *TxData);