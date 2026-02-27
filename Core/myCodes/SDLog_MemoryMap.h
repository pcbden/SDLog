/*
 * memoryMap.h
 *
 *  Created on: Feb 15, 2024
 *      Author: pcbde
 */

#ifndef SDLOG_MEMORYMAP_H_
#define SDLOG_MEMORYMAP_H_


#include "stdint.h"

/*
 * SDLog_MemoryMap.c
 *
 *  Created on: Mar 1 2024
 *      Author: pcbde
 */

#define SDLOG_A (uint32_t)								0x08040000

#define SDLOG_A_DeviceType (uint32_t) 					SDLOG_A + 0x00000000
#define SDLOG_A_FirmwareVersion (uint32_t)				SDLOG_A + 0x00000010
#define SDLOG_A_Setting_Timeout (uint32_t)				SDLOG_A + 0x00000020
#define SDLOG_A_BuzzerLevel (uint32_t) 					SDLOG_A + 0x00000030
#define SDLOG_A_GreenLevel (uint32_t) 					SDLOG_A + 0x00000040
#define SDLOG_A_BlueLevel (uint32_t) 					SDLOG_A + 0x00000050
#define SDLOG_A_RedLevel (uint32_t) 					SDLOG_A + 0x00000060
#define SDLOG_A_Log (uint32_t)							SDLOG_A + 0x00000070
#define SDLOG_A_Fcount (uint32_t)						0x10000000
#define SDLOG_A_DFU (uint32_t)									  0x10007FF0


#define SDLOG_A_ACQ_Field (uint32_t)	 				SDLOG_A + 0x00000500
#define SDLOG_A_ACQ_Field_Count (uint32_t)	 			1
#define SDLOG_A_ACQ_Field_Index (uint32_t)	 			16

#define SDLOG_A_Struct_Field (uint32_t) 				SDLOG_A + 0x00000600
#define SDLOG_A_Struct_Field_Count (uint32_t) 			1
#define SDLOG_A_Struct_Field_Index (uint32_t) 			16

#define SDLOG_A_StructPrototype (uint32_t)				SDLOG_A + 0x00000700
#define SDLOG_A_StructPrototype_Count (uint32_t)		4
#define SDLOG_A_StructPrototype_Index (uint32_t)		64

#define SDLOG_A_Time (uint32_t) 						SDLOG_A + 0x00001700
#define SDLOG_A_Time_Index (uint32_t) 					4

#define SDLOG_A_Modem (uint32_t) 						SDLOG_A + 0x00001700
#define SDLOG_A_Modem_Count (uint32_t) 					4
#define SDLOG_A_Modem_Index (uint32_t) 					48

#define SDLOG_A_MQTT_ReceiveTopic (uint32_t) 			SDLOG_A + 0x00002300
#define SDLOG_A_MQTT_ReceiveTopic_Count (uint32_t) 		1
#define SDLOG_A_MQTT_ReceiveTopic_Index (uint32_t) 		16

#define SDLOG_A_MQTT_SendTopic (uint32_t)				SDLOG_A + 0x00002400
#define SDLOG_A_MQTT_SendTopic_Count (uint32_t)			4
#define SDLOG_A_MQTT_SendTopic_Index (uint32_t)			16

#define SDLOG_A_Modbus_Field (uint32_t)					SDLOG_A + 0x00002800
#define SDLOG_A_Modbus_Field_Count (uint32_t)			128
#define SDLOG_A_Modbus_Field_Index (uint32_t)			11

#define SDLOG_A_Modbus_Field_Calc_Index (uint32_t)		7

#define SDLOG_A_Uart_Setting (uint32_t)					SDLOG_A + 0x00008200
#define SDLOG_A_Uart_Setting_Count (uint32_t)			3
#define SDLOG_A_Uart_Setting_Index (uint32_t)			16

