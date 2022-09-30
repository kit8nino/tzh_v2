/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcdlib.h"
//#include <stdio.h>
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
extern float tSet;
extern float dsCalibrate[TEMP_MAX_SENSORS];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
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
  MX_DMA_Init();
  MX_RTC_Init();
  MX_TIM1_Init();
  MX_TIM4_Init();
  MX_TIM2_Init();
  MX_ADC1_Init();
  MX_USART1_UART_Init();
  MX_ADC2_Init();
  /* USER CODE BEGIN 2 */

  HAL_TIM_Base_Start(&htim2);
//  HAL_TIM_Base_Start(&htim4);

  lcdInit();
  //проверяем есть ли настройки
  HAL_Delay(100);
  lcdSetState(LCD_ENABLE, CURSOR_DISABLE, NO_BLINK);

  uint32_t buffer = readFlash(SETTINGS_PAGE);
  if(buffer==7)
  {
	  //если есть, считываем их
	  readSettings();
  }else
  {
	  initFlashErase();
//	  writeSettings();
	  //если нет, ничего не делаем, умолчания запишутся сами в основном таске
  }
  //если нажаты обе кнопки, то входим в меню калибровки
  if(((BTNS_GPIO_Port->IDR & BTN1_Pin) != BTN1_Pin) && ((BTNS_GPIO_Port->IDR & BTN2_Pin) != BTN2_Pin))
  {
	  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	  HAL_Delay(100);
	  HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);
	  HAL_Delay(100);
	  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	  HAL_Delay(100);
	  HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);
	  calibrateDsTemp();
  }

  lcdPrintInitText();
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
  HAL_Delay(700);
  HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);

  HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_SET);
  for (uint16_t i=0;i<1024;i++); //инициализация заряда затвора мосфета
  HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_RESET);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in freertos.c) */
  MX_FREERTOS_Init();
  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC|RCC_PERIPHCLK_ADC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV8;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void lcdPrintInitText(void)
{
	lcdSetUserChar(1, (uint8_t *)rus_P);
	lcdSetUserChar(2, (uint8_t *)rus_TS);
	lcdSetUserChar(3, (uint8_t *)rus_I);


	lcdSetXY(0, LCD_PATIENT_STRING);
	lcdSend(1, DATA); lcdOut("A"); lcdSend(2, DATA);
	lcdSend(3, DATA); lcdOut("EHT");
	lcdOut("  -----");
	lcdSend(0xdf, DATA); lcdOut("C");
	lcdSetXY(0, LCD_MAT_STRING);
	lcdOut("MATPA");
	lcdSend(2, DATA); lcdOut("    xxxx");
	lcdSend(0xdf, DATA); lcdOut("C");
}

void lcdPrintMainText(uint8_t inTSetView)
{
	lcdSetUserChar(0, (uint8_t *)rus_d);
	lcdSetUserChar(1, (uint8_t *)rus_p);
	lcdSetUserChar(2, (uint8_t *)rus_ts);

	if(!inTSetView){
		lcdSetXY(0, LCD_MAT_STRING);
		lcdOut("to");	lcdSend(0, DATA); lcdOut(" :     ");
		lcdSend(0xdf, DATA);  lcdOut(" ");
	}
	//уставка
//	char tempToStr[5];
//	lcdSetXY(12, 0);
//	floatToStr(tSetup, (char *)tempToStr, 1);
//	lcdOut(tempToStr);
	//пока не нужна

	lcdSetXY(0, LCD_PATIENT_STRING);
	lcdOut("t");	lcdSend(1, DATA); lcdOut("a");
	lcdSend(2, DATA); lcdOut(":     ");

	lcdSend(0xdf, DATA); lcdOut("     ");
}

void lcdPrintPatientText(void)
{
	lcdSetUserChar(1, (uint8_t *)rus_P);
	lcdSetUserChar(2, (uint8_t *)rus_TS);
	lcdSetUserChar(3, (uint8_t *)rus_I);

	lcdSetXY(0, LCD_PATIENT_STRING);
	lcdSend(1, DATA); lcdOut("A"); lcdSend(2, DATA);
	lcdSend(3, DATA); lcdOut("EHT       ");

	lcdSend(0xdf, DATA); lcdOut("C");
}

void lcdPrintMatText(void)
{
//	lcdSetUserChar(1, (uint8_t *)rus_P);
	lcdSetUserChar(2, (uint8_t *)rus_TS);
//	lcdSetUserChar(3, (uint8_t *)rus_I);

	lcdSetXY(0, LCD_MAT_STRING);
	lcdOut("MATPA");
	lcdSend(2, DATA); lcdOut("        ");
	lcdSend(0xdf, DATA);  lcdOut("C");
}

void lcdPrintTemp(uint8_t str_num, float ds1, uint8_t connected)
{
	char tempToStr[5];

	if(connected == 1) //датчик инициализировался
	{
		if((ds1 > HIGHEST_TEMP) && (str_num == LCD_MAT_STRING))
		{
			lcdSetXY(9, str_num);
			lcdOut("-----");
		}else
		{
			floatToStr(ds1, (char *)tempToStr, 1);
			lcdSetXY(10, str_num);
			lcdOut(tempToStr);
		}
	}else
	{
		lcdSetXY(9, str_num);
		lcdOut("-----");
	}
}

