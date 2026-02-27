/*
 * SDLOG_Clock.c
 *
 *  Created on: Apr 3, 2024
 *      Author: pcbde
 */


#include "SDLOG_Clock.h"
#include "rtc.h"

SDLOG_Time_t* SDLOG_Time_Create(void){
	*(uint32_t*)SDLOG_A_Fcount = 201;
	LOG_INIT(__func__, RUN);
	SDLOG_Time_t *tim = (SDLOG_Time_t*)malloc(sizeof(SDLOG_Time_t));
	LOG_INIT(__func__, OK);
	return tim;
}
SDLOG_STATUS_t SDLOG_Time_Delete(SDLOG_Time_t* sd_time){
	*(uint32_t*)SDLOG_A_Fcount = 202;
	LOG_INIT(__func__, RUN);
	free(sd_time);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Time_Init(SDLOG_Time_t* sd_time){
  UNUSED(sd_time);
	*(uint32_t*)SDLOG_A_Fcount = 203;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Time_DeInit(SDLOG_Time_t* sd_time){
  UNUSED(sd_time);
	*(uint32_t*)SDLOG_A_Fcount = 204;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}

SDLOG_STATUS_t SDLOG_Time_Set_RTC(SDLOG_Time_t* sd_time,RTC_HandleTypeDef* rtc){
	*(uint32_t*)SDLOG_A_Fcount = 205;
	LOG_INIT(__func__, RUN);
	sd_time->rtc = rtc;
	LOG_INIT(__func__, OK);
	return OK;
}

SDLOG_STATUS_t SDLOG_Get_Time(SDLOG_Time_t* sd_time){
	*(uint32_t*)SDLOG_A_Fcount = 206;
	LOG_INIT(__func__, RUN);
	assert(sd_time->data != NULL);
	HAL_StatusTypeDef status = HAL_ERROR;
	status = HAL_RTC_GetTime(&hrtc, &myTime, RTC_FORMAT_BCD);
	status = HAL_RTC_GetDate(&hrtc, &myDate, RTC_FORMAT_BCD);
	sprintf((char*) sd_time->data, "%02x:%02x:%02x",myTime.Hours, myTime.Minutes, myTime.Seconds);//OK
	int i;
	for(i=strlen((char*)sd_time->data);i<16;i++){
		sd_time->data[i] = '\0';
	}
	LOG_INIT(__func__, OK);
	return HAL2SDLog(status);
}
SDLOG_STATUS_t SDLOG_Set_Time(SDLOG_Time_t* sd_time){
	*(uint32_t*)SDLOG_A_Fcount = 207;
	LOG_INIT(__func__, RUN);
	assert(sd_time->data != NULL);
	HAL_StatusTypeDef status = HAL_ERROR;
	int t1,t2,t3;
	sscanf((char*)sd_time->data,"%x:%x:%x",&t1,&t2,&t3);
	myTime.Hours = t1;
	myTime.Minutes = t2;
	myTime.Seconds = t3;
	status = HAL_RTC_SetTime(&hrtc, &myTime, RTC_FORMAT_BCD);
	strncpy((char*)sd_time->data,"OK",16);
	LOG_INIT(__func__, OK);
	return HAL2SDLog(status);
}
SDLOG_STATUS_t SDLOG_Get_Date(SDLOG_Time_t* sd_time){
	*(uint32_t*)SDLOG_A_Fcount = 208;
	LOG_INIT(__func__, RUN);
	assert(sd_time->data != NULL);
	HAL_StatusTypeDef status = HAL_ERROR;
	status = HAL_RTC_GetTime(&hrtc, &myTime, RTC_FORMAT_BCD);
	status = HAL_RTC_GetDate(&hrtc, &myDate, RTC_FORMAT_BCD);
	sprintf((char*) sd_time->data, "%02x/%02x/%02x", myDate.Year, myDate.Month, myDate.Date);//OK
	int i;
	for(i=strlen((char*)sd_time->data);i<16;i++){
		sd_time->data[i] = '\0';
	}
	LOG_INIT(__func__, OK);
	return HAL2SDLog(status);
}
SDLOG_STATUS_t SDLOG_Set_Date(SDLOG_Time_t* sd_time){
	*(uint32_t*)SDLOG_A_Fcount = 209;
	LOG_INIT(__func__, RUN);
	assert(sd_time->data != NULL);
	HAL_StatusTypeDef status = HAL_ERROR;
	int t1,t2,t3;
	sscanf((char*)sd_time->data,"%x/%x/%x",&t1,&t2,&t3);
	myDate.Year = t1;
	myDate.Month = t2;
	myDate.Date = t3;
	status = HAL_RTC_SetDate(&hrtc, &myDate, RTC_FORMAT_BCD);
	strncpy((char*)sd_time->data,"OK",16);
	LOG_INIT(__func__, OK);
	return HAL2SDLog(status);
}
