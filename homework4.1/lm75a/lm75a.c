#include "lm75a.h"
#include "i2c.h"

void LM75A_ReadTemp(float *temperature) 
{
	uint8_t buffer[2];
	uint16_t data;
	int16_t temp_raw;
	
	HAL_I2C_Mem_Read(&hi2c1, LM75A_ADDR, LM75A_TEMP_REG, I2C_MEMADD_SIZE_8BIT, buffer, 2, 100);
	data = ((uint16_t)buffer[0] << 8 | buffer[1]);
	temp_raw = (int16_t)data >> 5;
	*temperature = temp_raw * 0.125f;
}