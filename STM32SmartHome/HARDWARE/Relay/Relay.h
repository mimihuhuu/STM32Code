#ifndef	__RELAY_H
#define __RELAY_H

#include "stm32f10x.h"                  // Device header

#define Relay1_PIN		GPIO_Pin_11
#define Relay2_PIN		GPIO_Pin_12
#define Relay_PROT	GPIOA

void Relay_Init(void);
void Fun_Relay1_ON(void);
void Fun_Relay1_OFF(void);
void Relay2_ON(void);
void Relay2_OFF(void);

#endif
