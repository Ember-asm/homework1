#include "spi.h"
#include "w25q64.h"

void saveNum(uint8_t *num, uint16_t len)
{
	// 写使能
	uint8_t writeEnableCmd[] = {0x06};	
	
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);	
	HAL_SPI_Transmit(&hspi1, writeEnableCmd, 1, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);

	// 扇区擦除
	uint8_t sectorEraseCmd[] = {0x20, 0x00, 0x00, 0x00};
	
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, sectorEraseCmd, 4, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
	
	waitBusy();
	// 写使能	
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);	
	HAL_SPI_Transmit(&hspi1, writeEnableCmd, 1, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
	// 页编程
	uint8_t pageProCmd[5] = {0x02, 0x00, 0x00, 0x00};
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, pageProCmd, 4, HAL_MAX_DELAY);
	HAL_SPI_Transmit(&hspi1, num, len, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
	
	waitBusy();
}

void loadNum(uint8_t *num)
{
	uint8_t readDataCmd[] = {0x03, 0x00, 0x00, 0x00};
	
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, readDataCmd, 4, HAL_MAX_DELAY);
	HAL_SPI_Receive(&hspi1, num, 11, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

uint8_t waitBusy(void)
{
	uint8_t cmd = 0x05;
	uint8_t status;
	
	do 
	{
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
		HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
		HAL_SPI_Receive(&hspi1, &status, 1, HAL_MAX_DELAY);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
	} while (status & 0x01);
	return 0;
}