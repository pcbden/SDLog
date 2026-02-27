/*
 * SDLOG_Sensor.c
 *
 *  Created on: Mar 5, 2024
 *      Author: pcbde
 */

#include "SDLOG_Sensor.h"
#include "SDLOG_MODBUS.h"
#include "SDLOG_GPIO.h"
#include "SDLOG_Flash.h"
#include "SDLOG_IO.h"

SDLOG_SENSOR_t* SDLOG_SENSOR_Create(int index){
	*(uint32_t*)SDLOG_A_Fcount = 1301;
	LOG_INIT(__func__, RUN);
	SDLOG_SENSOR_t *sense = (SDLOG_SENSOR_t*)malloc(sizeof(SDLOG_SENSOR_t));
	sense->index = index;
	LOG_INIT(__func__, OK);
	return sense;
}
SDLOG_STATUS_t SDLOG_SENSOR_Init(SDLOG_SENSOR_t* sensor){
	*(uint32_t*)SDLOG_A_Fcount = 1302;
	LOG_INIT(__func__, RUN);
	sensor->name_String = (SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 0));
	sensor->protocol_String = (SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 1));
	sensor->filterType_String = (SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 2));
	sensor->numberOfSamples_Int = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 3)));
	sensor->FilterField_String[0] = (SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 4));
	sensor->FilterField_String[1] = (SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 5));
	sensor->FilterField_String[2] = (SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 6));
	sensor->FilterField_String[3] = (SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 7));
	sensor->modbusIndex_Int = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 8)));
	sensor->modbusLen_Int = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 9)));
	sensor->modbus_Wait = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 10)));
	sensor->modbus_Timeout = atol((char*)flash_read(SDLOG_ADRESS_get(SDLOG_A_Sensor_Field, SDLOG_A_Sensor_Field_Count, SDLOG_A_Sensor_Field_Index, sensor->index, 11)));
	if (sensor->modbus_Timeout == 0) {
		sensor->modbus_Timeout = 5000;
	}
	LOG_INIT(__func__, OK);

	return OK;
}
SDLOG_STATUS_t SDLOG_SENSOR_DeInit(SDLOG_SENSOR_t* sensor){
  UNUSED(sensor);
	*(uint32_t*)SDLOG_A_Fcount = 1303;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SENSOR_Delete(SDLOG_SENSOR_t* sensor){
  UNUSED(sensor);
	*(uint32_t*)SDLOG_A_Fcount = 1304;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SENSOR_IO_Set(SDLOG_SENSOR_t* sensor,SDLOG_IO_t* io){
	*(uint32_t*)SDLOG_A_Fcount = 1305;
	LOG_INIT(__func__, RUN);
	sensor->io = io;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_SENSOR_SET_Modbus(SDLOG_SENSOR_t* sensor,SDLOG_MODBUS_t* modbus){
	*(uint32_t*)SDLOG_A_Fcount = 1306;
	LOG_INIT(__func__, RUN);
	sensor->com = (SDLOG_MODBUS_t*)modbus;
	LOG_INIT(__func__, OK);
	return OK;
}

SDLOG_STATUS_t SDLOG_SENSOR_Read(SDLOG_SENSOR_t* sensor){
	*(uint32_t*)SDLOG_A_Fcount = 1307;
	LOG_INIT(__func__, RUN);
	assert(sensor->io->data != NULL);
	int i;
	SDLOG_STATUS_t res = EROR;
	for(i=0;i<sensor->modbusLen_Int;i++){
		SDLOG_SENSOR_SET_Modbus(sensor, sd_modbus[sensor->modbusIndex_Int + i]);
		sensor->com->index = sensor->modbusIndex_Int + i;
		sensor->com->protocol = sensor->protocol_String;
		sensor->com->modbus_timeout = sensor->modbus_Timeout;
		if(SDLOG_MODBUS_TX_RX(sensor->com) != OK){
			sensor->io->data = sensor->com->uart->Buffer;
			strncpy((char*)sensor->io->data,"-1",16);
			sensor->io->address = sensor->com->store_Hex;
			SDLOG_RW_Write(sensor->io);
			res = EROR;
		}
		else{
			res = OK;
		}
		HAL_Delay(sensor->modbus_Wait);
	}
	LOG_INIT(__func__, OK);
	return res;
}