void lcdPrintTSetZadano(float tSetup){
	lcdSetUserChar(5, (uint8_t *)rus_D);
	lcdSetXY(0, LCD_MAT_STRING);
	lcdOut("3A"); lcdSend(5, DATA); lcdOut("AHO ");
	char tempToStr[5];
	floatToStr(tSetup, (char *)tempToStr, 1);
//	lcdSetXY(8, LCD_MAT_STRING);
	lcdOut(tempToStr); lcdSend(0xdf, DATA); lcdOut("C   ");
}

void lcdPrintMenu(void)
{
	lcdSetUserChar(6, (uint8_t *)rus_I);
	lcdSetUserChar(5, (uint8_t *)rus_D);

	lcdSetXY(0, LCD_MAT_STRING);
	lcdOut("3A");
	lcdSend(5, DATA); lcdOut("AH"); lcdSend(6, DATA);
	lcdOut("E:        ");

}

void lcdPrintTSet(float tSetup)
{
	char tempToStr[5];

	floatToStr(tSetup, (char *)tempToStr, 1);
	lcdSetXY(9, LCD_MAT_STRING);
	lcdOut(tempToStr);
	lcdSend(0xdf, DATA);
	lcdOut("C ");
}

void lcdPrintPoweroff(void)
{
	lcdSetUserChar(0, (uint8_t *)rus_d);
	lcdSetUserChar(6, (uint8_t *)rus_ya);
	lcdSetUserChar(7, (uint8_t *)rus_l);
	lcdSetUserChar(3, (uint8_t *)rus_t);
	lcdSetUserChar(4, (uint8_t *)rus_k);

	lcdSetXY(0, 0);
	lcdOut("O"); lcdSend(0, DATA); lcdOut("e");
	lcdSend(6, DATA); lcdSend(7, DATA); lcdOut("o o");
	lcdSend(3, DATA); lcdSend(4, DATA); lcdSend(7, DATA);
	lcdOut(".    ");
}

void lcdPrintError(void)
{

	lcdSetUserChar(7, (uint8_t *)rus_myagk);
	lcdSetUserChar(4, (uint8_t *)rus_I);
	lcdSetUserChar(7, (uint8_t *)rus_myagk);
	lcdSetUserChar(6, (uint8_t *)rus_P);
	lcdSetUserChar(7, (uint8_t *)rus_myagk);


	lcdSetXY(0, LCD_MAT_STRING);
	lcdOut("HE"); lcdSend(4, DATA); lcdOut("C");
	lcdSend(6, DATA); lcdOut("PABHOCT"); lcdSend(7, DATA);
	lcdOut("   ");
}


void lcdPrintDsError(uint8_t dsNum)
{
	lcdSetUserChar(0, (uint8_t *)rus_d);
	lcdSetUserChar(3, (uint8_t *)rus_t);
	lcdSetUserChar(5, (uint8_t *)rus_i);
	lcdSetUserChar(1, (uint8_t *)rus_p);
	lcdSetUserChar(2, (uint8_t *)rus_ts);
	lcdSetXY(0, 1);
	lcdOut("He");lcdSend(5, DATA);lcdOut("c");lcdSend(1, DATA);
	lcdOut("p. ");lcdSend(0, DATA);lcdOut("a");lcdSend(3, DATA);
	lcdOut(".");
	if(1==dsNum)
	{
		lcdSend(1, DATA); lcdOut("a");
		lcdSend(2, DATA); lcdOut(" ");
	}
	else
	{
		lcdOut("o"); lcdSend(0, DATA); lcdOut("  ");
	}
}

void lcdPrintShortcutError(void)
{
	lcdClear();
	lcdPrintPoweroff();
	lcdSetXY(0, 1);
	lcdOut("K3 o"); lcdSend(0, DATA); lcdOut("e");
	lcdSend(6, DATA); lcdSend(7, DATA); lcdOut("a");
}

void lcdPrintShortcutErrorE795(void)
{
	lcdClear();
	lcdPrintError();
	lcdSetXY(0, 0);
	lcdOut("E795_            ");
}

void lcdPrintHightempError(void)
{
//	lcdClear();
	lcdPrintPoweroff();

	lcdSetUserChar(2, (uint8_t *)rus_p);
	lcdSetUserChar(5, (uint8_t *)rus_n);
	lcdSetXY(0, 1);
	lcdOut("O"); lcdSend(2, DATA); lcdOut("ac");
	lcdSend(5, DATA); lcdOut(". ");
	lcdOut("t"); lcdSend(0xdf, DATA); lcdOut("C!     ");
}

void lcdPrintWirebreakError(void)
{
//	lcdClear();
	lcdPrintPoweroff();
	lcdSetUserChar(2, (uint8_t *)rus_b);
	lcdSetUserChar(5, (uint8_t *)rus_y);
	lcdSetUserChar(1, (uint8_t *)rus_v);

	lcdSetXY(0, 1);
	lcdOut("O"); lcdSend(2, DATA); lcdOut("p");
	lcdSend(5, DATA); lcdSend(1, DATA);
	lcdOut(" o"); lcdSend(0, DATA); lcdOut(".");
	lcdOut("       ");
}

