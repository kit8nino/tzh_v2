/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "semphr.h"
#include "queue.h"
#include "adc.h"
#include "tim.h"
#include <stdio.h>
#include "lcdlib.h"
#include "delay10us.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
typedef StaticTask_t osStaticThreadDef_t;
typedef StaticQueue_t osStaticMessageQDef_t;
typedef StaticTimer_t osStaticTimerDef_t;
typedef StaticSemaphore_t osStaticSemaphoreDef_t;
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
float tSet = 38.0;
uint32_t pwmOut=0;
uint8_t inMenu=0, inTSetView=0;
float dsCalibrate[TEMP_MAX_SENSORS];
float tempValue[TEMP_MAX_SENSORS];
uint8_t tempConnected[TEMP_MAX_SENSORS];

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal4,
};
/* Definitions for menuTask */
osThreadId_t menuTaskHandle;
uint32_t menuTaskBuffer[ 128 ];
osStaticThreadDef_t menuTaskControlBlock;
const osThreadAttr_t menuTask_attributes = {
  .name = "menuTask",
  .cb_mem = &menuTaskControlBlock,
  .cb_size = sizeof(menuTaskControlBlock),
  .stack_mem = &menuTaskBuffer[0],
  .stack_size = sizeof(menuTaskBuffer),
  .priority = (osPriority_t) osPriorityNormal5,
};
/* Definitions for btnManager */
osThreadId_t btnManagerHandle;
const osThreadAttr_t btnManager_attributes = {
  .name = "btnManager",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal5,
};
/* Definitions for pwmTask */
osThreadId_t pwmTaskHandle;
uint32_t pwmTaskBuffer[ 128 ];
osStaticThreadDef_t pwmTaskControlBlock;
const osThreadAttr_t pwmTask_attributes = {
  .name = "pwmTask",
  .cb_mem = &pwmTaskControlBlock,
  .cb_size = sizeof(pwmTaskControlBlock),
  .stack_mem = &pwmTaskBuffer[0],
  .stack_size = sizeof(pwmTaskBuffer),
  .priority = (osPriority_t) osPriorityAboveNormal7,
};
/* Definitions for tempRead */
osThreadId_t tempReadHandle;
uint32_t tempReadBuffer[ 128 ];
osStaticThreadDef_t tempReadControlBlock;
const osThreadAttr_t tempRead_attributes = {
  .name = "tempRead",
  .cb_mem = &tempReadControlBlock,
  .cb_size = sizeof(tempReadControlBlock),
  .stack_mem = &tempReadBuffer[0],
  .stack_size = sizeof(tempReadBuffer),
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for xCurrQu */
osMessageQueueId_t xCurrQuHandle;
uint8_t xCurrQuBuffer[ 5 * sizeof( uint16_t ) ];
osStaticMessageQDef_t xCurrQuControlBlock;
const osMessageQueueAttr_t xCurrQu_attributes = {
  .name = "xCurrQu",
  .cb_mem = &xCurrQuControlBlock,
  .cb_size = sizeof(xCurrQuControlBlock),
  .mq_mem = &xCurrQuBuffer,
  .mq_size = sizeof(xCurrQuBuffer)
};
/* Definitions for xOutPwmQu */
osMessageQueueId_t xOutPwmQuHandle;
uint8_t xOutPwmQuBuffer[ 1 * sizeof( uint32_t ) ];
osStaticMessageQDef_t xOutPwmQuControlBlock;
const osMessageQueueAttr_t xOutPwmQu_attributes = {
  .name = "xOutPwmQu",
  .cb_mem = &xOutPwmQuControlBlock,
  .cb_size = sizeof(xOutPwmQuControlBlock),
  .mq_mem = &xOutPwmQuBuffer,
  .mq_size = sizeof(xOutPwmQuBuffer)
};
/* Definitions for menuEnter */
osTimerId_t menuEnterHandle;
osStaticTimerDef_t menuEnterControlBlock;
const osTimerAttr_t menuEnter_attributes = {
  .name = "menuEnter",
  .cb_mem = &menuEnterControlBlock,
  .cb_size = sizeof(menuEnterControlBlock),
};
/* Definitions for settingsEnter */
osTimerId_t settingsEnterHandle;
osStaticTimerDef_t settingsEnterControlBlock;
const osTimerAttr_t settingsEnter_attributes = {
  .name = "settingsEnter",
  .cb_mem = &settingsEnterControlBlock,
  .cb_size = sizeof(settingsEnterControlBlock),
};
/* Definitions for resetMenu */
osTimerId_t resetMenuHandle;
osStaticTimerDef_t resetMenuControlBlock;
const osTimerAttr_t resetMenu_attributes = {
  .name = "resetMenu",
  .cb_mem = &resetMenuControlBlock,
  .cb_size = sizeof(resetMenuControlBlock),
};
/* Definitions for xBeepMutex */
osMutexId_t xBeepMutexHandle;
const osMutexAttr_t xBeepMutex_attributes = {
  .name = "xBeepMutex"
};
/* Definitions for evMenuEnter */
osSemaphoreId_t evMenuEnterHandle;
osStaticSemaphoreDef_t evMenuEnterControlBlock;
const osSemaphoreAttr_t evMenuEnter_attributes = {
  .name = "evMenuEnter",
  .cb_mem = &evMenuEnterControlBlock,
  .cb_size = sizeof(evMenuEnterControlBlock),
};
/* Definitions for errTempHigh */
osSemaphoreId_t errTempHighHandle;
osStaticSemaphoreDef_t errTempHighControlBlock;
const osSemaphoreAttr_t errTempHigh_attributes = {
  .name = "errTempHigh",
  .cb_mem = &errTempHighControlBlock,
  .cb_size = sizeof(errTempHighControlBlock),
};
/* Definitions for errShortcut */
osSemaphoreId_t errShortcutHandle;
osStaticSemaphoreDef_t errShortcutControlBlock;
const osSemaphoreAttr_t errShortcut_attributes = {
  .name = "errShortcut",
  .cb_mem = &errShortcutControlBlock,
  .cb_size = sizeof(errShortcutControlBlock),
};
/* Definitions for errWireBreak */
osSemaphoreId_t errWireBreakHandle;
osStaticSemaphoreDef_t errWireBreakControlBlock;
const osSemaphoreAttr_t errWireBreak_attributes = {
  .name = "errWireBreak",
  .cb_mem = &errWireBreakControlBlock,
  .cb_size = sizeof(errWireBreakControlBlock),
};
/* Definitions for evSettingsEnter */
osSemaphoreId_t evSettingsEnterHandle;
osStaticSemaphoreDef_t evSettingsEnterControlBlock;
const osSemaphoreAttr_t evSettingsEnter_attributes = {
  .name = "evSettingsEnter",
  .cb_mem = &evSettingsEnterControlBlock,
  .cb_size = sizeof(evSettingsEnterControlBlock),
};
/* Definitions for btn1Pressed */
osSemaphoreId_t btn1PressedHandle;
const osSemaphoreAttr_t btn1Pressed_attributes = {
  .name = "btn1Pressed"
};
/* Definitions for btn2Pressed */
osSemaphoreId_t btn2PressedHandle;
const osSemaphoreAttr_t btn2Pressed_attributes = {
  .name = "btn2Pressed"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void beep (uint32_t beep_time, uint32_t pause_time);
void manualResetMenu(void);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void startMenuTask(void *argument);
void vBtnManager(void *argument);
void tPwmTask(void *argument);
void task_tempRead(void *argument);
void tMenuEnter(void *argument);
void tSettingsEnter(void *argument);
void tResetMenu(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
       
  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of xBeepMutex */
  xBeepMutexHandle = osMutexNew(&xBeepMutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of evMenuEnter */
  evMenuEnterHandle = osSemaphoreNew(1, 0, &evMenuEnter_attributes);

  /* creation of errTempHigh */
  errTempHighHandle = osSemaphoreNew(1, 0, &errTempHigh_attributes);

  /* creation of errShortcut */
  errShortcutHandle = osSemaphoreNew(1, 0, &errShortcut_attributes);

  /* creation of errWireBreak */
  errWireBreakHandle = osSemaphoreNew(1, 0, &errWireBreak_attributes);

  /* creation of evSettingsEnter */
  evSettingsEnterHandle = osSemaphoreNew(1, 0, &evSettingsEnter_attributes);

  /* creation of btn1Pressed */
  btn1PressedHandle = osSemaphoreNew(16, 0, &btn1Pressed_attributes);

  /* creation of btn2Pressed */
  btn2PressedHandle = osSemaphoreNew(16, 0, &btn2Pressed_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* Create the timer(s) */
  /* creation of menuEnter */
  menuEnterHandle = osTimerNew(tMenuEnter, osTimerOnce, NULL, &menuEnter_attributes);

  /* creation of settingsEnter */
  settingsEnterHandle = osTimerNew(tSettingsEnter, osTimerOnce, NULL, &settingsEnter_attributes);

  /* creation of resetMenu */
  resetMenuHandle = osTimerNew(tResetMenu, osTimerOnce, NULL, &resetMenu_attributes);

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of xCurrQu */
  xCurrQuHandle = osMessageQueueNew (5, sizeof(uint16_t), &xCurrQu_attributes);

  /* creation of xOutPwmQu */
  xOutPwmQuHandle = osMessageQueueNew (1, sizeof(uint32_t), &xOutPwmQu_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of menuTask */
  menuTaskHandle = osThreadNew(startMenuTask, NULL, &menuTask_attributes);

  /* creation of btnManager */
  btnManagerHandle = osThreadNew(vBtnManager, NULL, &btnManager_attributes);

  /* creation of pwmTask */
  pwmTaskHandle = osThreadNew(tPwmTask, NULL, &pwmTask_attributes);

  /* creation of tempRead */
  tempReadHandle = osThreadNew(task_tempRead, NULL, &tempRead_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  vTaskSuspend(pwmTaskHandle);
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used 
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
//	FLASH_EraseInitTypeDef EraseInitStruct;
//	uint32_t PAGEError = 0;
//
//	EraseInitStruct.TypeErase   = FLASH_TYPEEROSE_PAGES;
//	EraseInitStruct.PageAddress = FLASH_USER_START_ADDR;
//	EraseInitStruct.NbPages     = (FLASH_USER_END_ADDR - FLASH_USER_START_ADDR) / FLASH_PAGE_SIZE;
//	HAL_FLASH_Unlock();
//	if (HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError) != HAL_OK)
//	{
//	// error
//	}
	float pidErr=0, pidIntErr=0, pidDiffErr=0, lastError=0;
	volatile float out;
	float t1_old, t2_old;
	uint8_t temp_dec=0;

	inMenu = 0;
	osTimerStop(menuEnterHandle);

	//delay for first temperature read
	osDelay(2000);
	vTaskResume(pwmTaskHandle);
	//lcd timer init
	Delay_100usInit();
//	xSemaphoreGive(xLcdMutexHandle);
	t1_old = tempValue[0];
	t2_old = tempValue[1];
//	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);

	for(;;)
	{
	//		считывание и обновление ШИМ идет всегда, пока нет ошибок
		//PID calc
		pidErr = tSet - tempValue[0];
		pidDiffErr = (pidErr - lastError);
		pidIntErr += consKi*pidErr;
		lastError = pidErr;
		out = consKp*pidErr - consKd*pidDiffErr + pidIntErr;

	//		setPWM(htim1, TIM_CHANNEL_3, 255, (uint32_t)out);
		if(25.<out)
		{
			pwmOut = 25;
		}else
		{
			if (0.>out)
			{
				pwmOut = 0;
			}
			else
			{
				pwmOut = out;
			}
		}

		if(xSemaphoreTake(errShortcutHandle, 0) == pdTRUE)
		{
			HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_RESET);
			pwmOut = 0;
			vTaskSuspend(pwmTaskHandle);
			vTaskSuspend(btnManagerHandle);
			vTaskSuspend(menuTaskHandle);
			vTaskSuspend(tempReadHandle);
//			taskENTER_CRITICAL();
//			lcdSetUserChar(4, (uint8_t *)rus_I);
//			HAL_Delay(30);
//			lcdPrintShortcutErrorE795();
//			HAL_Delay(100);
//			lcdPrintError();
//			lcdClear();
			HAL_Delay(30);
//			taskEXIT_CRITICAL();
			lcdSetXY(0, 0);
			lcdOut("E795_            ");
			HAL_Delay(30);
			lcdSetUserChar(7, (uint8_t *)rus_myagk);
			lcdSetUserChar(4, (uint8_t *)rus_I);
			lcdSetUserChar(7, (uint8_t *)rus_myagk);
			lcdSetUserChar(6, (uint8_t *)rus_P);
			lcdSetUserChar(7, (uint8_t *)rus_myagk);


			lcdSetXY(0, LCD_MAT_STRING);
			lcdOut("HE"); lcdSend(4, DATA); lcdOut("C");
			lcdSend(6, DATA); lcdOut("PABHOCT"); lcdSend(7, DATA);
			lcdOut("   ");

			for(;;)
			{
				HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
				HAL_Delay(SHORTCUT_ERR_BEEP);
				HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);
				HAL_Delay(400);
//				xSemaphoreGive(xLcdMutexHandle);

//				if(xSemaphoreTake(xBeepMutexHandle, tPERIOD ) == pdTRUE)
//				{
//					beep(SHORTCUT_ERR_BEEP, 300);
//
//				}
			}
		}else
		{
			if(tempValue[0] >= HIGHEST_TEMP)
			{
				HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_RESET);
				pwmOut = 0;
				//при превышении порога температуры сбрасываем интегральную ошибку
				pidIntErr = 0;
				if(inMenu==0)
				{
//					lcdPrintHightempError();
//					lcdPrintError45();
//					lcdPrintError();
//					xSemaphoreGive(xLcdMutexHandle);
					lcdPrintMatText();
					lcdPrintTemp(LCD_MAT_STRING, t1_old, tempConnected[0]);
					lcdPrintPatientText();
					lcdPrintTemp(LCD_PATIENT_STRING, t2_old, tempConnected[1]);
				}

				if(xSemaphoreTake(xBeepMutexHandle, tPERIOD ) == pdTRUE)
				{
					beep(HIGHTEMP_ERR_BEEP, HIGHTEMP_ERR_BEEP);
				}
			}else

			{
				if(xSemaphoreTake(errWireBreakHandle, 0) == pdTRUE)
				{
					//при обрыве сбрасываем интегральную ошибку
					pidIntErr = 0;
					if(inMenu==0)
					{
//						lcdPrintWirebreakError();
						lcdPrintError45();
						lcdPrintError();
//						xSemaphoreGive(xLcdMutexHandle);
					}

					if(xSemaphoreTake(xBeepMutexHandle, tPERIOD ) == pdTRUE)
					{
						beep(WIREBREAK_ERR_BEEP, WIREBREAK_ERR_BEEP);
					}
				}else
				{
					if(tempConnected[0] != 1){
						HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_RESET);
						pwmOut = 0;
						//при ошибке датчика сбрасываем интегральную ошибку
						pidIntErr = 0;
						if(inMenu==0)
						{
							lcdPrintError();
							lcdPrintError45();
						}
						if(xSemaphoreTake(xBeepMutexHandle, tPERIOD ) == pdTRUE)
						{
							beep(DS_ERR_BEEP, DS_ERR_BEEP);
						}
					}else
					{
						if(tempConnected[1] != 1)
						{
//							lcdPrintError45();
//							lcdPrintError();
//							if(xSemaphoreTake(xBeepMutexHandle, tPERIOD ) == pdTRUE)
//							{
//								beep(DS_ERR_BEEP, DS_ERR_BEEP);
//
//							}
							lcdPrintPatientText();
							lcdPrintTemp(LCD_PATIENT_STRING, t2_old, tempConnected[1]);
						}else
						{
							if(inMenu==0)
							{
								lcdPrintPatientText();
								lcdPrintTemp(LCD_PATIENT_STRING, t2_old, tempConnected[1]);
							}


						}

						if(inMenu==0)
						{
							if(inTSetView==0) {
								lcdPrintMatText();
								lcdPrintTemp(LCD_MAT_STRING, t1_old, tempConnected[0]);
							}else
							{
								lcdPrintTSetZadano(tSet);
							}

				//			xSemaphoreGive(xLcdMutexHandle);
						}else
						{
//							lcdPrintMenu();
						}

					}
				}
			}
		}

//		xSemaphoreGive(xLcdMutexHandle);
		if(++temp_dec>TEMP_DECREMENT)
		{
			t1_old = tempValue[0];
			t2_old = tempValue[1];
			temp_dec = 0;
		}

		osDelay(tPERIOD);
	}
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_startMenuTask */
/**
* @brief Function implementing the menuTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_startMenuTask */
void startMenuTask(void *argument)
{
  /* USER CODE BEGIN startMenuTask */
  float tNewSet;
  uint8_t k=0;
  /* Infinite loop */
  for(;;)
  {
	xSemaphoreTake(evMenuEnterHandle, portMAX_DELAY);
//	osTimerStart(settingsEnterHandle, SETTINGS_ENTER_DELAY_MS);
	osTimerStart(resetMenuHandle, RESET_MENU_DELAY_MS);
	lcdPrintMenu();
	inMenu = 1;
	tNewSet = tSet;
	//обнуление счетчиков кнопок
	for(uint8_t i=0; i<uxSemaphoreGetCount(btn1PressedHandle);i++){
		xSemaphoreTake(btn1PressedHandle, 0);
	}
	for(uint8_t i=0; i<uxSemaphoreGetCount(btn2PressedHandle);i++){
		xSemaphoreTake(btn2PressedHandle, 0);
	}
	while((xSemaphoreTake(evMenuEnterHandle, 0) != pdTRUE))
	{
		k++;
		taskENTER_CRITICAL();
		inMenu = 1;
		lcdPrintTSet(tNewSet);
		taskEXIT_CRITICAL();
		if(xSemaphoreTake(btn1PressedHandle, 0) == pdTRUE )
		{
			tNewSet += TEMP_STEP;
			if(tNewSet > MAX_TEMP) tNewSet = MAX_TEMP;
		    osTimerStart(resetMenuHandle, RESET_MENU_DELAY_MS);
		}
		if(xSemaphoreTake(btn2PressedHandle, 0) == pdTRUE )
		{
			tNewSet -= TEMP_STEP;
			if(tNewSet < MIN_TEMP) tNewSet = MIN_TEMP;
		    osTimerStart(resetMenuHandle, RESET_MENU_DELAY_MS);
		}
		osDelay(BTN_READ_DELAY_MS);
		if(k>5){
			lcdPrintMenu();
			k = 0;
		}
	}
	tSet = tNewSet;
	writeSettings();
	//
	osDelay(100);
  }
  /* USER CODE END startMenuTask */
}

/* USER CODE BEGIN Header_vBtnManager */
/**
* @brief Function implementing the btnManager thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_vBtnManager */
void vBtnManager(void *argument)
{
  /* USER CODE BEGIN vBtnManager */
  /* Infinite loop */
	uint32_t tickcount = xTaskGetTickCount();
	uint32_t btn_state=0; //1-btn1, 2-btn2, 3-both
	for(;;)
	{
		vTaskDelayUntil(&tickcount, BTN_READ_DELAY_MS);
		if(((BTNS_GPIO_Port->IDR & BTN1_Pin) != BTN1_Pin) && ((BTNS_GPIO_Port->IDR & BTN2_Pin) != BTN2_Pin))
		{
			if((btn_state != 3) && (!inMenu))
			{
				osTimerStart(menuEnterHandle, MENU_ENTER_DELAY_MS);
				osTimerStop(settingsEnterHandle);
			}
			btn_state = 3;
		}else
		{
			if(HAL_GPIO_ReadPin(BTN1_GPIO_Port, BTN1_Pin) == GPIO_PIN_RESET)
			{
				xSemaphoreGive(btn1PressedHandle);
				osTimerStart(settingsEnterHandle, RESET_TSET_DELAY_MS);
				if(inMenu==0)
				{
					inTSetView = 1;
				}
				if(xSemaphoreTake(xBeepMutexHandle, portMAX_DELAY ) == pdTRUE)
				{
					beep(BTN_PRESSED_BEEP, BTN_PRESSED_BEEP);
				}
			}
			if(HAL_GPIO_ReadPin(BTN2_GPIO_Port, BTN2_Pin) == GPIO_PIN_RESET)
			{
				xSemaphoreGive(btn2PressedHandle);
				osTimerStart(settingsEnterHandle, RESET_TSET_DELAY_MS);
				if(inMenu==0)
				{
					inTSetView = 1;
				}
				if(xSemaphoreTake(xBeepMutexHandle, portMAX_DELAY ) == pdTRUE)
				{
					beep(BTN_PRESSED_BEEP, BTN_PRESSED_BEEP);
//					osTimerStart(settingsEnterHandle, RESET_TSET_DELAY_MS);
				}
			}
			osTimerStop(menuEnterHandle);

			btn_state = 0;
		}

	}
  /* USER CODE END vBtnManager */
}

/* USER CODE BEGIN Header_tPwmTask */
/**
* @brief Function implementing the pwmTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_tPwmTask */
void tPwmTask(void *argument)
{
  /* USER CODE BEGIN tPwmTask */
	TickType_t xLastWakeTime;
	xLastWakeTime = xTaskGetTickCount();

	volatile uint32_t adc;
	const uint8_t convNumber=8;
	uint16_t adc_buffer[convNumber];

	HAL_ADCEx_Calibration_Start(&hadc1);

	HAL_ADC_Start_DMA(&hadc1, (uint32_t *) &adc_buffer, sizeof(adc_buffer));
//	HAL_ADC_Start_DMA(&hadc1, (uint32_t *) &adc, sizeof(adc));

  /* Infinite loop */
	for(;;)
	{
		vTaskDelayUntil(&xLastWakeTime, PWM_PERIOD);

		if(pwmOut>0)
		{
			for(uint8_t j=0;j<pwmOut;j++)
			{
				HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_SET);
//				osDelay(1);
	//			delay for conversions
				for(uint16_t i=0;i<128;i++)
					{
//						for(uint8_t n=0;n<250;n++);
						adc = 0;
						for(uint8_t j=0; j<convNumber;j++) adc += adc_buffer[j];
//						adc = adc >> 3;
						if(adc > CURRENT_MAX_LIMIT)
						{
						//			HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
							HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_RESET);
							pwmOut = 0;
							xSemaphoreGive(errShortcutHandle);
						}
					}

				if((pwmOut > 1) && (adc <= CURRENT_MIN_LIMIT))
				{
					xSemaphoreGive(errWireBreakHandle);
				}
				osDelay(1);
			}
		}else
		{
			HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_RESET);
		}
	}
  /* USER CODE END tPwmTask */
}

