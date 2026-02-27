/*
 * SDLOG_GPIO.c
 *
 *  Created on: Mar 1, 2024
 *      Author: pcbde
 */


#include "SDLOG_GPIO.h"

SDLOG_STATUS_t SDLOG_GPIO_Get_PortPin(SDLOG_GPIO_t* gpio);
SDLOG_STATUS_t SDLOG_GPIO_Get_InitValues(SDLOG_GPIO_t* gpio);


SDLOG_GPIO_t* SDLOG_GPIO_Create(void){
	*(uint32_t*)SDLOG_A_Fcount = 601;
	LOG_INIT(__func__, RUN);
	SDLOG_GPIO_t *gpio = (SDLOG_GPIO_t*)malloc(sizeof(SDLOG_GPIO_t));
	LOG_INIT(__func__, OK);
	return gpio;
}
SDLOG_STATUS_t SDLOG_GPIO_Init(SDLOG_GPIO_t* gpio){
	*(uint32_t*)SDLOG_A_Fcount = 602;
	assert(gpio->buffer != NULL);
	int i;
	for(i=0;i<SDLOG_A_GPIO_Init_Index;i++){
		gpio->address = SDLOG_ADRESS_get(SDLOG_A_GPIO_Init_Start, SDLOG_A_GPIO_Init_Count, SDLOG_A_GPIO_Init_Index, 0, i);
		strncpy((char*)gpio->buffer,(char*)flash_read(gpio->address),16);
		if(strlen((char*)gpio->buffer) == 8){
			gpio->address += SDLOG_A_GPIO_Init_Diff;
			SDLOG_GPIO_Get_PortPin(gpio);
			gpio->init.Pin = gpio->pin;
			SDLOG_GPIO_Get_InitValues(gpio);
			HAL_GPIO_Init(gpio->Port, &gpio->init);
		}
	}
	return OK;
}
SDLOG_STATUS_t SDLOG_GPIO_DeInit(SDLOG_GPIO_t* gpio){
	*(uint32_t*)SDLOG_A_Fcount = 603;
	assert(gpio->buffer != NULL);
	LOG_INIT(__func__, RUN);
	int i;
	for(i=0;i<SDLOG_A_GPIO_Init_Index;i++){
		gpio->address = SDLOG_ADRESS_get(SDLOG_A_GPIO_DeInit_Start, SDLOG_A_GPIO_DeInit_Count, SDLOG_A_GPIO_DeInit_Index, 0, i);
		strncpy((char*)gpio->buffer,(char*)flash_read(gpio->address),16);
		if(strlen((char*)gpio->buffer) == 8){
			gpio->address += SDLOG_A_GPIO_DeInit_Diff;
			SDLOG_GPIO_Get_PortPin(gpio);
			gpio->init.Pin = gpio->pin;
			SDLOG_GPIO_Get_InitValues(gpio);
			HAL_GPIO_Init(gpio->Port, &gpio->init);
		}
	}
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_GPIO_Delete(SDLOG_GPIO_t* gpio){
  UNUSED(gpio);
	*(uint32_t*)SDLOG_A_Fcount = 604;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_GPIO_Get_PortPin(SDLOG_GPIO_t* gpio){
	*(uint32_t*)SDLOG_A_Fcount = 605;
	switch (gpio->address) {
		case SDLOG_A_GPIO_WAKE0://PE2
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_2;
			break;
		case SDLOG_A_GPIO_ADC_IN0://PC0
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_0;
			break;
		case SDLOG_A_GPIO_ADC_OUT0://PC1
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_1;
			break;
		case SDLOG_A_GPIO_BOARD0_D://PA7
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_7;
			break;
		case SDLOG_A_GPIO_UART2_RXD://PD5
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_5;
			break;
		case SDLOG_A_GPIO_UART2_TXD://PA3
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_3;
			break;
		case SDLOG_A_GPIO_LORA0_D://PA2
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_2;
			break;
		case SDLOG_A_GPIO_MOD0_D://PE5
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_5;
			break;
		case SDLOG_A_GPIO_UART2_CTC://PA1
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_1;
			break;
		case SDLOG_A_GPIO_UART2_RTC://PD3
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_3;
			break;
		case SDLOG_A_GPIO_UART2_DTR://PE6
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_6;
			break;
		case SDLOG_A_GPIO_UART2_RI://PC13
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_13;
			break;
		case SDLOG_A_GPIO_SPI1_CLK://PE13
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_13;
			break;
		case SDLOG_A_GPIO_SPI1_MISO://PE14
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_14;
			break;
		case SDLOG_A_GPIO_SPI1_MOSI://PE15
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_15;
			break;
		case SDLOG_A_GPIO_SPI1_SS://PE12
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_12;
			break;
		case SDLOG_A_GPIO_W0_DIS://PE9
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_9;
			break;
		case SDLOG_A_GPIO_PERST0://PA15
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_15;
			break;
		case SDLOG_A_GPIO_SCL1://PB8
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_8;
			break;
		case SDLOG_A_GPIO_SDA1://PB9
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_9;
			break;
		case SDLOG_A_GPIO_LED_WAN://PD9
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_9;
			break;
		case SDLOG_A_GPIO_STATUS0://PD8
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_8;
			break;
		case SDLOG_A_GPIO_1PPS://PE3
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_3;
			break;
		case SDLOG_A_GPIO_UNUSED1://PE7
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_7;
			break;
		case SDLOG_A_GPIO_UNUSED2://PD10
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_10;
			break;
		case SDLOG_A_GPIO_UNUSED3://PD11
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_11;
			break;
		case SDLOG_A_GPIO_BUZZER://PD12
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_12;
			break;
		case SDLOG_A_GPIO_SD0://PC8
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_8;
			break;
		case SDLOG_A_GPIO_SD1://PC9
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_9;
			break;
		case SDLOG_A_GPIO_USART1_TX://PA10
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_10;
			break;
		case SDLOG_A_GPIO_SWDIO://PA13
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_13;
			break;
		case SDLOG_A_GPIO_SWDCLK://PA14
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_14;
			break;
		case SDLOG_A_GPIO_WAKE1://PE4
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_4;
			break;
		case SDLOG_A_GPIO_ADC_IN1://PC2
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_2;
			break;
		case SDLOG_A_GPIO_ADC_OUT1://PC3
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_3;
			break;
		case SDLOG_A_GPIO_BOARD1_D://PA8
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_8;
			break;
		case SDLOG_A_GPIO_UART3_RXD://PC4
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_4;
			break;
		case SDLOG_A_GPIO_UART3_TXD://PC5
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_5;
			break;
		case SDLOG_A_GPIO_LORA1_D://PB7
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_7;
			break;
		case SDLOG_A_GPIO_MOD1_D://PE0
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_0;
			break;
		case SDLOG_A_GPIO_UART3_CTC://PB1
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_1;
			break;
		case SDLOG_A_GPIO_UART3_RTC://PA6
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_6;
			break;
		case SDLOG_A_GPIO_UART3_DTR://PD1
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_1;
			break;
		case SDLOG_A_GPIO_UART3_RI://PD0
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_0;
			break;
		case SDLOG_A_GPIO_SPI2_CLK://PB13
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_13;
			break;
		case SDLOG_A_GPIO_SPI2_MISO://PB14
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_14;
			break;
		case SDLOG_A_GPIO_SPI2_MOSI://PB15
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_15;
			break;
		case SDLOG_A_GPIO_SPI2_SS://PB12
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_12;
			break;
		case SDLOG_A_GPIO_W1_DIS://PA4
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_4;
			break;
		case SDLOG_A_GPIO_PERST1://PA5
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_5;
			break;
		case SDLOG_A_GPIO_SCL2://PB10
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_10;
			break;
		case SDLOG_A_GPIO_SDA2://PB11
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_11;
			break;
		case SDLOG_A_GPIO_SD2://PC10
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_10;
			break;
		case SDLOG_A_GPIO_SD3://PC11
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_11;
			break;
		case SDLOG_A_GPIO_SD_CLK://PC12
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_12;
			break;
		case SDLOG_A_GPIO_SD_CMD://PD2
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_2;
			break;
		case SDLOG_A_GPIO_UNUSED4://PD4
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_4;
			break;
		case SDLOG_A_GPIO_SWDTR://PB3
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_3;
			break;
		case SDLOG_A_GPIO_UNUSED5://PB4
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_4;
			break;
		case SDLOG_A_GPIO_USART1_RX://PB11
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_11;
			break;
		case SDLOG_A_GPIO_UNUSED6://PE1
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_1;
			break;
		case SDLOG_A_GPIO_DN://PA11
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_11;
			break;
		case SDLOG_A_GPIO_DP://PA12
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_12;
			break;

		case SDLOG_A_GPIO_REF_EN://PA0
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_0;
			break;
		case SDLOG_A_GPIO_BATM_EN://PB0
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_0;
			break;
		case SDLOG_A_GPIO_SOLAR_EN://PD13
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_13;
			break;
		case SDLOG_A_GPIO_SENSOR_EN://PD15
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_15;
			break;
		case SDLOG_A_GPIO_3V3_ON://PC6
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_6;
			break;
		case SDLOG_A_GPIO_3V3_EN://PC7
			gpio->Port = GPIOC;
			gpio->pin = GPIO_PIN_7;
			break;
		case SDLOG_A_GPIO_BATM://PB2
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_2;
			break;
		case SDLOG_A_GPIO_STDBY://PD6
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_6;
			break;
		case SDLOG_A_GPIO_CHRG://PD7
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_7;
			break;
		case SDLOG_A_GPIO_BUTTON://PB5
			gpio->Port = GPIOB;
			gpio->pin = GPIO_PIN_5;
			break;
		case SDLOG_A_GPIO_SD_DET://PD14
			gpio->Port = GPIOD;
			gpio->pin = GPIO_PIN_14;
			break;
		case SDLOG_A_GPIO_VUSB://PA9
			gpio->Port = GPIOA;
			gpio->pin = GPIO_PIN_9;
			break;
		case SDLOG_A_GPIO_RED://PE11
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_11;
			break;
		case SDLOG_A_GPIO_GREEN://PE10
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_10;
			break;
		case SDLOG_A_GPIO_BLUE://PE8
			gpio->Port = GPIOE;
			gpio->pin = GPIO_PIN_8;
			break;
	}
	return OK;
}

SDLOG_STATUS_t SDLOG_GPIO_Get_InitValues(SDLOG_GPIO_t* gpio){
	*(uint32_t*)SDLOG_A_Fcount = 606;
	uint8_t temp[3];
	temp[2] = '\0';
	temp[0] = gpio->buffer[0];
	temp[1] = gpio->buffer[1];
	switch (atoi((char*)temp)) {
		case 0://PE2
			gpio->init.Mode = GPIO_MODE_INPUT;
			break;
		case 1://PE2
			gpio->init.Mode = GPIO_MODE_OUTPUT_PP;
			break;
		case 2://PE2
			gpio->init.Mode = GPIO_MODE_OUTPUT_OD;
			break;
		case 3://PE2
			gpio->init.Mode = GPIO_MODE_AF_PP;
			break;
		case 4://PE2
			gpio->init.Mode = GPIO_MODE_AF_OD;
			break;
		case 5://PE2
			gpio->init.Mode = GPIO_MODE_ANALOG;
			break;
		case 6://PE2
			gpio->init.Mode = GPIO_MODE_ANALOG_ADC_CONTROL;
			break;
		case 7://PE2
			gpio->init.Mode = GPIO_MODE_IT_RISING;
			break;
		case 8://PE2
			gpio->init.Mode = GPIO_MODE_IT_FALLING;
			break;
		case 9://PE2
			gpio->init.Mode = GPIO_MODE_IT_RISING_FALLING;
			break;
		case 10://PE2
			gpio->init.Mode = GPIO_MODE_EVT_RISING;
			break;
		case 11://PE2
			gpio->init.Mode = GPIO_MODE_EVT_FALLING;
			break;
		case 12://PE2
			gpio->init.Mode = GPIO_MODE_EVT_RISING_FALLING;
			break;
	}
	temp[0] = gpio->buffer[2];
	temp[1] = gpio->buffer[3];
	switch (atoi((char*)temp)) {
		case 0://PE2
			gpio->init.Speed = GPIO_SPEED_FREQ_LOW;
			break;
		case 1://PE2
			gpio->init.Speed = GPIO_SPEED_FREQ_MEDIUM;
			break;
		case 2://PE2
			gpio->init.Speed = GPIO_SPEED_FREQ_HIGH;
			break;
		case 3://PE2
			gpio->init.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
			break;
	}
	temp[0] = gpio->buffer[4];
	temp[1] = gpio->buffer[5];
	switch (atoi((char*)temp)) {
		case 0://PE2
			gpio->init.Pull = GPIO_NOPULL;
			break;
		case 1://PE2
			gpio->init.Pull = GPIO_PULLUP;
			break;
		case 2://PE2
			gpio->init.Pull = GPIO_PULLDOWN;
			break;
	}
	if(gpio->init.Mode == GPIO_MODE_AF_PP || gpio->init.Mode == GPIO_MODE_AF_OD){
		temp[0] = gpio->buffer[6];
		temp[1] = gpio->buffer[7];
		switch (atoi((char*)temp)) {
			case 0://PE2
				gpio->init.Alternate = GPIO_AF0_RTC_50Hz;
				break;
			case 1://PE2
				gpio->init.Alternate = GPIO_AF0_MCO;
				break;
			case 2://PE2
				gpio->init.Alternate = GPIO_AF0_SWJ;
				break;
			case 3://PE2
				gpio->init.Alternate = GPIO_AF0_LCDBIAS;
				break;
			case 4://PE2
				gpio->init.Alternate = GPIO_AF0_TRACE;
				break;

			case 5://PE2
				gpio->init.Alternate = GPIO_AF1_TIM1;
				break;
			case 6://PE2
				gpio->init.Alternate = GPIO_AF1_TIM2;
				break;
			case 7://PE2
				gpio->init.Alternate = GPIO_AF1_TIM5;
				break;
			case 8://PE2
				gpio->init.Alternate = GPIO_AF1_TIM8;
				break;
			case 9://PE2
				gpio->init.Alternate = GPIO_AF1_IR;
				break;

			case 10://PE2
				gpio->init.Alternate = GPIO_AF2_TIM1;
				break;
			case 11://PE2
				gpio->init.Alternate = GPIO_AF2_TIM2;
				break;
			case 12://PE2
				gpio->init.Alternate = GPIO_AF2_TIM3;
				break;
			case 13://PE2
				gpio->init.Alternate = GPIO_AF2_TIM4;
				break;
			case 14://PE2
				gpio->init.Alternate = GPIO_AF2_TIM5;
				break;

			case 16://PE2
				gpio->init.Alternate = GPIO_AF3_TIM8;
				break;
			case 17://PE2
				gpio->init.Alternate = GPIO_AF3_TIM1_COMP2;
				break;
			case 18://PE2
				gpio->init.Alternate = GPIO_AF3_TIM1_COMP1;
				break;

			case 19://PE2
				gpio->init.Alternate = GPIO_AF4_I2C1;
				break;
			case 20://PE2
				gpio->init.Alternate = GPIO_AF4_I2C2;
				break;
			case 21://PE2
				gpio->init.Alternate = GPIO_AF4_I2C3;
				break;

			case 22://PE2
				gpio->init.Alternate = GPIO_AF5_SPI1;
				break;
			case 23://PE2
				gpio->init.Alternate = GPIO_AF5_SPI2;
				break;

			case 24://PE2
				gpio->init.Alternate = GPIO_AF6_SPI3;
				break;
			case 25://PE2
				gpio->init.Alternate = GPIO_AF6_DFSDM1;
				break;

			case 26://PE2
				gpio->init.Alternate = GPIO_AF7_USART1;
				break;
			case 27://PE2
				gpio->init.Alternate = GPIO_AF7_USART2;
				break;
			case 28://PE2
				gpio->init.Alternate = GPIO_AF7_USART3;
				break;

			case 29://PE2
				gpio->init.Alternate = GPIO_AF8_UART4;
				break;
			case 30://PE2
				gpio->init.Alternate = GPIO_AF8_UART5;
				break;
			case 31://PE2
				gpio->init.Alternate = GPIO_AF8_LPUART1;
				break;

			case 32://PE2
				gpio->init.Alternate = GPIO_AF9_CAN1;
				break;
			case 33://PE2
				gpio->init.Alternate = GPIO_AF9_TSC;
				break;

			case 34://PE2
				gpio->init.Alternate = GPIO_AF10_OTG_FS;
				break;
			case 35://PE2
				gpio->init.Alternate = GPIO_AF10_QUADSPI;
				break;

			case 36://PE2
				gpio->init.Alternate = GPIO_AF11_LCD;
				break;

			case 37://PE2
				gpio->init.Alternate = GPIO_AF12_FMC;
				break;
			case 38://PE2
				gpio->init.Alternate = GPIO_AF12_SWPMI1;
				break;
			case 39://PE2
				gpio->init.Alternate = GPIO_AF12_COMP1;
				break;
			case 40://PE2
				gpio->init.Alternate = GPIO_AF12_COMP2;
				break;
			case 41://PE2
				gpio->init.Alternate = GPIO_AF12_SDMMC1;
				break;

			case 42://PE2
				gpio->init.Alternate = GPIO_AF13_SAI1;
				break;
			case 43://PE2
				gpio->init.Alternate = GPIO_AF13_SAI2;
				break;
			case 44://PE2
				gpio->init.Alternate = GPIO_AF13_TIM8_COMP2;
				break;
			case 45://PE2
				gpio->init.Alternate = GPIO_AF13_TIM8_COMP1;
				break;

			case 46://PE2
				gpio->init.Alternate = GPIO_AF14_TIM2;
				break;
			case 47://PE2
				gpio->init.Alternate = GPIO_AF14_TIM15;
				break;
			case 48://PE2
				gpio->init.Alternate = GPIO_AF14_TIM16;
				break;
			case 49://PE2
				gpio->init.Alternate = GPIO_AF14_TIM17;
				break;
			case 50://PE2
				gpio->init.Alternate = GPIO_AF14_LPTIM2;
				break;
			case 51://PE2
				gpio->init.Alternate = GPIO_AF14_TIM8_COMP1;
				break;

			case 52://PE2
				gpio->init.Alternate = GPIO_AF15_EVENTOUT;
				break;
		}
	}
	return OK;
}

SDLOG_STATUS_t SDLOG_GPIO_Get(SDLOG_GPIO_t* gpio){
	*(uint32_t*)SDLOG_A_Fcount = 607;
	SDLOG_GPIO_Get_PortPin(gpio);
	gpio->shift = 0;
	switch (gpio->pin) {
		case GPIO_PIN_0:
			gpio->shift = 0;
			break;
		case GPIO_PIN_1:
			gpio->shift = 2;
			break;
		case GPIO_PIN_2:
			gpio->shift = 4;
			break;
		case GPIO_PIN_3:
			gpio->shift = 6;
			break;
		case GPIO_PIN_4:
			gpio->shift = 8;
			break;
		case GPIO_PIN_5:
			gpio->shift = 10;
			break;
		case GPIO_PIN_6:
			gpio->shift = 12;
			break;
		case GPIO_PIN_7:
			gpio->shift = 14;
			break;
		case GPIO_PIN_8:
			gpio->shift = 16;
			break;
		case GPIO_PIN_9:
			gpio->shift = 18;
			break;
		case GPIO_PIN_10:
			gpio->shift = 20;
			break;
		case GPIO_PIN_11:
			gpio->shift = 22;
			break;
		case GPIO_PIN_12:
			gpio->shift = 24;
			break;
		case GPIO_PIN_13:
			gpio->shift = 26;
			break;
		case GPIO_PIN_14:
			gpio->shift = 28;
			break;
		case GPIO_PIN_15:
			gpio->shift = 30;
			break;
	}
	if((gpio->Port->MODER & (0x03 << gpio->shift)) == (uint32_t)(0x00 << gpio->shift)){//input
		gpio->data[0]='0';
		gpio->data[1]='0';
	}
	else if((gpio->Port->MODER & (0x03 << gpio->shift)) == (uint32_t)(0x01 << gpio->shift)){//output
		gpio->data[0]='0';
		gpio->data[1]='1';
	}
	else if((gpio->Port->MODER & (0x03 << gpio->shift)) == (uint32_t)(0x02 << gpio->shift)){//Alternate
		gpio->data[0]='1';
		gpio->data[1]='0';
	}
	else if((gpio->Port->MODER & (0x03 << gpio->shift)) == (uint32_t)(0x03 << gpio->shift)){//analog
		gpio->data[0]='1';
		gpio->data[1]='1';
	}
	if((gpio->Port->IDR & gpio->pin)  != (uint32_t)0x00u){//set
		gpio->data[2]='0';
		gpio->data[3]='1';
	}
	else{//reset
		gpio->data[2]='0';
		gpio->data[3]='0';
	}
	int i;
	for(i=4;i<16;i++){
		gpio->data[i] = '\0';
	}
	return OK;
}
SDLOG_STATUS_t SDLOG_GPIO_Set(SDLOG_GPIO_t* gpio){
	*(uint32_t*)SDLOG_A_Fcount = 608;
	LOG_INIT(__func__, RUN);
	assert(gpio->data != NULL);
	SDLOG_GPIO_Get_PortPin(gpio);
	if(gpio->data[0] == '0'){
		gpio->Port->BRR = (uint32_t)gpio->pin;
	}
	if(gpio->data[0] == '1'){
		gpio->Port->BSRR = (uint32_t)gpio->pin;
	}
	strncpy((char*)sd_gpio->data,"OK",16);
	LOG_INIT(__func__, OK);
	return OK;
}
