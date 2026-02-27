/*
 * SDLOG_Sleep.c
 *
 *  Created on: Apr 13, 2024
 *      Author: pcbde
 */

#include "SDLOG_Sleep.h"
#include "SDLog_Uart.h"
#include "SDLOG_GPIO.h"
#include "tim.h"

void SystemClock_Config1(void);

SDLOG_Sleep_t* SDLOG_SLEEP_Create(void) {
	*(uint32_t*)SDLOG_A_Fcount = 1401;
	LOG_INIT(__func__, RUN);
	SDLOG_Sleep_t *slp = (SDLOG_Sleep_t*) malloc(sizeof(SDLOG_Sleep_t));
	LOG_INIT(__func__, OK);
	return slp;
}
SDLOG_STATUS_t SDLOG_SLEEP_Init(SDLOG_Sleep_t *sleep) {
	*(uint32_t*)SDLOG_A_Fcount = 1402;
	LOG_INIT(__func__, RUN);
	int i;
	for (i = 0; i < 4; i++) {
		sd_data->ACQ_Period_Int[i] = atol((char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_ACQ_Field, SDLOG_A_ACQ_Field_Count, SDLOG_A_ACQ_Field_Index, 0, i + 8)));
		if (sd_data->ACQ_Period_Int[i] == 0) {
			sd_data->ACQ_Period_Int[i] = 0xFFFFFFFF;
		}
		sleep->interval[i] = sleep->send->mem->data->ACQ_Period_Int[i];
	}
	sleep->usb_counter = 60;
	LOG_INIT(__func__, OK);
	HAL_Delay(100);
	return OK;
}
SDLOG_STATUS_t SDLOG_SLEEP_DeInit(SDLOG_Sleep_t *sleep) {
	*(uint32_t*)SDLOG_A_Fcount = 1403;
	LOG_INIT(__func__, RUN);
	free(sleep);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SLEEP_Delete(SDLOG_Sleep_t *sleep) {
  UNUSED(sleep);
	*(uint32_t*)SDLOG_A_Fcount = 1404;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}

SDLOG_STATUS_t SDLOG_SLEEP_Sleep(SDLOG_Sleep_t *sleep) {
	*(uint32_t*)SDLOG_A_Fcount = 1405;
	LOG_INIT(__func__, RUN);
	if (sleep->wake[0] == 0 && sleep->wake[1] == 0 && sleep->wake[2] == 0 && sleep->wake[3] == 0) {
		while (sleep->wake[0] == 0 && sleep->wake[1] == 0 && sleep->wake[2] == 0 && sleep->wake[3] == 0) {
      __NOP();
			if(usbDebug == 0){
		    SDLOG_UART_Pause(sd_uart[0]);
		    SDLOG_UART_Pause(sd_uart[1]);
		    SDLOG_UART_Pause(sd_uart[2]);
		    HAL_SuspendTick();
				HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);
			  HAL_ResumeTick();
			  SystemClock_Config1();
		    SDLOG_UART_Resume(sd_uart[0]);
		    SDLOG_UART_Resume(sd_uart[1]);
		    SDLOG_UART_Resume(sd_uart[2]);
			}
			sleep->usb_counter++;
			if (sleep->usb_counter >= (int)(60/secondsIncrement)) {
				sleep->usb_counter = 0;
				if (usbDebug == 0) {
					MX_USB_DEVICE_Init();
				}
				else{
					usbDebugFailSafe ++;
					if(usbDebugFailSafe > 50){
						usbDebug = 0;
						usbDebugFailSafe = 0;
					}
				}
				if(usbFirst == 1){
					usbFirst = 0;
					HAL_Delay(2000);
				}
				mySeconds = seconds;
				if (usb_device_check_plug_state() == USB_CABLE_PLUGGED && usbDebug == 0) {
					SDLOG_GPIO_Init(sd_gpio);
					sleep->wake[0] = 1;
					sleep->wake[1] = 1;
					sleep->wake[2] = 0;
					sleep->wake[3] = 0;
					mySeconds = seconds - secondsIncrement;
					timeout = atol((char*) flash_read(SDLOG_A_Setting_Timeout));
          __HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,180);
          HAL_Delay(1000);
          __HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,0);
					CDC_Transmit_FS(logData, strlen((char*)logData));
					while (1) {
						HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_RESET);
						HAL_Delay(100);
						HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
						HAL_Delay(900);
						if(timeout == 0){
							timeout = 300;
						}
						if ((seconds - mySeconds) > timeout) {
							HAL_Delay(1000);
							if ((seconds - mySeconds) > timeout) {
								   break;
							}
						}
					}
				}
				if (usbDebug == 0) {
					USBD_DeInit(&hUsbDeviceFS);
				}
			}
		}
	}
	SDLOG_SLEEP_Init(sleep);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SLEEP_Set_Send(SDLOG_Sleep_t *sleep, SDLOG_SEND_t *send) {
	*(uint32_t*)SDLOG_A_Fcount = 1406;
	LOG_INIT(__func__, RUN);
	sleep->send = send;
	LOG_INIT(__func__, OK);
	return OK;
}

void SystemClock_Config1(void) {
	*(uint32_t*)SDLOG_A_Fcount = 1407;
	LOG_INIT(__func__, RUN);
	RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

	/** Configure the main internal regulator output voltage
	 */
	if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK) {
		Error_Handler();
	}
	/** Configure LSE Drive Capability
	 */
	HAL_PWR_EnableBkUpAccess();
	__HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);
	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_LSE | RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.LSEState = RCC_LSE_ON;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLM = 1;
	RCC_OscInitStruct.PLL.PLLN = 20;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}
	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK) {
		Error_Handler();
	}
	LOG_INIT(__func__, OK);
}
