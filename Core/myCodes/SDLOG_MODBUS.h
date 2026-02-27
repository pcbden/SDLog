/*
 * SDLOG_MODBUS.h
 *
 *  Created on: Mar 6, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_MODBUS_H_
#define SDLOG_MODBUS_H_

#include "SDLog_Types.h"

SDLOG_MODBUS_t* SDLOG_MODBUS_Create(int index);
SDLOG_STATUS_t SDLOG_MODBUS_Init(SDLOG_MODBUS_t* modbus);
SDLOG_STATUS_t SDLOG_MODBUS_DeInit(SDLOG_MODBUS_t* modbus);
SDLOG_STATUS_t SDLOG_MODBUS_Delete(SDLOG_MODBUS_t* modbus);
SDLOG_STATUS_t SDLOG_MODBUS_SET_Uart(SDLOG_MODBUS_t* modbus,SDLOG_UART_t* uart);
SDLOG_STATUS_t SDLOG_MODBUS_SET_CRC(SDLOG_MODBUS_t* modbus,CRC_HandleTypeDef* crc);
SDLOG_STATUS_t SDLOG_MODBUS_SET_IO(SDLOG_MODBUS_t* modbus,SDLOG_IO_t* io);
SDLOG_STATUS_t SDLOG_MODBUS_TX_RX(SDLOG_MODBUS_t* modbus);
SDLOG_STATUS_t SDLOG_MODBUS_Calculate(SDLOG_MODBUS_t* modbus);

SDLOG_STATUS_t SDLOG_MODBUS_SEND(uint8_t* data);


#endif /* SDLOG_MODBUS_H_ */
