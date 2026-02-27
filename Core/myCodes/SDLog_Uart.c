/*
 * SDLog_Uart.c
 *
 *  Created on: Feb 19, 2024
 *      Author: pcbde
 */

#include "SDLog_Uart.h"
#include "SDLOG_IO.h"

/**
  * @brief Create SDLOG_Uart
  * @param uart number on the board
  * @retval Pointer for created SDLOG_Uart
  */
SDLOG_UART_t* SDLOG_UART_Create(int port){
	*(uint32_t*)SDLOG_A_Fcount = 1701;
	LOG_INIT(__func__, RUN);
	SDLOG_UART_t *uart = (SDLOG_UART_t*)malloc(sizeof(SDLOG_UART_t));
	if(port == 1){
		uart->uart = &huart1;
	}
	else if(port == 2){
		uart->uart = &huart2;
	}
	else if(port == 3){
		uart->uart = &huart3;
	}
	return uart;
	LOG_INIT(__func__, OK);
}


/**
  * @brief Delete SDLOG_Uart
  * @param Pointer to SDLOG_Uart to be deleted
  * @retval SDLOG Status
  */
SDLOG_STATUS_t SDLOG_UART_Delete(SDLOG_UART_t *sd_uart){
	*(uint32_t*)SDLOG_A_Fcount = 1702;
	LOG_INIT(__func__, RUN);
	free(sd_uart);
	LOG_INIT(__func__, OK);
	return OK;
}


/**
  * @brief Initialize the SDLOG_Uart and clear all flags, clear buffer, reset counters and variables
  * @param Pointer to SDLOG_Uart to be Initialized
  * @retval SDLOG Status
  */
