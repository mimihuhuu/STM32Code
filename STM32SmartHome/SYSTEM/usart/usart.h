#ifndef __USART_H
#define __USART_H

#include <stdio.h>
#include "sys.h" 

#define USART_DEBUG		USART1		//调试打印所使用的串口组

#define USART_REC_LEN  			200  	//定义最大接收字节数 200
#define EN_USART1_RX 			1		//使能（1）/禁止（0）串口1接收

void USART_init(void);					
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *Array, uint16_t Length);
void Serial_SendString(char *String);
void Serial_SendNumber(uint32_t Number, uint8_t Length);
void UsartPrintf(char *format, ...);

void Serial_SendPacket(void);
#endif


