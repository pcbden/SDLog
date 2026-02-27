/*
 * SDLOG_MODULE.c
 *
 *  Created on: Mar 12, 2024
 *      Author: pcbde
 */

#include "SDLOG_MODULE.h"
#include "SDLOG_GPIO.h"
#include "SDLOG_Flash.h"
#include "SDLOG_Sensor.h"

SDLOG_MODULE_t* SDLOG_MODULE_Create(int index){
	*(uint32_t*)SDLOG_A_Fcount = 1001;
	LOG_INIT(__func__, RUN);
	SDLOG_MODULE_t *module = (SDLOG_MODULE_t*)malloc(sizeof(SDLOG_MODULE_t));
	module->index = index;
	LOG_INIT(__func__, OK);
	return module;
}
SDLOG_STATUS_t SDLOG_MODULE_Init(SDLOG_MODULE_t* module){
	*(uint32_t*)SDLOG_A_Fcount = 1002;
	LOG_INIT(__func__, RUN);
	int i;
	for(i=0;i<4;i++){
		module->outputPin_Hex[i] = strtol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 0+i)),NULL,16);
		module->outputLevelOn_Int[i] = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 4+i)));
		module->outputLevelOff_Int[i] = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 8+i)));
		module->delay_Int[i] = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 12+i)));
		module->inputPin_Hex[i] = strtol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 16+i)),NULL,16);
		module->inputLevelOn_Int[i] = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 20+i)));
		module->inputLevelOff_Int[i] = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 24+i)));
	}
	for(i=0;i<16;i++){
		module->sensorList_Hex[i] = strtol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 32+i)),NULL,16);
	}
	module->timeout_int = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 29)));
	module->offTime_Int = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 31)));
	module->onTime_Int = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 30)));
	LOG_INIT(__func__, OK);

	return OK;
}
SDLOG_STATUS_t SDLOG_MODULE_DeInit(SDLOG_MODULE_t* module){
  UNUSED(module);
	*(uint32_t*)SDLOG_A_Fcount = 1003;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODULE_Delete(SDLOG_MODULE_t* module){
  UNUSED(module);
	*(uint32_t*)SDLOG_A_Fcount = 1004;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODULE_IO_Set(SDLOG_MODULE_t* module, SDLOG_IO_t* io){
	*(uint32_t*)SDLOG_A_Fcount = 1005;
	LOG_INIT(__func__, RUN);
	module->io = io;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODULE_SENSOR_Set(SDLOG_MODULE_t* module, SDLOG_SENSOR_t* sensor){
	*(uint32_t*)SDLOG_A_Fcount = 1006;
	LOG_INIT(__func__, RUN);
	module->sensor = sensor;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODULE_Read_All(SDLOG_MODULE_t* module){
	*(uint32_t*)SDLOG_A_Fcount = 1007;
	SDLOG_STATUS_t res = EROR;
	LOG_INIT(__func__, RUN);
	int i=0,j,scanfCount;
	char temp_A[32];
	for(i=0;i<16;i++){
		strncpy(temp_A,(char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Module_Field, SDLOG_A_Module_Field_Count, SDLOG_A_Module_Field_Index, module->index, 32+i)),16);
		scanfCount = sscanf(temp_A,"%d",&j);
		if(j >= 0 && scanfCount == 1){
			SDLOG_MODULE_SENSOR_Set(module, sd_sensor[j]);
			res = SDLOG_SENSOR_Read(module->sensor);
		}
	}
	LOG_INIT(__func__, OK);
	return res;
}
SDLOG_STATUS_t SDLOG_MODULE_On(SDLOG_MODULE_t* module){
	*(uint32_t*)SDLOG_A_Fcount = 1008;
	LOG_INIT(__func__, RUN);
	int i;
	uint32_t timeout;
	for(i=0;i<4;i++){
		if(module->outputPin_Hex[i] >= SDLOG_A_GPIO_WAKE0 && module->outputPin_Hex[i] <= SDLOG_A_GPIO_BLUE){
			module->io->gpio->address = module->outputPin_Hex[i];
			module->io->gpio->data = module->io->gpio->buffer;
			if(module->outputLevelOn_Int[i] == 1){
				module->io->gpio->data[0] = '1';
			}
			else if(module->outputLevelOn_Int[i] == 0){
				module->io->gpio->data[0] = '0';
			}
			SDLOG_GPIO_Set(module->io->gpio);
		}

		HAL_Delay(module->delay_Int[i]);

		if(module->inputPin_Hex[i] >= SDLOG_A_GPIO_WAKE0 && module->inputPin_Hex[i] <= SDLOG_A_GPIO_BLUE){
			module->io->gpio->address = module->inputPin_Hex[i];
			module->io->gpio->data = module->io->gpio->buffer;
			SDLOG_GPIO_Get(module->io->gpio);
			HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, green[2]);
			HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, red[2]);
			HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, blue[2]);
			timeout = HAL_GetTick();
			if(module->inputLevelOn_Int[i] == 1){
				while(module->io->gpio->data[3] == '0' && (HAL_GetTick() - timeout) < module->timeout_int){
					SDLOG_GPIO_Get(module->io->gpio);
				}
				if(module->io->gpio->data[3] == '0'){
					LOG_INIT(__func__, EROR);
					return EROR;
				}
			}
			else if(module->inputLevelOn_Int[i] == 0){
				while(module->io->gpio->data[3] == '1' && (HAL_GetTick() - timeout) < module->timeout_int){
					SDLOG_GPIO_Get(module->io->gpio);
				}
				if(module->io->gpio->data[3] == '1'){
					LOG_INIT(__func__, EROR);
					return EROR;
				}
			}
			HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, GPIO_PIN_SET);
		}
	}
	HAL_Delay(module->onTime_Int);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODULE_Off(SDLOG_MODULE_t* module){
	*(uint32_t*)SDLOG_A_Fcount = 1009;
	LOG_INIT(__func__, RUN);
	int i;
	uint32_t timeout;
	HAL_Delay(module->offTime_Int);
	for(i=0;i<4;i++){
		if(module->outputPin_Hex[i] >= SDLOG_A_GPIO_WAKE0 && module->outputPin_Hex[i] <= SDLOG_A_GPIO_BLUE){
			module->io->gpio->address = module->outputPin_Hex[i];
			module->io->gpio->data = module->io->gpio->buffer;
			if(module->outputLevelOff_Int[i] == 1){
				module->io->gpio->data[0] = '1';
			}
			else if(module->outputLevelOff_Int[i] == 0){
				module->io->gpio->data[0] = '0';
			}
			SDLOG_GPIO_Set(module->io->gpio);
		}

		HAL_Delay(module->delay_Int[i]);

		if(module->inputPin_Hex[i] >= SDLOG_A_GPIO_WAKE0 && module->inputPin_Hex[i] <= SDLOG_A_GPIO_BLUE){
			module->io->gpio->address = module->inputPin_Hex[i];
			module->io->gpio->data = module->io->gpio->buffer;
			SDLOG_GPIO_Get(module->io->gpio);
			HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, green[3]);
			HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, red[3]);
			HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, blue[3]);
			timeout = HAL_GetTick();
			if(module->inputLevelOff_Int[i] == 1){
				while(module->io->gpio->data[3] == '0' && (HAL_GetTick() - timeout) < module->timeout_int){
					SDLOG_GPIO_Get(module->io->gpio);
				}
				if(module->io->gpio->data[3] == '0'){
					LOG_INIT(__func__, EROR);
					return EROR;
				}
			}
			else if(module->inputLevelOff_Int[i] == 0 && (HAL_GetTick() - timeout) < module->timeout_int){
				while(module->io->gpio->data[3] == '1'){
					SDLOG_GPIO_Get(module->io->gpio);
				}
				if(module->io->gpio->data[3] == '1'){
					LOG_INIT(__func__, EROR);
					return EROR;
				}
			}
			HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, GPIO_PIN_SET);
		}
	}
	LOG_INIT(__func__, OK);
	return OK;
}
