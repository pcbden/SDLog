/*
 * SDLOG_GPIO.h
 *
 *  Created on: Mar 1, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_GPIO_H_
#define SDLOG_GPIO_H_

#include "SDLog_Types.h"

SDLOG_GPIO_t* SDLOG_GPIO_Create(void);
SDLOG_STATUS_t SDLOG_GPIO_Init(SDLOG_GPIO_t* gpio);
SDLOG_STATUS_t SDLOG_GPIO_DeInit(SDLOG_GPIO_t* gpio);
SDLOG_STATUS_t SDLOG_GPIO_Delete(SDLOG_GPIO_t* gpio);
SDLOG_STATUS_t SDLOG_GPIO_Get(SDLOG_GPIO_t* gpio);
SDLOG_STATUS_t SDLOG_GPIO_Set(SDLOG_GPIO_t* gpio);

#endif /* SDLOG_GPIO_H_ */
