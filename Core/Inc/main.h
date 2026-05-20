/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
#include "FreeRTOS.h"
#include "task.h"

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

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define led0_Pin GPIO_PIN_0
#define led0_GPIO_Port GPIOA
#define led1_Pin GPIO_PIN_1
#define led1_GPIO_Port GPIOA
#define voice_uart2_Tx_Pin GPIO_PIN_2
#define voice_uart2_Tx_GPIO_Port GPIOA
#define voice_uart2_Rx_Pin GPIO_PIN_3
#define voice_uart2_Rx_GPIO_Port GPIOA
#define GPS_uart3_Tx_Pin GPIO_PIN_10
#define GPS_uart3_Tx_GPIO_Port GPIOB
#define GPS_uart3_Rx_Pin GPIO_PIN_11
#define GPS_uart3_Rx_GPIO_Port GPIOB
#define KEY1_Pin GPIO_PIN_12
#define KEY1_GPIO_Port GPIOA
#define KEY0_Pin GPIO_PIN_15
#define KEY0_GPIO_Port GPIOA
#define trig_Pin GPIO_PIN_8
#define trig_GPIO_Port GPIOB
#define echo_Pin GPIO_PIN_9
#define echo_GPIO_Port GPIOB
#define RS485_DE_Pin GPIO_PIN_4
#define RS485_DE_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
