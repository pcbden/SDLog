/*
 * SDLOG_Sensor.h
 *
 *  Created on: Mar 5, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_SENSOR_H_
#define SDLOG_SENSOR_H_

#include "SDLog_Types.h"

SDLOG_SENSOR_t* SDLOG_SENSOR_Create(int index);
SDLOG_STATUS_t SDLOG_SENSOR_Init(SDLOG_SENSOR_t* sensor);
SDLOG_STATUS_t SDLOG_SENSOR_DeInit(SDLOG_SENSOR_t* sensor);
SDLOG_STATUS_t SDLOG_SENSOR_Delete(SDLOG_SENSOR_t* sensor);
SDLOG_STATUS_t SDLOG_SENSOR_IO_Set(SDLOG_SENSOR_t* sensor,SDLOG_IO_t* io);
SDLOG_STATUS_t SDLOG_SENSOR_Read(SDLOG_SENSOR_t* sensor);
SDLOG_STATUS_t SDLOG_SENSOR_SET_Modbus(SDLOG_SENSOR_t* sensor,SDLOG_MODBUS_t* modbus);


#endif /* SDLOG_SENSOR_H_ */
