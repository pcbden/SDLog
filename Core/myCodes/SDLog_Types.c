/*
 * SDLog_Types.c
 *
 *  Created on: Mar 12, 2024
 *      Author: pcbde
 */

#include "SDLog_Types.h"
#include "SDLOG_Flash.h"
#include "SDLOG_IO.h"
#include "usbd_cdc_if.h"
#include "dac.h"
#include "comp.h"

GPIO_PinState green[16];
GPIO_PinState red[16];
GPIO_PinState blue[16];
int buzz[8];
uint8_t BATT[16];
uint8_t firmware[16];
uint8_t buildDate[16];
uint8_t buildTime[16];
uint8_t resetDate[16];
uint8_t resetTime[16];
RTC_DateTypeDef date_reset;
RTC_TimeTypeDef time_reset;

SDLOG_MODBUS_t* sd_modbus[128];
SDLOG_SENSOR_t* sd_sensor[16];
SDLOG_MODULE_t* sd_module[2];
SDLOG_CMD_t* sd_cmd[400];
SDLOG_UART_t* sd_uart[3];

SDLOG_GPIO_t* sd_gpio;
SDLOG_SD_t* sd_sd;
SDLOG_IO_t* sd_io;
SDLOG_FLASH_t* sd_flash;
SDLOG_SRAM_t* sd_sram;
SDLOG_MEMORY_t* sd_mem;
SDLOG_Time_t* sd_time;
SDLOG_DATA_t* sd_data;
SDLOG_SEND_t* sd_send;
SDLOG_Sleep_t* sd_sleep;
volatile uint8_t strstr_C_rep[512];
uint64_t seconds;
uint64_t timeout;
uint64_t mySeconds;
uint32_t secondsIncrement;
int cmd_run;
int mem_run;
int init_run;
uint8_t logData[256];
uint8_t logData2[256];
volatile int usbDebug;
volatile int usbDebugFailSafe;
volatile int usbFirst;

USB_CABLE_e usbstate;


RTC_DateTypeDef myDate;
RTC_TimeTypeDef myTime;

volatile uint32_t sram_data;
volatile uint8_t flash_data[17];

uint32_t SDLOG_ADRESS_get(uint32_t start, uint32_t maxCount, uint32_t MaxIndex, uint32_t count, uint32_t index) {
	*(uint32_t*)SDLOG_A_Fcount = 1601;
	if (count >= maxCount || index >= MaxIndex) {
		return 0;
	}
	return start + ((MaxIndex * 0x10) * count) + (index * 0x10);
}

void SDLOG_FILL(uint8_t *data, const uint8_t fillData[][32]) {
	*(uint32_t*)SDLOG_A_Fcount = 1602;
	LOG_INIT(__func__, RUN);
	assert(data != NULL);
	static uint8_t temp_A[128];
	static uint8_t *temp_Start;
	static uint8_t *temp_Stop;
	static uint8_t temp_Fill[32];
	static uint32_t temp_Int;
	temp_Start = (uint8_t*) strstr((char*) data, "<");
	if (temp_Start != NULL) {
		temp_Stop = (uint8_t*) strstr((char*) data, ">");
		strncpy((char*) temp_A, (char*) (temp_Stop + 1),128);
		*temp_Stop = '\0';

		temp_Int = strtol((char*) (temp_Start + 1), NULL, 16);
		if (temp_Int < 0x80) {
			strncpy((char*) temp_Fill, (char*) fillData[temp_Int],32);
		} else {
			sd_io->address = temp_Int;
			sd_io->data = temp_Fill;
			SDLOG_RW_Read(sd_io);
		}

		*temp_Start = '\0';
		strcat((char*) data, (char*) temp_Fill);
		strcat((char*) data, (char*) temp_A);
		SDLOG_FILL(data, fillData);
	}
	LOG_INIT(__func__, OK);
}
void SDLOG_CALCULATE(uint8_t *data) {
	*(uint32_t*)SDLOG_A_Fcount = 1603;
	int count = 0;
	  count++;
	  uint32_t num1, num2, res = 0, isFloat = 0, scanfCount = 0, pow = 0;
	  double num1d, num2d, resd = 0;
	  char operand;
	  char rest[128];
	  if (strstr((char*) data, ".") != NULL) {
	    isFloat = 1;
	  }
	  if (strstr((char*) (data + 1), "(") != NULL) {
	    SDLOG_CALCULATE((uint8_t*) strstr((char*) (data + 1), "("));
	  }
	  rest[0] = '\0';
	  if (isFloat) {
	    scanfCount = sscanf((char*) data, "(%lf%c%lf)%127s", &num1d, &operand, &num2d, rest);
	    num2 = num2d;
	    num1 = num1d;
	  } else {
	    scanfCount = sscanf((char*) data, "(%lu%c%lu)%127s", &num1, &operand, &num2, rest);
	    num2d = num2;
	    num1d = num1;
	  }
	  if (scanfCount > 2) {
	    if (operand == '+') {
	      res = num1 + num2;
	      resd = num1d + num2d;
	    }
	    if (operand == '-') {
	      res = num1 - num2;
	      resd = num1d - num2d;
	    }
	    if (operand == '*') {
	      res = num1 * num2;
	      resd = num1d * num2d;
	    }
	    if (operand == '/') {
	    	if(num2 != 0){
	    		res = num1 / num2;
	    	}
	    	if(num2d != 0){
	  	      resd = num1d / num2d;
	    	}
	    }
	    if (operand == '%') {
	      res = num1 % num2;
	    }
	    if (operand == 'l') {
	    	if(num2 < 64){
	  	      res = num1 << num2;
	    	}
	    }
	    if (operand == 'r') {
	    	if(num2 < 64){
	  	      res = num1 >> num2;
	    	}
	    }
	    if (operand == '^') {
	      resd = 1.0;
	      res = 1;
	      if(num2 > 256){
	    	  num2 = 0;
	      }
	      for (pow = 0; pow < num2; pow++) {
	        res = res * num1;
	        resd = resd * num1d;
	      }
	    }
	    if (isFloat) {
	      sprintf((char*) data, "%lf", resd);
	    } else {
	      sprintf((char*) data, "%ld", res);
	    }
	    if (strlen(rest) > 0) {
	      strcat((char*) data, rest);
	    }
	  }
}

