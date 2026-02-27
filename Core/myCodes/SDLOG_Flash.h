/*
 * SDLOG_Flash.h
 *
 *  Created on: Feb 21, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_FLASH_H_
#define SDLOG_FLASH_H_

#include "SDLog_Types.h"

SDLOG_FLASH_t* SDLOG_FLASH_Create(void);
SDLOG_STATUS_t SDLOG_FLASH_Delete(SDLOG_FLASH_t* sd_flash);
SDLOG_STATUS_t SDLOG_FLASH_Init(SDLOG_FLASH_t* sd_flash);
SDLOG_STATUS_t SDLOG_FLASH_DeInit(SDLOG_FLASH_t* sd_flash);
SDLOG_STATUS_t SDLOG_FLASH_Write(SDLOG_FLASH_t* sd_flash);
SDLOG_STATUS_t SDLOG_FLASH_Read(SDLOG_FLASH_t* sd_flash);

#endif /* SDLOG_FLASH_H_ */
