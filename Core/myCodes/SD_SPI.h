/*
 * SD_SPI.h
 *
 *  Created on: Apr 3, 2024
 *      Author: pcbde
 */

#ifndef SD_SPI_H_
#define SD_SPI_H_

#include "SDLog_Types.h"

#define SD_READ_TIMEOUT 100000UL
#define SD_WRITE_TIMEOUT 250000UL
#define DELAY 2//us
#define CMD0 0x40
#define CMD8 0x48
#define CMD58 0x7A
#define CMD55 0x77
#define ACMD41 0x69
#define CMD17 0x51
#define CMD24 0x58
#define CMD32 0x60  // ERASE_WR_BLK_START
#define CMD33 0x61  // ERASE_WR_BLK_END
#define CMD38 0x66  // ERASE

uint8_t CRCAdd(uint8_t CRC1, uint8_t message_byte);
uint8_t getCRC(uint8_t message[], int length);
void GenerateCRCTable();

int SD_Read_blocks(uint8_t* data,uint32_t address,int len);
int SD_Write_blocks(uint8_t* data,uint32_t address,int len);
int SPI_IO(uint8_t* data, uint8_t* res,int lenData,int lenResult,int timeout);
uint8_t SPI_RW(uint8_t data);
void CS_H(void);
void CS_L(void);
int SPI_Wait(int type,int clock);
void SPI_Delay(uint32_t timeout);
int SD_Init();
int SD_Erase_Start(uint32_t startBlock);
int SD_Erase_End(uint32_t endBlock);
int SD_Erase(void);

#endif /* SD_SPI_H_ */
