/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usbd_cdc_if.h"
#include "string.h"
#include "adc1283.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
ADC1283_Handle_t hadc1283[6];
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define ADC1_CHANNELS_COUNT	8
#define ADC2_CHANNELS_COUNT	7
#define ADC3_CHANNELS_COUNT	5
#define ADC4_CHANNELS_COUNT	5
#define ADC5_CHANNELS_COUNT	7
#define ADC6_CHANNELS_COUNT	8
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi3;
SPI_HandleTypeDef hspi4;

TIM_HandleTypeDef htim4;

/* USER CODE BEGIN PV */
uint8_t seriRxBuf[255], seriTxBuf[255];
uint8_t seriRxBufLen, seriTxBufLen;

uint16_t ADCVals[40];

uint8_t readFlag = 0;

ADC1283_Channel_t ADC1Channels[ADC1_CHANNELS_COUNT] = {
	ADC1283_CH0,
	ADC1283_CH1,
	ADC1283_CH2,
	ADC1283_CH3,
	ADC1283_CH4,
	ADC1283_CH5,
	ADC1283_CH6,
	ADC1283_CH7,
};

ADC1283_Channel_t ADC2Channels[ADC2_CHANNELS_COUNT] = {
	ADC1283_CH0,
	ADC1283_CH1,
	ADC1283_CH2,
	ADC1283_CH3,
	ADC1283_CH4,
	ADC1283_CH6,
	ADC1283_CH7,
};

ADC1283_Channel_t ADC3Channels[ADC3_CHANNELS_COUNT] = {
	ADC1283_CH0,
	ADC1283_CH1,
	ADC1283_CH2,
	ADC1283_CH3,
	ADC1283_CH4,
};

ADC1283_Channel_t ADC4Channels[ADC4_CHANNELS_COUNT] = {
	ADC1283_CH0,
	ADC1283_CH1,
	ADC1283_CH2,
	ADC1283_CH3,
	ADC1283_CH4,
};

ADC1283_Channel_t ADC5Channels[ADC5_CHANNELS_COUNT] = {
	ADC1283_CH1,
	ADC1283_CH2,
	ADC1283_CH3,
	ADC1283_CH4,
	ADC1283_CH5,
	ADC1283_CH6,
	ADC1283_CH7,
};

