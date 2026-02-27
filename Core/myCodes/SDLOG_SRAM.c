/*
 * SDLOG_SRAM.c
 *
 *  Created on: Mar 28, 2024
 *      Author: pcbde
 */

#include "SDLOG_SRAM.h"


SDLOG_SRAM_t* SDLOG_SRAM_Create(void){
	*(uint32_t*)SDLOG_A_Fcount = 1501;
	LOG_INIT(__func__, RUN);
	SDLOG_SRAM_t* sram = (SDLOG_SRAM_t*)malloc(sizeof(SDLOG_SRAM_t));
	LOG_INIT(__func__, OK);
	return sram;
}
SDLOG_STATUS_t SDLOG_SRAM_Delete(SDLOG_SRAM_t* sram){
	*(uint32_t*)SDLOG_A_Fcount = 1502;
	LOG_INIT(__func__, RUN);
	free(sram);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SRAM_Init(SDLOG_SRAM_t* sram){
  UNUSED(sram);
	*(uint32_t*)SDLOG_A_Fcount = 1503;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SRAM_DeInit(SDLOG_SRAM_t* sram){
  UNUSED(sram);
	*(uint32_t*)SDLOG_A_Fcount = 1504;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SRAM_Write(SDLOG_SRAM_t* sram){
	*(uint32_t*)SDLOG_A_Fcount = 1505;
	LOG_INIT(__func__, RUN);
	assert(sram->data != NULL);
	int i;
	for(i=0;i<16;i+=4){
		sram_data = sram->data[i] + (sram->data[i+1] << 8) + (sram->data[i+2] << 16) + (sram->data[i+3] << 24);
		*(volatile uint32_t*)sram->address = sram_data;
		sram->address += 4;
	}
	sram->address -= 16;
	strncpy((char*)sram->data,"OK",16);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SRAM_Read(SDLOG_SRAM_t* sram){
	//*(uint32_t*)SDLOG_A_Fcount = 1506;
	LOG_INIT(__func__, RUN);
	assert(sram->data != NULL);
	memcpy((char*)sram->data,(char*)flash_read(sram->address),FLASH_DATA_SIZE);
	LOG_INIT(__func__, OK);
	return OK;
}