void text2Hex(uint8_t *data) {
	*(uint32_t*)SDLOG_A_Fcount = 1604;
	LOG_INIT(__func__, RUN);
	uint8_t str_t[1024];
	memcpy(str_t, data, strlen((char*) data));
	int i, j, l;
	l = strlen((char*) data);
	if (l > 512) {
		l = 512;
	}
	for (i = 0, j = 0; i < l; i++, j += 2) {
		sprintf((char*) data + j, "%02X", str_t[i]);
	}
	data[j] = '\0';
	LOG_INIT(__func__, OK);
}
void Hex2Text(uint8_t *data) {
	*(uint32_t*)SDLOG_A_Fcount = 1605;
	LOG_INIT(__func__, RUN);
	assert(data != NULL);
	char temppp[1024];
	strncpy((char*) temppp, (char*) data,1024);

	for (int i = 0; i < (int)strlen((char*) temppp); i += 2) {
		char hex_byte[3];
		hex_byte[0] = temppp[i];
		hex_byte[1] = temppp[i + 1];
		hex_byte[2] = '\0';

		data[i / 2] = (char) strtol((char*) hex_byte, NULL, 16);
	}
	data[strlen((char*) temppp) / 2] = '\0'; // Add null terminator
	LOG_INIT(__func__, OK);
}
char* strstr_C(char *haystack, char *needle) {
	*(uint32_t*)SDLOG_A_Fcount = 1606;
	LOG_INIT(__func__, RUN);
	assert(haystack != NULL);
	assert(needle != NULL);
	char tok[50] = "";
	strcpy((char*)strstr_C_rep, "");//becasue
	char shor[2] = "*";
	strtok_C((char*) needle, (char*) shor, tok);
	const char *ptr = strstr(haystack, tok);

	if (ptr == NULL) {
		return NULL;  // Not found
	}
	strncpy((char*)strstr_C_rep, ptr,512);
	const char *p = needle;
	while (*p) {
		if (*p == '*') {
			ptr++;
			p++;
		} else if (*p == *ptr) {
			p++;
			ptr++;

		} else {
			return NULL;  //(uint8_t*)strstr_C_rep;  // Not Found
		}
	}
	LOG_INIT(__func__, OK);
	return (char*) strstr_C_rep; // Found
}
char* strtok_C(char *haystack, char *needle, char *repl) {
	*(uint32_t*)SDLOG_A_Fcount = 1607;
	LOG_INIT(__func__, RUN);
	assert(haystack != NULL);
	assert(needle != NULL);
	assert(repl != NULL);
	char *tok;
	strcpy(repl, haystack);//I can't do anything about it
	tok = strstr((char*) repl, (char*) needle);
	*tok = '\0';
	LOG_INIT(__func__, OK);
	return repl;
}
void SDLOG_FORMAT(uint8_t *data) {
	*(uint32_t*)SDLOG_A_Fcount = 1608;
	LOG_INIT(__func__, RUN);
	assert(data!=NULL);
	static uint8_t format[32];
	static uint8_t myData[32];
	static uint8_t type;
	static int64_t num = 0;
	static uint32_t num32;
	static uint8_t *temp_P;
	static double numd = 0;
	temp_P = (uint8_t*) strstr((char*) data, "(");
	strncpy((char*) myData, (char*) temp_P, 32);
	temp_P = (uint8_t*) strstr((char*) data, "(");
	*temp_P = '\0';
	strncpy((char*) format, (char*) data,32);
	type = format[strlen((char*) format) - 1];
	if (format[0] == '%') {
		if (type == 'f') {
			sscanf((char*) myData, "(%lf)", &numd);
			sprintf((char*) data, (char*) format, numd);
		} else {
			sscanf((char*) myData, "(%lld)", &num);
			sprintf((char*) data, (char*) format, num);
		}
	}
	if (format[0] == 'm') {
		sscanf((char*) myData, "(%lu)", &num32);
		sd_flash->address = num32;
		sd_flash->data = data;
		SDLOG_FLASH_Read(sd_flash);
	}
	LOG_INIT(__func__, OK);
	return;
}

