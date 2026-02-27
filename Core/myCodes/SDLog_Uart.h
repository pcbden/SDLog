/*
 * SDLog_Uart.h
 *
 *  Created on: Feb 19, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_UART_H_
#define SDLOG_UART_H_


#include "SDLog_Types.h"

SDLOG_UART_t* SDLOG_UART_Create(int port);
SDLOG_STATUS_t SDLOG_UART_Delete(SDLOG_UART_t *sd_uart);
SDLOG_STATUS_t SDLOG_UART_Init(SDLOG_UART_t *sd_uart);
SDLOG_STATUS_t SDLOG_UART_DeInit(SDLOG_UART_t *sd_uart);
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_Select(SDLOG_UART_t* sd_debug,SDLOG_UART_t* sd_uart);
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_BaudRate(SDLOG_UART_t* sd_uart,const uint8_t *data);
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_Bits(SDLOG_UART_t* sd_uart,const uint8_t *data);
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_Parity(SDLOG_UART_t* sd_uart,const uint8_t *data);
SDLOG_STATUS_t	SDLOG_UART_DEBUG_SET_StopBits(SDLOG_UART_t* sd_uart,const uint8_t *data);
SDLOG_STATUS_t	SDLOG_UART_DEBUG_Link(SDLOG_UART_t* sd_uart,const uint8_t *data);
SDLOG_STATUS_t	SDLOG_UART_Receive(SDLOG_UART_t* rx_uart,const char *end,uint32_t timeout);
SDLOG_STATUS_t	SDLOG_UART_Transmit(SDLOG_UART_t*,const char* data);
SDLOG_STATUS_t	SDLOG_UART_Pause(SDLOG_UART_t* sd_uart);
SDLOG_STATUS_t	SDLOG_UART_Resume(SDLOG_UART_t* sd_uart);
SDLOG_UART_t* SDLOG_GET_Uart(UART_HandleTypeDef* huart);


#endif /* SDLOG_UART_H_ */