/* USER CODE BEGIN Header_task_tempRead */
/**
* @brief Function implementing the tempRead thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_task_tempRead */
void task_tempRead(void *argument)
{
  /* USER CODE BEGIN task_tempRead */
  TickType_t xLastWakeTime;
  xLastWakeTime = xTaskGetTickCount();
  uint32_t tempADC1, tempADC2;
  uint16_t t_old[2][8];

  HAL_ADCEx_Calibration_Start(&hadc2);
  /* Infinite loop */
  for(;;)
  {
	  HAL_ADCEx_InjectedStart(&hadc2);
	  HAL_ADCEx_InjectedPollForConversion(&hadc2, 100);
	  tempADC1 = HAL_ADCEx_InjectedGetValue(&hadc2, ADC_INJECTED_RANK_2);
	  tempADC2 = HAL_ADCEx_InjectedGetValue(&hadc2, ADC_INJECTED_RANK_3);
	  // подключен ли датчик
	  if (tempADC1 > 3800) tempConnected[0] = 0; else tempConnected[0] = 1;
	  if (tempADC2 > 3800) tempConnected[1] = 0; else tempConnected[1] = 1;
	  //преобразование температуры в градусы
	  t_old[0][7] = calc_temperature(tempADC1*64);
	  t_old[1][7] = calc_temperature(tempADC2*64);
	  tempADC1 = 0;
	  tempADC2 = 0;
	  for(uint8_t i=0; i<8; i++)
	  {
		  tempADC1 += t_old[0][i];
		  tempADC2 += t_old[1][i];
	  }
	  tempValue[0] = (tempADC1>>3)*.1 + dsCalibrate[0];
	  tempValue[1] = (tempADC2>>3)*.1 + dsCalibrate[1];
	  for(uint8_t i=0; i<7; i++)
	  {
		  t_old[0][i] = t_old[0][i+1];
		  t_old[1][i] = t_old[1][i+1];
	  }

	  HAL_ADCEx_InjectedStop(&hadc2);

      vTaskDelayUntil(&xLastWakeTime, TEMP_UPDATE_INTERVAL_MS);
  }
  /* USER CODE END task_tempRead */
}