SDLOG_STATUS_t SDLOG_UART_Init(SDLOG_UART_t *sd_uart){
	*(uint32_t*)SDLOG_A_Fcount = 1703;
	LOG_INIT(__func__, RUN);
	if(sd_uart != 0){
#ifdef UART_CHANGE_SETTINGS
		if(sd_uart->uart->Instance == USART1){

			sd_uart->uart->Instance = USART1;
			sd_uart->uart->Init.BaudRate = 9600;
			sd_uart->uart->Init.WordLength = UART_WORDLENGTH_8B;
			sd_uart->uart->Init.StopBits = UART_STOPBITS_1;
			sd_uart->uart->Init.Parity = UART_PARITY_NONE;
			sd_uart->uart->Init.Mode = UART_MODE_TX_RX;
			sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
			sd_uart->uart->Init.OverSampling = UART_OVERSAMPLING_16;
			sd_uart->uart->Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
			sd_uart->uart->AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_SWAP_INIT;
			sd_uart->uart->AdvancedInit.Swap = UART_ADVFEATURE_SWAP_DISABLE;

			if(atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*0))) > 1223 && atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*0))) < 5000000){
				sd_uart->uart->Init.BaudRate = atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*0)));
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*1)))){
				case 7:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_7B;
					break;
				case 8:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_8B;
					break;
				case 9:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_9B;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*2)))){
				case 1:
					sd_uart->uart->Init.Parity = UART_PARITY_NONE;
					break;
				case 2:
					sd_uart->uart->Init.Parity = UART_PARITY_EVEN;
					break;
				case 3:
					sd_uart->uart->Init.Parity = UART_PARITY_ODD;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*3)))){
				case 1:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_1;
					break;
				case 2:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_2;
					break;
				case 3:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_0_5;
					break;
				case 4:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_1_5;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*4)))){
				case 1:
					sd_uart->uart->Init.Mode = UART_MODE_TX_RX;
					break;
				case 2:
					sd_uart->uart->Init.Mode = UART_MODE_TX;
					break;
				case 3:
					sd_uart->uart->Init.Mode = UART_MODE_RX;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*5)))){
				case 1:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
					break;
				case 2:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_CTS;
					break;
				case 3:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_RTS;
					break;
				case 4:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_RTS_CTS;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*6)))){
				case 1:
					sd_uart->uart->AdvancedInit.Swap = UART_ADVFEATURE_SWAP_DISABLE;
					break;
				case 2:
					sd_uart->uart->AdvancedInit.Swap= UART_ADVFEATURE_SWAP_ENABLE;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*7)))){
				case 1:
					HAL_UART_Init(sd_uart->uart);
					break;
				case 2:
					HAL_RS485Ex_Init(&huart3, UART_DE_POLARITY_HIGH, atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*8))), atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0) + (0x10*9))));
					break;
			}
		}
		if(sd_uart->uart->Instance == USART2){

			sd_uart->uart->Instance = USART2;
			sd_uart->uart->Init.BaudRate = 9600;
			sd_uart->uart->Init.WordLength = UART_WORDLENGTH_8B;
			sd_uart->uart->Init.StopBits = UART_STOPBITS_1;
			sd_uart->uart->Init.Parity = UART_PARITY_NONE;
			sd_uart->uart->Init.Mode = UART_MODE_TX_RX;
			sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
			sd_uart->uart->Init.OverSampling = UART_OVERSAMPLING_16;
			sd_uart->uart->Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
			sd_uart->uart->AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_SWAP_INIT;
			sd_uart->uart->AdvancedInit.Swap = UART_ADVFEATURE_SWAP_DISABLE;

			if(atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*0))) > 1223 && atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*0))) < 5000000){
				sd_uart->uart->Init.BaudRate = atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*0)));
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*1)))){
				case 7:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_7B;
					break;
				case 8:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_8B;
					break;
				case 9:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_9B;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*2)))){
				case 1:
					sd_uart->uart->Init.Parity = UART_PARITY_NONE;
					break;
				case 2:
					sd_uart->uart->Init.Parity = UART_PARITY_EVEN;
					break;
				case 3:
					sd_uart->uart->Init.Parity = UART_PARITY_ODD;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*3)))){
				case 1:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_1;
					break;
				case 2:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_2;
					break;
				case 3:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_0_5;
					break;
				case 4:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_1_5;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*4)))){
				case 1:
					sd_uart->uart->Init.Mode = UART_MODE_TX_RX;
					break;
				case 2:
					sd_uart->uart->Init.Mode = UART_MODE_TX;
					break;
				case 3:
					sd_uart->uart->Init.Mode = UART_MODE_RX;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*5)))){
				case 1:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
					break;
				case 2:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_CTS;
					break;
				case 3:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_RTS;
					break;
				case 4:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_RTS_CTS;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*6)))){
				case 1:
					sd_uart->uart->AdvancedInit.Swap = UART_ADVFEATURE_SWAP_DISABLE;
					break;
				case 2:
					sd_uart->uart->AdvancedInit.Swap= UART_ADVFEATURE_SWAP_ENABLE;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*7)))){
				case 1:
					HAL_UART_Init(sd_uart->uart);
					break;
				case 2:
					HAL_RS485Ex_Init(&huart3, UART_DE_POLARITY_HIGH, atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*8))), atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x10) + (0x10*9))));
					break;
			}
		}
		if(sd_uart->uart->Instance == USART3){

			sd_uart->uart->Instance = USART3;
			sd_uart->uart->Init.BaudRate = 9600;
			sd_uart->uart->Init.WordLength = UART_WORDLENGTH_8B;
			sd_uart->uart->Init.StopBits = UART_STOPBITS_1;
			sd_uart->uart->Init.Parity = UART_PARITY_NONE;
			sd_uart->uart->Init.Mode = UART_MODE_TX_RX;
			sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
			sd_uart->uart->Init.OverSampling = UART_OVERSAMPLING_16;
			sd_uart->uart->Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
			sd_uart->uart->AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_SWAP_INIT;
			sd_uart->uart->AdvancedInit.Swap = UART_ADVFEATURE_SWAP_ENABLE;

			if(atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*0))) > 1223 && atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*0))) < 5000000){
				sd_uart->uart->Init.BaudRate = atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*0)));
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*1)))){
				case 7:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_7B;
					break;
				case 8:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_8B;
					break;
				case 9:
					sd_uart->uart->Init.WordLength = UART_WORDLENGTH_9B;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*2)))){
				case 1:
					sd_uart->uart->Init.Parity = UART_PARITY_NONE;
					break;
				case 2:
					sd_uart->uart->Init.Parity = UART_PARITY_EVEN;
					break;
				case 3:
					sd_uart->uart->Init.Parity = UART_PARITY_ODD;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*3)))){
				case 1:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_1;
					break;
				case 2:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_2;
					break;
				case 3:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_0_5;
					break;
				case 4:
					sd_uart->uart->Init.StopBits = UART_STOPBITS_1_5;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*4)))){
				case 1:
					sd_uart->uart->Init.Mode = UART_MODE_TX_RX;
					break;
				case 2:
					sd_uart->uart->Init.Mode = UART_MODE_TX;
					break;
				case 3:
					sd_uart->uart->Init.Mode = UART_MODE_RX;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index  * 0x20) + (0x10*5)))){
				case 1:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
					break;
				case 2:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_CTS;
					break;
				case 3:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_RTS;
					break;
				case 4:
					sd_uart->uart->Init.HwFlowCtl = UART_HWCONTROL_RTS_CTS;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*6)))){
				case 1:
					sd_uart->uart->AdvancedInit.Swap = UART_ADVFEATURE_SWAP_DISABLE;
					break;
				case 2:
					sd_uart->uart->AdvancedInit.Swap= UART_ADVFEATURE_SWAP_ENABLE;
					break;
			}
			switch (atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*7)))){
				case 1:
					HAL_UART_Init(sd_uart->uart);
					break;
				case 2:
					HAL_RS485Ex_Init(&huart3, UART_DE_POLARITY_HIGH, atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*8))), atol((char*)flash_read(SDLOG_A_Uart_Setting + (SDLOG_A_Uart_Setting_Index * 0x20) + (0x10*9))));
					break;
			}
		}