void lcdPrintError45(void)
{
//	lcdClear();

	lcdSetXY(0, 0);
	lcdOut("45              ");
}

void uLongToStr(uint32_t Value, char * String)
{
  uint8_t zero = 0;
  uint8_t tmp = 0;
  uint32_t cnt = 1000000000;
  while(cnt != 1)
  {
    while(Value>=cnt)
    {
      Value -= cnt;
      tmp++;
    }
    if (tmp) zero = 1;
    if (zero) * String++ = tmp + 48;
    tmp = 0;
    cnt /= 10;
  }
  * String++ = Value + 48;
  * String = 0;
}

void floatToStr(float Value, char * String, uint8_t Accuracy)
{
	int32_t k = 1;
	uint32_t tmp;
	uint8_t Len;
	while (Accuracy--) k *= 10;
        tmp = MOD((int32_t)((Value*(float)k)) - ((int32_t)Value)*k);
        if(Value<0)
        {
          * String++ = '-';
          Value = -Value;
        }
	uLongToStr((uint32_t)Value, String);
	Len = StringLen(String);
	String[Len++]='.';
	uLongToStr(tmp, String + Len);
}

uint8_t StringLen(char * String)
{
        char cnt = 0;
        while (* String++) cnt++;
        return cnt;
}

uint32_t MOD(int32_t Value)
{
	if (Value>0)
          return Value;
	else
          return -Value;
}

uint32_t readFlash(uint32_t address)
{
	return (*(__IO uint32_t*)address);
}

uint8_t readSettings(void)
{
	uint32_t buffer;
	buffer = readFlash(SETTINGS_PAGE+sizeof(uint32_t));
	tSet = *(float *)&buffer;
	buffer = readFlash(SETTINGS_PAGE + 2*sizeof(uint32_t));
	dsCalibrate[0] = *(float *)&buffer;
	buffer = readFlash(SETTINGS_PAGE + 3*sizeof(uint32_t));
	dsCalibrate[1] = *(float *)&buffer;

	return 1;
}

void initFlashErase(void)
{
    FLASH_EraseInitTypeDef EraseInitStruct;

    uint32_t PAGEError = 0;
    EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.PageAddress = SETTINGS_PAGE;
    EraseInitStruct.NbPages     = 1;
    HAL_FLASH_Unlock();   // Разблокируем флеш память
    HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError);
//    HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, 0x0800F800, sTimeWorkL);   // Записываем значение переменной isTimeWorkL на 63 странице флеш памяти
    HAL_FLASH_Lock();   // Блокируем флеш память
}

void writeSettings(void)
{
	initFlashErase();

    HAL_FLASH_Unlock();   // Разблокируем флеш память
    HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, SETTINGS_PAGE, 7); //флаг присутствия настроек
    HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, SETTINGS_PAGE + sizeof(uint32_t), *(uint32_t *)&tSet);
    HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, SETTINGS_PAGE + 2*sizeof(uint32_t), *(uint32_t *)&dsCalibrate[0]);
    HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, SETTINGS_PAGE + 3*sizeof(uint32_t), *(uint32_t *)&dsCalibrate[1]);

    HAL_FLASH_Lock();   // Блокируем флеш память
}

void calibrateDsTemp(void)
{
	char tempToStr[5];
	lcdClear();
	lcdSetXY(0, 0);
	lcdOut("Mat calibrate:");
	lcdSetXY(0, 1);
	for(uint16_t i=0;i<200;i++)
	{
		lcdSetXY(0, 1);
		floatToStr(dsCalibrate[0], (char *)tempToStr, 2);
		lcdOut(tempToStr);
		if(HAL_GPIO_ReadPin(BTN1_GPIO_Port, BTN1_Pin) == GPIO_PIN_RESET)
		{
			dsCalibrate[0] += .05;
		}
		if(HAL_GPIO_ReadPin(BTN2_GPIO_Port, BTN2_Pin) == GPIO_PIN_RESET)
		{
			dsCalibrate[0] -= .05;
		}
		HAL_Delay(50);
	}

	lcdSetXY(0, 0);
	lcdOut("Patient calibr:");
	lcdSetXY(0, 1);

	for(uint16_t i=0;i<200;i++)
	{
		lcdSetXY(0, 1);
		floatToStr(dsCalibrate[1], (char *)tempToStr, 2);
		lcdOut(tempToStr);
		if(HAL_GPIO_ReadPin(BTN1_GPIO_Port, BTN1_Pin) == GPIO_PIN_RESET)
		{
			dsCalibrate[1] += .05;
		}
		if(HAL_GPIO_ReadPin(BTN2_GPIO_Port, BTN2_Pin) == GPIO_PIN_RESET)
		{
			dsCalibrate[1] -= .05;
		}
		HAL_Delay(50);
	}
	writeSettings();
}
/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM3 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM3) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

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
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

