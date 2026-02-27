/*
 * SDLOG_Flash.c
 *
 *  Created on: Feb 21, 2024
 *      Author: pcbde
 */

#include "SDLOG_Flash.h"

SDLOG_FLASH_t* SDLOG_FLASH_Create(void){
	*(uint32_t*)SDLOG_A_Fcount = 501;
	LOG_INIT(__func__, RUN);
	SDLOG_FLASH_t *flash = (SDLOG_FLASH_t*)malloc(sizeof(SDLOG_FLASH_t));
	LOG_INIT(__func__, OK);
	return flash;
}
SDLOG_STATUS_t SDLOG_FLASH_Delete(SDLOG_FLASH_t* sd_flash){
	*(uint32_t*)SDLOG_A_Fcount = 502;
	LOG_INIT(__func__, RUN);
	free(sd_flash);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_FLASH_Init(SDLOG_FLASH_t* sd_flash){
	*(uint32_t*)SDLOG_A_Fcount = 503;
	LOG_INIT(__func__, RUN);
	memset(sd_flash->backup,0,FLASH_PAGESIZE);
	sd_flash->backupAddress = 0;
	sd_flash->dataBackup[0] = 0;
	sd_flash->dataBackup[1] = 0;
	sd_flash->erase.Banks = 0;
	sd_flash->erase.NbPages = 0;
	sd_flash->erase.Page = 0;
	sd_flash->erase.TypeErase = 0;
	sd_flash->pageError = 0xFFFFFFFF;
	sd_flash->address = 0;
	sd_flash->data = '\0';
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_FLASH_DeInit(SDLOG_FLASH_t* sd_flash){
  UNUSED(sd_flash);
	*(uint32_t*)SDLOG_A_Fcount = 504;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_FLASH_Write(SDLOG_FLASH_t* sd_flash){
	*(uint32_t*)SDLOG_A_Fcount = 505;
	assert(sd_flash->data != NULL);
	LOG_MEM(__func__,sd_flash->address, RUN);
	//check if address is in correct range
	if(sd_flash->address < FLASH_A_DATA_START || sd_flash->address > FLASH_A_DATA_END){
		return EROR;
	}
	//check for banks
	if(sd_flash->address >= FLASH_A_HALF){
		sd_flash->erase.Banks = 2;
	}
	else{
		sd_flash->erase.Banks = 1;
	}
	sd_flash->erase.TypeErase = FLASH_TYPEERASE_PAGES;
	//erase only one page
	sd_flash->erase.NbPages = 1;
	//calculate page to be erased
	sd_flash->erase.Page = (sd_flash->address - FLASH_A_START) / FLASH_PAGESIZE;
	if(sd_flash->erase.Page > 127){
		sd_flash->erase.Page += 128;
		sd_flash->backupAddress = (((sd_flash->erase.Page-128)*FLASH_PAGESIZE) + FLASH_A_START);
	}
	else{
		sd_flash->backupAddress = ((sd_flash->erase.Page*FLASH_PAGESIZE) + FLASH_A_START);
	}
	//set backup address
	//copy for backup
	int i;
	for(i=0;i<FLASH_PAGESIZE;i+=16){
		memcpy(sd_flash->backup + (i/16)*2,flash_read(sd_flash->backupAddress + i),16);
	}
	//memcpy(sd_flash->backup,(char*)sd_flash->backupAddress,FLASH_PAGESIZE);//bug
	//change backup in specific address
	int index = ((sd_flash->address - sd_flash->backupAddress)/16)*2;
	sd_flash->backup[index] = ((uint64_t) sd_flash->data[0] << 0) | ((uint64_t) sd_flash->data[1] << 8) | ((uint64_t) sd_flash->data[2] << 16) | ((uint64_t) sd_flash->data[3] << 24)
			| ((uint64_t) sd_flash->data[4] << 32) | ((uint64_t) sd_flash->data[5] << 40) | ((uint64_t) sd_flash->data[6] << 48) | ((uint64_t) sd_flash->data[7] << 56);
	sd_flash->backup[index+1] = ((uint64_t) sd_flash->data[8] << 0) | ((uint64_t) sd_flash->data[9] << 8) | ((uint64_t) sd_flash->data[10] << 16) | ((uint64_t) sd_flash->data[11] << 24)
			| ((uint64_t) sd_flash->data[12] << 32) | ((uint64_t) sd_flash->data[13] << 40) | ((uint64_t) sd_flash->data[14] << 48) | ((uint64_t) sd_flash->data[15] << 56);

	//erase the page
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_OPTVERR);
	HAL_FLASH_Unlock();
	if(HAL_FLASHEx_Erase(&sd_flash->erase, &sd_flash->pageError) != HAL_OK){
		HAL_FLASH_Lock();
		HAL_Delay(10);
		HAL_FLASH_Unlock();
		if(HAL_FLASHEx_Erase(&sd_flash->erase, &sd_flash->pageError) != HAL_OK){//Bug
			HAL_FLASH_Lock();
			LOG_MEM(__func__,sd_flash->address, EROR);
			return EROR;
		}
	}
	//Write doublewords
	for(i=0;i<FLASH_PAGESIZE/8;i++){
		if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, sd_flash->backupAddress + (i*8), sd_flash->backup[i]) != HAL_OK){
			HAL_FLASH_Lock();
			LOG_MEM(__func__,sd_flash->address, EROR);
			return EROR;
		}
	}
	HAL_FLASH_Lock();
	LOG_MEM(__func__,sd_flash->address, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_FLASH_Read(SDLOG_FLASH_t* sd_flash){
	*(uint32_t*)SDLOG_A_Fcount = 506;
	assert(sd_flash->data != NULL);
	LOG_MEM(__func__,sd_flash->address, RUN);
	if(sd_flash->address < FLASH_A_DATA_START || sd_flash->address > FLASH_A_DATA_END){
		strcpy((char*)sd_flash->data,"ERROR RANGE");//because ERROR RANGE is never greater than data;
		LOG_MEM(__func__,sd_flash->address, EROR);
		return EROR;
	}
	memcpy((char*)sd_flash->data,(char*)flash_read(sd_flash->address),16);
	sd_flash->data[16] = '\0';
	LOG_MEM(__func__,sd_flash->address, OK);
	return OK;
}