#endif
		sd_uart->DEBUG_linkBool = 0;
		int i;
		for(i=0;i<UART_BUFFER_SIZE;i++){
			sd_uart->Buffer[i] = 0;
		}
		sd_uart->DataChar = 0;
		sd_uart->CHAR_Counter = 0;
		sd_uart->ReceiveZeroBool = 0;
		sd_uart->settingUartBool = 0;
		sd_uart->TransmitCompleteBool = 1;
		sd_uart->MaxRecChar = UART_BUFFER_SIZE;
		if(SDLOG_UART_Resume(sd_uart) != OK){
			return EROR;
		}
		LOG_INIT(__func__, OK);
		return OK;
	}
	return EROR;
}

/**
  * @brief DeInitialize the SDLOG_Uart debug uart
  * @param Pointer to SDLOG_Uart to be DeInitialized
  * @retval SDLOG Status
  */
SDLOG_STATUS_t SDLOG_UART_DeInit(SDLOG_UART_t *sd_uart){
	*(uint32_t*)SDLOG_A_Fcount = 1704;
	LOG_INIT(__func__, RUN);
	HAL_UART_DeInit(sd_uart->uart);
	LOG_INIT(__func__, OK);
	return OK;
}



/**
  * @brief Selects debug uart
  * @param Pointer to SDLOG_Uart
  * @param Name of the uart
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_Select(SDLOG_UART_t* sd_debug,SDLOG_UART_t* sd_uart){
	*(uint32_t*)SDLOG_A_Fcount = 1705;
	LOG_INIT(__func__, RUN);
	if(sd_debug != NULL && sd_uart != NULL){
		sd_debug->uart->Instance = sd_uart->uart->Instance;
		LOG_INIT(__func__, EROR);
		return OK;
	}
	LOG_INIT(__func__, OK);
	return EROR;
}

/**
  * @brief Sets baud rate for debug uart
  * @param Pointer to SDLOG_Uart
  * @param Uart Baud rate
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_BaudRate(SDLOG_UART_t* sd_uart,const uint8_t *data){
	*(uint32_t*)SDLOG_A_Fcount = 1706;
	if(sd_uart != NULL){
		sd_uart->uart->Init.BaudRate = atol((char*)data);
		return EROR;
	}
	return OK;
}

/**
  * @brief Sets data bit length for debug uart
  * @param Pointer to SDLOG_Uart
  * @param Data bit length
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_Bits(SDLOG_UART_t* sd_uart,const uint8_t *data){
	*(uint32_t*)SDLOG_A_Fcount = 1707;
#ifdef UART_WORDLENGTH_7B
	if(strstr((char*)data,"7")!= NULL){
		sd_uart->uart->Init.WordLength = UART_WORDLENGTH_7B;
		return OK;
	}
#endif
#ifdef UART_WORDLENGTH_8B
	if(strstr((char*)data,"8")!= NULL){
		sd_uart->uart->Init.WordLength = UART_WORDLENGTH_8B;
		return OK;
	}
#endif
#ifdef UART_WORDLENGTH_9B
	if(strstr((char*)data,"9")!= NULL){
		sd_uart->uart->Init.WordLength = UART_WORDLENGTH_9B;
		return OK;
	}
#endif
	return EROR;
}

/**
  * @brief Sets parity for debug uart
  * @param Pointer to SDLOG_Uart
  * @param Parity
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_Parity(SDLOG_UART_t* sd_uart,const uint8_t *data){
	*(uint32_t*)SDLOG_A_Fcount = 1708;
	if (strstr((char*) data, "ODD") != NULL) {
		sd_uart->uart->Init.Parity = UART_PARITY_ODD;
		return OK;
	}
	else if (strstr((char*) data, "EVEN") != NULL) {
		sd_uart->uart->Init.Parity = UART_PARITY_EVEN;
		return OK;
	}
	else if (strstr((char*) data, "NONE") != NULL) {
		sd_uart->uart->Init.Parity = UART_PARITY_NONE;
		return OK;
	}
	return EROR;
}

/**
  * @brief Sets stop bits for debug uart
  * @param Pointer to SDLOG_Uart
  * @param Stop bits
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_StopBits(SDLOG_UART_t* sd_uart,const uint8_t *data){
	*(uint32_t*)SDLOG_A_Fcount = 1709;
	if (strstr((char*) data, "0.5") != NULL) {
		sd_uart->uart->Init.StopBits = UART_STOPBITS_0_5;
		return OK;
	}
	else if (strstr((char*) data, "1.0") != NULL) {
		sd_uart->uart->Init.StopBits = UART_STOPBITS_1;
		return OK;
	}
	else if (strstr((char*) data, "1.5") != NULL) {
		sd_uart->uart->Init.StopBits = UART_STOPBITS_1_5;
		return OK;
	}
	else if (strstr((char*) data, "2.0") != NULL) {
		sd_uart->uart->Init.StopBits = UART_STOPBITS_2;
		return OK;
	}
	return EROR;
}

/**
  * @brief Sets link flags for debug uart and turns on blue LED
  * @param Pointer to SDLOG_Uart
  * @param '1' to set flag
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_DEBUG_Link(SDLOG_UART_t* sd_uart,const uint8_t *data){
	*(uint32_t*)SDLOG_A_Fcount = 1720;
	if (strstr((char*) data, "1") != NULL) {
		sd_uart->DEBUG_linkBool = 1;
	}
	return OK;
}


/**
  * @brief	Universal receive function to receive data from uart until timeout or
  * until given number of bytes received or until occurrence of given string
  * @param Pointer to SDLOG_UartTypedef
  * @param end string (Function stops when received this string)
  * @param timeout (function stops after this time in ms passes )
  * @retval SDLOG Status OK if either end received or given number of bytes received
  * SDLOG_TIMEOUT if given time passes without other condition
  */