void JumpToBootloader(void) {
	*(uint32_t*)SDLOG_A_Fcount = 1609;
	void (*SysMemBootJump)(void);

	/**
	 * Step: Set system memory address.
	 *
	 *       For STM32F429, system memory is on 0x1FFF 0000
	 *       For other families, check AN2606 document table 110 with descriptions of memory addresses
	 */
	volatile uint32_t addr = 0x1FFF0000;

	/**
	 * Step: Disable RCC, set it to default (after reset) settings
	 *       Internal clock, no PLL, etc.
	 */
#if defined(USE_HAL_DRIVER)
	HAL_RCC_DeInit();
	HAL_DeInit(); // add by ctien
#endif /* defined(USE_HAL_DRIVER) */
#if defined(USE_STDPERIPH_DRIVER)
	RCC_DeInit();
#endif /* defined(USE_STDPERIPH_DRIVER) */

	/**
	 * Step: Disable systick timer and reset it to default values
	 */
	SysTick->CTRL = 0;
	SysTick->LOAD = 0;
	SysTick->VAL = 0;

	/**
	 * Step: Disable all interrupts
	 */
//    __disable_irq(); // changed by ctien
	/**
	 * Step: Remap system memory to address 0x0000 0000 in address space
	 *       For each family registers may be different.
	 *       Check reference manual for each family.
	 *
	 *       For STM32F4xx, MEMRMP register in SYSCFG is used (bits[1:0])
	 *       For STM32F0xx, CFGR1 register in SYSCFG is used (bits[1:0])
	 *       For others, check family reference manual
	 */
	//Remap by hand... {
#if defined(STM32F7)
	SYSCFG->MEMRMP = 0x01;
#endif
#if defined(STM32F0)
    SYSCFG->CFGR1 = 0x01;
#endif
	//} ...or if you use HAL drivers
	__HAL_SYSCFG_REMAPMEMORY_SYSTEMFLASH();//Call HAL macro to do this for you

	/**
	 * Step: Set jump memory location for system memory
	 *       Use address with 4 bytes offset which specifies jump location where program starts
	 */
	SysMemBootJump = (void (*)(void)) (*((uint32_t*) (addr + 4)));

	/**
	 * Step: Set main stack pointer.
	 *       This step must be done last otherwise local variables in this function
	 *       don't have proper value since stack pointer is located on different position
	 *
	 *       Set direct address location which specifies stack pointer in SRAM location
	 */
	__set_MSP(*(uint32_t*) addr);

	/**
	 * Step: Actually call our function to jump to set location
	 *       This will start system memory execution
	 */
	SysMemBootJump();

	/**
	 * Step: Connect USB<->UART converter to dedicated USART pins and test
	 *       and test with bootloader works with STM32 STM32 Cube Programmer
	 */
}

