/*
 * SDLOG_SD.h
 *
 *  Created on: Feb 29, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_SD_H_
#define SDLOG_SD_H_

#include "SDLog_Types.h"

SDLOG_SD_t* SDLOG_SD_Create(void);
SDLOG_STATUS_t SDLOG_SD_Init(SDLOG_SD_t* sd);
SDLOG_STATUS_t SDLOG_SD_Deinit(SDLOG_SD_t* sd);
SDLOG_STATUS_t SDLOG_SD_Delete(SDLOG_SD_t* sd);

SDLOG_STATUS_t SDLOG_SD_Write(SDLOG_SD_t* sd);
SDLOG_STATUS_t SDLOG_SD_Read(SDLOG_SD_t* sd);
SDLOG_STATUS_t SDLOG_SD_Format(SDLOG_SD_t* sd);


#endif /* SDLOG_SD_H_ */
