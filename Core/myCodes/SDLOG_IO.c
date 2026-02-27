/*
 * SDLOG_IO.c
 *
 *  Created on: Feb 26, 2024
 *      Author: pcbde
 */

#include "SDLOG_IO.h"
#include "SDLOG_Flash.h"
#include "SDLOG_SD.h"
#include "SDLOG_GPIO.h"
#include "SDLOG_SRAM.h"
#include "SDLOG_Clock.h"
#include "SDLOG_CMD.h"
#include "tim.h"
#include "SDLog_Uart.h"
#include "SDLOG_Data.h"
#include "SDLOG_Memory.h"
#include "SDLOG_MODULE.h"
#include "SDLOG_SEND.h"
#include "SDLOG_MODBUS.h"
#include "SDLOG_Sleep.h"
#include "SDLOG_Sensor.h"

SDLOG_IO_t* SDLOG_RW_Create(void) {
	*(uint32_t*)SDLOG_A_Fcount = 701;
	LOG_INIT(__func__, RUN);
	SDLOG_IO_t *rw = (SDLOG_IO_t*) malloc(sizeof(SDLOG_IO_t));
	LOG_INIT(__func__, OK);
	return rw;
}
SDLOG_STATUS_t SDLOG_RW_Delete(SDLOG_IO_t **rw) {
	*(uint32_t*)SDLOG_A_Fcount = 702;
	LOG_INIT(__func__, RUN);
	free(rw);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_RW_Init(SDLOG_IO_t *rw) {
	*(uint32_t*)SDLOG_A_Fcount = 703;
	LOG_INIT(__func__, RUN);
	rw->address = 0;
	rw->data = NULL;
	uint8_t temp_A[20];
	uint8_t temp_B[20];
	uint8_t temp_C[20];
	char temp_A2[4];
	rw->data = temp_A;
	rw->address = SDLOG_A_BuzzerLevel;
	SDLOG_RW_Read(rw);
	int i;
	for (i = 0; i < 8; i += 2) {
		temp_A2[0] = temp_A[i];
		temp_A2[1] = temp_A[i + 1];
		temp_A2[2] = '\0';
		if(temp_A2[0] == 255 && temp_A2[1] == 255){
			buzz[i / 2] = 20;
		}
		else{
			buzz[i / 2] = strtol(temp_A2, NULL, 16);
		}
	}
	rw->data = temp_A;
	rw->address = SDLOG_A_GreenLevel;
	SDLOG_RW_Read(rw);
	rw->data = temp_B;
	rw->address = SDLOG_A_RedLevel;
	SDLOG_RW_Read(rw);
	rw->data = temp_C;
	rw->address = SDLOG_A_BlueLevel;
	SDLOG_RW_Read(rw);
	for (i = 0; i < 16; i++) {
		if (temp_A[i] == '1') {
			green[i] = GPIO_PIN_RESET;
		} else {
			green[i] = GPIO_PIN_SET;
		}
		if (temp_B[i] == '1') {
			red[i] = GPIO_PIN_RESET;
		} else {
			red[i] = GPIO_PIN_SET;
		}
		if (temp_C[i] == '1') {
			blue[i] = GPIO_PIN_RESET;
		} else {
			blue[i] = GPIO_PIN_SET;
		}
	}
	strcpy((char*) temp_A, (char*) flash_read(SDLOG_A_Log));//because flash_read is never greater than data;
	cmd_run = 0;
	mem_run = 0;
	init_run = 0;
	if (temp_A[0] == '1') {
		cmd_run = 1;
	}
	if (temp_A[1] == '1') {
		mem_run = 1;
	}
	if (temp_A[2] == '1') {
		init_run = 1;
	}
	usbDebug = 0;
	timeout = atol((char*) flash_read(SDLOG_A_Setting_Timeout));
	mySeconds = 0xFFFFFFFF;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_RW_DeInit(SDLOG_IO_t *rw) {
  UNUSED(rw);
	*(uint32_t*)SDLOG_A_Fcount = 704;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_RW_Write(SDLOG_IO_t *rw) {
	*(uint32_t*)SDLOG_A_Fcount = 705;
	LOG_INIT(__func__, RUN);
	assert(rw->data != NULL);
	SDLOG_STATUS_t res = EROR;
	if (rw->address % 0x10 != 0) {
		return EROR;
	}
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, buzz[0]);
	HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, green[0]);
	HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, red[0]);
	HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, blue[0]);
	HAL_Delay(5);
	HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, GPIO_PIN_SET);
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
	rw->dataLen = strlen((char*) rw->data);
	if (rw->address >= FLASH_A_DATA_START && rw->address < FLASH_A_DATA_END) {
		rw->flash->address = rw->address;
		rw->flash->data = rw->data;
		do {
			res = SDLOG_FLASH_Write(rw->flash);
			if (res != OK) {
				break;
			}
			rw->flash->data += 16;
			rw->flash->address += 16;
			rw->dataLen -= 16;
		} while (rw->dataLen > 0);
		rw->flash->data = rw->data;
		if (res == OK) {
			strncpy((char*) rw->data, "OK", 16);
		} else {
			strncpy((char*) rw->data, "ERROR READ", 16);
		}
	}
	if (rw->address >= SD_A_START && rw->address < SD_A_END) {
		rw->sd->address = rw->address;
		rw->sd->data = rw->data;
		do {
			res = SDLOG_SD_Write(rw->sd);
			if (res != OK) {
				break;
			}
			rw->sd->data += 16;
			rw->sd->address += 16;
			rw->dataLen -= 16;
		} while (rw->dataLen > 0);
		rw->sd->data = rw->data;
		if (res == OK) {
			strncpy((char*) rw->sd->data, "OK", 16);
		} else {
			strncpy((char*) rw->sd->data, "ERROR READ", 16);
		}
	}
	if (rw->address <= GPIO_A_START && rw->address >= GPIO_A_END) {
		rw->gpio->address = rw->address;
		rw->gpio->data = rw->data;
		res = SDLOG_GPIO_Set(rw->gpio);
	}
	if (rw->address >= SRAM_A_START && rw->address < SRAM_A_END) {
		rw->sram->address = rw->address;
		rw->sram->data = rw->data;
		do {
			res = SDLOG_SRAM_Write(rw->sram);
			if (res != OK) {
				break;
			}
			rw->sram->data += 16;
			rw->sram->address += 16;
			rw->dataLen -= 16;
		} while (rw->dataLen > 0);
		rw->sram->data = rw->data;
		if (res == OK) {
			strncpy((char*) rw->sram->data, "OK", 16);
		} else {
			strncpy((char*) rw->sram->data, "ERROR READ", 16);
		}
	}
	if (rw->address >= CMD_A_START && rw->address <= CMD_A_END) {
		//SDLOG_CMD_t *cmd = sd_cmd[(rw->address - CMD_A_START) / 0x10];
		//res = SDLOG_CMD_WRITE(cmd);
	}
	if (rw->address == SDLOG_A_Date_MCU) {
		rw->time->data = rw->data;
		res = SDLOG_Set_Date(rw->time);
	}
	if (rw->address == SDLOG_A_Time_MCU) {
		rw->time->data = rw->data;
		res = SDLOG_Set_Time(rw->time);
	}
	if (rw->address == SDLOG_A_AT_UART1) {
		SDLOG_UART_Transmit(sd_uart[0], (char*) rw->data);
		if (SDLOG_UART_Receive(sd_uart[0], "", 5000) == OK) {
			strcpy((char*) rw->data, (char*) sd_uart[0]->Buffer);//because I can't do anything
		} else {
			strcpy((char*) rw->data, "ERROR TIMEOUT");//because ERROR RANGE is never greater than data;
		}
	}
	if (rw->address == SDLOG_A_AT_UART2) {
		if (rw->data[0] == '\0') {
			HAL_UART_Transmit(sd_uart[1]->uart, rw->data, 1, 1000);
		} else {
			SDLOG_UART_Transmit(sd_uart[1], (char*) rw->data);
			if (SDLOG_UART_Receive(sd_uart[1], "", 5000) == OK) {
				strcpy((char*) rw->data, (char*) sd_uart[1]->Buffer);//because I can't do anything
			} else {
				strcpy((char*) rw->data, "ERROR TIMEOUT");//because ERROR RANGE is never greater than data;
			}
		}
	}
	if (rw->address == SDLOG_A_AT_UART3) {
		SDLOG_UART_Transmit(sd_uart[2], (char*) rw->data);
		if (SDLOG_UART_Receive(sd_uart[2], "", 5000) == OK) {
			strcpy((char*) rw->data, (char*) sd_uart[2]->Buffer);//because I can't do anything
		} else {
			strcpy((char*) rw->data, "ERROR TIMEOUT");//because ERROR RANGE is never greater than data;
		}
	}
	if (rw->address == SDLOG_A_MODBUS_SEND) {
		SDLOG_MODBUS_SEND(rw->data);
	}
	if (rw->address == SYS_A_SET_TIMEOUT) {
		timeout = atol((char*) rw->data);
		res = OK;
	}
	if (rw->address <= MEM_A_START && rw->address >= MEM_A_END) {
		int i = (rw->address - MEM_A_END) / 0x10;
		if (i < 4) {
			sd_mem->added[i] = atoi((char*) rw->data);
		} else {
			sd_mem->sent[i - 4] = atoi((char*) rw->data);
		}
		strncpy((char*) rw->data, "OK", 16);
		res = OK;
	}
	return res;
}
SDLOG_STATUS_t SDLOG_RW_Read(SDLOG_IO_t *rw) {
	//*(uint32_t*)SDLOG_A_Fcount = 706;
	assert(rw->data != NULL);
	SDLOG_STATUS_t res = EROR;
	if (rw->address == 0x7FFFFF77) {
		rw->address = SYS_A_BOOT;
	}
	if (rw->address % 0x10 != 0) {
		return EROR;
	}
	if (rw->address == SYS_A_BOOT) {
		rw->address = SDLOG_A_DFU;
		strcpy((char*) rw->data, "DFUStart");//because DFUStart is never greater than data;
		SDLOG_RW_Write(rw);
		NVIC_SystemReset();
	}
	if (rw->address == SYS_A_RESET) {
		NVIC_SystemReset();
	}
	if (rw->address == SYS_A_GET_BATT) {
		SDLOG_Get_Battery(0);
		strncpy((char*)rw->data,(char*)BATT,16);
		res = OK;
	}
	if (rw->address == SYS_A_GET_BATT_VOLTS) {
		SDLOG_Get_Battery(1);
		strncpy((char*)rw->data,(char*)BATT,16);
		res = OK;
	}
	if(rw->address == SDLOG_A_FIRMWARE_VERSION){
		strncpy((char*)rw->data,(char*)firmware,16);
		res = OK;
	}
	if(rw->address == SDLOG_A_Date_BUILD){
		strncpy((char*)rw->data,(char*)buildDate,16);
		res = OK;
	}
	if(rw->address == SDLOG_A_Time_BUILD){
		strncpy((char*)rw->data,(char*)buildTime,16);
		res = OK;
	}
	if(rw->address == SDLOG_A_Date_RESET){
		strncpy((char*)rw->data,(char*)resetDate,16);
		res = OK;
	}
	if(rw->address == SDLOG_A_Time_RESET){
		strncpy((char*)rw->data,(char*)resetTime,16);
		res = OK;
	}
	if(rw->address == SDLOG_A_Seconds_Res){
		seconds = 1;
		res = OK;
	}
	if(rw->address == SDLOG_A_SD_FORMAT){
		res = SDLOG_SD_Format(rw->sd);
	}
	if(rw->address == SDLOG_A_Last_data_0){
		sd_mem->sent[0] = sd_mem->added[0];
		res = OK;
	}
	if(rw->address == SDLOG_A_Last_data_1){
		sd_mem->sent[1] = sd_mem->added[1];
		res = OK;
	}
	if(rw->address == SDLOG_A_Last_data_2){
		sd_mem->sent[2] = sd_mem->added[2];
		res = OK;
	}
	if(rw->address == SDLOG_A_Last_data_3){
		sd_mem->sent[3] = sd_mem->added[3];
		res = OK;
	}
	if (rw->address < SDLOG_A_DELAY_50_ms || rw->address > SDLOG_A_DELAY_200_s) {
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, buzz[1]);
		HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, green[1]);
		HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, red[1]);
		HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, blue[1]);
		HAL_Delay(5);
		HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(RED_GPIO_Port, RED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(BLUE_GPIO_Port, BLUE_Pin, GPIO_PIN_SET);
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
	}
	if (rw->address >= FLASH_A_START && rw->address < FLASH_A_END) {
		rw->flash->address = rw->address;
		rw->flash->data = rw->data;
		res = SDLOG_FLASH_Read(rw->flash);
	}
	if (rw->address >= SD_A_START && rw->address < SD_A_END) {
		rw->sd->address = rw->address;
		rw->sd->data = rw->data;
		res = SDLOG_SD_Read(rw->sd);
	}
	if (rw->address <= GPIO_A_START && rw->address >= GPIO_A_END) {
		rw->gpio->address = rw->address;
		rw->gpio->data = rw->data;
		res = SDLOG_GPIO_Get(rw->gpio);
	}
	if (rw->address >= SRAM_A_START && rw->address < SRAM_A_END) {
		rw->sram->address = rw->address;
		rw->sram->data = rw->data;
		res = SDLOG_SRAM_Read(rw->sram);
	}
	if (rw->address >= CMD_A_START && rw->address <= CMD_A_END) {
		SDLOG_CMD_t *cmd = sd_cmd[(rw->address - CMD_A_START) / 0x10];
		res = SDLOG_CMD_CMD(cmd);
	}
	if (rw->address >= CMD_START_A_START && rw->address <= CMD_START_A_END) {
		SDLOG_CMD_t *cmd = sd_cmd[(rw->address - CMD_START_A_START) / 0x10];
		uint32_t addresTemp = rw->address;
		res = SDLOG_CMD_START(cmd);
		rw->address = addresTemp;
	}
	if (rw->address >= MODBUS_A_TX_RX_START && rw->address <= MODBUS_A_TX_RX_END) {
		SDLOG_MODBUS_t *mod = sd_modbus[(rw->address - MODBUS_A_TX_RX_START) / 0x10];
		mod->data = rw->data;
		res = SDLOG_MODBUS_TX_RX(mod);
	}
	if (rw->address >= MODBUS_A_SENSOR_START && rw->address <= MODBUS_A_SENSOR_END) {
		SDLOG_SENSOR_t *sen = sd_sensor[(rw->address - MODBUS_A_SENSOR_START) / 0x10];
		res = SDLOG_SENSOR_Read(sen);
	}
	if (rw->address >= sdlog_A_MODULE_0_ON && rw->address <= sdlog_A_MODULE_1_READ) {
		if (rw->address == sdlog_A_MODULE_0_ON) {
			res = SDLOG_MODULE_On(sd_module[0]);
		}
		if (rw->address == sdlog_A_MODULE_1_ON) {
			res = SDLOG_MODULE_On(sd_module[1]);
		}
		if (rw->address == sdlog_A_MODULE_0_OFF) {
			res = SDLOG_MODULE_Off(sd_module[0]);
		}
		if (rw->address == sdlog_A_MODULE_1_OFF) {
			res = SDLOG_MODULE_Off(sd_module[1]);
		}
		if (rw->address == sdlog_A_MODULE_0_READ) {
			res = SDLOG_MODULE_Read_All(sd_module[0]);
		}
		if (rw->address == sdlog_A_MODULE_1_READ) {
			res = SDLOG_MODULE_Read_All(sd_module[0]);
		}
	}
	if (rw->address >= SDLOG_A_BUZ_ON && rw->address <= SDLOG_A_RED_OFF) {
		if (rw->address == SDLOG_A_BUZ_ON) {
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, buzz[2]);
			res = OK;
		}
		if (rw->address == SDLOG_A_BUZ_OFF) {
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
			res = OK;
		}
		if (rw->address == SDLOG_A_GREEN_ON) {
			HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, green[5]);
			res = OK;
		}
		if (rw->address == SDLOG_A_GREEN_OFF) {
			HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
			res = OK;
		}
		if (rw->address == SDLOG_A_BLUE_ON) {
			HAL_GPIO_WritePin(GREEN_GPIO_Port, BLUE_Pin, blue[5]);
			res = OK;
		}
		if (rw->address == SDLOG_A_BLUE_OFF) {
			HAL_GPIO_WritePin(GREEN_GPIO_Port, BLUE_Pin, GPIO_PIN_SET);
			res = OK;
		}
		if (rw->address == SDLOG_A_RED_ON) {
			HAL_GPIO_WritePin(GREEN_GPIO_Port, RED_Pin, red[5]);
			res = OK;
		}
		if (rw->address == SDLOG_A_RED_OFF) {
			HAL_GPIO_WritePin(GREEN_GPIO_Port, RED_Pin, GPIO_PIN_SET);
			res = OK;
		}
	}
	if (rw->address >= SDLOG_A_DELAY_50_ms && rw->address <= SDLOG_A_DELAY_200_s) {
		if (rw->address == SDLOG_A_DELAY_50_ms) {
			HAL_Delay(50);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_100_ms) {
			HAL_Delay(100);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_200_ms) {
			HAL_Delay(200);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_500_ms) {
			HAL_Delay(500);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_1000_ms) {
			HAL_Delay(1000);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_2000_ms) {
			HAL_Delay(2000);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_5_s) {
			HAL_Delay(5000);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_10_s) {
			HAL_Delay(10000);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_20_s) {
			HAL_Delay(20000);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_50_s) {
			HAL_Delay(50000);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_100_s) {
			HAL_Delay(100000);
			res = OK;
		}
		if (rw->address == SDLOG_A_DELAY_200_s) {
			HAL_Delay(200000);
			res = OK;
		}
	}
	if (rw->address >= SDLOG_A_BUILD_REC_Topic && rw->address <= SDLOG_A_SET_SEND_STATUS_3) {
		switch (rw->address) {
			case SDLOG_A_BUILD_REC_Topic:
				res = SDLOG_Data_Build_REC_Topic(sd_mem, 0);
				strncpy((char*) rw->data, "OK", 16);
				sd_mem->data->recTopicLen = strlen((char*) sd_mem->data->rectopic);
				break;
			case SDLOG_A_BUILD_Topic_0:
				res = SDLOG_Data_Build_Topic(sd_mem, 0);
				sd_mem->data->topicLen[0] = strlen((char*) sd_mem->data->topic[0]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_BUILD_Topic_1:
				res = SDLOG_Data_Build_Topic(sd_mem, 1);
				sd_mem->data->topicLen[1] = strlen((char*) sd_mem->data->topic[1]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_BUILD_Topic_2:
				res = SDLOG_Data_Build_Topic(sd_mem, 2);
				sd_mem->data->topicLen[2] = strlen((char*) sd_mem->data->topic[2]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_BUILD_Topic_3:
				res = SDLOG_Data_Build_Topic(sd_mem, 3);
				sd_mem->data->topicLen[3] = strlen((char*) sd_mem->data->topic[3]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_BUILD_DATA_0:
				sd_mem->index = 0;
				res = SDLOG_Data_GET_Last(sd_mem, 0);
				sd_mem->data->dataLen[0] = strlen((char*) sd_mem->data->data[0]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_BUILD_DATA_1:
				sd_mem->index = 1;
				res = SDLOG_Data_GET_Last(sd_mem, 1);
				sd_mem->data->dataLen[1] = strlen((char*) sd_mem->data->data[1]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_BUILD_DATA_2:
				sd_mem->index = 2;
				res = SDLOG_Data_GET_Last(sd_mem, 2);
				sd_mem->data->dataLen[2] = strlen((char*) sd_mem->data->data[2]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_BUILD_DATA_3:
				sd_mem->index = 3;
				res = SDLOG_Data_GET_Last(sd_mem, 3);
				sd_mem->data->dataLen[3] = strlen((char*) sd_mem->data->data[3]);
				strncpy((char*) rw->data, "OK", 16);
				break;
			case SDLOG_A_GET_REC_TOPIC:
				strcpy((char*) rw->data, (char*) sd_mem->data->rectopic);//because rectopic is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_TOPIC_0:
				strcpy((char*) rw->data, (char*) sd_mem->data->topic[0]);//because topic is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_TOPIC_1:
				strcpy((char*) rw->data, (char*) sd_mem->data->topic[1]);//because topic is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_TOPIC_2:
				strcpy((char*) rw->data, (char*) sd_mem->data->topic[2]);//because topic is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_TOPIC_3:
				strcpy((char*) rw->data, (char*) sd_mem->data->topic[3]);//because topic is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_DATA_0:
				strcpy((char*) rw->data, (char*) sd_mem->data->data[0]);//because data is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_DATA_1:
				strcpy((char*) rw->data, (char*) sd_mem->data->data[1]);//because data is smaller than data
	 			res = OK;
				break;
			case SDLOG_A_GET_DATA_2:
				strcpy((char*) rw->data, (char*) sd_mem->data->data[2]);//because data is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_DATA_3:
				strcpy((char*) rw->data, (char*) sd_mem->data->data[3]);//because data is smaller than data
				res = OK;
				break;
			case SDLOG_A_GET_LEN_RECTOPIC:
				itoa(sd_mem->data->recTopicLen, (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_TOPIC_0:
				itoa(sd_mem->data->topicLen[0], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_TOPIC_1:
				itoa(sd_mem->data->topicLen[1], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_TOPIC_2:
				itoa(sd_mem->data->topicLen[2], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_TOPIC_3:
				itoa(sd_mem->data->topicLen[2], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_DATA_0:
				itoa(sd_mem->data->dataLen[0], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_DATA_1:
				itoa(sd_mem->data->dataLen[1], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_DATA_2:
				itoa(sd_mem->data->dataLen[2], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_GET_LEN_DATA_3:
				itoa(sd_mem->data->dataLen[3], (char*) rw->data, 10);
				res = OK;
				break;
			case SDLOG_A_SET_SEND_STATUS_0:
				res = SDLOG_SEND_Change_Status(sd_send, 0);
				break;
			case SDLOG_A_SET_SEND_STATUS_1:
				res = SDLOG_SEND_Change_Status(sd_send, 1);
				break;
			case SDLOG_A_SET_SEND_STATUS_2:
				res = SDLOG_SEND_Change_Status(sd_send, 2);
				break;
			case SDLOG_A_SET_SEND_STATUS_3:
				res = SDLOG_SEND_Change_Status(sd_send, 3);
				break;
		}
	}
	if (rw->address >= SDLOG_A_BUILD_REC_Topic_HEX && rw->address <= SDLOG_A_BUILD_DATA_3_HEX) {
		if (rw->address == SDLOG_A_BUILD_REC_Topic_HEX) {
			res = SDLOG_Data_Build_REC_Topic(sd_mem, 0);
			strncpy((char*) rw->data, "OK", 16);
			text2Hex(sd_mem->data->rectopic);
			sd_mem->data->recTopicLen = strlen((char*) sd_mem->data->rectopic);
		}
		if (rw->address == SDLOG_A_BUILD_Topic_0_HEX) {
			res = SDLOG_Data_Build_Topic(sd_mem, 0);
			text2Hex(sd_mem->data->topic[0]);
			sd_mem->data->topicLen[0] = strlen((char*) sd_mem->data->topic[0]);
			strncpy((char*) rw->data, "OK", 16);
		}
		if (rw->address == SDLOG_A_BUILD_Topic_1_HEX) {
			res = SDLOG_Data_Build_Topic(sd_mem, 1);
			text2Hex(sd_mem->data->topic[1]);
			sd_mem->data->topicLen[1] = strlen((char*) sd_mem->data->topic[1]);
			strncpy((char*) rw->data, "OK", 16);
		}
		if (rw->address == SDLOG_A_BUILD_Topic_2_HEX) {
			res = SDLOG_Data_Build_Topic(sd_mem, 2);
			text2Hex(sd_mem->data->topic[2]);
			sd_mem->data->topicLen[2] = strlen((char*) sd_mem->data->topic[2]);
			strncpy((char*) rw->data, "OK", 16);
		}
		if (rw->address == SDLOG_A_BUILD_Topic_3_HEX) {
			res = SDLOG_Data_Build_Topic(sd_mem, 3);
			text2Hex(sd_mem->data->topic[3]);
			sd_mem->data->topicLen[3] = strlen((char*) sd_mem->data->topic[3]);
			strncpy((char*) rw->data, "OK", 16);
		}
		if (rw->address == SDLOG_A_BUILD_DATA_0_HEX) {
			res = SDLOG_Data_GET_Last(sd_mem, 0);
			text2Hex(sd_mem->data->data[0]);
			sd_mem->data->dataLen[0] = strlen((char*) sd_mem->data->data[0]);
			strncpy((char*) rw->data, "OK", 16);
		}
		if (rw->address == SDLOG_A_BUILD_DATA_1_HEX) {
			res = SDLOG_Data_GET_Last(sd_mem, 1);
			text2Hex(sd_mem->data->data[1]);
			sd_mem->data->dataLen[1] = strlen((char*) sd_mem->data->data[1]);
			strncpy((char*) rw->data, "OK", 16);
		}
		if (rw->address == SDLOG_A_BUILD_DATA_2_HEX) {
			res = SDLOG_Data_GET_Last(sd_mem, 2);
			text2Hex(sd_mem->data->data[2]);
			sd_mem->data->dataLen[2] = strlen((char*) sd_mem->data->data[2]);
			strncpy((char*) rw->data, "OK", 16);
		}
		if (rw->address == SDLOG_A_BUILD_DATA_3_HEX) {
			res = SDLOG_Data_GET_Last(sd_mem, 3);
			text2Hex(sd_mem->data->data[3]);
			sd_mem->data->dataLen[3] = strlen((char*) sd_mem->data->data[3]);
			strncpy((char*) rw->data, "OK", 16);
		}
	}
	/*if(rw->address == SDLOG_A_REC_Action){
	 uint8_t temp_A[33];
	 res = OK;
	 memcpy((char*)temp_A,(char*)flash_read(sd_data->recData_Hex),16);
	 memcpy((char*)temp_A + 0x10,(char*)flash_read(sd_data->recData_Hex + 0x10),16);
	 rw->data = temp_A;
	 uint8_t* temp = (uint8_t*)strstr((char*)rw->data,"#");
	 *temp = '\0';
	 if(strchr((char*)rw->data,UART_SDLOG_SETTING_EQUAL) != NULL){//write
	 rw->address = strtol((char*)rw->data,NULL,16);
	 memcpy((char*)rw->data,strchr((char*)rw->data,UART_SDLOG_SETTING_EQUAL)+1,strlen((char*)rw->data));
	 res = SDLOG_RW_Write(rw);
	 }
	 else{//read
	 rw->address = strtol((char*)rw->data, NULL, 16);
	 res = SDLOG_RW_Read(rw);
	 }
	 }*/
	if (rw->address == SDLOG_A_REC_Action) {
		uint8_t temp_A[128];
		res = OK;
		memcpy((char*) temp_A, (char*) flash_read(sd_data->recData_Hex), 16);
		memcpy((char*) temp_A + 0x10, (char*) flash_read(sd_data->recData_Hex + 0x10), 16);
		memcpy((char*) temp_A + 0x20, (char*) flash_read(sd_data->recData_Hex + 0x20), 16);
		memcpy((char*) temp_A + 0x30, (char*) flash_read(sd_data->recData_Hex + 0x30), 16);
		memcpy((char*) temp_A + 0x40, (char*) flash_read(sd_data->recData_Hex + 0x40), 16);
		memcpy((char*) temp_A + 0x50, (char*) flash_read(sd_data->recData_Hex + 0x50), 16);
		memcpy((char*) temp_A + 0x60, (char*) flash_read(sd_data->recData_Hex + 0x60), 16);
		memcpy((char*) temp_A + 0x70, (char*) flash_read(sd_data->recData_Hex + 0x70), 16);

		rw->data = temp_A;
		uint8_t *temp = (uint8_t*) strstr((char*) rw->data, "#");
		*temp = '\0';
		int i;
		if (strchr((char*) rw->data, UART_SDLOG_SETTING_EQUAL) != NULL) { //write
			rw->address = strtol((char*) rw->data, NULL, 16);
			memcpy((char*) rw->data, strchr((char*) rw->data, UART_SDLOG_SETTING_EQUAL) + 1, strlen((char*) rw->data));
			for (i = strlen((char*) rw->data); i < 128; i++) {
				rw->data[i] = '\0';
			}
			SDLOG_RW_Write(rw);
		} else { //read
			rw->address = strtol((char*) rw->data, NULL, 16);
			SDLOG_RW_Read(rw);
		}
	}
	if (rw->address == SDLOG_A_REC_Action_Hex) {
		uint8_t temp_A[128];
		res = OK;
		//01234567890123456789012345678901234567890123456789abc max 54 for datarate 9    108/16
		memcpy((char*) temp_A, (char*) flash_read(sd_data->recData_Hex), 16);
		memcpy((char*) temp_A + 0x10, (char*) flash_read(sd_data->recData_Hex + 0x10), 16);
		memcpy((char*) temp_A + 0x20, (char*) flash_read(sd_data->recData_Hex + 0x20), 16);
		memcpy((char*) temp_A + 0x30, (char*) flash_read(sd_data->recData_Hex + 0x30), 16);
		memcpy((char*) temp_A + 0x40, (char*) flash_read(sd_data->recData_Hex + 0x40), 16);
		memcpy((char*) temp_A + 0x50, (char*) flash_read(sd_data->recData_Hex + 0x50), 16);
		memcpy((char*) temp_A + 0x60, (char*) flash_read(sd_data->recData_Hex + 0x60), 16);
		memcpy((char*) temp_A + 0x70, (char*) flash_read(sd_data->recData_Hex + 0x70), 16);
		Hex2Text(temp_A);
		rw->data = temp_A;
		uint8_t *temp = (uint8_t*) strstr((char*) rw->data, "#");
		*temp = '\0';
		int i;
		if (strchr((char*) rw->data, UART_SDLOG_SETTING_EQUAL) != NULL) { //write
			rw->address = strtol((char*) rw->data, NULL, 16);
			memcpy((char*) rw->data, strchr((char*) rw->data, UART_SDLOG_SETTING_EQUAL) + 1, strlen((char*) rw->data));
			for (i = strlen((char*) rw->data); i < 128; i++) {
				rw->data[i] = '\0';
			}
			SDLOG_RW_Write(rw);
		} else { //read
			rw->address = strtol((char*) rw->data, NULL, 16);
			SDLOG_RW_Read(rw);
		}
	}
	if (rw->address == SDLOG_A_Date_MCU) {
		rw->time->data = rw->data;
		res = SDLOG_Get_Date(rw->time);
	}
	if (rw->address == SDLOG_A_Time_MCU) {
		rw->time->data = rw->data;
		res = SDLOG_Get_Time(rw->time);
	}
	if (rw->address == SYS_Seconds) {
		sprintf((char*) rw->data, "%d", (int)seconds);//OK
		int i;
		for (i = strlen((char*) rw->data); i < 16; i++) {
			rw->data[i] = '\0';
		}
	}
	if (rw->address == SDLOG_A_USB_DEBUG) {
		usbDebug = 1;
		res = OK;
	}
	if (rw->address == SDLOG_A_USB_DEBUG_OFF) {
		usbDebug = 0;
		res = OK;
	}
	if (rw->address <= MEM_A_START && rw->address >= MEM_A_END) {
		int i = (rw->address - MEM_A_END) / 0x10;
		if (i < 4) {
			itoa((int) sd_mem->added[i], (char*) rw->data, 10);
		} else {
			itoa((int) sd_mem->sent[i - 4], (char*) rw->data, 10);
		}
		for (i = strlen((char*) rw->data); i < 16; i++) {
			rw->data[i] = '\0';
		}
		res = OK;
	}
	if (rw->address == SDLOG_A_ID) {
		res = getID(rw->data);
	}
	if (rw->address == SYS_UART_DEBUG_1) {
		sd_uart[0]->settingUartBool = 1;
	}
	if (rw->address == SYS_UART_DEBUG_2) {
		sd_uart[1]->settingUartBool = 2;
	}
	if (rw->address == SYS_UART_DEBUG_3) {
		sd_uart[2]->settingUartBool = 3;
	}
	if (rw->address == SDLOG_A_GPIO_INIT) {
		res = SDLOG_GPIO_Init(sd_gpio);
	}
	if (rw->address == SDLOG_A_GPIO_DEINIT) {
		res = SDLOG_GPIO_DeInit(sd_gpio);
	}
	if (rw->address == SDLOG_A_SLEEP) {
		res = SDLOG_SLEEP_Sleep(sd_sleep);
	}
	if (rw->address == SDLOG_A_MEMORY_WRITE_0) {
		res = SDLOG_MEMORY_Write(sd_mem, 0);
	}
	if (rw->address == SDLOG_A_MEMORY_WRITE_1) {
		res = SDLOG_MEMORY_Write(sd_mem, 1);
	}
	if (rw->address == SDLOG_A_MEMORY_WRITE_2) {
		res = SDLOG_MEMORY_Write(sd_mem, 2);
	}
	if (rw->address == SDLOG_A_MEMORY_WRITE_3) {
		res = SDLOG_MEMORY_Write(sd_mem, 3);
	}
	return res;
}
SDLOG_STATUS_t SDLOG_RW_Command(SDLOG_IO_t *rw) {
	//*(uint32_t*)SDLOG_A_Fcount = 707;
	SDLOG_STATUS_t res = EROR;
	uint8_t *temp = (uint8_t*) strstr((char*) rw->data, "#");
	*temp = '\0';
	int i;
	if (strchr((char*) rw->data, UART_SDLOG_SETTING_EQUAL) != NULL) { //write
		rw->address = strtol((char*) rw->data, NULL, 16);
		memcpy((char*) rw->data, strchr((char*) rw->data, UART_SDLOG_SETTING_EQUAL) + 1, strlen((char*) rw->data));
		for (i = strlen((char*) rw->data); i < 128; i++) {
			rw->data[i] = '\0';
		}
		res = SDLOG_RW_Write(rw);
	} else { //read
		rw->address = strtol((char*) rw->data, NULL, 16);
		res = SDLOG_RW_Read(rw);
	}
	mySeconds = seconds - secondsIncrement;
	return res;
}

SDLOG_STATUS_t SDLOG_RW_SET_FLASH(SDLOG_IO_t *rw, SDLOG_FLASH_t *flash) {
	*(uint32_t*)SDLOG_A_Fcount = 708;
	LOG_INIT(__func__, RUN);
	rw->flash = flash;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_RW_SET_SD(SDLOG_IO_t *rw, SDLOG_SD_t *sd) {
	*(uint32_t*)SDLOG_A_Fcount = 709;
	LOG_INIT(__func__, RUN);
	rw->sd = sd;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_RW_SET_GPIO(SDLOG_IO_t *rw, SDLOG_GPIO_t *gpio) {
	*(uint32_t*)SDLOG_A_Fcount = 710;
	LOG_INIT(__func__, RUN);
	rw->gpio = gpio;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_RW_SET_SRAM(SDLOG_IO_t *rw, SDLOG_SRAM_t *sram) {
	*(uint32_t*)SDLOG_A_Fcount = 711;
	LOG_INIT(__func__, RUN);
	rw->sram = sram;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_RW_SET_Time(SDLOG_IO_t *rw, SDLOG_Time_t *time) {
	*(uint32_t*)SDLOG_A_Fcount = 712;
	LOG_INIT(__func__, RUN);
	rw->time = time;
	LOG_INIT(__func__, OK);
	return OK;
}

