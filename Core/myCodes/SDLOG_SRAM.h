/*
 * SDLOG_SRAM.h
 *
 *  Created on: Mar 28, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_SRAM_H_
#define SDLOG_SRAM_H_

#include "SDLog_Types.h"

SDLOG_SRAM_t* SDLOG_SRAM_Create(void);
SDLOG_STATUS_t SDLOG_SRAM_Delete(SDLOG_SRAM_t* sram);
SDLOG_STATUS_t SDLOG_SRAM_Init(SDLOG_SRAM_t* sram);
SDLOG_STATUS_t SDLOG_SRAM_DeInit(SDLOG_SRAM_t* sram);
SDLOG_STATUS_t SDLOG_SRAM_Write(SDLOG_SRAM_t* sram);
SDLOG_STATUS_t SDLOG_SRAM_Read(SDLOG_SRAM_t* sram);



#endif /* SDLOG_SRAM_H_ */
