/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "string.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
char rx_buf1[34];
char rx_buf2[34];
char tx_buf[34];
volatile uint8_t rx_len1 = 0, rx_len2 = 0;
volatile uint8_t rx_state = 1, both_ready = 0;
uint8_t dp[33][33] = {0};
uint8_t maxlen = 0, end = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static uint8_t strip_eol(char *buf, uint16_t len) {
	while (len > 0 && buf[len-1] == '\n') {
		len --;
	}
	return len;
}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
	if (huart -> Instance == USART1) {
		uint8_t k = 0, s;
		if (rx_state == 1) {
			while (k < Size && rx_buf1[k] != '\n') {
				k ++;
			}
			rx_len1 = k;
			s = k + 1;
			if (s < Size) {
				memcpy(rx_buf2, &rx_buf1[s], Size-s);
				rx_len2 = strip_eol(rx_buf2, Size-s);
				rx_state = 2;
				both_ready = 1;
				return;
			}
			rx_state = 2;
			HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t*)rx_buf2, sizeof(rx_buf2));			
		} else if (rx_state == 2) {
			rx_len2 = strip_eol(rx_buf2, Size);
			both_ready = 1;
		}
	}
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
			if (rx_state == 1 && both_ready == 0) {
				HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t*)rx_buf1, sizeof(rx_buf1));
			}
			if (both_ready == 1) {
				maxlen = 0, end = 0;
				for (int i=0; i<=rx_len1; i++) {
					for (int j=0; j<=rx_len2; j++) {
						dp[i][j] = 0;
					}
				}
				for (int i=1; i<=rx_len1; i++) {
					for (int j=1; j<=rx_len2; j++) {
						if (rx_buf1[i-1] == rx_buf2[j-1]) {
							dp[i][j] = dp[i-1][j-1] + 1;
							if (dp[i][j] > maxlen) {
								maxlen = dp[i][j];
								end = i;
							}
						} else {
							dp[i][j] = 0;
						}
					} 
				}
				if (maxlen >= 1) {
					for (int i=end-maxlen, j=0; i<end; i++, j++) {
						tx_buf[j] = rx_buf1[i];
					}
					HAL_UART_Transmit_DMA(&huart1, (uint8_t*)tx_buf, maxlen);
				} else {
					strcpy(tx_buf, "NONE");
					HAL_UART_Transmit_DMA(&huart1, (uint8_t*)tx_buf, strlen(tx_buf));
				}			
				both_ready = 0;
				rx_state = 1;
			}		
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
