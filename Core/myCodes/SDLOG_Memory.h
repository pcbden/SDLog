/*
 * SDLOG_Memory.h
 *
 *  Created on: Mar 28, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_MEMORY_H_
#define SDLOG_MEMORY_H_

#include "SDLog_Types.h"
#include "SDLOG_IO.h"

SDLOG_MEMORY_t* SDLOG_MEMORY_Create();
SDLOG_STATUS_t SDLOG_MEMORY_Init(SDLOG_MEMORY_t* mem);
SDLOG_STATUS_t SDLOG_MEMORY_DeInit(SDLOG_MEMORY_t* mem);
SDLOG_STATUS_t SDLOG_MEMORY_Delete(SDLOG_MEMORY_t* mem);
SDLOG_STATUS_t SDLOG_MEMORY_SET_IO(SDLOG_MEMORY_t* mem,SDLOG_IO_t* io);
SDLOG_STATUS_t SDLOG_MEMORY_SET_Data(SDLOG_MEMORY_t* mem,SDLOG_DATA_t* data);
SDLOG_STATUS_t SDLOG_MEMORY_Write(SDLOG_MEMORY_t* mem,int index);


#endif /* SDLOG_MEMORY_H_ */
