/*
 * SDLOG_Data.h
 *
 *  Created on: Apr 4, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_DATA_H_
#define SDLOG_DATA_H_

#include "SDLog_Types.h"

SDLOG_DATA_t* SDLOG_Data_Create(void);
SDLOG_STATUS_t SDLOG_Data_Delete(SDLOG_DATA_t* sd_data);
SDLOG_STATUS_t SDLOG_Data_Init(SDLOG_DATA_t* sd_data);
SDLOG_STATUS_t SDLOG_Data_DeInit(SDLOG_DATA_t* sd_data);
SDLOG_STATUS_t SDLOG_Data_Set_IO(SDLOG_DATA_t* sd_data,SDLOG_IO_t* io);
SDLOG_STATUS_t SDLOG_Data_Build_Data(SDLOG_DATA_t* sd_data,SDLOG_MEMORY_t* mem,int i);
SDLOG_STATUS_t SDLOG_Data_GET_Last(SDLOG_MEMORY_t* mem,int index);
void SDLOG_DATA_FILL(uint8_t* data,SDLOG_MEMORY_t* mem);
//SDLOG_STATUS_t SDLOG_DATA_GET(uint8_t* data,uint8_t* format);
SDLOG_STATUS_t SDLOG_DATA_GET(uint8_t* data,uint8_t* format,int dir);
SDLOG_STATUS_t SDLOG_Data_Build_Topic(SDLOG_MEMORY_t* mem,int i);
SDLOG_STATUS_t SDLOG_Data_Build_REC_Topic(SDLOG_MEMORY_t* mem,int i);

#endif /* SDLOG_DATA_H_ */
