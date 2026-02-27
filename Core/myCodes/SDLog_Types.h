/*
 * SDLog_Types.h
 *
 *  Created on: Feb 19, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_TYPES_H_
#define SDLOG_TYPES_H_

#define UART_CHANGE_SETTINGS 0


#define UART_BUFFER_SIZE 1024
#define UART_LAST_BYTES_TIME 100
#define UART_MAX_UARTS 3
#define UART_SDLOG_SETTING_END '#'
#define UART_SDLOG_SETTING_EQUAL '='

#define FLASH_A_START 0x08000000
#define FLASH_A_DATA_START 0x08040000
#define FLASH_A_DATA_END 0x0807FFFF
#define FLASH_A_END 0x0807FFFF
#define FLASH_A_HALF 0x08040000
#define FLASH_PAGESIZE 2048
#define FLASH_DATA_SIZE 16

#define SD_BUFFER_SIZE 512
#define SD_DATA_SIZE 16
#define SD_VOLUME 133169152
#define SD_TIMEOUT 3000
#define SD_A_START 0x08100000
#define SD_A_END 0x10000000

#define GPIO_A_START 0x70000610
#define GPIO_A_END 0x70000130

#define SRAM_A_START 0x10000000
#define SRAM_A_END 0x10008000

#define MEM_A_START 0x700006A0
#define MEM_A_END 0x70000630

#define CMD_A_START 0x70001000
#define CMD_A_END 0x700028F0

#define CMD_START_A_START 0x70002A00
#define CMD_START_A_END 0x700042F0

#define MODBUS_A_TX_RX_START 0x70004400
#define MODBUS_A_TX_RX_END 0x70004BF0

#define MODBUS_A_SENSOR_START 0x70004D00
#define MODBUS_A_SENSOR_END 0x70004DF0

#define DEVICE_NAME_STR "SDLOG"

#define MEMORY_BUFFER_SIZE 128
#define MEMORY_ADDED "ADDED"
#define MEMORY_SENT "SENT"

#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "usart.h"
#include "SDLog_MemoryMap.h"
#include "SD_SPI.h"
#include "stm32l4xx_hal_gpio.h"
#include "usbd_def.h"
#include "usbd_core.h"
#include "usbd_cdc_if.h"
#include "usbd_desc.h"
#include "usb_device.h"


typedef enum
{
  OK       = 0x00,
  EROR    = 0x01,
  EMPTY     = 0x02,
  TIMEOUT  = 0x03,
  CRCERROR = 0x05,
  RUN = 0x04
} SDLOG_STATUS_t;

typedef enum
 {
   USB_CABLE_UNPLUGGED = 0U,
   USB_CABLE_PLUGGED,
 } USB_CABLE_e;


typedef struct SDLOG_SPI_{
	SPI_HandleTypeDef* spi;
}SDLOG_SPI_t;

typedef struct SDLOG_I2C_{
	I2C_HandleTypeDef* i2c;
}SDLOG_I2C_t;

typedef struct SDLOG_Time_{
	RTC_HandleTypeDef* rtc;
	RTC_DateTypeDef d;
	RTC_TimeTypeDef t;
	uint8_t* data;
}SDLOG_Time_t;

typedef struct SDLOG_UART_{
	UART_HandleTypeDef* uart;
	uint8_t DEBUG_linkBool;
	uint8_t DataChar;
	uint8_t Buffer[UART_BUFFER_SIZE];
	uint32_t CHAR_Counter;
	uint8_t ReceiveZeroBool;
	uint8_t TransmitCompleteBool;
	uint8_t settingUartBool;
	uint32_t MaxRecChar;
}SDLOG_UART_t;

typedef struct SDLOG_GPIO_{
	GPIO_TypeDef* Port;
	GPIO_InitTypeDef init;
	uint16_t pin;
	uint32_t address;
	uint8_t* data;
	uint32_t shift;
	uint8_t buffer[16];
}SDLOG_GPIO_t;

typedef struct SDLOG_SD_{
	uint8_t backup[SD_BUFFER_SIZE];
	uint32_t blockAddress;
	uint32_t address;
	uint8_t* data;
}SDLOG_SD_t;

typedef struct SDLOG_FLASH_{
	FLASH_EraseInitTypeDef erase;
	uint32_t pageError;
	uint64_t dataBackup[2];
	uint64_t backup[FLASH_PAGESIZE/8];
	uint32_t backupAddress;
	uint32_t address;
	uint8_t* data;
}SDLOG_FLASH_t;

typedef struct SDLOG_SRAM_{
	uint32_t address;
	uint8_t* data;
}SDLOG_SRAM_t;

typedef struct SDLOG_IO_{
	SDLOG_FLASH_t* flash;
	SDLOG_SD_t* sd;
	SDLOG_GPIO_t* gpio;
	SDLOG_SRAM_t* sram;
	SDLOG_Time_t* time;
	uint32_t address;
	uint8_t* data;
	int dataLen;
}SDLOG_IO_t;

typedef struct SDLOG_DATA_{
	SDLOG_IO_t* io;
	uint8_t data[4][1024];
	uint8_t topic[4][256];
	uint8_t rectopic[256];
	int dataLen[4];
	int topicLen[4];
	int recTopicLen;

	uint32_t name_Str[4];
	uint32_t ACQ_Str[4];
	uint32_t ACQ_Buffer_Str[4];
	uint32_t ACQ_Period_Int[4];
	uint32_t ACQ_Priority_Str[4];
	uint32_t desc_Str[4];
	uint32_t installed_Str[4];
	uint32_t prototype_Str[4];
	uint32_t topic_Str[4];
	uint32_t topic_REC_Str;
	uint32_t recData_Hex;
}SDLOG_DATA_t;

typedef struct SDLOG_MEMORY_{
	SDLOG_IO_t* io;
	SDLOG_DATA_t* data;
	int len[4];
	int index;
	uint8_t buffer[1024];
	uint32_t store_A_Hex[4][MEMORY_BUFFER_SIZE];
	int32_t sent[4];
	int32_t added[4];
	uint32_t current[4];
	uint32_t addressStart[4];
	uint32_t section;
}SDLOG_MEMORY_t;

typedef struct SDLOG_SEND_{
	SDLOG_MEMORY_t* mem;
	uint32_t type_Str[4];
	int repeat[4];
}SDLOG_SEND_t;

typedef struct SDLOG_MODBUS_{

	CRC_HandleTypeDef* crc;
	SDLOG_UART_t* uart;
	SDLOG_IO_t* io;

	uint32_t protocol;
	uint32_t crc_name;

	uint8_t* data;//pointer
	uint8_t* calc;//pointer

	int dataLength;//temp
	uint16_t crcValue;//temp


	int index;//index

	uint32_t commandName_String;//stored
	uint32_t command_String;//stored
	uint32_t format_String;//pointer
	uint32_t calc_String;//stored
	uint32_t store_Hex;//stored
	int modbus_timeout;//index
}SDLOG_MODBUS_t;

typedef struct SDLOG_SENSOR_{
	SDLOG_MODBUS_t *com;
	SDLOG_IO_t* io;

	int index;
	uint32_t name_String;//stored
	uint32_t protocol_String;//stored
	uint32_t filterType_String;//stored
	int numberOfSamples_Int;//stored
	uint32_t FilterField_String[4];//stored
	uint32_t modbusIndex_Int;//stored
	int modbusLen_Int;//stored
	int modbus_Wait;//stored
	int modbus_Timeout;//stored

}SDLOG_SENSOR_t;

typedef struct SDLOG_MODULE_{
	int index;

	SDLOG_SENSOR_t* sensor;
	SDLOG_IO_t* io;

	uint32_t port_String;//stored
	uint32_t timeout_int;//stored
	uint32_t onTime_Int;//stored
	uint32_t offTime_Int;//stored
	uint32_t outputPin_Hex[4];//stored
	uint32_t outputLevelOn_Int[4];//stored
	uint32_t outputLevelOff_Int[4];//stored
	uint32_t delay_Int[4];//stored
	uint32_t inputPin_Hex[4];//stored
	uint32_t inputLevelOn_Int[4];//stored
	uint32_t inputLevelOff_Int[4];//stored

	uint32_t sensorList_Hex[16];//stored
}SDLOG_MODULE_t;

typedef struct SDLOG_Sleep_{
	SDLOG_SEND_t* send;
	uint32_t interval[4];
	int wake[4];
	int usb_counter;
}SDLOG_Sleep_t;

typedef struct SDLOG_CMD_{
	SDLOG_MEMORY_t* mem;
	SDLOG_UART_t* uart;
	//uint8_t* data;
	int index;
	int type;
	int repeat;
	int timeout;
	int delay;
	uint32_t command_Str;
	uint32_t response_Str;
	uint32_t store_Hex;
	uint32_t store_Format_Str;
	uint32_t check_Hex;
	uint32_t uncheck_Hex;
	uint32_t name_str;
}SDLOG_CMD_t;

extern GPIO_PinState green[16];
extern GPIO_PinState red[16];
extern GPIO_PinState blue[16];
extern int buzz[8];
extern uint8_t BATT[16];
extern uint8_t firmware[16];
extern uint8_t buildDate[16];
extern uint8_t buildTime[16];
extern uint8_t resetDate[16];
extern uint8_t resetTime[16];
extern RTC_DateTypeDef date_reset;
extern RTC_TimeTypeDef time_reset;

extern SDLOG_MODBUS_t* sd_modbus[128];
extern SDLOG_SENSOR_t* sd_sensor[16];
extern SDLOG_MODULE_t* sd_module[2];
extern SDLOG_CMD_t* sd_cmd[400];
extern SDLOG_UART_t* sd_uart[3];

extern SDLOG_GPIO_t* sd_gpio;
extern SDLOG_SD_t* sd_sd;
extern SDLOG_IO_t* sd_io;
extern SDLOG_FLASH_t* sd_flash;
extern SDLOG_SRAM_t* sd_sram;
extern SDLOG_MEMORY_t* sd_mem;
extern SDLOG_Time_t* sd_time;
extern SDLOG_DATA_t* sd_data;
extern SDLOG_SEND_t* sd_send;
extern SDLOG_Sleep_t* sd_sleep;
extern volatile uint8_t strstr_C_rep[512];
extern uint64_t seconds;
extern uint64_t timeout;
extern uint64_t mySeconds;
extern uint32_t secondsIncrement;
extern int cmd_run;
extern int mem_run;
extern int init_run;
extern uint8_t logData[256];
extern volatile int usbDebug;
extern volatile int usbDebugFailSafe;
extern volatile int usbFirst;

extern USBD_HandleTypeDef hUsbDeviceFS;

extern USB_CABLE_e usbstate;


extern RTC_DateTypeDef myDate;
extern RTC_TimeTypeDef myTime;

extern volatile uint32_t sram_data;
extern volatile uint8_t flash_data[17];

uint32_t SDLOG_ADRESS_get(uint32_t start,uint32_t maxCount,uint32_t MaxIndex,uint32_t count,uint32_t index);

void SDLOG_FILL(uint8_t* data,const uint8_t fillData[][32]);
void SDLOG_CALCULATE(uint8_t* data);
void SDLOG_FORMAT(uint8_t* data);
void text2Hex(uint8_t *data);
void Hex2Text(uint8_t *data);
char* strstr_C(char *main, char *needle);
char* strtok_C(char *main, char *needle,char* repl);
USB_CABLE_e usb_device_check_plug_state(void);
int SDLOG_Get_Battery(int type);


void JumpToBootloader(void);

void LOG_CMD(SDLOG_CMD_t* cmd,SDLOG_STATUS_t res);
void LOG_MEM(const char *name,uint32_t address,SDLOG_STATUS_t res);
void LOG_INIT(const char *name,SDLOG_STATUS_t res);
void LOG_UART_TX(const char* data);
void LOG_UART_RX(char* data);
SDLOG_STATUS_t getID(uint8_t* data);
uint8_t* flash_read(uint32_t address);
HAL_StatusTypeDef SDLog2HAL(SDLOG_STATUS_t stat);
SDLOG_STATUS_t HAL2SDLog(HAL_StatusTypeDef stat);
#endif /* SDLOG_TYPES_H_ */
