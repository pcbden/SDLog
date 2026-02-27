/*
 * SDLOG_IO.h
 *
 *  Created on: Feb 26, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_IO_H_
#define SDLOG_IO_H_

#include "SDLog_Types.h"

SDLOG_IO_t* SDLOG_RW_Create(void);
SDLOG_STATUS_t SDLOG_RW_Delete(SDLOG_IO_t* *rw);
SDLOG_STATUS_t SDLOG_RW_Init(SDLOG_IO_t* rw);
SDLOG_STATUS_t SDLOG_RW_DeInit(SDLOG_IO_t* rw);
SDLOG_STATUS_t SDLOG_RW_Command(SDLOG_IO_t *rw);
SDLOG_STATUS_t SDLOG_RW_Write(SDLOG_IO_t* rw);
SDLOG_STATUS_t SDLOG_RW_Read(SDLOG_IO_t* rw);
SDLOG_STATUS_t SDLOG_RW_SET_FLASH(SDLOG_IO_t* rw, SDLOG_FLASH_t *flash);
SDLOG_STATUS_t SDLOG_RW_SET_SD(SDLOG_IO_t* rw, SDLOG_SD_t *sd);
SDLOG_STATUS_t SDLOG_RW_SET_GPIO(SDLOG_IO_t* rw, SDLOG_GPIO_t *gpio);
SDLOG_STATUS_t SDLOG_RW_SET_SRAM(SDLOG_IO_t* rw, SDLOG_SRAM_t *sram);
SDLOG_STATUS_t SDLOG_RW_SET_Time(SDLOG_IO_t* rw, SDLOG_Time_t *time);

#endif /* SDLOG_IO_H_ */