ADC1283_Channel_t ADC6Channels[ADC6_CHANNELS_COUNT] = {
	ADC1283_CH0,
	ADC1283_CH1,
	ADC1283_CH2,
	ADC1283_CH3,
	ADC1283_CH4,
	ADC1283_CH5,
	ADC1283_CH6,
	ADC1283_CH7,
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_SPI3_Init(void);
static void MX_SPI4_Init(void);
static void MX_TIM4_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_SPI1_Init();
  MX_SPI3_Init();
  MX_SPI4_Init();
  MX_TIM4_Init();
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN 2 */
  ADC1283_Init(&hadc1283[0], &hspi4, GPIOE, GPIO_PIN_3);
  ADC1283_Init(&hadc1283[1], &hspi4, GPIOE, GPIO_PIN_4);
  ADC1283_Init(&hadc1283[2], &hspi1, GPIOB, GPIO_PIN_6);
  ADC1283_Init(&hadc1283[3], &hspi1, GPIOB, GPIO_PIN_7);
  ADC1283_Init(&hadc1283[4], &hspi3, GPIOD, GPIO_PIN_0);
  ADC1283_Init(&hadc1283[5], &hspi3, GPIOD, GPIO_PIN_1);

  HAL_TIM_Base_Start_IT(&htim4);
  HAL_TIM_Base_Start(&htim4);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(readFlag){
		  readFlag = 0;
		  ADC1283_ReadMultipleChannels(&hadc1283[0], ADC1Channels, &ADCVals[0], ADC1_CHANNELS_COUNT);
		  ADC1283_ReadMultipleChannels(&hadc1283[1], ADC2Channels, &ADCVals[8], ADC2_CHANNELS_COUNT);
		  ADC1283_ReadMultipleChannels(&hadc1283[2], ADC3Channels, &ADCVals[15], ADC3_CHANNELS_COUNT);
		  ADC1283_ReadMultipleChannels(&hadc1283[3], ADC4Channels, &ADCVals[20], ADC4_CHANNELS_COUNT);
		  ADC1283_ReadMultipleChannels(&hadc1283[4], ADC5Channels, &ADCVals[25], ADC5_CHANNELS_COUNT);
		  ADC1283_ReadMultipleChannels(&hadc1283[5], ADC6Channels, &ADCVals[32], ADC6_CHANNELS_COUNT);

		  seriTxBufLen = sprintf((char*)seriTxBuf, "\033[3;1H%-6d%-6d%-6d%-6d%-6d%-6d%-6d%-6d\r\n", ADCVals[0], ADCVals[1], ADCVals[2], ADCVals[3], ADCVals[4], ADCVals[5], ADCVals[6], ADCVals[7]);
		  CDC_Transmit_FS(seriTxBuf, seriTxBufLen); // Send data via USB
		  seriTxBufLen = sprintf((char*)seriTxBuf, "\033[4;1H%-6d%-6d%-6d%-6d%-6d%-6d%-6d%-6d\r\n", ADCVals[8], ADCVals[9], ADCVals[10], ADCVals[11], ADCVals[12], ADCVals[13], ADCVals[14], ADCVals[15]);
		  CDC_Transmit_FS(seriTxBuf, seriTxBufLen); // Send data via USB
		  seriTxBufLen = sprintf((char*)seriTxBuf, "\033[5;1H%-6d%-6d%-6d%-6d%-6d%-6d%-6d%-6d\r\n", ADCVals[16], ADCVals[17], ADCVals[18], ADCVals[19], ADCVals[20], ADCVals[21], ADCVals[22], ADCVals[23]);
		  CDC_Transmit_FS(seriTxBuf, seriTxBufLen); // Send data via USB
		  seriTxBufLen = sprintf((char*)seriTxBuf, "\033[6;1H%-6d%-6d%-6d%-6d%-6d%-6d%-6d%-6d\r\n", ADCVals[24], ADCVals[25], ADCVals[26], ADCVals[27], ADCVals[28], ADCVals[29], ADCVals[30], ADCVals[31]);
		  CDC_Transmit_FS(seriTxBuf, seriTxBufLen); // Send data via USB
		  seriTxBufLen = sprintf((char*)seriTxBuf, "\033[7;1H%-6d%-6d%-6d%-6d%-6d%-6d%-6d%-6d\r\n", ADCVals[32], ADCVals[33], ADCVals[34], ADCVals[35], ADCVals[36], ADCVals[37], ADCVals[38], ADCVals[39]);
		  CDC_Transmit_FS(seriTxBuf, seriTxBufLen); // Send data via USB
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 6;
  RCC_OscInitStruct.PLL.PLLN = 144;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 6;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief SPI3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI3_Init(void)
{

  /* USER CODE BEGIN SPI3_Init 0 */

  /* USER CODE END SPI3_Init 0 */

  /* USER CODE BEGIN SPI3_Init 1 */

  /* USER CODE END SPI3_Init 1 */
  /* SPI3 parameter configuration*/
  hspi3.Instance = SPI3;
  hspi3.Init.Mode = SPI_MODE_MASTER;
  hspi3.Init.Direction = SPI_DIRECTION_2LINES;
  hspi3.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi3.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi3.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi3.Init.NSS = SPI_NSS_SOFT;
  hspi3.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
  hspi3.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi3.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi3.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi3.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI3_Init 2 */

  /* USER CODE END SPI3_Init 2 */

}

/**
  * @brief SPI4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI4_Init(void)
{

  /* USER CODE BEGIN SPI4_Init 0 */

  /* USER CODE END SPI4_Init 0 */

  /* USER CODE BEGIN SPI4_Init 1 */

  /* USER CODE END SPI4_Init 1 */
  /* SPI4 parameter configuration*/
  hspi4.Instance = SPI4;
  hspi4.Init.Mode = SPI_MODE_MASTER;
  hspi4.Init.Direction = SPI_DIRECTION_2LINES;
  hspi4.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi4.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi4.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi4.Init.NSS = SPI_NSS_SOFT;
  hspi4.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
  hspi4.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi4.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi4.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi4.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI4_Init 2 */

  /* USER CODE END SPI4_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 144-1;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 1000-1;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, SPI3_CS1_Pin|SPI3_CS2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, SPI3_CS1D0_Pin|SPI3_CS2D1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, SPI1_CS1_Pin|SPI1_CS2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : SPI3_CS1_Pin SPI3_CS2_Pin */
  GPIO_InitStruct.Pin = SPI3_CS1_Pin|SPI3_CS2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : SPI3_CS1D0_Pin SPI3_CS2D1_Pin */
  GPIO_InitStruct.Pin = SPI3_CS1D0_Pin|SPI3_CS2D1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : SPI1_CS1_Pin SPI1_CS2_Pin */
  GPIO_InitStruct.Pin = SPI1_CS1_Pin|SPI1_CS2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
	if(htim == &htim4){
		static uint8_t counter = 0;
		counter++;
		readFlag = 1;
	}
}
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

#ifdef  USE_FULL_ASSERT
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
