/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l4xx_hal.h"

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

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define WAKE0_Pin GPIO_PIN_2
#define WAKE0_GPIO_Port GPIOE
#define PPS1_Pin GPIO_PIN_3
#define PPS1_GPIO_Port GPIOE
#define WAKE1_Pin GPIO_PIN_4
#define WAKE1_GPIO_Port GPIOE
#define ADC_IN0_Pin GPIO_PIN_0
#define ADC_IN0_GPIO_Port GPIOC
#define ADC_OUT0_Pin GPIO_PIN_1
#define ADC_OUT0_GPIO_Port GPIOC
#define ADC_IN1_Pin GPIO_PIN_2
#define ADC_IN1_GPIO_Port GPIOC
#define ADC_OUT1_Pin GPIO_PIN_3
#define ADC_OUT1_GPIO_Port GPIOC
#define REF_EN_Pin GPIO_PIN_0
#define REF_EN_GPIO_Port GPIOA
#define LORA0_D__Pin GPIO_PIN_2
#define LORA0_D__GPIO_Port GPIOA
#define W1_DIS__Pin GPIO_PIN_4
#define W1_DIS__GPIO_Port GPIOA
#define PERST1__Pin GPIO_PIN_5
#define PERST1__GPIO_Port GPIOA
#define BATMON_Pin GPIO_PIN_0
#define BATMON_GPIO_Port GPIOB
#define BLUE_Pin GPIO_PIN_8
#define BLUE_GPIO_Port GPIOE
#define W0_DIS_Pin GPIO_PIN_9
#define W0_DIS_GPIO_Port GPIOE
#define GREEN_Pin GPIO_PIN_10
#define GREEN_GPIO_Port GPIOE
#define RED_Pin GPIO_PIN_11
#define RED_GPIO_Port GPIOE
#define STATUS0_Pin GPIO_PIN_8
#define STATUS0_GPIO_Port GPIOD
#define LED_WAN_Pin GPIO_PIN_9
#define LED_WAN_GPIO_Port GPIOD
#define LED_WAN_EXTI_IRQn EXTI9_5_IRQn
#define ONSOL_Pin GPIO_PIN_13
#define ONSOL_GPIO_Port GPIOD
#define SD_DET_Pin GPIO_PIN_14
#define SD_DET_GPIO_Port GPIOD
#define ONSENSOR_Pin GPIO_PIN_15
#define ONSENSOR_GPIO_Port GPIOD
#define ON33V_Pin GPIO_PIN_6
#define ON33V_GPIO_Port GPIOC
#define EN33V_Pin GPIO_PIN_7
#define EN33V_GPIO_Port GPIOC
#define MISO_Pin GPIO_PIN_8
#define MISO_GPIO_Port GPIOC
#define PERST0_Pin GPIO_PIN_15
#define PERST0_GPIO_Port GPIOA
#define CS_Pin GPIO_PIN_11
#define CS_GPIO_Port GPIOC
#define CLK_Pin GPIO_PIN_12
#define CLK_GPIO_Port GPIOC
#define MOSI_Pin GPIO_PIN_2
#define MOSI_GPIO_Port GPIOD
#define STDBY_Pin GPIO_PIN_6
#define STDBY_GPIO_Port GPIOD
#define CHRG_Pin GPIO_PIN_7
#define CHRG_GPIO_Port GPIOD
#define BUT_Pin GPIO_PIN_5
#define BUT_GPIO_Port GPIOB
#define BUT_EXTI_IRQn EXTI9_5_IRQn

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
