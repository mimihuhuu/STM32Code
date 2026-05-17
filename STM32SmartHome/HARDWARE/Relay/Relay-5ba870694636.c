#include "relay.h"


void Relay_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = Relay1_PIN|Relay2_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(Relay_PROT, &GPIO_InitStructure);
	
	GPIO_ResetBits(Relay_PROT,Relay1_PIN);
	GPIO_ResetBits(Relay_PROT,Relay2_PIN);
}

void Fun_Relay1_ON(void)
{
	GPIO_SetBits(GPIOA, Relay1_PIN);		
}

void Fun_Relay1_OFF(void)
{
	GPIO_ResetBits(GPIOA, Relay1_PIN);	
}

void Relay2_ON(void)
{
	GPIO_SetBits(GPIOA, Relay2_PIN);		
}

void Relay2_OFF(void)
{
	GPIO_ResetBits(GPIOA, Relay2_PIN);	
}
