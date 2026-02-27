/*
 * SD_SPI.c
 *
 *  Created on: Apr 3, 2024
 *      Author: pcbde
 */

#include "SD_SPI.h"
#include "tim.h"


uint8_t CRCTable[256];;


uint8_t getCRC(uint8_t message[], int length)
{
	*(uint32_t*)SDLOG_A_Fcount = 101;
  int i;
  uint8_t CRC1 = 0;

  for (i = 0; i < length; ++i)
    CRC1 = CRCAdd(CRC1, message[i]);

  return CRC1;
}
uint8_t CRCAdd(uint8_t CRC1, uint8_t message_byte)
{
	*(uint32_t*)SDLOG_A_Fcount = 102;
    return CRCTable[(CRC1 << 1) ^ message_byte];
}
void GenerateCRCTable()
{
	*(uint32_t*)SDLOG_A_Fcount = 103;
  int i, j;
  uint8_t CRCPoly = 0x89;  // the value of our CRC-7 polynomial

  // generate a table value for all 256 possible byte values
  for (i = 0; i < 256; ++i) {
    CRCTable[i] = (i & 0x80) ? i ^ CRCPoly : i;
    for (j = 1; j < 8; ++j) {
        CRCTable[i] <<= 1;
        if (CRCTable[i] & 0x80)
            CRCTable[i] ^= CRCPoly;
    }
  }
}
int SD_Read_blocks(uint8_t* data,uint32_t address,int len){
  UNUSED(len);
	*(uint32_t*)SDLOG_A_Fcount = 104;
	uint32_t count = 0,i;
	address *= 512;
	CS_L();
	data[0] = CMD17;
	data[1] = (uint8_t)(address >> 24);
	data[2] = (uint8_t)(address >> 16);
	data[3] = (uint8_t)(address >> 8);
	data[4] = (uint8_t)(address >> 0);
	data[5] = (getCRC(data, 5) << 1) | 1;
	if(SPI_IO(data, data, 6, 1, 16)){
		if(data[0] != 0xFF){
			while(count ++ < (SD_READ_TIMEOUT/(16*DELAY))){
				if(SPI_RW(0xFF) == 0xFE){
					break;
				}
			}
			if(count == (SD_READ_TIMEOUT/(16*DELAY))){
				CS_H();
				return 0;
			}
			for(i=0;i<SD_BUFFER_SIZE;i++){
				data[i] = SPI_RW(0xFF);
			}
			SPI_RW(0xFF);
			SPI_RW(0xFF);
		}
		else{
			CS_H();
			return 0;
		}
	}
	else{
		CS_H();
		return 0;
	}
	CS_H();
	return 1;
}
int SD_Write_blocks(uint8_t* data,uint32_t address,int len){
  UNUSED(len);
	*(uint32_t*)SDLOG_A_Fcount = 105;
	uint32_t count = 0;
  int i;
	address *= 512;
	uint8_t arg[10];
	CS_L();
	arg[0] = CMD24;
	arg[1] = (uint8_t)(address >> 24);
	arg[2] = (uint8_t)(address >> 16);
	arg[3] = (uint8_t)(address >> 8);
	arg[4] = (uint8_t)(address >> 0);
	arg[5] = (getCRC(arg, 5) << 1) | 1;
	if(SPI_IO(arg, arg, 6, 1, 16)){
		if(arg[0] == 0x00){
			SPI_RW(0xFE);
			for(i=0;i<SD_BUFFER_SIZE;i++){
				SPI_RW(data[i]);
			}
			while(count ++ < (SD_WRITE_TIMEOUT/(16*DELAY))){
				data[0] = SPI_RW(0xFF);
				if(data[0] != 0xFF){
					break;
				}
			}
			if(count == SD_WRITE_TIMEOUT/(16*DELAY)){
				CS_H();
				return 0;
			}
			if((data[0] & 0x1F) == 0x05){//data Accepted
				count = 0;
				while(count ++ < (SD_WRITE_TIMEOUT/(16*DELAY))){
					if(SPI_RW(0xFF) != 0x00){
						break;
					}
				}
				if(count == SD_WRITE_TIMEOUT/(16*DELAY)){
					CS_H();
					return 0;
				}
			}
		}
		else{
			CS_H();
			return 0;
		}
	}
	else{
		CS_H();
		return 0;
	}
	CS_H();
	return 1;
}
int SD_Init(){
	*(uint32_t*)SDLOG_A_Fcount = 106;
	LOG_INIT(__func__, RUN);
	GenerateCRCTable();
	int count = 0;
	uint8_t data[10];
	uint8_t res[10];
	CS_H();
	SPI_Delay(10000);// 10ms delay
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	SPI_RW(0xFF);
	CS_L();
	do{
		data[0] = CMD0;
		data[1] = 0x00;
		data[2] = 0x00;
		data[3] = 0x00;
		data[4] = 0x00;
		data[5] = (getCRC(data, 5) << 1) | 1;
		if(SPI_IO(data, res, 6, 1, 16)){
			if(res[0] == 0x01){
				break;
			}
		}
		count ++;
	}while(count < 10000);
	if(count == 10000){
		CS_H();
		LOG_INIT(__func__, EROR);
		return 0;
	}
	data[0] = CMD8;
	data[1] = 0x00;
	data[2] = 0x00;
	data[3] = 0x01;
	data[4] = 0xAA;
	data[5] = (getCRC(data, 5) << 1) | 1;
	if(SPI_IO(data, res, 6, 5, 16)){
		if(res[0] & (1 << 2)){//Illegal Command Older Card
		}
		else{
			if(res[0] == 0x01){//In idle State
				if((res[3] & 0x0F) == 0x01){//2.7v - 3.3v accepted
					if(res[4] == 0xAA){//Pattern checked
						data[0] = CMD58;
						data[1] = 0x00;
						data[2] = 0x00;
						data[3] = 0x00;
						data[4] = 0x00;
						data[5] = (getCRC(data, 5) << 1) | 1;
						if(SPI_IO(data, res, 6, 5, 16)){
							count = 0;
							do{
								count++;
								SPI_Delay(10000);
								data[0] = CMD55;
								data[1] = 0x00;
								data[2] = 0x00;
								data[3] = 0x00;
								data[4] = 0x00;
								data[5] = (getCRC(data, 5) << 1) | 1;
								SPI_IO(data, res, 6, 1, 16);
								data[0] = ACMD41;
								data[1] = 0x40;
								data[2] = 0x00;
								data[3] = 0x00;
								data[4] = 0x00;
								data[5] = (getCRC(data, 5) << 1) | 1;
								SPI_IO(data, res, 6, 1, 16);
							}while(res[0] != 0x00 && count < 100);
							if(count == 100){
								CS_H();
								LOG_INIT(__func__, EROR);
								return 0;
							}
							data[0] = CMD58;
							data[1] = 0x00;
							data[2] = 0x00;
							data[3] = 0x00;
							data[4] = 0x00;
							data[5] = (getCRC(data, 5) << 1) | 1;
							if(SPI_IO(data, res, 6, 5, 16)){
								if(res[1] & (1 << 7)){//power up status is set
									CS_H();
									if(res[1] & (1 << 6)){//SDHC
										LOG_INIT(__func__, OK);
										return 3;
									}
									else{//SD
										LOG_INIT(__func__, OK);
										return 2;
									}
								}
							}

						}
						else{
							CS_H();
							LOG_INIT(__func__, EROR);
							return 0;
						}
					}
					else{
						CS_H();
						LOG_INIT(__func__, EROR);
						return 0;
					}
				}
				else{
					CS_H();
					LOG_INIT(__func__, EROR);
					return 0;
				}
			}
			else{
				CS_H();
				LOG_INIT(__func__, EROR);
				return 0;
			}
		}
	}
	CS_H();
	LOG_INIT(__func__, EROR);
	return 0;
}
int SPI_IO(uint8_t* data, uint8_t* res,int lenData,int lenResult,int timeout){
	*(uint32_t*)SDLOG_A_Fcount = 107;
	int i;
	for(i=0;i<lenData;i++){
		SPI_RW(data[i]);
	}
	if(SPI_Wait(1, timeout) == 0){
		return 0;
	}
	for(i=0;i<lenResult;i++){
		res[i] = SPI_RW(0xFF);
	}
	return 1;
}
uint8_t SPI_RW(uint8_t data){
	*(uint32_t*)SDLOG_A_Fcount = 108;
	int i=0;
	uint8_t ret = 0x00;
	for(i=7;i>-1;i--){
		if(data & (1 << i)){
			GPIOD->BSRR = (uint32_t)GPIO_PIN_2;
		}
		else{
			GPIOD->BRR = (uint32_t)GPIO_PIN_2;
		}
		GPIOC->BSRR = (uint32_t)GPIO_PIN_12;
		SPI_Delay(DELAY);
		if(GPIOC->IDR & GPIO_PIN_8){
			ret |= (1 << i);
		}
		else{
			ret &= ~(1 << i);
		}
		GPIOC->BRR = (uint32_t)GPIO_PIN_12;
		SPI_Delay(DELAY);
	}
	return ret;
}
int SPI_Wait(int type,int clock){
	*(uint32_t*)SDLOG_A_Fcount = 109;
	uint8_t ret = 0x00;
	int i = 0;
	while((GPIOC->IDR & GPIO_PIN_8) && i < clock){
		i++;
		if(type){
			if(GPIOC->IDR & GPIO_PIN_8){
				ret |= (1 << 0);
			}
			else{
				ret &= ~(1 << 0);
			}
			GPIOC->BSRR = (uint32_t)GPIO_PIN_12;
			SPI_Delay(DELAY);
			if(GPIOC->IDR & GPIO_PIN_8){
				ret |= (1 << 0);
			}
			else{
				ret &= ~(1 << 0);
			}
			GPIOC->BRR = (uint32_t)GPIO_PIN_12;
			SPI_Delay(DELAY);
		}
	}
	if(i == clock){
		return 0;
	}
	return 1;
}
void CS_H(void){
	*(uint32_t*)SDLOG_A_Fcount = 110;
	GPIOC->BSRR = (uint32_t)GPIO_PIN_11;
}
void CS_L(void){
	*(uint32_t*)SDLOG_A_Fcount = 111;
	GPIOC->BRR = (uint32_t)GPIO_PIN_11;
}
void SPI_Delay(uint32_t timeout){
	*(uint32_t*)SDLOG_A_Fcount = 112;
	__HAL_TIM_SET_COUNTER(&htim1,0);
	while(__HAL_TIM_GET_COUNTER(&htim1) < timeout)
		;
}
int SD_Erase_Start(uint32_t startBlock){
	*(uint32_t*)SDLOG_A_Fcount = 113;
	uint8_t arg[10];
	
	startBlock *= 512; // Byte address for SDSC
	
	CS_L();
	arg[0] = CMD32;
	arg[1] = (uint8_t)(startBlock >> 24);
	arg[2] = (uint8_t)(startBlock >> 16);
	arg[3] = (uint8_t)(startBlock >> 8);
	arg[4] = (uint8_t)(startBlock >> 0);
	arg[5] = (getCRC(arg, 5) << 1) | 1;
	
	if(SPI_IO(arg, arg, 6, 1, 16)){
		if(arg[0] == 0x00){
			CS_H();
			return 1;
		}
	}
	CS_H();
	return 0;
}

