/*
 * SDLOG_CMD.h
 *
 *  Created on: Apr 15, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_CMD_H_
#define SDLOG_CMD_H_

#include "SDLog_Types.h"

SDLOG_CMD_t* SDLOG_CMD_Create(int index);
SDLOG_STATUS_t SDLOG_CMD_Delete(SDLOG_CMD_t* cmd);
SDLOG_STATUS_t SDLOG_CMD_Init(SDLOG_CMD_t* cmd);
SDLOG_STATUS_t SDLOG_CMD_DeInit(SDLOG_CMD_t* cmd);
SDLOG_STATUS_t SDLOG_CMD_CMD(SDLOG_CMD_t* cmd);
SDLOG_STATUS_t SDLOG_CMD_START(SDLOG_CMD_t* cmd);
SDLOG_STATUS_t SDLOG_CMD_Set_MEM(SDLOG_CMD_t* cmd,SDLOG_MEMORY_t* mem);
SDLOG_STATUS_t SDLOG_CMD_Set_UART(SDLOG_CMD_t* cmd,SDLOG_UART_t* uart);


#endif /* SDLOG_CMD_H_ */