void LOG_CMD(SDLOG_CMD_t *cmd, SDLOG_STATUS_t res) {
	*(uint32_t*)SDLOG_A_Fcount = 1609;
	if (cmd_run == 1) {
		int i,len;
		if (strlen((char*) flash_read(cmd->name_str)) > 0) {
			if (res == RUN) {
				sprintf((char*) logData, "\r\n%-16.16s() 0x70001%02X0 (%d s)", (char*) flash_read(cmd->name_str), cmd->index, (int)seconds);
				for (i = strlen((char*) logData); i < 40; i++) {
					logData[i] = (uint8_t) ' ';
				}
				logData[i] = '\0';
			}
			if (res == OK) {
				sprintf((char*) logData2, " [       OK ]");
			}
			if (res == EROR) {
				sprintf((char*) logData2, " [  FAILED  ]");
			}
			if (res == EMPTY) {
				sprintf((char*) logData2, " [   EMPTY  ]");
			}
			if (res == TIMEOUT) {
				sprintf((char*) logData2, " [ TIMEOUT  ]");
			}
			if (res == CRCERROR) {
				sprintf((char*) logData2, " [ CRCERROR ]");
			}
			if(res == RUN){
				if (usbDebug == 1) {
					CDC_Transmit_FS(logData, strlen((char*) logData));
					HAL_Delay(1);
				} else {
					len = strlen((char*)logData);
					for (i = 0; i < len; i++) {
						ITM_SendChar(logData[i]);
					}
				}
			}
			else{
				if (usbDebug == 1) {
					CDC_Transmit_FS(logData2, strlen((char*) logData2));
					HAL_Delay(1);
				} else {
					len = strlen((char*)logData2);
					for (i = 0; i < len; i++) {
						ITM_SendChar(logData2[i]);
					}
				}
			}
		}
		HAL_Delay(1);
	}
}
void LOG_MEM(const char *name, uint32_t address, SDLOG_STATUS_t res) {
	*(uint32_t*)SDLOG_A_Fcount = 1610;
	if (mem_run == 1) {
		int i,len;
		if (res == RUN) {
			sprintf((char*) logData, "\n%s() 0x%08lX (%d s)", name, address, (int)seconds);
			for (i = strlen((char*) logData); i < 62; i++) {
				logData[i] = (uint8_t) ' ';
			}
			logData[i] = '\0';
		}
		if (res == OK) {
			sprintf((char*) logData2, " [       OK ]");
		}
		if (res == EROR) {
			sprintf((char*) logData2, " [  FAILED  ]");
		}
		if (res == EMPTY) {
			sprintf((char*) logData2, " [   EMPTY  ]");
		}
		if (res == TIMEOUT) {
			sprintf((char*) logData2, " [ TIMEOUT  ]");
		}
		if (res == CRCERROR) {
			sprintf((char*) logData2, " [ CRCERROR ]");
		}
		if(res == RUN){
			if (usbDebug == 1) {
				CDC_Transmit_FS(logData, strlen((char*) logData));
				HAL_Delay(1);
			} else {
				len = strlen((char*)logData);
				for (i = 0; i < len; i++) {
					ITM_SendChar(logData[i]);
				}
			}
		}
		else{
			if (usbDebug == 1) {
				CDC_Transmit_FS(logData2, strlen((char*) logData2));
				HAL_Delay(1);
			} else {
				len = strlen((char*)logData2);
				for (i = 0; i < len; i++) {
					ITM_SendChar(logData2[i]);
				}
			}
		}
		HAL_Delay(1);
	}
}
void LOG_INIT(const char *name, SDLOG_STATUS_t res) {
	if (init_run == 1) {
		int i,len;
		if (res == RUN) {
			sprintf((char*) logData, "\n%s() (%d s)", name, (int)seconds);
			for (i = strlen((char*) logData); i < 62; i++) {
				logData[i] = (uint8_t) ' ';
			}
			logData[i] = '\0';
		}
		if (res == OK) {
			sprintf((char*) logData2, " [       OK ]");
		}
		if (res == EROR) {
			sprintf((char*) logData2, " [  FAILED  ]");
		}
		if (res == EMPTY) {
			sprintf((char*) logData2, " [   EMPTY  ]");
		}
		if (res == TIMEOUT) {
			sprintf((char*) logData2, " [ TIMEOUT  ]");
		}
		if (res == CRCERROR) {
			sprintf((char*) logData2, " [ CRCERROR ]");
		}
		if(res == RUN){
			if (usbDebug == 1) {
				CDC_Transmit_FS(logData, strlen((char*) logData));
				HAL_Delay(1);
			} else {
				len = strlen((char*)logData);
				for (i = 0; i < len; i++) {
					ITM_SendChar(logData[i]);
				}
			}
		}
		else{
			if (usbDebug == 1) {
				CDC_Transmit_FS(logData2, strlen((char*) logData2));
				HAL_Delay(1);
			} else {
				len = strlen((char*)logData2);
				for (i = 0; i < len; i++) {
					ITM_SendChar(logData2[i]);
				}
			}
		}
	}
}
SDLOG_STATUS_t getID(uint8_t *data) {
	uint8_t temp_A[30];
	uint32_t IDAddress = 0x1FFF7590;
	memcpy((char*) data, (char*) flash_read(IDAddress), 12);
	memcpy(temp_A,data,16);
  memcpy(data,temp_A+5,6);
	sprintf((char*) data+6, "%02X%04X%04X", temp_A[4], (temp_A[1] << 8) + temp_A[0], (temp_A[3] << 8) + temp_A[2]);
	return OK;
}
uint8_t* flash_read(uint32_t address) {
	//*(uint32_t*)SDLOG_A_Fcount = 1613;
	assert(address != 0);
	volatile uint32_t read_data;
	memset((uint8_t*) flash_data, 0, 17);
	int i;
	for (i = 0; i < 16; i += 4) {
		read_data = *(uint32_t*) (address + i);
		flash_data[i] = (uint8_t) read_data;
		flash_data[i + 1] = (uint8_t) (read_data >> 8);
		flash_data[i + 2] = (uint8_t) (read_data >> 16);
		flash_data[i + 3] = (uint8_t) (read_data >> 24);
	}
	return (uint8_t*) flash_data;
}

