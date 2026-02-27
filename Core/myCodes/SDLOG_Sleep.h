/*
 * SDLOG_Sleep.h
 *
 *  Created on: Apr 13, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_SLEEP_H_
#define SDLOG_SLEEP_H_

#include "SDLog_Types.h"

SDLOG_Sleep_t* SDLOG_SLEEP_Create(void);
SDLOG_STATUS_t SDLOG_SLEEP_Init(SDLOG_Sleep_t* sleep);
SDLOG_STATUS_t SDLOG_SLEEP_DeInit(SDLOG_Sleep_t* sleep);
SDLOG_STATUS_t SDLOG_SLEEP_Delete(SDLOG_Sleep_t* sleep);
SDLOG_STATUS_t SDLOG_SLEEP_Sleep(SDLOG_Sleep_t* sleep);
SDLOG_STATUS_t SDLOG_SLEEP_Set_Send(SDLOG_Sleep_t* sleep,SDLOG_SEND_t* send);


#endif /* SDLOG_SLEEP_H_ */
