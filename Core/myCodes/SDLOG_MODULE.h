/*
 * SDLOG_MODULE.h
 *
 *  Created on: Mar 12, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_MODULE_H_
#define SDLOG_MODULE_H_

#include "SDLog_Types.h"

SDLOG_MODULE_t* SDLOG_MODULE_Create(int index);
SDLOG_STATUS_t SDLOG_MODULE_Init(SDLOG_MODULE_t* module);
SDLOG_STATUS_t SDLOG_MODULE_DeInit(SDLOG_MODULE_t* module);
SDLOG_STATUS_t SDLOG_MODULE_Delete(SDLOG_MODULE_t* module);
SDLOG_STATUS_t SDLOG_MODULE_IO_Set(SDLOG_MODULE_t* module, SDLOG_IO_t* io);
SDLOG_STATUS_t SDLOG_MODULE_SENSOR_Set(SDLOG_MODULE_t* module, SDLOG_SENSOR_t* sensor);
SDLOG_STATUS_t SDLOG_MODULE_Read_All(SDLOG_MODULE_t* module);
SDLOG_STATUS_t SDLOG_MODULE_On(SDLOG_MODULE_t* module);
SDLOG_STATUS_t SDLOG_MODULE_Off(SDLOG_MODULE_t* module);

#endif /* SDLOG_MODULE_H_ */
