/*
 * SDLOG_SEND.h
 *
 *  Created on: Apr 5, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_SEND_H_
#define SDLOG_SEND_H_

#include "SDLog_Types.h"

SDLOG_SEND_t* SDLOG_SEND_Create(void);
SDLOG_STATUS_t SDLOG_SEND_Delete(SDLOG_SEND_t* sd_send);
SDLOG_STATUS_t SDLOG_SEND_Init(SDLOG_SEND_t* sd_send);
SDLOG_STATUS_t SDLOG_SEND_DeInit(SDLOG_SEND_t* sd_send);
SDLOG_STATUS_t SDLOG_SEND_Change_Status(SDLOG_SEND_t* sd_send,int i);
SDLOG_STATUS_t SDLOG_SEND_SEND(SDLOG_SEND_t* sd_send,int index);
SDLOG_STATUS_t SDLOG_SEND_Set_MEM(SDLOG_SEND_t* sd_send,SDLOG_MEMORY_t* sd_mem);


#endif /* SDLOG_SEND_H_ */
