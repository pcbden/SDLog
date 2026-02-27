/*
 * SDLOG_Clock.h
 *
 *  Created on: Apr 3, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_CLOCK_H_
#define SDLOG_CLOCK_H_

#include "SDLog_Types.h"

SDLOG_Time_t* SDLOG_Time_Create(void);
SDLOG_STATUS_t SDLOG_Time_Delete(SDLOG_Time_t* sd_time);
SDLOG_STATUS_t SDLOG_Time_Init(SDLOG_Time_t* sd_time);
SDLOG_STATUS_t SDLOG_Time_DeInit(SDLOG_Time_t* sd_time);
SDLOG_STATUS_t SDLOG_Time_Set_RTC(SDLOG_Time_t* sd_time,RTC_HandleTypeDef* rtc);
SDLOG_STATUS_t SDLOG_Get_Time(SDLOG_Time_t* sd_time);
SDLOG_STATUS_t SDLOG_Set_Time(SDLOG_Time_t* sd_time);
SDLOG_STATUS_t SDLOG_Get_Date(SDLOG_Time_t* sd_time);
SDLOG_STATUS_t SDLOG_Set_Date(SDLOG_Time_t* sd_time);

#endif /* SDLOG_CLOCK_H_ */