SDLOG_STATUS_t	SDLOG_UART_Receive(SDLOG_UART_t* rx_uart,const char *end,uint32_t timeout){
	*(uint32_t*)SDLOG_A_Fcount = 1721;
	LOG_INIT(__func__, RUN);
	uint32_t uartReceiveTimeout = HAL_GetTick();
	uint32_t uartLastBytesTimeout = 0;
	uint32_t uartLastBytesCounter = 0;
	rx_uart->CHAR_Counter = 0;
	while((HAL_GetTick() - uartReceiveTimeout) < timeout){
		if((strnstr((char*)rx_uart->Buffer,(char*)end,rx_uart->CHAR_Counter) != NULL || rx_uart->MaxRecChar <= rx_uart->CHAR_Counter) && rx_uart->CHAR_Counter > 0){
			uartLastBytesTimeout = HAL_GetTick();
			uartLastBytesCounter = rx_uart->CHAR_Counter;
			while((HAL_GetTick() - uartLastBytesTimeout) < UART_LAST_BYTES_TIME){
				if(uartLastBytesCounter != rx_uart->CHAR_Counter){
					uartLastBytesTimeout = HAL_GetTick();
					uartLastBytesCounter = rx_uart->CHAR_Counter;
				}
			}
			rx_uart->Buffer[rx_uart->CHAR_Counter] = '\0';
			LOG_INIT(__func__, OK);
			return OK;
		}
	}
	rx_uart->Buffer[rx_uart->CHAR_Counter] = '\0';
	LOG_INIT(__func__, TIMEOUT);
	return TIMEOUT;
}


