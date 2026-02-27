/*
 * SDLOG_MODBUS.c
 *
 *  Created on: Mar 6, 2024
 *      Author: pcbde
 */


#include "SDLOG_MODBUS.h"
#include "SDLog_Uart.h"
#include "SDLOG_IO.h"
#include "SDLOG_MODULE.h"
#include "SDLOG_Data.h"


uint8_t SDLOG_LRC_Calculate(uint8_t* data,int len);

SDLOG_MODBUS_t* SDLOG_MODBUS_Create(int index){
	*(uint32_t*)SDLOG_A_Fcount = 901;
	LOG_INIT(__func__, RUN);
	SDLOG_MODBUS_t *mod = (SDLOG_MODBUS_t*)malloc(sizeof(SDLOG_MODBUS_t));
	mod->index = index;
	LOG_INIT(__func__, OK);
	return mod;
}
SDLOG_STATUS_t SDLOG_MODBUS_Init(SDLOG_MODBUS_t* modbus){
	*(uint32_t*)SDLOG_A_Fcount = 902;
	LOG_INIT(__func__, RUN);

	modbus->commandName_String = SDLOG_ADRESS_get(SDLOG_A_Modbus_Field, SDLOG_A_Modbus_Field_Count, SDLOG_A_Modbus_Field_Index, modbus->index, 0);
	modbus->command_String = SDLOG_ADRESS_get(SDLOG_A_Modbus_Field, SDLOG_A_Modbus_Field_Count, SDLOG_A_Modbus_Field_Index, modbus->index, 1);
	modbus->store_Hex = strtol((char*)flash_read((SDLOG_ADRESS_get(SDLOG_A_Modbus_Field, SDLOG_A_Modbus_Field_Count, SDLOG_A_Modbus_Field_Index, modbus->index, 2))),NULL,16);
	modbus->format_String = SDLOG_ADRESS_get(SDLOG_A_Modbus_Field, SDLOG_A_Modbus_Field_Count, SDLOG_A_Modbus_Field_Index, modbus->index, 3);
	modbus->calc_String = SDLOG_ADRESS_get(SDLOG_A_Modbus_Field, SDLOG_A_Modbus_Field_Count, SDLOG_A_Modbus_Field_Index, modbus->index, 4);
	LOG_INIT(__func__, OK);

	return OK;
}
SDLOG_STATUS_t SDLOG_MODBUS_DeInit(SDLOG_MODBUS_t* modbus){
  UNUSED(modbus);
	*(uint32_t*)SDLOG_A_Fcount = 903;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODBUS_Delete(SDLOG_MODBUS_t* modbus){
  UNUSED(modbus);
	*(uint32_t*)SDLOG_A_Fcount = 904;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODBUS_SET_Uart(SDLOG_MODBUS_t* modbus,SDLOG_UART_t* uart){
	*(uint32_t*)SDLOG_A_Fcount = 905;
	LOG_INIT(__func__, RUN);
	modbus->uart = uart;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODBUS_SET_CRC(SDLOG_MODBUS_t* modbus,CRC_HandleTypeDef* crc){
	*(uint32_t*)SDLOG_A_Fcount = 906;
	LOG_INIT(__func__, RUN);
	modbus->crc = crc;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MODBUS_SET_IO(SDLOG_MODBUS_t* modbus,SDLOG_IO_t* io){
	*(uint32_t*)SDLOG_A_Fcount = 907;
	LOG_INIT(__func__, RUN);
	modbus->io = io;
	LOG_INIT(__func__, OK);
	return OK;
}

//type(1 byte)/timeout seconds(1 byte)/data(16 bytes)
//type 1 -> hex with CRC
//type 2 -> hex without CRC (MCU will add CRC)
//type 3 -> ASCII with CRC
//type 4 -> ASCII without CRC (MCU will add CRC)
SDLOG_STATUS_t SDLOG_MODBUS_SEND(uint8_t* data){
	*(uint32_t*)SDLOG_A_Fcount = 908;
	LOG_INIT(__func__, RUN);
	assert(data != NULL);
	SDLOG_MODULE_On(sd_module[1]);
	int type = data[0] - 0x30;
	int timeout = (data[1] - 0x30)*100;
	uint8_t temp_A2[128];
	memcpy(temp_A2,(data+2),128);
	uint8_t temp_A[10];
	uint8_t temp_A3[128];
	int len = strlen((char*)temp_A2);
	int i;
  unsigned int val;
	if(type == 1 || type == 2){//hex
		for(i=0;i<len;i+=2){
			temp_A[0] = temp_A2[i];
			temp_A[1] = temp_A2[i+1];
			temp_A[2] = '\0';
			temp_A2[i/2] = strtol((char*)temp_A, NULL, 16);
		}
		len = len/2;
		if(type == 2){
			sd_modbus[0]->crcValue = HAL_CRC_Calculate(sd_modbus[0]->crc, (uint32_t*)temp_A2, len);
			temp_A2[len] = sd_modbus[0]->crcValue;
			temp_A2[len+1] = (sd_modbus[0]->crcValue >> 8);
			len +=2;
		}
		HAL_UART_Transmit(sd_modbus[0]->uart->uart, temp_A2, len, timeout);
		if(SDLOG_UART_Receive(sd_modbus[0]->uart, "", timeout) == OK){
			for(i=0;i<(int)sd_modbus[0]->uart->CHAR_Counter;i++){
				sprintf((char*)data + (2*i),"%2X",(unsigned int)sd_modbus[0]->uart->Buffer[i]);
				//sprintf((char*)data + (2*i),"%02X",sd_modbus[0]->uart->Buffer[i]);//OK
			}
			LOG_INIT(__func__, OK);
			return OK;
		}
		else{
			strncpy((char*)data,"ERROR TIMEOUT",16);
			LOG_INIT(__func__, EROR);
			return EROR;
		}
	}
	if(type == 3 || type == 4){
		len = len/2;
		if(type == 4){
			for(i=0;i<8;i++){
				sscanf((char*)temp_A2 + (2*i),"%2X",&val);
        temp_A3[i] = val;
				//sscanf((char*)temp_A2 + (2*i),"%02X",(unsigned int*)&temp_A3[i]);
			}
			sd_modbus[0]->crcValue = SDLOG_LRC_Calculate(temp_A3, len);
			sprintf((char*)temp_A,"%2X",(unsigned int)sd_modbus[0]->crcValue);
			//sprintf((char*)temp_A,"%02X",sd_modbus[0]->crcValue);
			len *= 2;
			temp_A2[len] = temp_A[0];
			temp_A2[len+1] = temp_A[1];
			len += 2;
		}
		if(type == 3){
			len *= 2;
		}
		HAL_UART_Transmit(sd_modbus[0]->uart->uart, (uint8_t*)":", 1, timeout);
		HAL_UART_Transmit(sd_modbus[0]->uart->uart, temp_A2, len, timeout);
		HAL_UART_Transmit(sd_modbus[0]->uart->uart, (uint8_t*)"\r\n", 2, timeout);
		if(SDLOG_UART_Receive(sd_modbus[0]->uart, "", timeout) == OK){
			strcpy((char*)data,(char*)sd_modbus[0]->uart->Buffer);//I can't do nothing about it
			LOG_INIT(__func__, OK);
			return OK;
		}
		else{
			strncpy((char*)data,"ERROR TIMEOUT",16);//because ERROR TIMEOUT is smaller than data
			LOG_INIT(__func__, EROR);
			return EROR;
		}
	}
	SDLOG_MODULE_Off(sd_module[1]);
	LOG_INIT(__func__, EROR);
	return EROR;
}
SDLOG_STATUS_t SDLOG_MODBUS_TX_RX(SDLOG_MODBUS_t* modbus){
	*(uint32_t*)SDLOG_A_Fcount = 909;
	LOG_INIT(__func__, RUN);
	SDLOG_MODBUS_Init(modbus);
	modbus->data = modbus->uart->Buffer;
	modbus->calc = modbus->uart->Buffer;
	SDLOG_STATUS_t res = EROR;
	uint8_t temp_A[40];
	int i;
  unsigned int val;

	memcpy(modbus->data,(char*)flash_read(modbus->command_String),16);
	memcpy(modbus->data + 0x10,(char*)flash_read(modbus->calc_String + 0x40),16);
	memcpy(modbus->data + 0x20,(char*)flash_read(modbus->calc_String + 0x50),16);
	memcpy(modbus->data + 0x30,(char*)flash_read(modbus->calc_String + 0x60),16);

	modbus->dataLength = strlen((char*)modbus->data)/2;

	if(modbus->dataLength == 0){
		SDLOG_MODBUS_Calculate(modbus);
		modbus->io->data = modbus->data;
		modbus->io->address = modbus->store_Hex;
		SDLOG_RW_Write(modbus->io);
		res = OK;
	}
	else{
		////////////////////////////////////////////////////////////////////////////////////
		if(strstr((char*)flash_read(modbus->protocol),"MODBUS RTU") != NULL){
			for(i=0;i<32;i++){
				sscanf((char*)modbus->data + (2*i),"%2X",&val);
        modbus->data[i] = val;
				//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&modbus->data[i]);
			}
			modbus->crcValue = HAL_CRC_Calculate(modbus->crc, (uint32_t*)modbus->data, modbus->dataLength);
			modbus->data[modbus->dataLength] = (uint8_t)modbus->crcValue;
			modbus->data[modbus->dataLength + 1] = (uint8_t)(modbus->crcValue >> 8);
			modbus->dataLength = modbus->dataLength + 2;
			HAL_UART_Transmit(modbus->uart->uart, modbus->data, modbus->dataLength, 1000);
			if(SDLOG_UART_Receive(modbus->uart, "", modbus->modbus_timeout) == OK){
				modbus->dataLength = (int)modbus->data[2] + 3;
				modbus->crcValue = HAL_CRC_Calculate(modbus->crc, (uint32_t*)modbus->data, modbus->dataLength);
				if(modbus->crcValue == ((modbus->data[modbus->dataLength + 1] << 8) + (modbus->data[modbus->dataLength]))){
					SDLOG_MODBUS_Calculate(modbus);
					modbus->io->data = modbus->data;
					modbus->io->address = modbus->store_Hex;
					SDLOG_RW_Write(modbus->io);
					res = OK;
				}
				else{
					res = CRCERROR;
				}
			}
			else{
				res = TIMEOUT;
			}
		}
		////////////////////////////////////////////////////////////////////////////////////
		else if(strstr((char*)flash_read(modbus->protocol),"MODBUS ASCII") != NULL){
			for(i=0;i<32;i++){
				sscanf((char*)modbus->data + (2*i),"%2X",&val);
        temp_A[i] = val;
				//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&temp_A[i]);
			}
			modbus->crcValue = SDLOG_LRC_Calculate(temp_A, modbus->dataLength);
			sprintf((char*)temp_A,"%2X",(unsigned int)modbus->crcValue);
			//sprintf((char*)temp_A,"%02X",modbus->crcValue);//OK
			modbus->data[modbus->dataLength*2] = temp_A[0];
			modbus->data[(modbus->dataLength*2) + 1] = temp_A[1];
			modbus->dataLength = modbus->dataLength*2 + 2;
			HAL_UART_Transmit(modbus->uart->uart, (uint8_t*)":", 1, 1000);
			HAL_UART_Transmit(modbus->uart->uart, modbus->data, modbus->dataLength, 1000);
			HAL_UART_Transmit(modbus->uart->uart, (uint8_t*)"\r\n", 2, 1000);
			if(SDLOG_UART_Receive(modbus->uart, "", modbus->modbus_timeout) == OK){
				memcpy(modbus->data,modbus->data+1,UART_BUFFER_SIZE);
				for(i=0;i<1024;i++){
					sscanf((char*)modbus->data + (2*i),"%2X",&val);
          modbus->data[i] = val;
					//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&modbus->data[i]);
				}
				modbus->dataLength = (int)modbus->data[2] + 3;
				modbus->crcValue = SDLOG_LRC_Calculate(modbus->data, modbus->dataLength);
				if(modbus->crcValue == (modbus->data[modbus->dataLength])){
					SDLOG_MODBUS_Calculate(modbus);
					modbus->io->data = modbus->data;
					modbus->io->address = modbus->store_Hex;
					SDLOG_RW_Write(modbus->io);
					res =  OK;
				}
				else{
					res = CRCERROR;
				}
			}
			else{
				res = TIMEOUT;
			}
		}
		////////////////////////////////////////////////////////////////////////////////////
		if(strstr((char*)flash_read(modbus->protocol),"MODBUS RRTU") != NULL){
			if(SDLOG_UART_Receive(modbus->uart, "", modbus->modbus_timeout) == OK){
				modbus->dataLength = (int)modbus->data[2] + 3;
				modbus->crcValue = HAL_CRC_Calculate(modbus->crc, (uint32_t*)modbus->data, modbus->dataLength);
				if(modbus->crcValue == ((modbus->data[modbus->dataLength + 1] << 8) + (modbus->data[modbus->dataLength]))){
					SDLOG_MODBUS_Calculate(modbus);
					modbus->io->data = modbus->data;
					modbus->io->address = modbus->store_Hex;
					SDLOG_RW_Write(modbus->io);
					res = OK;
				}
				else{
					res = CRCERROR;
				}
			}
			else{
				res = TIMEOUT;
			}
		}
		////////////////////////////////////////////////////////////////////////////////////
		else if(strstr((char*)flash_read(modbus->protocol),"MODBUS RASCII") != NULL){
			if(SDLOG_UART_Receive(modbus->uart, "", modbus->modbus_timeout) == OK){
				memcpy(modbus->data,modbus->data+1,UART_BUFFER_SIZE);
				for(i=0;i<1024;i++){
					sscanf((char*)modbus->data + (2*i),"%2X",&val);
          modbus->data[i] = val;
					//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&modbus->data[i]);
				}
				modbus->dataLength = (int)modbus->data[2] + 3;
				modbus->crcValue = SDLOG_LRC_Calculate(modbus->data, modbus->dataLength);
				if(modbus->crcValue == (modbus->data[modbus->dataLength])){
					SDLOG_MODBUS_Calculate(modbus);
					modbus->io->data = modbus->data;
					modbus->io->address = modbus->store_Hex;
					SDLOG_RW_Write(modbus->io);
					res =  OK;
				}
				else{
					res = CRCERROR;
				}
			}
			else{
				res = TIMEOUT;
			}
		}
		////////////////////////////////////////////////////////////////////////////////////
		if(strstr((char*)flash_read(modbus->protocol),"CUSTOM RTU") != NULL){
			for(i=0;i<32;i++){
				sscanf((char*)modbus->data + (2*i),"%2X",&val);
        modbus->data[i] = val;
				//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&modbus->data[i]);
			}
			HAL_UART_Transmit(modbus->uart->uart, modbus->data, modbus->dataLength, 1000);
			if(SDLOG_UART_Receive(modbus->uart, "", modbus->modbus_timeout) == OK){
				SDLOG_MODBUS_Calculate(modbus);
				modbus->io->data = modbus->data;
				modbus->io->address = modbus->store_Hex;
				SDLOG_RW_Write(modbus->io);
				res = OK;
			}
			else{
				res = TIMEOUT;
			}
		}
		////////////////////////////////////////////////////////////////////////////////////
		else if(strstr((char*)flash_read(modbus->protocol),"CUSTOM ASCII") != NULL){
			for(i=0;i<32;i++){
				sscanf((char*)modbus->data + (2*i),"%2X",&val);
        temp_A[i] = val;
				//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&temp_A[i]);
			}
			modbus->dataLength = modbus->dataLength*2;
			HAL_UART_Transmit(modbus->uart->uart, modbus->data, modbus->dataLength, 1000);
			if(SDLOG_UART_Receive(modbus->uart, "", modbus->modbus_timeout) == OK){
				memcpy(modbus->data,modbus->data+1,UART_BUFFER_SIZE);
				for(i=0;i<1024;i++){
					sscanf((char*)modbus->data + (2*i),"%2X",&val);
          modbus->data[i] = val;
					//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&modbus->data[i]);
				}
				SDLOG_MODBUS_Calculate(modbus);
				modbus->io->data = modbus->data;
				modbus->io->address = modbus->store_Hex;
				SDLOG_RW_Write(modbus->io);
				res =  OK;
			}
			else{
				res = TIMEOUT;
			}
		}
		else if(strstr((char*)flash_read(modbus->protocol),"CUSTOM+ASCII") != NULL){
			for(i=0;i<32;i++){
				sscanf((char*)modbus->data + (2*i),"%2X",&val);
        temp_A[i] = val;
				//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&temp_A[i]);
			}
			modbus->dataLength = modbus->dataLength*2;
			HAL_UART_Transmit(modbus->uart->uart, (uint8_t*)"#", 1, 100);
			HAL_UART_Transmit(modbus->uart->uart, modbus->data, modbus->dataLength, 1000);
			if(SDLOG_UART_Receive(modbus->uart, "", modbus->modbus_timeout) == OK){
				memcpy(modbus->data,modbus->data+1,UART_BUFFER_SIZE);
				for(i=0;i<1024;i++){
					sscanf((char*)modbus->data + (2*i),"%2X",&val);
          modbus->data[i] = val;
					//sscanf((char*)modbus->data + (2*i),"%02X",(unsigned int*)&modbus->data[i]);
				}
				SDLOG_MODBUS_Calculate(modbus);
				modbus->io->data = modbus->data;
				modbus->io->address = modbus->store_Hex;
				SDLOG_RW_Write(modbus->io);
				res =  OK;
			}
			else{
				res = TIMEOUT;
			}
		}
	}
	LOG_INIT(__func__, res);
	return res;
}
SDLOG_STATUS_t SDLOG_MODBUS_Calculate(SDLOG_MODBUS_t* modbus){
	*(uint32_t*)SDLOG_A_Fcount = 910;
	assert(modbus->calc != NULL);
	LOG_INIT(__func__, RUN);
	uint8_t format[16];
	uint8_t data[128][32];
	uint8_t temp_A[16];
	uint8_t temp_A2[1024];


	memcpy(temp_A2 + 0x00,(char*)flash_read(modbus->calc_String + 0x00),16);
	memcpy(temp_A2 + 0x10,(char*)flash_read(modbus->calc_String + 0x10),16);
	memcpy(temp_A2 + 0x20,(char*)flash_read(modbus->calc_String + 0x20),16);
	memcpy(temp_A2 + 0x30,(char*)flash_read(modbus->calc_String + 0x30),16);

	int index[8]={3,4,5,6,7,8,9,10};
	unsigned int byteCount,type,size,endian,i;

	uint8_t temp_uint8=0;
	uint16_t temp_uint16=0;
	uint32_t temp_uint32=0;
	uint64_t temp_uint64=0;
	int8_t temp_int8=0;
	int16_t temp_int16=0;
	int32_t temp_int32=0;
	int64_t temp_int64=0;
	float temp_float=0;
	double temp_double=0;
	strncpy((char*)format,(char*)flash_read(modbus->format_String),16);

	if(strlen((char*)modbus->data) > 0){

		byteCount = modbus->data[2];
		temp_A[0]=format[0];
		temp_A[1]=format[1];
		temp_A[2]='\0';
		type = atoi((char*)temp_A);

		temp_A[0]=format[2];
		temp_A[1]=format[3];
		temp_A[2]='\0';
		size = atoi((char*)temp_A);

		temp_A[0]=format[4];
		temp_A[1]=format[5];
		temp_A[2]=format[6];
		temp_A[3]=format[7];
		temp_A[4]='\0';
		endian = strtol((char*)temp_A, NULL, 16);
		if(type < 5){
			switch (endian) {
				case 0xabcd://bigEndian
					if(size == 8){
						index[0] = 3;
					}
					else if(size == 16){
						index[0] = 3;
						index[1] = 4;
					}
					else if(size == 32){
						index[0] = 3;
						index[1] = 4;
						index[2] = 5;
						index[3] = 6;
					}
					else if(size == 64){
						index[0] = 3;
						index[1] = 4;
						index[2] = 5;
						index[3] = 6;
						index[4] = 7;
						index[5] = 8;
						index[6] = 9;
						index[7] = 10;
					}
					break;
				case 0xdcba://litleEndian
					if(size == 8){
						index[0] = 3;
					}
					else if(size == 16){
						index[0] = 4;
						index[1] = 3;

					}
					else if(size == 32){
						index[0] = 6;
						index[1] = 5;
						index[2] = 4;
						index[3] = 3;
					}
					else if(size == 64){
						index[0] = 10;
						index[1] = 9;
						index[2] = 8;
						index[3] = 7;
						index[4] = 6;
						index[5] = 5;
						index[6] = 4;
						index[7] = 3;
					}
					break;
				case 0xbadc://bigEndianByteSwap
					if(size == 8){
						index[0] = 3;
					}
					else if(size == 16){
						index[0] = 4;
						index[1] = 3;
					}
					else if(size == 32){
						index[0] = 4;
						index[1] = 3;
						index[2] = 6;
						index[3] = 5;
					}
					else if(size == 64){
						index[0] = 4;
						index[1] = 3;
						index[2] = 6;
						index[3] = 5;
						index[4] = 8;
						index[5] = 7;
						index[6] = 10;
						index[7] = 9;
					}
					break;
				case 0xcdab://littleEndianByteSwap
					if(size == 8){
						index[0] = 3;
					}
					else if(size == 16){
						index[0] = 3;
						index[1] = 4;
					}
					else if(size == 32){
						index[0] = 5;
						index[1] = 6;
						index[2] = 3;
						index[3] = 4;
					}
					else if(size == 64){
						index[0] = 9;
						index[1] = 10;
						index[2] = 7;
						index[3] = 8;
						index[4] = 5;
						index[5] = 6;
						index[6] = 3;
						index[7] = 4;
					}
					break;
			}
			for(i=0;i<byteCount/(size/8);i++){
				switch (type) {
					case 0://unsigned
						switch (size) {
							case 8:
								temp_uint8 = modbus->data[index[0]+i];
								sprintf((char*)data[i],"%u",((uint8_t)temp_uint8));
								break;
							case 16:
								temp_uint16 = ((uint16_t)modbus->data[index[0]+(i*2)] << 8);
								temp_uint16 |= ((uint16_t)modbus->data[index[1]+(i*2)]);
								sprintf((char*)data[i],"%hu",temp_uint16);
								break;
							case 32:
								temp_uint32 = ((uint32_t)modbus->data[index[0]+(i*4)] << 24);
								temp_uint32 |= ((uint32_t)modbus->data[index[1]+(i*4)] << 16);
								temp_uint32 |= ((uint32_t)modbus->data[index[2]+(i*4)] << 8);
								temp_uint32 |= ((uint32_t)modbus->data[index[3]+(i*4)]);
								sprintf((char*)data[i],"%lu",temp_uint32);
								break;
							case 64:
								temp_uint64 = ((uint64_t) modbus->data[index[0]+(i*8)] << 56);
								temp_uint64 |= ((uint64_t) modbus->data[index[1]+(i*8)] << 48);
								temp_uint64 |= ((uint64_t) modbus->data[index[2]+(i*8)] << 40);
								temp_uint64 |= ((uint64_t) modbus->data[index[3]+(i*8)] << 32);
								temp_uint64 |= ((uint64_t) modbus->data[index[4]+(i*8)] << 24);
								temp_uint64 |= ((uint64_t) modbus->data[index[5]+(i*8)] << 16);
								temp_uint64 |= ((uint64_t) modbus->data[index[6]+(i*8)] << 8);
								temp_uint64 |= ((uint64_t) modbus->data[index[7]+(i*8)]);
								sprintf((char*)data[i],"%llu",temp_uint64);
								break;
						}
						break;
					case 1://signed
						switch (size) {
							case 8:
								temp_int8 = modbus->data[index[0]+i];
								sprintf((char*)data[i],"%d",((int8_t)temp_int8));
								break;
							case 16:
								temp_int16 = ((int16_t)modbus->data[index[0]+(i*2)] << 8);
								temp_int16 |= ((int16_t) modbus->data[index[1]+(i*2)]);
								sprintf((char*)data[i],"%hd",temp_int16);
								break;
							case 32:
								temp_int32 = ((int32_t)modbus->data[index[0]+(i*4)] << 24);
								temp_int32 |= ((int32_t)modbus->data[index[1]+(i*4)] << 16);
								temp_int32 |= ((int32_t)modbus->data[index[2]+(i*4)] << 8);
								temp_int32 |= ((int32_t)modbus->data[index[3]+(i*4)]);
								sprintf((char*)data[i],"%ld",temp_int32);
								break;
							case 64:
								temp_int64 = ((int64_t) modbus->data[index[0]+(i*8)] << 56);
								temp_int64 |= ((int64_t) modbus->data[index[1]+(i*8)] << 48);
								temp_int64 |= ((int64_t) modbus->data[index[1]+(i*8)] << 40);
								temp_int64 |= ((int64_t) modbus->data[index[3]+(i*8)] << 32);
								temp_int64 |= ((int64_t) modbus->data[index[4]+(i*8)] << 24);
								temp_int64 |= ((int64_t) modbus->data[index[5]+(i*8)] << 16);
								temp_int64 |= ((int64_t) modbus->data[index[6]+(i*8)] << 8);
								temp_int64 |= ((int64_t) modbus->data[index[7]+(i*8)]);
								sprintf((char*)data[i],"%lld",temp_int64);
								break;
						}
						break;
					case 2://hex
						switch (size) {
							case 8:
								temp_uint8 = modbus->data[index[0]+i];
								sprintf((char*)data[i],"%X",((uint8_t)temp_uint8));
								break;
							case 16:
								temp_uint16 = ((uint16_t)modbus->data[index[0]+(i*2)] << 8);
								temp_uint16 |= ((uint16_t)modbus->data[index[1]+(i*2)]);
								sprintf((char*)data[i],"%hX",temp_uint16);
								break;
							case 32:
								temp_uint32 = ((uint32_t)modbus->data[index[0]+(i*4)] << 24);
								temp_uint32 |= ((uint32_t)modbus->data[index[1]+(i*4)] << 16);
								temp_uint32 |= ((uint32_t)modbus->data[index[2]+(i*4)] << 8);
								temp_uint32 |= ((uint32_t)modbus->data[index[3]+(i*4)]);
								sprintf((char*)data[i],"%lX",temp_uint32);
								break;
							case 64:
								temp_uint64 = ((uint64_t) modbus->data[index[0]+(i*8)] << 56);
								temp_uint64 |= ((uint64_t) modbus->data[index[1]+(i*8)] << 48);
								temp_uint64 |= ((uint64_t) modbus->data[index[2]+(i*8)] << 40);
								temp_uint64 |= ((uint64_t) modbus->data[index[3]+(i*8)] << 32);
								temp_uint64	|= ((uint64_t) modbus->data[index[4]+(i*8)] << 24);
								temp_uint64 |= ((uint64_t) modbus->data[index[5]+(i*8)] << 16);
								temp_uint64 |= ((uint64_t) modbus->data[index[6]+(i*8)] << 8);
								temp_uint64 |= ((uint64_t) modbus->data[index[7]+(i*8)]);
								sprintf((char*)data[i],"%llX",temp_uint64);
								break;
						}
						break;
					case 3://float
						if(size == 32){
							temp_uint32 = ((uint32_t)modbus->data[index[0]+(i*4)] << 24);
							temp_uint32 |= ((uint32_t)modbus->data[index[1]+(i*4)] << 16);
							temp_uint32 |= ((uint32_t)modbus->data[index[2]+(i*4)] << 8);
							temp_uint32 |= ((uint32_t)modbus->data[index[3]+(i*4)]);
							memcpy(&temp_float,&temp_uint32,sizeof(float));
							sprintf((char*)data[i],"%.17lf",temp_float);
							break;
						}
						break;
					case 4://double
						if(size == 64){
							temp_uint64 = ((uint64_t) modbus->data[index[0]+(i*8)] << 56);
							temp_uint64 |= ((uint64_t) modbus->data[index[1]+(i*8)] << 48);
							temp_uint64 |= ((uint64_t) modbus->data[index[2]+(i*8)] << 40);
							temp_uint64 |= ((uint64_t) modbus->data[index[3]+(i*8)] << 32);
							temp_uint64 |= ((uint64_t) modbus->data[index[4]+(i*8)] << 24);
							temp_uint64 |= ((uint64_t) modbus->data[index[5]+(i*8)] << 16);
							temp_uint64 |= ((uint64_t) modbus->data[index[6]+(i*8)] << 8);
							temp_uint64 |= ((uint64_t) modbus->data[index[7]+(i*8)]);
							memcpy(&temp_double,&temp_uint64,sizeof(temp_double));
							sprintf((char*)data[i],"%.17lf",temp_double);
						}
						break;
				}
			}
		}
		if(type == 5){
			if (SDLOG_DATA_GET(modbus->data, temp_A2, 3) == OK) {
				return OK;
			}
		}
	}


	memcpy(modbus->data + 0x00,(char*)flash_read(modbus->calc_String + 0x00),16);
	memcpy(modbus->data + 0x10,(char*)flash_read(modbus->calc_String + 0x10),16);
	memcpy(modbus->data + 0x20,(char*)flash_read(modbus->calc_String + 0x20),16);
	memcpy(modbus->data + 0x30,(char*)flash_read(modbus->calc_String + 0x30),16);

	SDLOG_FILL(modbus->data, data);
	SDLOG_CALCULATE(modbus->data);
	SDLOG_FORMAT(modbus->data);
	for(i=strlen((char*)modbus->data);i<16;i++){
		modbus->data[i] = 0x00;
	}
	LOG_INIT(__func__, OK);
	return OK;
}

uint8_t SDLOG_LRC_Calculate(uint8_t* data,int len){
	*(uint32_t*)SDLOG_A_Fcount = 911;
	LOG_INIT(__func__, RUN);
	uint8_t res = 0;
	while(len --){
		res += *data++;
	}
	res = (uint8_t) (-((int8_t)res));
	LOG_INIT(__func__, OK);
	return res;
}