#define SDLOG_A_Sensor_Field (uint32_t)					SDLOG_A + 0x00008500
#define SDLOG_A_Sensor_Field_Count (uint32_t)			16
#define SDLOG_A_Sensor_Field_Index (uint32_t)			16

#define SDLOG_A_Module_Field (uint32_t)					SDLOG_A + 0x00009600
#define SDLOG_A_Module_Field_Count (uint32_t)			2
#define SDLOG_A_Module_Field_Index (uint32_t)			256

#define SDLOG_A_GPIO_Init_Start (uint32_t)				SDLOG_A + 0x0000B730
#define SDLOG_A_GPIO_Init_Diff (uint32_t)				0x67FB4A00
#define SDLOG_A_GPIO_Init_Count							1
#define SDLOG_A_GPIO_Init_Index							79

#define SDLOG_A_GPIO_DeInit_Start (uint32_t)			SDLOG_A + 0x0000BC30
#define SDLOG_A_GPIO_DeInit_Diff (uint32_t)				0x67FB4500
#define SDLOG_A_GPIO_DeInit_Count						1
#define SDLOG_A_GPIO_DeInit_Index						79

#define SDLOG_A_Memory_Length (uint32_t)				SDLOG_A + 0x0000C180
#define SDLOG_A_Memory_Length_Count (uint32_t)			1
#define SDLOG_A_Memory_Length_Index (uint32_t)			4

#define SDLOG_A_Memory_Status (uint32_t)				SDLOG_A + 0x0000C1C0
#define SDLOG_A_Memory_Status_Count (uint32_t)			1
#define SDLOG_A_Memory_Status_Index (uint32_t)			4

#define SDLOG_A_Memory_Field (uint32_t)					SDLOG_A + 0x0000C200
#define SDLOG_A_Memory_Field_Count (uint32_t)			4
#define SDLOG_A_Memory_Field_Index (uint32_t)			128

#define SDLOG_A_Send_Field (uint32_t)					SDLOG_A + 0x0000E200
#define SDLOG_A_Send_Field_Count (uint32_t)				4
#define SDLOG_A_Send_Field_Index (uint32_t)				64

#define SDLOG_A_CMD_Field (uint32_t)					SDLOG_A + 0x0000F200
#define SDLOG_A_CMD_Field_Count (uint32_t)				400
#define SDLOG_A_CMD_Field_Index (uint32_t)				8

#define SDLOG_A_Table (uint32_t)						SDLOG_A + 0x0001C000
#define SDLOG_A_Table_Index (uint32_t)					1024

//////////////////////////////////////////////////////////////////////////////////////////

#define SDLOG_A_Device_ID (uint32_t)					0x1FFF7590
#define SDLOG_A_Date_MCU (uint32_t)						0x70000000
#define SDLOG_A_Time_MCU (uint32_t) 					0x70000010
#define SDLOG_A_Date_BUILD (uint32_t) 					0x70000020
#define SDLOG_A_Time_BUILD (uint32_t) 					0x70000030
#define SDLOG_A_Date_RESET (uint32_t) 					0x70000040
#define SDLOG_A_Time_RESET (uint32_t) 					0x70000050
#define SDLOG_A_Date_GSM (uint32_t) 					0x70000060
#define SDLOG_A_Time_GSM (uint32_t) 					0x70000070

#define SYS_Seconds (uint32_t)							0x70000080
#define SDLOG_A_ID (uint32_t)							0x70000090
#define SYS_A_RESET (uint32_t)							0x700000A0
#define SYS_A_BOOT (uint32_t)							0x700000B0
#define SYS_A_SET_TIMEOUT (uint32_t)					0x700000C0
#define SYS_A_GET_BATT (uint32_t)						0x700000D0
#define SYS_A_GET_BATT_VOLTS (uint32_t)					0x700000E0
#define SDLOG_A_USB_DEBUG (uint32_t)					0x70000100
#define SDLOG_A_MODBUS_SEND	(uint32_t)					0x70000110
#define SDLOG_A_USB_DEBUG_OFF (uint32_t)				0x70000120
#define SYS_UART_DEBUG_1 (uint32_t)						0x700006C0
#define SYS_UART_DEBUG_2 (uint32_t)						0x700006D0
#define SYS_UART_DEBUG_3 (uint32_t)						0x700006E0


