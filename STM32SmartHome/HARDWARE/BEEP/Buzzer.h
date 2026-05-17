#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f10x.h"                  // Device header

#define Buzzer_PIN			GPIO_Pin_15
#define Buzzer_PROT		GPIOA

extern uint8_t Buzzer_Flag;
void Buzzer_Init(void);
void Buzzer_Tip(void);	
void Buzzer_ON(void);
void Buzzer_OFF(void);

#endif
