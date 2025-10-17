/* USER CODE BEGIN Header */
/**
  ****************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ****************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ****************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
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
TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_TIM2_Init(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

int TIMER_CYCLE = 10;

int timer0_counter = 0;
int timer0_flag = 0;

int Dot_counter = 0;
int Dot_flag = 0;

int seg_counter = 0;
int seg_flag = 0;

int ledMatrix_counter = 0;
int ledMatrix_flag = 0;

const int MAX_LED = 4;
int index_led = 0;

int shift = 0;

void setTimer0(int duration) {
	timer0_counter = duration / TIMER_CYCLE;
	timer0_flag = 0;
}

void setTimer_seg(int duration) {
	seg_counter = duration / TIMER_CYCLE;
	seg_flag = 0;
}

void setTimer_dot(int duration) {
	Dot_counter = duration / TIMER_CYCLE;
	Dot_flag = 0;
}

void setTimer_ledMatrix(int duration) {
	ledMatrix_counter = duration / TIMER_CYCLE;
	ledMatrix_flag = 0;
}

void timerRun() {
	if(timer0_counter > 0) {
		timer0_counter--;
		if(timer0_counter == 0) timer0_flag = 1;
	}

	if (seg_counter > 0) {
		seg_counter--;
		if(seg_counter == 0) seg_flag = 1;
	}

	if(Dot_counter > 0) {
		Dot_counter--;
		if(Dot_counter == 0) Dot_flag = 1;
	}

	if(ledMatrix_counter > 0) {
		ledMatrix_counter--;
		if(ledMatrix_counter == 0) ledMatrix_flag = 1;
	}
}

const uint8_t segCode[10][7] = {
  {0,0,0,0,0,0,1},
  {1,0,0,1,1,1,1},
  {0,0,1,0,0,1,0},
  {0,0,0,0,1,1,0},
  {1,0,0,1,1,0,0},
  {0,1,0,0,1,0,0},
  {0,1,0,0,0,0,0},
  {0,0,0,1,1,1,1},
  {0,0,0,0,0,0,0},
  {0,0,0,0,1,0,0}
};

void display7SEG(int num){
    if(num < 0 || num > 9) return;

    HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, segCode[num][0]);
    HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, segCode[num][1]);
    HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, segCode[num][2]);
    HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, segCode[num][3]);
    HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, segCode[num][4]);
    HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, segCode[num][5]);
    HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, segCode[num][6]);
}

uint8_t matrix_buffer[8] = {
    0x18, // 00011000
    0x24, // 00100100
    0x42, // 01000010
    0x42, // 01000010
    0x7E, // 01111110
    0x42, // 01000010
    0x42, // 01000010
    0x42  // 01000010
};

uint8_t letterA[8] = {
	0x18, // 00011000
	0x24, // 00100100
	0x42, // 01000010
	0x42, // 01000010
	0x7E, // 01111110
	0x42, // 01000010
	0x42, // 01000010
	0x42  // 01000010
};

void shiftMatrixLeft(void) {
    uint8_t s = shift & 7;
    for (int i = 0; i < 8; i++) {
        uint8_t x = letterA[i];
        if (s == 0) {
            matrix_buffer[i] = x;
        } else {
            matrix_buffer[i] = (uint8_t)((x << s) | (x >> (8 - s)));
        }
    }
    shift = (shift + 1) & 7;
}

void shiftMatrixRight() {
	for (int i = 0; i < 8; i++) {
		matrix_buffer[i] = (letterA[i] >> shift) | (letterA[i] << (8 - shift));
	}
	shift++;
	if (shift >= 8) shift = 0;
}


GPIO_PinState convertToBit(uint8_t hexa, int index) {
    return ((hexa >> index) & 0x01) ? SET : RESET;
}

void displayLEDMatrix(int rowIndex) {
    uint8_t data = matrix_buffer[rowIndex];

    HAL_GPIO_WritePin(ROW0_GPIO_Port, ROW0_Pin, convertToBit(data, 0));
    HAL_GPIO_WritePin(ROW1_GPIO_Port, ROW1_Pin, convertToBit(data, 1));
    HAL_GPIO_WritePin(ROW2_GPIO_Port, ROW2_Pin, convertToBit(data, 2));
    HAL_GPIO_WritePin(ROW3_GPIO_Port, ROW3_Pin, convertToBit(data, 3));
    HAL_GPIO_WritePin(ROW4_GPIO_Port, ROW4_Pin, convertToBit(data, 4));
    HAL_GPIO_WritePin(ROW5_GPIO_Port, ROW5_Pin, convertToBit(data, 5));
    HAL_GPIO_WritePin(ROW6_GPIO_Port, ROW6_Pin, convertToBit(data, 6));
    HAL_GPIO_WritePin(ROW7_GPIO_Port, ROW7_Pin, convertToBit(data, 7));
}

int hour = 15 , minute = 8 , second = 50;
int led_buffer[4];
void updateClockBuffer() {
    led_buffer[0] = hour / 10;
    led_buffer[1] = hour % 10;
    led_buffer[2] = minute / 10;
    led_buffer[3] = minute % 10;
}

void update7SEG(int index){
	display7SEG(led_buffer[index]);
	switch(index){
		case 0:
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
			break;
		case 1:
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
			break;
		case 2:
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
			break;
		case 3:
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
			break;
		default:
			break;
	}
}

int led7_index = 0;

void updateLEDMatrix(int index) {
  displayLEDMatrix(index);

  switch(index) {
	  case 0:
		  HAL_GPIO_WritePin(ENM0_GPIO_Port, ENM0_Pin, GPIO_PIN_SET);
		  break;
	  case 1:
		  HAL_GPIO_WritePin(ENM1_GPIO_Port, ENM1_Pin, GPIO_PIN_SET);
		  break;
	  case 2:
		  HAL_GPIO_WritePin(ENM2_GPIO_Port, ENM2_Pin, GPIO_PIN_SET);
		  break;
	  case 3:
		  HAL_GPIO_WritePin(ENM3_GPIO_Port, ENM3_Pin, GPIO_PIN_SET);
		  break;
	  case 4:
		  HAL_GPIO_WritePin(ENM4_GPIO_Port, ENM4_Pin, GPIO_PIN_SET);
		  break;
	  case 5:
		  HAL_GPIO_WritePin(ENM5_GPIO_Port, ENM5_Pin, GPIO_PIN_SET);
		  break;
	  case 6:
		  HAL_GPIO_WritePin(ENM6_GPIO_Port, ENM6_Pin, GPIO_PIN_SET);
		  break;
	  case 7:
		  HAL_GPIO_WritePin(ENM7_GPIO_Port, ENM7_Pin, GPIO_PIN_SET);
		  break;
	  default:
		  break;
  }
}

int rowMatrixLed = 0;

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
  MX_TIM2_Init();
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  HAL_TIM_Base_Start_IT(&htim2);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  setTimer0(1000);
  setTimer_seg(1000);
  setTimer_dot(1000);
  setTimer_ledMatrix(100);
  while (1)
  {
	  if(seg_flag == 1){
		  setTimer_seg(1000);

		  HAL_GPIO_WritePin(GPIOA, EN0_Pin|EN1_Pin|EN2_Pin|EN3_Pin, GPIO_PIN_SET);

		  update7SEG(led7_index);

		  led7_index++;
		  if(led7_index >= 4) led7_index = 0;
	  }

	  if(Dot_flag == 1){
		  setTimer_dot(1000);

		  static int dot_state = 0;
		  dot_state = !dot_state;
		  if(dot_state) {
			  HAL_GPIO_WritePin(Dot_GPIO_Port, Dot_Pin, GPIO_PIN_SET);
		  }

		  else{
			  HAL_GPIO_WritePin(Dot_GPIO_Port, Dot_Pin, GPIO_PIN_RESET);
		  }
	  }

	  if(timer0_flag == 1) {
		  setTimer0(1000);

		  second++;
		  if (second >= 60) {
			  second = 0;
			  minute++;
		  }

		  if(minute >= 60) {
			  minute = 0;
			  hour++;
		  }

		  if(hour >= 24) {
			  hour = 0;
		  }
	  }
	  updateClockBuffer();

	  if(ledMatrix_flag == 1) {
		  setTimer_ledMatrix(30);

		  HAL_GPIO_WritePin(GPIOA, ENM0_Pin|ENM1_Pin|ENM2_Pin|ENM3_Pin|
				  	  	  	  	   ENM4_Pin|ENM5_Pin|ENM6_Pin|ENM7_Pin, GPIO_PIN_RESET);

		  updateLEDMatrix(rowMatrixLed);

		  rowMatrixLed++;
		  if(rowMatrixLed >= 8) rowMatrixLed = 0;

		  static int matrix_shift_counter = 0;
		  matrix_shift_counter++;
		  if (matrix_shift_counter >= 16) {
			  matrix_shift_counter = 0;
			  shiftMatrixRight();
		  }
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

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 7999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 9;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, ENM0_Pin|ENM1_Pin|Dot_Pin|GPIO_PIN_5
                          |EN0_Pin|EN1_Pin|EN2_Pin|EN3_Pin
                          |ENM2_Pin|ENM3_Pin|ENM4_Pin|ENM5_Pin
                          |ENM6_Pin|ENM7_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|ROW2_Pin
                          |ROW3_Pin|ROW4_Pin|ROW5_Pin|ROW6_Pin
                          |ROW7_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin
                          |SEG6_Pin|ROW0_Pin|ROW1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : ENM0_Pin ENM1_Pin DOT_Pin PA5
                           EN0_Pin EN1_Pin EN2_Pin EN3_Pin
                           ENM2_Pin ENM3_Pin ENM4_Pin ENM5_Pin
                           ENM6_Pin ENM7_Pin */
  GPIO_InitStruct.Pin = ENM0_Pin|ENM1_Pin|Dot_Pin|GPIO_PIN_5
                          |EN0_Pin|EN1_Pin|EN2_Pin|EN3_Pin
                          |ENM2_Pin|ENM3_Pin|ENM4_Pin|ENM5_Pin
                          |ENM6_Pin|ENM7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : SEG0_Pin SEG1_Pin SEG2_Pin ROW2_Pin
                           ROW3_Pin ROW4_Pin ROW5_Pin ROW6_Pin
                           ROW7_Pin SEG3_Pin SEG4_Pin SEG5_Pin
                           SEG6_Pin ROW0_Pin ROW1_Pin */
  GPIO_InitStruct.Pin = SEG0_Pin|SEG1_Pin|SEG2_Pin|ROW2_Pin
                          |ROW3_Pin|ROW4_Pin|ROW5_Pin|ROW6_Pin
                          |ROW7_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin
                          |SEG6_Pin|ROW0_Pin|ROW1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}


/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	timerRun();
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
