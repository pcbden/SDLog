/*
 * SDLOG_Memory.c
 *
 *  Created on: Mar 28, 2024
 *      Author: pcbde
 */

#include "SDLOG_Memory.h"
#include "SDLOG_IO.h"
#include "SDLOG_SD.h"

SDLOG_STATUS_t SDLOG_MEMORY_INDEX_Init(SDLOG_MEMORY_t *mem);

SDLOG_MEMORY_t* SDLOG_MEMORY_Create() {
	*(uint32_t*) SDLOG_A_Fcount = 801;
	LOG_INIT(__func__, RUN);
	SDLOG_MEMORY_t *mem = (SDLOG_MEMORY_t*) malloc(sizeof(SDLOG_MEMORY_t));
	LOG_INIT(__func__, OK);
	return mem;
}
SDLOG_STATUS_t SDLOG_MEMORY_Init(SDLOG_MEMORY_t *mem) {
	*(uint32_t*) SDLOG_A_Fcount = 802;
	uint8_t temp_A[1024];
	mem->io->data = temp_A;
	assert(mem->io->data != NULL);
	LOG_INIT(__func__, RUN);
	int i, j;
	mem->addressStart[0] = 0x08100000;
	mem->addressStart[1] = 0x09F00000;
	mem->addressStart[2] = 0x0bd00000;
	mem->addressStart[3] = 0x0db00000;
	mem->section = 0x1E00000;
	if (SDLOG_SD_Init(sd_sd) != OK) {
		return EROR;
	}
	mem->io->data = mem->buffer;
	int b1 = buzz[0];
	int b2 = buzz[1];
	buzz[0] = 0;
	buzz[1] = 0;
	for (i = 0; i < 4; i++) {
		mem->len[i] = atol((char*) flash_read(SDLOG_ADRESS_get(SDLOG_A_Memory_Length, SDLOG_A_Memory_Length_Count, SDLOG_A_Memory_Length_Index, 0, i)));
		for (j = 0; j < mem->len[i]; j++) {
			mem->store_A_Hex[i][j] = strtol((char*) flash_read((SDLOG_ADRESS_get(SDLOG_A_Memory_Field, SDLOG_A_Memory_Field_Count, SDLOG_A_Memory_Field_Index, i, j))), NULL, 16);
		}

		mem->index = i;
		SDLOG_MEMORY_INDEX_Init(mem);
	}
	buzz[0] = b1;
	buzz[1] = b2;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MEMORY_DeInit(SDLOG_MEMORY_t *mem) {
  UNUSED(mem);
	*(uint32_t*) SDLOG_A_Fcount = 803;
	LOG_INIT(__func__, RUN);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MEMORY_Delete(SDLOG_MEMORY_t *mem) {
	*(uint32_t*) SDLOG_A_Fcount = 804;
	LOG_INIT(__func__, RUN);
	free(mem);
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MEMORY_SET_IO(SDLOG_MEMORY_t *mem, SDLOG_IO_t *io) {
	*(uint32_t*) SDLOG_A_Fcount = 805;
	LOG_INIT(__func__, RUN);
	mem->io = io;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MEMORY_SET_Data(SDLOG_MEMORY_t *mem, SDLOG_DATA_t *data) {
	*(uint32_t*) SDLOG_A_Fcount = 806;
	LOG_INIT(__func__, RUN);
	mem->data = data;
	LOG_INIT(__func__, OK);
	return OK;
}
SDLOG_STATUS_t SDLOG_MEMORY_Write(SDLOG_MEMORY_t *mem, int index) {
	*(uint32_t*) SDLOG_A_Fcount = 807;
	LOG_INIT(__func__, RUN);
	assert(mem->io->data != NULL);
	int i = index;
	int j;
	if (mem->data->ACQ_Buffer_Str[i] > 0) {
		if (strstr((char*) flash_read(mem->data->ACQ_Buffer_Str[i]), "NONE") == NULL) {
			//strcpy((char*)mem->io->data,(char*)mem->buffer);
			for (j = 1; j < mem->len[i]; j++) {
				mem->io->address = mem->store_A_Hex[i][j];
				if (SDLOG_RW_Read(mem->io) == OK) {
					mem->io->address = mem->addressStart[i] + ((mem->len[i] * (mem->added[i])) + j) * (0x10);
					if (SDLOG_RW_Write(mem->io) != OK) {
						break;
					}
				}
			}
			if (j < mem->len[i] || mem->len[i] < 1) {
				LOG_INIT(__func__, EROR);
				return EROR;
			} else {
				strcpy((char*) mem->io->data, "ADDED"); //because ADDED is smaller than data
				mem->io->address = mem->addressStart[i] + ((mem->len[i] * (mem->added[i]))) * 0x10;
				if (SDLOG_RW_Write(mem->io) == OK) {
					mem->added[i]++;
				} else {
					LOG_INIT(__func__, EROR);
					return EROR;
				}
			}
		} else {
			mem->added[index]++;
		}
	}
	LOG_INIT(__func__, OK);
	return OK;
}

SDLOG_STATUS_t SDLOG_MEMORY_INDEX_Init(SDLOG_MEMORY_t *mem) {
	*(uint32_t*) SDLOG_A_Fcount = 808;
	LOG_INIT(__func__, RUN);
	int len = mem->len[mem->index];
	mem->sent[mem->index] = 0;
	mem->added[mem->index] = 0;
	if (len > 0) {
		int left;
		int right;
		int mid;
		int first;
		int second;
		int count;

		left = 0;
		right = (mem->section / (len * 0x10)) - 1;
		count = 0;
		while (left <= right && count++ < 25) {
			first = 0;
			second = 0;
			mid = left + ((right - left) / 2); //(left+right)/2
			mem->io->address = mem->addressStart[mem->index] + mid * len * 0x10;
			if (SDLOG_RW_Read(mem->io) != OK) {
				break;
			}
			if (strstr((char*) mem->io->data, MEMORY_ADDED) != NULL) {
				first = 1;
			}
			mem->io->address += len * 0x10;
			if (SDLOG_RW_Read(mem->io) != OK) {
				break;
			}
			if (strstr((char*) mem->io->data, MEMORY_ADDED) != NULL) {
				second = 1;
			}

			if (first == 1 && second == 0) {
				mem->added[mem->index] = mid + 1;
				break;
			}
			if (first == 0 && second == 0) {
				right = mid - 1;
			}
			if (first == 1 && second == 1) {
				left = mid + 1;
			}
		}
		left = 0;
		right = (mem->section / (len * 0x10)) - 1;
		count = 0;
		while (left <= right && count++ < 25) {
			first = 0;
			second = 0;
			mid = left + ((right - left) / 2); //(left+right)/2
			mem->io->address = mem->addressStart[mem->index] + mid * len * 0x10;
			if (SDLOG_RW_Read(mem->io) != OK) {
				break;
			}
			if (strstr((char*) mem->io->data, MEMORY_SENT) != NULL) {
				first = 1;
			}
			mem->io->address += len * 0x10;
			if (SDLOG_RW_Read(mem->io) != OK) {
				break;
			}
			if (strstr((char*) mem->io->data, MEMORY_SENT) != NULL) {
				second = 1;
			}

			if (first == 1 && second == 0) {
				mem->sent[mem->index] = mid + 1;
				break;
			}
			if (first == 0 && second == 0) {
				right = mid - 1;
			}
			if (first == 1 && second == 1) {
				left = mid + 1;
			}
		}
	}
	LOG_INIT(__func__, OK);
	return OK;
}
