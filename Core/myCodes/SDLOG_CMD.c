/*
 * SDLOG_CMD.c
 *
 *  Created on: Apr 15, 2024
 *      Author: pcbde
 */
#include "SDLOG_CMD.h"
#include "SDLog_Uart.h"
#include "SDLOG_Data.h"
#include "SDLOG_IO.h"
#include "SDLOG_Sleep.h"
#include "SDLOG_GPIO.h"

SDLOG_CMD_t* SDLOG_CMD_Create(int index) {
	*(uint32_t*)SDLOG_A_Fcount = 301;
	LOG_INIT(__func__, RUN);
	SDLOG_CMD_t *cmd = (SDLOG_CMD_t*) malloc(sizeof(SDLOG_CMD_t));
	cmd->index = index;
	LOG_INIT(__func__, OK);
	return cmd;
}
SDLOG_STATUS_t SDLOG_CMD_Delete(SDLOG_CMD_t *cmd) {
	*(uint32_t*)SDLOG_A_Fcount = 302;
	LOG_INIT(__func__, RUN);
	free(cmd);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_CMD_Init(SDLOG_CMD_t *cmd) {
	*(uint32_t*)SDLOG_A_Fcount = 303;
	LOG_INIT(__func__, RUN);
	uint8_t temp_A[20];
	uint8_t temp_A2[20];
	strcpy((char*) temp_A, (char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 0)));//because flash_read is smaller than data
	temp_A2[0] = temp_A[0];
	temp_A2[1] = temp_A[1];
	temp_A2[2] = '\0';
	cmd->type = atoi((char*) temp_A2);
	temp_A2[0] = temp_A[2];
	temp_A2[1] = temp_A[3];
	temp_A2[2] = temp_A[4];
	temp_A2[3] = temp_A[5];
	temp_A2[4] = '\0';
	cmd->repeat = atoi((char*) temp_A2);
	temp_A2[0] = temp_A[6];
	temp_A2[1] = temp_A[7];
	temp_A2[2] = temp_A[8];
	temp_A2[3] = temp_A[9];
	temp_A2[4] = temp_A[10];
	temp_A2[5] = temp_A[11];
	temp_A2[6] = '\0';
	cmd->timeout = atoi((char*) temp_A2);
	temp_A2[0] = temp_A[12];
	temp_A2[1] = temp_A[13];
	temp_A2[2] = temp_A[14];
	temp_A2[3] = temp_A[15];
	temp_A2[4] = '\0';
	cmd->delay = atoi((char*) temp_A2);
	cmd->command_Str = SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 1);
	cmd->response_Str = SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 2);
	cmd->store_Hex = strtol((char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 3)), NULL, 16);
	cmd->store_Format_Str = SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 4);
	cmd->check_Hex = strtol((char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 5)), NULL, 16);
	cmd->uncheck_Hex = strtol((char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 6)), NULL, 16);
	cmd->name_str = SDLOG_ADRESS_get(SDLOG_A_CMD_Field, SDLOG_A_CMD_Field_Count, SDLOG_A_CMD_Field_Index, cmd->index, 7);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_CMD_DeInit(SDLOG_CMD_t *cmd) {
  UNUSED(cmd);
	*(uint32_t*)SDLOG_A_Fcount = 304;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_CMD_CMD(SDLOG_CMD_t *cmd) {
	*(uint32_t*)SDLOG_A_Fcount = 305;
	LOG_CMD(cmd, RUN);
	int count;
	SDLOG_STATUS_t res = OK;
	static uint8_t temp_A[1024];
	uint8_t temp_A2[20];
	uint8_t temp_A3[20];
	SDLOG_CMD_Init(cmd);
	if (cmd->type > 0) {
		memcpy(temp_A, (char*) (cmd->command_Str), 16);
		memcpy(temp_A2, (char*) (cmd->response_Str), 16);
		memcpy(temp_A3, (char*) (cmd->store_Format_Str), 16);
		switch (cmd->type) {
		case 1: //just send
			SDLOG_DATA_FILL(temp_A, cmd->mem);
			if (strlen((char*) temp_A) > 0) {
				SDLOG_UART_Transmit(cmd->uart, (char*) temp_A);
				while (cmd->uart->TransmitCompleteBool == 0)
					;
			}
			HAL_Delay(cmd->delay);
			res = OK;
			break;
		case 2: //receieve
			res = SDLOG_UART_Receive(cmd->uart, (char*) temp_A2, cmd->timeout);
			HAL_Delay(cmd->delay);
			break;
		case 3: //send and receieve
			SDLOG_DATA_FILL(temp_A, cmd->mem);
			SDLOG_UART_Transmit(cmd->uart, (char*) temp_A);
			res = SDLOG_UART_Receive(cmd->uart, (char*) temp_A2, cmd->timeout);
			HAL_Delay(cmd->delay);
			break;
		case 4: //send and receive until
			SDLOG_DATA_FILL(temp_A, cmd->mem);
			count = 0;
			while (count < cmd->repeat) {
				SDLOG_UART_Transmit(cmd->uart, (char*) temp_A);
				if (SDLOG_UART_Receive(cmd->uart, (char*) temp_A2, cmd->timeout) == OK) {
					HAL_Delay(cmd->delay);
					res = OK;
					break;
				}
				count++;
			}
			if (count == cmd->repeat) {
				HAL_Delay(cmd->delay);
				res = EROR;
			}
			break;
		case 5: //send and receive and store
			res = EROR;
			SDLOG_DATA_FILL(temp_A, cmd->mem);
			SDLOG_UART_Transmit(cmd->uart, (char*) temp_A);
			if (SDLOG_UART_Receive(cmd->uart, (char*) temp_A2, cmd->timeout) == OK) {
				if (SDLOG_DATA_GET(cmd->uart->Buffer, temp_A3, 0) == OK) {
					cmd->mem->io->data = cmd->uart->Buffer;
					cmd->mem->io->address = cmd->store_Hex;
					res = SDLOG_RW_Write(cmd->mem->io);
				}
			}
			HAL_Delay(cmd->delay);
			break;
		case 6: //read
			cmd->mem->io->address = strtol((char*) temp_A, NULL, 16);
			cmd->mem->io->data = temp_A2;
			res = SDLOG_RW_Read(cmd->mem->io);
			HAL_Delay(cmd->delay);
			break;
		case 7: //send and receive hex until and store
			res = EROR;
			SDLOG_DATA_FILL(temp_A, cmd->mem);
			SDLOG_UART_Transmit(cmd->uart, (char*) temp_A);
			if (SDLOG_UART_Receive(cmd->uart, (char*) temp_A2, cmd->timeout) == OK) {
				if (SDLOG_DATA_GET(cmd->uart->Buffer, temp_A3, 2) == OK) {
					Hex2Text(cmd->uart->Buffer);
					cmd->mem->io->data = cmd->uart->Buffer;
					cmd->mem->io->address = cmd->store_Hex;
					res = SDLOG_RW_Write(cmd->mem->io);
				}
			}
			HAL_Delay(cmd->delay);
			break;
    case 8:
      if(strstr((char*)cmd->uart->Buffer,(char*)temp_A2) != 0){
        res = OK;
      }
      else{
        res = EROR;
      }
      break;
    case 10:
      __NOP();
      break;
		}
	}
  else{
    SDLOG_GPIO_DeInit(sd_gpio);
    SDLOG_SLEEP_Sleep(sd_sleep);
    SDLOG_GPIO_Init(sd_gpio);
  }
	LOG_CMD(cmd, res);
	return res;
}
int SDLOG_GET_CMD(uint32_t address) {
	*(uint32_t*)SDLOG_A_Fcount = 306;
	LOG_INIT(__func__, RUN);
	if(address == 0){
		return -1;
	}
	int index = (address - SDLOG_A_CMD_Access ) / 0x10;
	if (index >= 0 && index < 400) {
		return index;
	}
	else{
		return -1;
	}
	LOG_INIT(__func__, OK);
}
SDLOG_STATUS_t SDLOG_CMD_START(SDLOG_CMD_t *cmd) {
	*(uint32_t*)SDLOG_A_Fcount = 307;
	LOG_INIT(__func__, RUN);
	SDLOG_STATUS_t res = OK;
	SDLOG_STATUS_t res2 = OK;
	int index = cmd->index;
	do {
		if(cmd->check_Hex == 0x70001820){
			__NOP();
		}
		res2 = SDLOG_CMD_CMD(sd_cmd[index]);
		if (res2 == OK) {
			index = SDLOG_GET_CMD(sd_cmd[index]->check_Hex);
		} else {
			index = SDLOG_GET_CMD(sd_cmd[index]->uncheck_Hex);
			res = res2;
		}
	} while (index > 0);
	LOG_INIT(__func__, OK);
	return res;
}
SDLOG_STATUS_t SDLOG_CMD_Set_MEM(SDLOG_CMD_t *cmd, SDLOG_MEMORY_t *mem) {
	*(uint32_t*)SDLOG_A_Fcount = 308;
	LOG_INIT(__func__, RUN);
	cmd->mem = mem;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_CMD_Set_UART(SDLOG_CMD_t *cmd, SDLOG_UART_t *uart) {
	*(uint32_t*)SDLOG_A_Fcount = 309;
	LOG_INIT(__func__, RUN);
	cmd->uart = uart;
	LOG_INIT(__func__, OK);
	return OK;
}