/**
  * @brief Transmits given data to given UART, waits until uart is free
  * @param Pointer to SDLOG_UartTypeDef
  * @param data to be sended
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_Transmit(SDLOG_UART_t* tx_uart,const char* data){
	*(uint32_t*)SDLOG_A_Fcount = 1722;
	LOG_INIT(__func__, RUN);
	if(strlen((char*)data) > 0){
		while(tx_uart->TransmitCompleteBool == 0){
			if(strlen((char*)data) == 0){
				break;
			}
		}
		tx_uart->TransmitCompleteBool = 0;
		if(HAL_UART_Transmit_IT(tx_uart->uart, (uint8_t*)data, strlen((char*)data)) == HAL_OK){
			LOG_INIT(__func__, OK);
			return OK;
		}
	}
	LOG_INIT(__func__, EROR);
	return EROR;
}


/**
  * @brief Pause uart receiving interrupt
  * @param Pointer to SDLOG_Uart
  * @retval SDLOG Status
  */
SDLOG_STATUS_t	SDLOG_UART_Pause(SDLOG_UART_t* sd_uart){
	*(uint32_t*)SDLOG_A_Fcount = 1723;
	if(HAL_UART_AbortReceive_IT(sd_uart->uart) == HAL_OK){
		return OK;
	}
	return EROR;
}


/**
 * @brief resume uart receiving interrupt
 * @param Pointer to SDLOG_Uart
 * @retval SDLOG Status
 */
SDLOG_STATUS_t	SDLOG_UART_Resume(SDLOG_UART_t* sd_uart){
	*(uint32_t*)SDLOG_A_Fcount = 1724;
	if(HAL_UART_Receive_IT(sd_uart->uart, &sd_uart->DataChar, 1) == HAL_OK){
		return OK;
	}
	return EROR;
}


SDLOG_UART_t* SDLOG_GET_Uart(UART_HandleTypeDef* huart){
	*(uint32_t*)SDLOG_A_Fcount = 1725;
	int i=0;
	while(i < UART_MAX_UARTS){
		if(huart->Instance == sd_uart[i]->uart->Instance){
			return sd_uart[i];
		}
		i++;
	}
	return NULL;
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	*(uint32_t*)SDLOG_A_Fcount = 1726;
	SDLOG_UART_t* sd_uart = SDLOG_GET_Uart(huart);

	if(sd_uart != NULL){
		if(sd_uart->DEBUG_linkBool == 1){

		}
		else{
			sd_uart->Buffer[sd_uart->CHAR_Counter++] = sd_uart->DataChar;
			ITM->PORT[1U].u8 = sd_uart->DataChar;
			if(sd_uart->settingUartBool == 1){
				if(sd_uart->Buffer[sd_uart->CHAR_Counter-1] == (uint8_t)UART_SDLOG_SETTING_END){
					int i;
					for(i=sd_uart->CHAR_Counter-1;i<30;i++){
						sd_uart->Buffer[i] = '\0';
					}
					sd_io->data = sd_uart->Buffer;
					SDLOG_RW_Command(sd_io);
					while(sd_uart->TransmitCompleteBool == 0){
					}
					sd_uart->TransmitCompleteBool = 0;
					HAL_UART_Transmit_IT(sd_uart->uart, (uint8_t*)sd_uart->Buffer, 16);
					sd_uart->CHAR_Counter = 0;
				}
			}
		}
		SDLOG_UART_Resume(sd_uart);
	}
}
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
	*(uint32_t*)SDLOG_A_Fcount = 1727;
	SDLOG_UART_t* sd_uart = SDLOG_GET_Uart(huart);

	if(sd_uart != NULL){
		sd_uart->TransmitCompleteBool = 1;
	}
}
