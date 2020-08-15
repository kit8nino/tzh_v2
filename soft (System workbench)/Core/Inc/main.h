/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void uLongToStr (unsigned long Value, char * String);
void floatToStr(float Value, char * String, uint8_t Accuracy);
void lcdPrintMainText(float tSetup);
void lcdPrintTemp(float ds1, float ds2);
void lcdPrintDsError(uint8_t dsNum);
void lcdPrintMenu(void);
void lcdPrintTSet(float tSetup);
void lcdPrintPoweroff(void);
void lcdPrintShortcutError(void);
void lcdPrintHightempError(void);
void lcdPrintWirebreakError(void);
void lcdPrintShortcutError(void);
uint8_t StringLen(char * String);
uint32_t MOD(int32_t Value);
uint32_t readFlash(uint32_t address);
uint8_t readSettings(void);
void writeSettings();
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LCD_D7_Pin GPIO_PIN_4
#define LCD_D7_GPIO_Port GPIOA
#define LCD_D6_Pin GPIO_PIN_5
#define LCD_D6_GPIO_Port GPIOA
#define LCD_D5_Pin GPIO_PIN_6
#define LCD_D5_GPIO_Port GPIOA
#define LCD_D4_Pin GPIO_PIN_7
#define LCD_D4_GPIO_Port GPIOA
#define LCD_EN_Pin GPIO_PIN_0
#define LCD_EN_GPIO_Port GPIOB
#define SHCUT_IN_Pin GPIO_PIN_1
#define SHCUT_IN_GPIO_Port GPIOB
#define LCD_RS_Pin GPIO_PIN_2
#define LCD_RS_GPIO_Port GPIOB
#define TEMP_Pin GPIO_PIN_10
#define TEMP_GPIO_Port GPIOB
#define CONTRAST_Pin GPIO_PIN_11
#define CONTRAST_GPIO_Port GPIOB
#define MAT_OUT_Pin GPIO_PIN_15
#define MAT_OUT_GPIO_Port GPIOB
#define BTN2_Pin GPIO_PIN_5
#define BTN2_GPIO_Port GPIOB
#define BTN2_EXTI_IRQn EXTI9_5_IRQn
#define BTN1_Pin GPIO_PIN_6
#define BTN1_GPIO_Port GPIOB
#define BTN1_EXTI_IRQn EXTI9_5_IRQn
#define BUZZER_Pin GPIO_PIN_7
#define BUZZER_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */
// Определяем параметры PID
//#define consKp  570
//#define consKi  2.7*30 *10
//#define consKd  100/30 /10

#define consKp  10
#define consKi  0.001
#define consKd  0.01

#define PWM_PERIOD 25

#define tPERIOD 1000

#define TEMP_STEP .1
#define MIN_TEMP	25.
#define MAX_TEMP	40.
#define HIGHEST_TEMP 42.

#define BTNS_GPIO_Port GPIOB
#define BTN_READ_DELAY_MS 100
#define BTN_DEBOUNCE_DELAY_MS 50
#define MENU_ENTER_DELAY_MS 700
#define MENU_ENTER_BEEP 300
#define RESET_MENU_DELAY_MS 6500
#define CURRENT_MAX_LIMIT 107 	//66 - 5.3A, 107, 0.5Ohm = 187, 162 - 11A
#define CURRENT_MIN_LIMIT 2 	//2, 38
#define SHORTCUT_ERR_BEEP 900
#define WIREBREAK_ERR_BEEP 250
#define HIGHTEMP_ERR_BEEP 600
#define DS_ERR_BEEP	100

#define CONTRAST_PWM_PERIOD 127
#define CONTRAST_PWM_PULSE 0

#define SETTINGS_ENTER_DELAY_MS 14000
#define SETTINGS_PAGE 0x0800F7C2
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
