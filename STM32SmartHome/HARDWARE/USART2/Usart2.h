#ifndef __USART2_H
#define __USART2_H

#include "stm32f10x.h"                  // Device header
#include "oled.h"

extern uint8_t Usart2_RxPacket[10];				//定义接收数据包数组
extern uint8_t Usart2_RxFlag;
extern uint8_t Usart2_seshig;
void USART2_IRQHandler(void);
void Uart2_Init(void);
uint8_t CalXorSum(const uint8_t *data, uint32_t len);

#endif


