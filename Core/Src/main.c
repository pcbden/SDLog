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
#include "comp.h"
#include "crc.h"
#include "dac.h"
#include "i2c.h"
#include "rtc.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <sys/stat.h>
#include "SDLog_Types.h"
#include "SDLOG_SD.h"
#include "SDLog_Uart.h"
#include "SDLOG_IO.h"
#include "SDLOG_Flash.h"
#include "SDLOG_GPIO.h"
#include "SDLOG_MODBUS.h"
#include "SDLOG_Sensor.h"
#include "SDLOG_MODULE.h"
#include "SDLOG_SRAM.h"
#include "SDLOG_Memory.h"
#include "SDLOG_Clock.h"
#include "SDLOG_Data.h"
#include "SDLOG_SEND.h"
#include "SDLOG_Sleep.h"
#include "SDLOG_CMD.h"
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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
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
	//after MX generate
	//1) Delete MX_USB_DEVICE_Init();
	//2) Delete HAL_RTC_SetDate and HAL_RTC_SetTime() in MX_RTC_Init();
	sprintf((char*) firmware, "Debug 11");
	sprintf((char*) buildDate, "%s", __DATE__);
	sprintf((char*) buildTime, "%s", __TIME__);
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  seconds = 0;
  secondsIncrement = 1;
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
	if (strstr((char*) flash_read(SDLOG_A_DFU), "DFUStart") != NULL) {
		*(uint32_t*) SDLOG_A_DFU = 0xFFFFFFFF;
		JumpToBootloader();
	}
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_COMP1_Init();
  MX_CRC_Init();
  MX_DAC1_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_RTC_Init();
  MX_SPI1_Init();
  MX_SPI2_Init();
  MX_TIM1_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
	HAL_Delay(100);
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 180);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	HAL_Delay(100);
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
	HAL_Delay(4000);

	HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
	HAL_COMP_Start(&hcomp1);

	sd_uart[0] = SDLOG_UART_Create(1); //BLE
	SDLOG_UART_Init(sd_uart[0]);

	sd_uart[1] = SDLOG_UART_Create(2); //Modem
	SDLOG_UART_Init(sd_uart[1]);

	sd_uart[2] = SDLOG_UART_Create(3); //Sensor
	SDLOG_UART_Init(sd_uart[2]);

	sd_flash = SDLOG_FLASH_Create();
	SDLOG_FLASH_Init(sd_flash);

	sd_sd = SDLOG_SD_Create();

	sd_gpio = SDLOG_GPIO_Create();
	SDLOG_GPIO_Init(sd_gpio);

	sd_sram = SDLOG_SRAM_Create();
	SDLOG_SRAM_Init(sd_sram);

	sd_time = SDLOG_Time_Create();
	SDLOG_Time_Init(sd_time);
	SDLOG_Time_Set_RTC(sd_time, &hrtc);

	sd_time->data = resetDate;
	SDLOG_Get_Date(sd_time);
	sd_time->data = resetTime;
	SDLOG_Get_Time(sd_time);

	sd_io = SDLOG_RW_Create();
	SDLOG_RW_SET_FLASH(sd_io, sd_flash);
	SDLOG_RW_SET_SD(sd_io, sd_sd);
	SDLOG_RW_SET_GPIO(sd_io, sd_gpio);
	SDLOG_RW_SET_SRAM(sd_io, sd_sram);
	SDLOG_RW_SET_Time(sd_io, sd_time);
	SDLOG_RW_Init(sd_io);

	sd_data = SDLOG_Data_Create();
	SDLOG_Data_Init(sd_data);
	SDLOG_Data_Set_IO(sd_data, sd_io);

	sd_mem = SDLOG_MEMORY_Create();
	SDLOG_MEMORY_SET_IO(sd_mem, sd_io);
	SDLOG_MEMORY_SET_Data(sd_mem, sd_data);
	SDLOG_MEMORY_Init(sd_mem);

	sd_send = SDLOG_SEND_Create();
	SDLOG_SEND_Set_MEM(sd_send, sd_mem);
	SDLOG_SEND_Init(sd_send);

	sd_sleep = SDLOG_SLEEP_Create();
	SDLOG_SLEEP_Set_Send(sd_sleep, sd_send);
	SDLOG_SLEEP_Init(sd_sleep);
	int i;
	for (i = 0; i < 400; i++) {
		if (i < 2) {
			sd_module[i] = SDLOG_MODULE_Create(i);
			SDLOG_MODULE_Init(sd_module[i]);
			SDLOG_MODULE_IO_Set(sd_module[i], sd_io);
			SDLOG_MODULE_Off(sd_module[i]);
		}
		if (i < 4) {
			sd_sleep->wake[i] = 0;
		}
		if (i < 16) {
			sd_sensor[i] = SDLOG_SENSOR_Create(i);
			SDLOG_SENSOR_Init(sd_sensor[i]);
			SDLOG_SENSOR_IO_Set(sd_sensor[i], sd_io);
		}
		if (i < 128) {
			sd_modbus[i] = SDLOG_MODBUS_Create(i);
			SDLOG_MODBUS_Init(sd_modbus[i]);
			SDLOG_MODBUS_SET_CRC(sd_modbus[i], &hcrc);
			SDLOG_MODBUS_SET_Uart(sd_modbus[i], sd_uart[2]);
			SDLOG_MODBUS_SET_IO(sd_modbus[i], sd_io);
		}
		sd_cmd[i] = SDLOG_CMD_Create(i);
		SDLOG_CMD_Init(sd_cmd[i]);
		SDLOG_CMD_Set_MEM(sd_cmd[i], sd_mem);
		SDLOG_CMD_Set_UART(sd_cmd[i], sd_uart[1]);
	}
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	int sys = 0;
	mySeconds = 0;
	usbDebugFailSafe = 0;
	usbFirst = 1;

	SDLOG_GPIO_DeInit(sd_gpio);
	SDLOG_SLEEP_Sleep(sd_sleep);
	SDLOG_GPIO_Init(sd_gpio);
	SDLOG_CMD_START(sd_cmd[4]); //Entry Init1
	SDLOG_CMD_START(sd_cmd[5]); //Entry Init2
	SDLOG_CMD_START(sd_cmd[6]); //Entry Init3

	//To do check usb wake (done)
	//add fail safe to usbdebug (done)
	//button fix (next time?)
	//sd card (done)

	//usb second time error (OK)
	//first time send error (false to do)
	//first sleep current high(done)
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		for (sys = 0; sys < 4; sys++) {
			if (sd_sleep->wake[sys] == 1) {
				sd_sleep->wake[sys] = 0;
				SDLOG_CMD_START(sd_cmd[sys]);
			}
		}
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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 20;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc) {
  UNUSED(hrtc);
	int i;
	for (i = 0; i < 4; i++) {
		if ((seconds >= sd_sleep->interval[i]) && (seconds%sd_sleep->interval[i] == 0)) {
			if (sd_sleep->interval[i] > 0) {
				sd_sleep->wake[i] = 1;
			}
		}
	}
	seconds += secondsIncrement;
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin == LED_WAN_Pin) {
		if (HAL_GPIO_ReadPin(LED_WAN_GPIO_Port, LED_WAN_Pin) == GPIO_PIN_SET) {
			//HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, green[4]);
			//HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, red[4]);
			//HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, blue[4]);
		} else {
			//HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
			//HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, GPIO_PIN_SET);
			//HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, GPIO_PIN_SET);
		}
	}
	if (GPIO_Pin == BUT_Pin) {
		SystemClock_Config();
		HAL_ResumeTick();
		SDLOG_UART_Resume(sd_uart[0]);
		SDLOG_UART_Resume(sd_uart[1]);
		SDLOG_UART_Resume(sd_uart[2]);
		int i;
		for (i = 0; i < 10; i++) {
			if (HAL_GPIO_ReadPin(BUT_GPIO_Port, BUT_Pin) == GPIO_PIN_SET) {
				__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 180);
				HAL_Delay(200);
				__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
				HAL_Delay(200);
			} else {
				break;
			}
		}
		if (i == 10) {
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 180);
			HAL_Delay(800);
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
			if (usbDebug == 0) {
				MX_USB_DEVICE_Init();
			}
			mySeconds = seconds;
			if (usb_device_check_plug_state() == USB_CABLE_PLUGGED && usbDebug == 0) {
				SDLOG_GPIO_Init(sd_gpio);
				sd_sleep->wake[0] = 1;
				sd_sleep->wake[1] = 1;
				sd_sleep->wake[2] = 1;
				sd_sleep->wake[3] = 1;
				while (1) {
					HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_RESET);
					HAL_Delay(100);
					HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
					HAL_Delay(900);
					if ((seconds - mySeconds) > timeout) {
						HAL_Delay(1000);
						if ((seconds - mySeconds) > timeout) {
							break;
						}
					}
				}
			}
			if (usbDebug == 0) {
				USBD_Stop(&hUsbDeviceFS);
				USBD_DeInit(&hUsbDeviceFS);
			}
		}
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