int SD_Erase_End(uint32_t endBlock){
	*(uint32_t*)SDLOG_A_Fcount = 114;
	uint8_t arg[10];
	
	endBlock *= 512; // Byte address for SDSC
	
	CS_L();
	arg[0] = CMD33;
	arg[1] = (uint8_t)(endBlock >> 24);
	arg[2] = (uint8_t)(endBlock >> 16);
	arg[3] = (uint8_t)(endBlock >> 8);
	arg[4] = (uint8_t)(endBlock >> 0);
	arg[5] = (getCRC(arg, 5) << 1) | 1;
	
	if(SPI_IO(arg, arg, 6, 1, 16)){
		if(arg[0] == 0x00){
			CS_H();
			return 1;
		}
	}
	CS_H();
	return 0;
}

int SD_Erase(void){
	*(uint32_t*)SDLOG_A_Fcount = 115;
	uint8_t arg[10];
	uint32_t count = 0;
	
	CS_L();
	arg[0] = CMD38;
	arg[1] = 0x00;
	arg[2] = 0x00;
	arg[3] = 0x00;
	arg[4] = 0x00;
	arg[5] = (getCRC(arg, 5) << 1) | 1;
	
	if(SPI_IO(arg, arg, 6, 1, 16)){
		if(arg[0] == 0x00){
			// Wait for erase to complete (busy signal)
			while(count < (SD_WRITE_TIMEOUT * 100 / (16 * DELAY))){
				if(SPI_RW(0xFF) != 0x00){
					CS_H();
					return 1;
				}
				count++;
			}
		}
	}
	CS_H();
	return 0;
}