USB_CABLE_e usb_device_check_plug_state(void) {
	//*(uint32_t*)SDLOG_A_Fcount = 1614;
	usbstate = USB_CABLE_UNPLUGGED;
	if(hUsbDeviceFS.dev_state == 0x03){
		usbstate = USB_CABLE_PLUGGED;
	}
	HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_RESET);
	HAL_Delay(100);
	HAL_GPIO_WritePin(GREEN_GPIO_Port, GREEN_Pin, GPIO_PIN_SET);
	HAL_Delay(1000);
	if(hUsbDeviceFS.dev_state == 0x03){
		usbstate = USB_CABLE_PLUGGED;
	}
	return usbstate;
}

int SDLOG_Get_Battery(int type){
	//vref = 2.5V -> 4095
	//vin = V/2
	//vin = (x*5)/4096
	//vin = (x/819.2)
	int i,j=0,bat,flag=0;
	if(HAL_GPIO_ReadPin(ONSENSOR_GPIO_Port, ONSENSOR_Pin) == GPIO_PIN_RESET){
		flag = 1;
		HAL_GPIO_WritePin(ONSENSOR_GPIO_Port, ONSENSOR_Pin, GPIO_PIN_SET);
	}
	HAL_GPIO_WritePin(BATMON_GPIO_Port, BATMON_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(REF_EN_GPIO_Port, REF_EN_Pin, GPIO_PIN_SET);
	float V;
	for(i=0;i<4096;i++){
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, i);
		if(HAL_COMP_GetOutputLevel(&hcomp1) == COMP_OUTPUT_LEVEL_HIGH){
			j++;
		}
	}
	V = j/819.2;
	if(V < 3){
		bat = 0;
	}
	if(V >= 3 && V < 3.4){
		bat = (10/0.4)*(V-3.0);
	}
	if(V >= 3.4 && V < 3.7){
		bat = 10 + 70*((V-3.4)/0.3);
	}
	if(V >= 3.7 && V <= 4.2){
		bat = 80 + 20*((V-3.7)/0.5);
	}
	if(V > 4.2){
		bat = 100;
  }
  if(type == 0){
	  itoa(bat,(char*)BATT,10);
  }
  if(type == 1){
    itoa((int)(V*1000),(char*)BATT,10);
  }
	if(flag){
		HAL_GPIO_WritePin(ONSENSOR_GPIO_Port, ONSENSOR_Pin, GPIO_PIN_RESET);
	}
	HAL_GPIO_WritePin(BATMON_GPIO_Port, BATMON_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(REF_EN_GPIO_Port, REF_EN_Pin, GPIO_PIN_RESET);
	return 0;
}
HAL_StatusTypeDef SDLog2HAL(SDLOG_STATUS_t stat){
  if(stat == OK)
    return HAL_OK;
  if(stat == EROR)
    return HAL_ERROR;
  if(stat == TIMEOUT)
    return HAL_TIMEOUT;
  return HAL_OK;
}
SDLOG_STATUS_t HAL2SDLog(HAL_StatusTypeDef stat){
  if(stat == HAL_OK)
    return OK;
  if(stat == HAL_ERROR)
    return EROR;
  if(stat == HAL_TIMEOUT)
    return TIMEOUT;
  return OK;
}