#define SDLOG_A_GPIO_WAKE0 (uint32_t)					0x70000130
#define SDLOG_A_GPIO_ADC_IN0 (uint32_t)					0x70000140
#define SDLOG_A_GPIO_ADC_OUT0 (uint32_t)				0x70000150
#define SDLOG_A_GPIO_BOARD0_D (uint32_t)				0x70000160
#define SDLOG_A_GPIO_UART2_RXD (uint32_t)				0x70000170
#define SDLOG_A_GPIO_UART2_TXD (uint32_t)				0x70000180
#define SDLOG_A_GPIO_LORA0_D (uint32_t)					0x70000190
#define SDLOG_A_GPIO_MOD0_D (uint32_t)					0x700001A0
#define SDLOG_A_GPIO_UART2_CTC (uint32_t)				0x700001B0
#define SDLOG_A_GPIO_UART2_RTC (uint32_t)				0x700001C0
#define SDLOG_A_GPIO_UART2_DTR (uint32_t)				0x700001D0
#define SDLOG_A_GPIO_UART2_RI (uint32_t)				0x700001E0
#define SDLOG_A_GPIO_SPI1_CLK (uint32_t)				0x700001F0
#define SDLOG_A_GPIO_SPI1_MISO (uint32_t)				0x70000200
#define SDLOG_A_GPIO_SPI1_MOSI (uint32_t)				0x70000210
#define SDLOG_A_GPIO_SPI1_SS (uint32_t)					0x70000220
#define SDLOG_A_GPIO_W0_DIS (uint32_t)					0x70000230
#define SDLOG_A_GPIO_PERST0 (uint32_t)					0x70000240
#define SDLOG_A_GPIO_SCL1 (uint32_t)					0x70000250
#define SDLOG_A_GPIO_SDA1 (uint32_t)					0x70000260
#define SDLOG_A_GPIO_LED_WAN (uint32_t)					0x70000270
#define SDLOG_A_GPIO_STATUS0 (uint32_t)					0x70000280
#define SDLOG_A_GPIO_1PPS (uint32_t)					0x70000290
#define SDLOG_A_GPIO_UNUSED1 (uint32_t)					0x700002A0
#define SDLOG_A_GPIO_UNUSED2 (uint32_t)					0x700002B0
#define SDLOG_A_GPIO_UNUSED3 (uint32_t)					0x700002C0
#define SDLOG_A_GPIO_BUZZER (uint32_t)					0x700002D0
#define SDLOG_A_GPIO_SD0 (uint32_t)						0x700002E0
#define SDLOG_A_GPIO_SD1 (uint32_t)						0x700002F0
#define SDLOG_A_GPIO_USART1_TX (uint32_t)				0x70000300
#define SDLOG_A_GPIO_SWDIO (uint32_t)					0x70000310
#define SDLOG_A_GPIO_SWDCLK (uint32_t)					0x70000320
#define SDLOG_A_GPIO_WAKE1 (uint32_t)					0x70000330
#define SDLOG_A_GPIO_ADC_IN1 (uint32_t)					0x70000340
#define SDLOG_A_GPIO_ADC_OUT1 (uint32_t)				0x70000350
#define SDLOG_A_GPIO_BOARD1_D (uint32_t)				0x70000360
#define SDLOG_A_GPIO_UART3_RXD (uint32_t)				0x70000370
#define SDLOG_A_GPIO_UART3_TXD (uint32_t)				0x70000380
#define SDLOG_A_GPIO_LORA1_D (uint32_t)					0x70000390
#define SDLOG_A_GPIO_MOD1_D (uint32_t)					0x700003A0
#define SDLOG_A_GPIO_UART3_CTC (uint32_t)				0x700003B0
#define SDLOG_A_GPIO_UART3_RTC (uint32_t)				0x700003C0
#define SDLOG_A_GPIO_UART3_DTR (uint32_t)				0x700003D0
#define SDLOG_A_GPIO_UART3_RI (uint32_t)				0x700003E0
#define SDLOG_A_GPIO_SPI2_CLK (uint32_t)				0x700003F0
#define SDLOG_A_GPIO_SPI2_MISO (uint32_t)				0x70000400
#define SDLOG_A_GPIO_SPI2_MOSI (uint32_t)				0x70000410
#define SDLOG_A_GPIO_SPI2_SS (uint32_t)					0x70000420
#define SDLOG_A_GPIO_W1_DIS (uint32_t)					0x70000430
#define SDLOG_A_GPIO_PERST1 (uint32_t)					0x70000440
#define SDLOG_A_GPIO_SCL2 (uint32_t)					0x70000450
#define SDLOG_A_GPIO_SDA2 (uint32_t)					0x70000460
#define SDLOG_A_GPIO_SD2 (uint32_t)						0x70000470
#define SDLOG_A_GPIO_SD3 (uint32_t)						0x70000480
#define SDLOG_A_GPIO_SD_CLK (uint32_t)					0x70000490
#define SDLOG_A_GPIO_SD_CMD (uint32_t)					0x700004A0
#define SDLOG_A_GPIO_UNUSED4 (uint32_t)					0x700004B0
#define SDLOG_A_GPIO_SWDTR (uint32_t)					0x700004C0
#define SDLOG_A_GPIO_UNUSED5 (uint32_t)					0x700004D0
#define SDLOG_A_GPIO_USART1_RX (uint32_t)				0x700004E0
#define SDLOG_A_GPIO_UNUSED6 (uint32_t)					0x700004F0
#define SDLOG_A_GPIO_DN (uint32_t)						0x70000500
#define SDLOG_A_GPIO_DP (uint32_t)						0x70000510

