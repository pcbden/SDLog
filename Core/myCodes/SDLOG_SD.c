/*
 * SDLOG_SD.c
 *
 *  Created on: Feb 29, 2024
 *      Author: pcbde
 */

#include "SDLOG_SD.h"
#include "tim.h"

SDLOG_SD_t* SDLOG_SD_Create(void){
	*(uint32_t*)SDLOG_A_Fcount = 1101;
	LOG_INIT(__func__, RUN);
	SDLOG_SD_t *sd_t = (SDLOG_SD_t*)malloc(sizeof(SDLOG_SD_t));
	LOG_INIT(__func__, OK);
	return sd_t;
}
SDLOG_STATUS_t SDLOG_SD_Init(SDLOG_SD_t* sd){
  UNUSED(sd);
	*(uint32_t*)SDLOG_A_Fcount = 1102;
	LOG_INIT(__func__, RUN);
	HAL_TIM_Base_Start(&htim1);
	if(SD_Init() > 0){
		LOG_INIT(__func__, OK);
		return OK;
	}
	LOG_INIT(__func__, EROR);
	return EROR;
}
SDLOG_STATUS_t SDLOG_SD_Deinit(SDLOG_SD_t* sd){
  UNUSED(sd);
	*(uint32_t*)SDLOG_A_Fcount = 1103;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SD_Delete(SDLOG_SD_t* sd){
	*(uint32_t*)SDLOG_A_Fcount = 2004;
	LOG_INIT(__func__, RUN);
	free(sd);
	LOG_INIT(__func__, OK);
	return OK;
}

SDLOG_STATUS_t SDLOG_SD_Write(SDLOG_SD_t* sd){
	*(uint32_t*)SDLOG_A_Fcount = 1105;
	LOG_MEM(__func__,sd->address, RUN);
	if(sd->address < SD_A_START || sd->address > SD_A_END){
		return EROR;
	}
	sd->blockAddress = (sd->address - SD_A_START)/SD_BUFFER_SIZE;
	//read backup
	if(SD_Read_blocks(sd->backup, sd->blockAddress, 1) == 0){
		if(SD_Init() > 0){
			if(SD_Read_blocks(sd->backup, sd->blockAddress, 1) == 0){
				LOG_MEM(__func__,sd->address, EROR);
				return EROR;
			}
		}
		else{
			LOG_MEM(__func__,sd->address, EROR);
			return EROR;
		}
	}
	int index = ((sd->address - SD_A_START) - (sd->blockAddress*SD_BUFFER_SIZE));
	int i;
	for(i=0;i<SD_DATA_SIZE;i++){
		sd->backup[index + i] = sd->data[i];
	}
	//write blocks
	if(SD_Write_blocks(sd->backup, sd->blockAddress, 1) == 0){
		LOG_MEM(__func__,sd->address, EROR);
		return EROR;
	}
	LOG_MEM(__func__,sd->address, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SD_Read(SDLOG_SD_t* sd){
	*(uint32_t*)SDLOG_A_Fcount = 1106;
	assert(sd->data != NULL);
	LOG_MEM(__func__,sd->address, RUN);
	if(sd->address < SD_A_START || sd->address > SD_A_END){
		strncpy((char*)sd->data,"ERROR RANGE",16);
		LOG_MEM(__func__,sd->address, EROR);
		return EROR;
	}
	sd->blockAddress = (sd->address - SD_A_START)/SD_BUFFER_SIZE;
	int index = ((sd->address - SD_A_START) - (sd->blockAddress*SD_BUFFER_SIZE));
	//readBlock
	if(SD_Read_blocks(sd->backup, sd->blockAddress, 1) == 0){
		if(SD_Init() > 0){
			if(SD_Read_blocks(sd->backup, sd->blockAddress, 1) == 0){
				strncpy((char*)sd->data,"ERROR READ",16);
				LOG_MEM(__func__,sd->address, EROR);
				return EROR;
			}
		}
		else{
			strncpy((char*)sd->data,"ERROR INIT",16);
			LOG_MEM(__func__,sd->address, EROR);
			return EROR;
		}
	}
	int i;
	for(i=0;i<SD_DATA_SIZE;i++){
		sd->data[i] = sd->backup[index+i];
	}
	LOG_MEM(__func__,sd->address, OK);
	return OK;
}

SDLOG_STATUS_t SDLOG_SD_Format(SDLOG_SD_t* sd){
  UNUSED(sd);
	*(uint32_t*)SDLOG_A_Fcount = 1107;
	LOG_INIT(__func__, RUN);

	uint32_t startBlock = 0;
	uint32_t endBlock = (SD_A_END - SD_A_START) / SD_BUFFER_SIZE - 1;

	// Re-init SD card
	if(SD_Init() == 0){
		LOG_INIT(__func__, EROR);
		return EROR;
	}

	// Send erase start address
	if(SD_Erase_Start(startBlock) == 0){
		LOG_INIT(__func__, EROR);
		return EROR;
	}

	// Send erase end address
	if(SD_Erase_End(endBlock) == 0){
		LOG_INIT(__func__, EROR);
		return EROR;
	}

	// Execute erase (this can take several seconds)
	if(SD_Erase() == 0){
		LOG_INIT(__func__, EROR);
		return EROR;
	}

	LOG_INIT(__func__, OK);
	return OK;
}