/* tMenuEnter function */
void tMenuEnter(void *argument)
{
  /* USER CODE BEGIN tMenuEnter */
//	if(xSemaphoreTake(xLcdMutexHandle, tPERIOD ) == pdTRUE)
	{
//		lcdClear();
		inTSetView = 0;

		vTaskSuspend(pwmTaskHandle);
		HAL_GPIO_WritePin(MAT_OUT_GPIO_Port, MAT_OUT_Pin, GPIO_PIN_RESET);
		lcdPrintMenu();
		//обнуление счетчиков кнопок
		for(uint8_t i=0; i<uxSemaphoreGetCount(btn1PressedHandle);i++){
			xSemaphoreTake(btn1PressedHandle, 0);
		}
		for(uint8_t i=0; i<uxSemaphoreGetCount(btn2PressedHandle);i++){
			xSemaphoreTake(btn2PressedHandle, 0);
		}
		xSemaphoreGive(evMenuEnterHandle);

		if(xSemaphoreTake(xBeepMutexHandle, portMAX_DELAY ) == pdTRUE)
		{
			beep(MENU_ENTER_BEEP, 1);
		}
		osDelay(30);
	}
  /* USER CODE END tMenuEnter */
}

/* tSettingsEnter function */
void tSettingsEnter(void *argument)
{
  /* USER CODE BEGIN tSettingsEnter */
//  xSemaphoreGive(evSettingsEnterHandle);
	// выход из режима просмотра уставки
	inTSetView = 0;
  /* USER CODE END tSettingsEnter */
}

/* tResetMenu function */
void tResetMenu(void *argument)
{
  /* USER CODE BEGIN tResetMenu */
	xSemaphoreGive(evMenuEnterHandle);
	inMenu = 0;
	inTSetView = 0;
	vTaskResume(pwmTaskHandle);
//	xSemaphoreGive(xLcdMutexHandle);
	if(xSemaphoreTake(xBeepMutexHandle, portMAX_DELAY ) == pdTRUE)
	{
		beep(MENU_ENTER_BEEP*2, 1);
	}
  /* USER CODE END tResetMenu */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void manualResetMenu(void)
{
	inMenu = 0;
	inTSetView = 0;
//	vTaskResume(pwmTaskHandle);
}

void beep(uint32_t beep_time, uint32_t pause_time)
{
//	BUZZER_GPIO_Port->BSRR |= BUZZER_Pin;
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	osDelay(beep_time);
//	BUZZER_GPIO_Port->BRR |= BUZZER_Pin;
	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);
	osDelay(pause_time);
	xSemaphoreGive(xBeepMutexHandle);
}

/* USER CODE END Application */