#define SDLOG_A_GPIO_REF_EN (uint32_t)					0x70000530
#define SDLOG_A_GPIO_BATM_EN (uint32_t)					0x70000540
#define SDLOG_A_GPIO_SOLAR_EN (uint32_t)				0x70000550
#define SDLOG_A_GPIO_SENSOR_EN (uint32_t)				0x70000560
#define SDLOG_A_GPIO_3V3_ON (uint32_t)					0x70000570
#define SDLOG_A_GPIO_3V3_EN (uint32_t)					0x70000580
#define SDLOG_A_GPIO_BATM (uint32_t)					0x70000590
#define SDLOG_A_GPIO_STDBY (uint32_t)					0x700005A0
#define SDLOG_A_GPIO_CHRG (uint32_t)					0x700005B0
#define SDLOG_A_GPIO_BUTTON (uint32_t)					0x700005C0
#define SDLOG_A_GPIO_SD_DET (uint32_t)					0x700005D0
#define SDLOG_A_GPIO_VUSB (uint32_t)					0x700005E0
#define SDLOG_A_GPIO_RED (uint32_t)						0x700005F0
#define SDLOG_A_GPIO_GREEN (uint32_t)					0x70000600
#define SDLOG_A_GPIO_BLUE (uint32_t)					0x70000610


#define SDLOG_A_MEM_Added (uint32_t)					0x70000630
#define SDLOG_A_MEM_Added_Count (uint32_t)				1
#define SDLOG_A_MEM_Added_Index (uint32_t)				4
#define SDLOG_A_MEM_Sent (uint32_t)						0x70000640
#define SDLOG_A_MEM_Sent_Count (uint32_t)				1
#define SDLOG_A_MEM_Sent_Index (uint32_t)				4
#define SDLOG_A_AT_UART1 (uint32_t)						0x700000D0
#define SDLOG_A_AT_UART2 (uint32_t)						0x700000E0
#define SDLOG_A_AT_UART3 (uint32_t)						0x700000F0

