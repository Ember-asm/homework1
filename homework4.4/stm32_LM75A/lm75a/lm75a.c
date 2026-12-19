#include "i2c.h"
#include "lm75a.h"

void LM75A_ReadData(uint8_t *TxData)
{
	HAL_I2C_Mem_Read(&hi2c1, LM75A_ADDR, LM75A_TEMP_REG,I2C_MEMADD_SIZE_8BIT, TxData, 2, HAL_MAX_DELAY);
}