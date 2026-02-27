/*
 * SDLOG_SEND.c
 *
 *  Created on: Apr 5, 2024
 *      Author: pcbde
 */

#include "SDLOG_SEND.h"
#include "SDLOG_Memory.h"
#include "SDLOG_Data.h"
#include "usbd_cdc_if.h"
#include "SDLog_Uart.h"

SDLOG_STATUS_t SDLOG_SEND_SEND_SEND(SDLOG_SEND_t* send);
SDLOG_SEND_t* SDLOG_SEND_Create(void){
	*(uint32_t*)SDLOG_A_Fcount = 1201;
	LOG_INIT(__func__, RUN);
	SDLOG_SEND_t* send = (SDLOG_SEND_t*)malloc(sizeof(SDLOG_SEND_t));
	LOG_INIT(__func__, OK);
	return send;
}
SDLOG_STATUS_t SDLOG_SEND_Delete(SDLOG_SEND_t* sd_send){
  UNUSED(sd_send);
	*(uint32_t*)SDLOG_A_Fcount = 1202;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SEND_Init(SDLOG_SEND_t* sd_send){
	*(uint32_t*)SDLOG_A_Fcount = 1203;
	LOG_INIT(__func__, RUN);
	int i;
	for(i=0;i<4;i++){
		sd_send->type_Str[i] = SDLOG_ADRESS_get(SDLOG_A_Send_Field, SDLOG_A_Send_Field_Count, SDLOG_A_Send_Field_Index, i, 1);
		sd_send->repeat[i] = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Send_Field, SDLOG_A_Send_Field_Count, SDLOG_A_Send_Field_Index, i, 2)));
	}
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SEND_DeInit(SDLOG_SEND_t* sd_send){
  UNUSED(sd_send);
	*(uint32_t*)SDLOG_A_Fcount = 1204;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SEND_Change_Status(SDLOG_SEND_t* sd_send,int i){
	*(uint32_t*)SDLOG_A_Fcount = 1205;
	LOG_INIT(__func__, RUN);
	assert(sd_send->mem->io->data != NULL);
	uint8_t temp_A[20];
	if(strstr((char*)flash_read(sd_send->mem->data->ACQ_Buffer_Str[i]),"NONE") == NULL){
		sd_send->mem->io->data = temp_A;
		strcpy((char*)sd_send->mem->io->data,"ADDED/SENT");//because ADDED/SENT is smaller than data
		sd_send->mem->io->address = sd_send->mem->addressStart[i] + ((sd_send->mem->len[i] * (sd_send->mem->sent[i])))*0x10;
		if(SDLOG_RW_Write(sd_send->mem->io) == OK){
			sd_send->mem->sent[i] ++;
			LOG_INIT(__func__, OK);
			return OK;
		}
	}
	else{
		sd_send->mem->sent[i] ++;
		LOG_INIT(__func__, OK);
		return OK;
	}
	LOG_INIT(__func__, EROR);
	return EROR;
}
SDLOG_STATUS_t SDLOG_SEND_SEND(SDLOG_SEND_t* sd_send,int index){
	*(uint32_t*)SDLOG_A_Fcount = 1206;
	LOG_INIT(__func__, RUN);
	assert(sd_send->mem->io->data != NULL);
	int i = index;
	char temp_A[20];
	int toBeSent;
	CDC_Transmit_FS((uint8_t*)"", 0);//Bug in CDC
	strncpy(temp_A,(char*)flash_read(sd_send->mem->data->name_Str[i]),16);
	if(strlen(temp_A) > 0){
		if(sd_send->mem->data->ACQ_Buffer_Str[i] > 0){
			if(strstr((char*)flash_read(sd_send->mem->data->ACQ_Buffer_Str[i]),"NONE") == NULL){
				sd_send->mem->index = i;
				toBeSent = sd_send->mem->added[i] - sd_send->mem->sent[i];
				if(strstr((char*)flash_read(sd_send->mem->data->ACQ_Buffer_Str[i]),"FIFO") != NULL){
					while(toBeSent > 0){
						sd_send->mem->current[i] = sd_send->mem->sent[i];
						SDLOG_Data_Build_Data(sd_send->mem->data,sd_send->mem,i);
						if(SDLOG_SEND_SEND_SEND(sd_send) == OK){
							strcpy((char*)sd_send->mem->io->data,"ADDED/SENT");//because ADDED/SENT is smaller than data
							sd_send->mem->io->address = sd_send->mem->addressStart[i] + ((sd_send->mem->len[i] * (sd_send->mem->sent[i])))*0x10;
							if(SDLOG_RW_Write(sd_send->mem->io) == OK){
								sd_send->mem->sent[i] ++;
								toBeSent = sd_send->mem->added[i] - sd_send->mem->sent[i];
							}
						}
						else{
							LOG_INIT(__func__, EROR);
							return EROR;
						}
					}
				}
				if(strstr((char*)flash_read(sd_send->mem->data->ACQ_Buffer_Str[i]),"FISFO") != NULL){
					sd_send->mem->current[i] = sd_send->mem->added[i]-1;
					SDLOG_Data_Build_Data(sd_send->mem->data,sd_send->mem,i);
					if(SDLOG_SEND_SEND_SEND(sd_send) == OK){
						strcpy((char*)sd_send->mem->io->data,"ADDED/SENT");//because ADDED/SENT is smaller than data
						sd_send->mem->io->address = sd_send->mem->addressStart[i] + ((sd_send->mem->len[i] * (sd_send->mem->sent[i])))*0x10;
						if(SDLOG_RW_Write(sd_send->mem->io) == OK){
							toBeSent = sd_send->mem->added[i] - sd_send->mem->sent[i];
							while(toBeSent > 1){
								sd_send->mem->current[i] = sd_send->mem->sent[i];
								SDLOG_Data_Build_Data(sd_send->mem->data,sd_send->mem,i);
								if(SDLOG_SEND_SEND_SEND(sd_send) == OK){
									strcpy((char*)sd_send->mem->io->data,"ADDED/SENT");//because ADDED/SENT is smaller than data
									sd_send->mem->io->address = sd_send->mem->addressStart[i] + ((sd_send->mem->len[i] * (sd_send->mem->sent[i])))*0x10;
									if(SDLOG_RW_Write(sd_send->mem->io) == OK){
										sd_send->mem->sent[i] ++;
										toBeSent = sd_send->mem->added[i] - sd_send->mem->sent[i];
									}
								}
								else{
									LOG_INIT(__func__, EROR);
									return EROR;
								}
							}
						}
					}
					else{
						LOG_INIT(__func__, EROR);
						return EROR;
					}
				}
			}
		}
	}
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SEND_Set_MEM(SDLOG_SEND_t* sd_send,SDLOG_MEMORY_t* sd_mem){
	*(uint32_t*)SDLOG_A_Fcount = 1207;
	LOG_INIT(__func__, RUN);
	sd_send->mem = sd_mem;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SEND_SEND_SEND(SDLOG_SEND_t* send){
	*(uint32_t*)SDLOG_A_Fcount = 1208;
	LOG_INIT(__func__, RUN);
	assert(sd_send->mem->io->data != NULL);
	uint8_t temp_A[1024];
	int len;
	int count = 0;
	memset(temp_A,0,1024);
	strncpy((char*)temp_A,(char*)send->mem->data->data[send->mem->index],1024);
	len = strlen((char*)temp_A);
	while(count  < send->repeat[send->mem->index]){
		if(strstr((char*)flash_read(send->type_Str[send->mem->index]),"USB") != NULL){
			CDC_Transmit_FS((uint8_t*)"", 0);//Bug in CDC
			if(CDC_Transmit_FS(temp_A, len) == USBD_OK){
				break;
			}
		}
		if(strstr((char*)flash_read(send->type_Str[send->mem->index]),"USART1") != NULL){
			SDLOG_UART_Transmit(sd_uart[0], (char*)temp_A);
			break;
		}
		if(strstr((char*)flash_read(send->type_Str[send->mem->index]),"0x") != NULL){
			send->mem->io->address = strtol((char*)flash_read(send->type_Str[send->mem->index]),NULL,16);
			send->mem->io->data = temp_A;
			SDLOG_RW_Write(send->mem->io);
			break;
		}
		count ++;
	}
	if(count == send->repeat[send->mem->index]){
		LOG_INIT(__func__, EROR);
		return EROR;
	}
	LOG_INIT(__func__, OK);
	return OK;
}