#define SDLOG_A_FIRMWARE_VERSION (uint32_t)				0x70000700
#define SDLOG_A_BUILD_REC_Topic (uint32_t)				0x70000710
#define SDLOG_A_BUILD_Topic_0 (uint32_t)				0x70000720
#define SDLOG_A_BUILD_Topic_1 (uint32_t)				0x70000730
#define SDLOG_A_BUILD_Topic_2 (uint32_t)				0x70000740
#define SDLOG_A_BUILD_Topic_3 (uint32_t)				0x70000750
#define SDLOG_A_BUILD_DATA_0 (uint32_t)					0x70000760
#define SDLOG_A_BUILD_DATA_1 (uint32_t)					0x70000770
#define SDLOG_A_BUILD_DATA_2 (uint32_t)					0x70000780
#define SDLOG_A_BUILD_DATA_3 (uint32_t)					0x70000790
#define SDLOG_A_GET_REC_TOPIC (uint32_t)				0x700007A0
#define SDLOG_A_GET_TOPIC_0 (uint32_t)					0x700007B0
#define SDLOG_A_GET_TOPIC_1 (uint32_t)					0x700007C0
#define SDLOG_A_GET_TOPIC_2 (uint32_t)					0x700007D0
#define SDLOG_A_GET_TOPIC_3 (uint32_t)					0x700007E0
#define SDLOG_A_GET_DATA_0 (uint32_t)					0x700007F0
#define SDLOG_A_GET_DATA_1 (uint32_t)					0x70000800
#define SDLOG_A_GET_DATA_2 (uint32_t)					0x70000810
#define SDLOG_A_GET_DATA_3 (uint32_t)					0x70000820
#define SDLOG_A_GET_LEN_RECTOPIC (uint32_t)				0x70000830
#define SDLOG_A_GET_LEN_TOPIC_0 (uint32_t)				0x70000840
#define SDLOG_A_GET_LEN_TOPIC_1 (uint32_t)				0x70000850
#define SDLOG_A_GET_LEN_TOPIC_2 (uint32_t)				0x70000860
#define SDLOG_A_GET_LEN_TOPIC_3 (uint32_t)				0x70000870
#define SDLOG_A_GET_LEN_DATA_0 (uint32_t)				0x70000880
#define SDLOG_A_GET_LEN_DATA_1 (uint32_t)				0x70000890
#define SDLOG_A_GET_LEN_DATA_2 (uint32_t)				0x700008A0
#define SDLOG_A_GET_LEN_DATA_3 (uint32_t)				0x700008B0
#define SDLOG_A_SET_SEND_STATUS_0 (uint32_t)			0x700008C0
#define SDLOG_A_SET_SEND_STATUS_1 (uint32_t)			0x700008D0
#define SDLOG_A_SET_SEND_STATUS_2 (uint32_t)			0x700008E0
#define SDLOG_A_SET_SEND_STATUS_3 (uint32_t)			0x700008F0
#define SDLOG_A_REC_Action (uint32_t)					0x70000900
#define SDLOG_A_REC_Action_Hex (uint32_t)        		0x70000910

#define SDLOG_A_BUZ_ON (uint32_t)						0x70000940
#define SDLOG_A_BUZ_OFF (uint32_t)						0x70000950
#define SDLOG_A_GREEN_ON (uint32_t)						0x70000960
#define SDLOG_A_GREEN_OFF (uint32_t)					0x70000970
#define SDLOG_A_BLUE_ON (uint32_t)						0x70000980
#define SDLOG_A_BLUE_OFF (uint32_t)						0x70000990
#define SDLOG_A_RED_ON (uint32_t)						0x700009A0
#define SDLOG_A_RED_OFF (uint32_t)						0x700009B0


