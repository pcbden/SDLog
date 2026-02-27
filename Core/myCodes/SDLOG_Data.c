/*
 * SDLOG_Data.c
 *
 *  Created on: Apr 4, 2024
 *      Author: pcbde
 */

#include "SDLOG_Data.h"
#include "SDLOG_IO.h"

SDLOG_DATA_t* SDLOG_Data_Create(void) {
	*(uint32_t*)SDLOG_A_Fcount = 401;
	LOG_INIT(__func__, RUN);
	SDLOG_DATA_t *dat = (SDLOG_DATA_t*) malloc(sizeof(SDLOG_DATA_t));
	LOG_INIT(__func__, OK);
	return dat;
}
SDLOG_STATUS_t SDLOG_Data_Delete(SDLOG_DATA_t *sd_data) {
	*(uint32_t*)SDLOG_A_Fcount = 402;
	LOG_INIT(__func__, RUN);
	free(sd_data);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Data_Init(SDLOG_DATA_t *sd_data) {
	*(uint32_t*)SDLOG_A_Fcount = 403;
	LOG_INIT(__func__, RUN);
	int i, j;
	char tempA[20];
	char tempA2[20];
	for (i = 0; i < 4; i++) {
		sd_data->ACQ_Buffer_Str[i] = 0;
		sd_data->ACQ_Period_Int[i] = 0;
		sd_data->ACQ_Priority_Str[i] = 0;
		sd_data->name_Str[i] = SDLOG_ADRESS_get(SDLOG_A_Struct_Field, SDLOG_A_Struct_Field_Count, SDLOG_A_Struct_Field_Index, 0, i);
		sd_data->ACQ_Str[i] = SDLOG_ADRESS_get(SDLOG_A_Struct_Field, SDLOG_A_Struct_Field_Count, SDLOG_A_Struct_Field_Index, 0, i + 4);
		sd_data->desc_Str[i] = SDLOG_ADRESS_get(SDLOG_A_Struct_Field, SDLOG_A_Struct_Field_Count, SDLOG_A_Struct_Field_Index, 0, i + 8);
		sd_data->installed_Str[i] = SDLOG_ADRESS_get(SDLOG_A_Struct_Field, SDLOG_A_Struct_Field_Count, SDLOG_A_Struct_Field_Index, 0, i + 12);
		sd_data->prototype_Str[i] = SDLOG_ADRESS_get(SDLOG_A_StructPrototype, SDLOG_A_StructPrototype_Count, SDLOG_A_StructPrototype_Index, i, 0);
		sd_data->topic_Str[i] = SDLOG_ADRESS_get(SDLOG_A_MQTT_SendTopic, SDLOG_A_MQTT_SendTopic_Count, SDLOG_A_MQTT_SendTopic_Index, i, 0);
	}
	sd_data->topic_REC_Str = SDLOG_ADRESS_get(SDLOG_A_MQTT_ReceiveTopic, SDLOG_A_MQTT_ReceiveTopic_Count, SDLOG_A_MQTT_ReceiveTopic_Index, 0, 0);
	sd_data->recData_Hex = strtol((char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_MQTT_ReceiveTopic, SDLOG_A_MQTT_ReceiveTopic_Count, SDLOG_A_MQTT_ReceiveTopic_Index, 0, 14)), NULL, 16);
	for (i = 0; i < 4; i++) {
		strcpy(tempA, (char*) flash_read(sd_data->ACQ_Str[i]));//because flash_read is smaller than data
		for (j = 0; j < 4; j++) {
			strcpy(tempA2, (char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_ACQ_Field, SDLOG_A_ACQ_Field_Count, SDLOG_A_ACQ_Field_Index, 0, j)));//because flash_read is smaller than data
			if (strstr(tempA, tempA2) != NULL && strlen(tempA2) > 0) {
				sd_data->ACQ_Buffer_Str[i] = SDLOG_ADRESS_get(SDLOG_A_ACQ_Field, SDLOG_A_ACQ_Field_Count, SDLOG_A_ACQ_Field_Index, 0, j + 4);
				sd_data->ACQ_Period_Int[i] = atol((char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_ACQ_Field, SDLOG_A_ACQ_Field_Count, SDLOG_A_ACQ_Field_Index, 0, j + 8)));
				if (sd_data->ACQ_Period_Int[i] == 0) {
					sd_data->ACQ_Period_Int[i] = 0xFFFFFFFF;
				}
				sd_data->ACQ_Priority_Str[i] = SDLOG_ADRESS_get(SDLOG_A_ACQ_Field, SDLOG_A_ACQ_Field_Count, SDLOG_A_ACQ_Field_Index, 0, j + 12);
			}
		}
	}
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Data_DeInit(SDLOG_DATA_t *sd_data) {
  UNUSED(sd_data);
	*(uint32_t*)SDLOG_A_Fcount = 404;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Data_Set_IO(SDLOG_DATA_t *sd_data, SDLOG_IO_t *io) {
	*(uint32_t*)SDLOG_A_Fcount = 405;
	LOG_INIT(__func__, RUN);
	sd_data->io = io;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Data_Build_Data(SDLOG_DATA_t *sd_data, SDLOG_MEMORY_t *mem, int i) {
	*(uint32_t*)SDLOG_A_Fcount = 406;
	LOG_INIT(__func__, RUN);
	assert(sd_data->data[i] != NULL);
	int j;
	strcpy((char*) sd_data->data[i], (char*) flash_read(sd_data->name_Str[i]));//because flash_read is smaller than data
	if (strlen((char*) sd_data->data[i]) > 0) {
		for (j = 0; j < 64; j++) {
			memcpy(sd_data->data[i] + (j * 0x10), (char*) flash_read(sd_data->prototype_Str[i] + (j * 0x10)), 16);
		}
		SDLOG_DATA_FILL(sd_data->data[i], mem);
	}
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Data_Build_Topic(SDLOG_MEMORY_t *mem, int i) {
	*(uint32_t*)SDLOG_A_Fcount = 407;
	LOG_INIT(__func__, RUN);
	assert(mem->data->topic[i] != NULL);
	int j;
	strcpy((char*) mem->data->topic[i], (char*) flash_read(mem->data->name_Str[i]));//because flash_read is smaller than data
	if (strlen((char*) mem->data->topic[i]) > 0) {
		for (j = 0; j < 16; j++) {
			memcpy(mem->data->topic[i] + (j * 0x10), (char*) flash_read(mem->data->topic_Str[i] + (j * 0x10)), 16);
		}
		SDLOG_DATA_FILL(mem->data->topic[i], mem);
	}
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Data_Build_REC_Topic(SDLOG_MEMORY_t *mem, int i) {
	*(uint32_t*)SDLOG_A_Fcount = 408;
	LOG_INIT(__func__, RUN);
	assert(mem->data->rectopic != NULL);
	int j;
	strcpy((char*) mem->data->rectopic, (char*) flash_read(mem->data->name_Str[i]));//because flash_read is smaller than data
	if (strlen((char*) mem->data->rectopic) > 0) {
		for (j = 0; j < 14; j++) {
			memcpy(mem->data->rectopic + (j * 0x10), (char*) flash_read(mem->data->topic_REC_Str + (j * 0x10)), 16);
		}
		SDLOG_DATA_FILL(mem->data->rectopic, mem);
	}
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_Data_GET_Last(SDLOG_MEMORY_t *mem, int i) {
	char temp_A[20];
	strncpy(temp_A, (char*) mem->data->name_Str[i], 16);
	if (strlen(temp_A) > 0) {
		if (mem->data->ACQ_Buffer_Str[i] > 0) {
			if (strstr((char*) flash_read(mem->data->ACQ_Buffer_Str[i]), "NONE") == NULL) {
				mem->index = i;
				if (strstr((char*) flash_read(mem->data->ACQ_Buffer_Str[i]), "FIFO") != NULL) {
					mem->current[i] = mem->sent[i];
					if (mem->added[i] > mem->sent[i]) {
						return SDLOG_Data_Build_Data(mem->data, mem, i);
					} else {
						return EMPTY;
					}
				}
			}
			if(mem->added[i] > mem->sent[i]){
				return SDLOG_Data_Build_Data(mem->data, mem, i);
			}
		}
	}
	return EROR;
}

/*void SDLOG_DATA_FILL(uint8_t* data,SDLOG_MEMORY_t* mem){
 uint8_t fill_A[1024];
 uint8_t temp_A2[20];
 uint8_t* temp_Start;
 uint8_t* temp_Stop;
 int i;
 temp_Start = (uint8_t*)strstr((char*)data,"<");
 if(temp_Start != NULL){
 temp_Stop = (uint8_t*)strstr((char*)data,">");
 strcpy((char*)fill_A,(char*)(temp_Stop + 1));
 *temp_Stop = '\0';
 mem->io->address = strtol((char*)(temp_Start+1),NULL,16);
 strncpy((char*)mem->io->data,(char*)temp_A2,16);
 *temp_Start = '\0';
 for(i=0;i<128;i++){
 if(mem->store_A_Hex[mem->index][i] == mem->io->address){
 break;
 }
 }
 if(i == 128){
 SDLOG_RW_Read(mem->io);
 }
 else{
 mem->io->address = mem->addressStart[mem->index] + ((mem->len[mem->index] * (mem->current[mem->index])) + i)*(0x10);
 SDLOG_RW_Read(mem->io);
 }
 strcat((char*)data,(char*)mem->io->data);
 strcat((char*)data,(char*)fill_A);
 SDLOG_DATA_FILL(data,mem);
 }
 }*/

void SDLOG_DATA_FILL(uint8_t *data, SDLOG_MEMORY_t *mem) {
	*(uint32_t*)SDLOG_A_Fcount = 410;
	LOG_INIT(__func__, RUN);
	assert(mem->io->data != NULL);
	assert(data != NULL);
	uint8_t fill_A[1024];
	uint8_t fill_A2[1024];
	//uint8_t temp_A2[20];
	uint8_t *temp_Start;
	uint8_t *temp_Stop;
	int i;
	temp_Start = (uint8_t*) strstr((char*) data, "<");
	mem->io->data = fill_A2;
	while (temp_Start != NULL) {
		temp_Stop = (uint8_t*) strstr((char*) data, ">");
		strncpy((char*) fill_A, (char*) (temp_Stop + 1),1024);
		*temp_Stop = '\0';
		mem->io->address = strtol((char*) (temp_Start + 1), NULL, 16);
		//strncpy((char*) mem->io->data, (char*) temp_A2, 16);//why?
		*temp_Start = '\0';
		for (i = 0; i < 128; i++) {
			if (mem->store_A_Hex[mem->index][i] == mem->io->address) {
				break;
			}
		}
		if (i != 128) {
			if (strstr((char*) flash_read(mem->data->ACQ_Buffer_Str[mem->index]), "NONE") == NULL){
				mem->io->address = mem->addressStart[mem->index] + ((mem->len[mem->index] * (mem->current[mem->index])) + i) * (0x10);
			}
		}
		SDLOG_RW_Read(mem->io);
		strcat((char*) data, (char*) mem->io->data);
		strcat((char*) data, (char*) fill_A);
		temp_Start = (uint8_t*) strstr((char*) data, "<");
	}
	LOG_INIT(__func__, OK);
}

/*SDLOG_STATUS_t SDLOG_DATA_GET(uint8_t* data,uint8_t* format){
 uint8_t begin[16];
 uint8_t end[16];
 uint8_t* temp;
 strcpy((char*)begin,(char*)format);
 temp = (uint8_t*)strstr((char*)begin,"<>");
 strcpy((char*)end,(char*)(temp+2));
 *temp = '\0';

 temp = (uint8_t*)strstr((char*)data,(char*)begin);
 if(temp != NULL){
 temp += strlen((char*)begin);
 strcpy((char*)data,(char*)temp);
 if(strstr((char*)data,(char*)end) != NULL){
 temp = (uint8_t*)strstr((char*)data,(char*)end);
 *temp = '\0';
 return OK;
 }
 }
 return EROR;
 }*/
SDLOG_STATUS_t SDLOG_DATA_GET(uint8_t *data, uint8_t *format, int dir) {
	*(uint32_t*)SDLOG_A_Fcount = 411;
	LOG_INIT(__func__, RUN);
	uint8_t begin[50];
	uint8_t end[50];
	uint8_t *temp;
	memset(begin,0,50);
	memset(end,0,50);
	int i;
	assert(data != NULL);
	assert(format != NULL);//D01(05.12.24,2.1142)
	strncpy((char*) begin, (char*) format,strlen((char*)format));//,
	temp = (uint8_t*) strstr((char*) begin, "<>");//<>)
	strncpy((char*) end, (char*) (temp + 2),strlen((char*)temp)-2);//)
	*temp = '\0';
	if (dir == 0) { //begin < ni chap tarafi
		temp = (uint8_t*) strstr((char*) data, (char*) begin);
		if (temp != NULL) {
			temp += strlen((char*) begin);
			strcpy((char*) data, (char*) temp);//because temp is never greater than data;
			if (strstr((char*) data, (char*) end) != NULL) {
				temp = (uint8_t*) strstr((char*) data, (char*) end);
				*temp = '\0';
				LOG_INIT(__func__, OK);
				return OK;
			}
		}
	}
	if (dir == 1) { //begin > ni o'ng tarafi
		temp = (uint8_t*) strstr((char*) data, (char*) begin);
		for (i = 0; i < (int)strlen((char*) data); i++) {
			temp = (uint8_t*) strstr((char*) temp, (char*) begin);
			if (temp != NULL) {
				temp += strlen((char*) begin);
				if (strstr((char*) temp, (char*) begin) == NULL) {
					break;
				}
			}
		}
		if (i == (int)strlen((char*) data)) {
			return EROR;
		}
		strcpy((char*) data, (char*) temp);//because temp is never greater than data;
		if (strstr((char*) data, (char*) end) != NULL) {
			temp = (uint8_t*) strstr((char*) data, (char*) end);
			*temp = '\0';
			LOG_INIT(__func__, OK);
			return OK;
		}
	}
	if (dir == 2) { // *  ni skipp qiladi  //15234252  23**52 bor
		temp = (uint8_t*) strstr_C((char*) data, (char*) begin);
		if (temp != NULL) {
			temp += strlen((char*) begin);
			strcpy((char*) data, (char*) temp);//because temp is never greater than data;
			if (strstr_C((char*) data, (char*) end) != NULL) {
				temp = (uint8_t*) strstr((char*) data, (char*) end);
				*temp = '\0';
				LOG_INIT(__func__, OK);
				return OK;
			}
		}
	}
	if (dir == 3) { //begin < ni chap tarafi
		temp = (uint8_t*) strstr((char*) data, (char*) begin);
		if (temp != NULL) {
			temp += strlen((char*) begin);
			strcpy((char*) data, (char*) temp);//because temp is never greater than data;
			if(strstr((char*)end,"<>") != NULL){
				temp = (uint8_t*) strstr((char*) end, "|");
				if(temp != NULL){
					i = strlen((char*)temp)-1;
					strncpy((char*) end, (char*) (temp + 1),i);//)
					while(i < 50){
						end[i++] = '\0';
					}
				}
				SDLOG_DATA_GET(data,end,3);
			}
			if (strstr((char*) data, (char*) end) != NULL) {
				temp = (uint8_t*) strstr((char*) data, (char*) end);
				*temp = '\0';
				LOG_INIT(__func__, OK);
				return OK;
			}
			else{
				return OK;
			}
		}
	}
	LOG_INIT(__func__, EROR);
	return EROR;
}