#define SDLOG_A_GPIO_INIT (uint32_t)					0x700009F0
#define SDLOG_A_GPIO_DEINIT (uint32_t)					0x70000A00
#define SDLOG_A_SLEEP (uint32_t)						0x70000A10

#define SDLOG_A_BUILD_REC_Topic_HEX (uint32_t)			0x70000A50
#define SDLOG_A_BUILD_Topic_0_HEX (uint32_t)			0x70000A60
#define SDLOG_A_BUILD_Topic_1_HEX (uint32_t)			0x70000A70
#define SDLOG_A_BUILD_Topic_2_HEX (uint32_t)			0x70000A80
#define SDLOG_A_BUILD_Topic_3_HEX (uint32_t)			0x70000A90
#define SDLOG_A_BUILD_DATA_0_HEX (uint32_t)				0x70000AA0
#define SDLOG_A_BUILD_DATA_1_HEX (uint32_t)				0x70000AB0
#define SDLOG_A_BUILD_DATA_2_HEX (uint32_t)				0x70000AC0
#define SDLOG_A_BUILD_DATA_3_HEX (uint32_t)				0x70000AD0

#define SDLOG_A_DELAY_50_ms (uint32_t)					0x70000B00
#define SDLOG_A_DELAY_100_ms (uint32_t)					0x70000B10
#define SDLOG_A_DELAY_200_ms (uint32_t)					0x70000B20
#define SDLOG_A_DELAY_500_ms (uint32_t)					0x70000B30
#define SDLOG_A_DELAY_1000_ms (uint32_t)				0x70000B40
#define SDLOG_A_DELAY_2000_ms (uint32_t)				0x70000B50
#define SDLOG_A_DELAY_5_s (uint32_t)					0x70000B60
#define SDLOG_A_DELAY_10_s (uint32_t)					0x70000B70
#define SDLOG_A_DELAY_20_s (uint32_t)					0x70000B80
#define SDLOG_A_DELAY_50_s (uint32_t)					0x70000B90
#define SDLOG_A_DELAY_100_s (uint32_t)					0x70000BA0
#define SDLOG_A_DELAY_200_s (uint32_t)					0x70000BB0
#define SDLOG_A_SD_FORMAT (uint32_t)					0x70000C00


#define SDLOG_A_Seconds_Res (uint32_t)					0x70000CB0
#define SDLOG_A_Last_data_0 (uint32_t)					0x70000CC0
#define SDLOG_A_Last_data_1 (uint32_t)					0x70000CD0
#define SDLOG_A_Last_data_2 (uint32_t)					0x70000CE0
#define SDLOG_A_Last_data_3 (uint32_t)					0x70000CF0


#define SDLOG_A_MEMORY_WRITE_0 (uint32_t)				0x70004E20
#define SDLOG_A_MEMORY_WRITE_1 (uint32_t)				0x70004E30
#define SDLOG_A_MEMORY_WRITE_2 (uint32_t)				0x70004E40
#define SDLOG_A_MEMORY_WRITE_3 (uint32_t)				0x70004E50

#define sdlog_A_MODULE_0_ON (uint32_t)					0x70004EA0
#define sdlog_A_MODULE_0_OFF (uint32_t)					0x70004EB0
#define sdlog_A_MODULE_1_ON (uint32_t)					0x70004EC0
#define sdlog_A_MODULE_1_OFF (uint32_t)					0x70004ED0
#define sdlog_A_MODULE_0_READ (uint32_t)				0x70004EE0
#define sdlog_A_MODULE_1_READ (uint32_t)				0x70004EF0




#define SDLOG_A_CMD_Access (uint32_t)					0x70001000

//////////////////////////////////////////////////////////////////////////////////////////
#endif /* SDLOG_MEMORYMAP_H_ */

