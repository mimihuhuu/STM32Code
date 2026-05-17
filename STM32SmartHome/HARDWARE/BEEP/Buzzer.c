#include "buzzer.h"
#include "sys.h"
#include "delay.h"
uint8_t Buzzer_Flag;

void Buzzer_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure; 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_AFIO,ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOA,GPIO_Pin_15);
}

void Buzzer_Tip(void)
{
	GPIO_SetBits(Buzzer_PROT,Buzzer_PIN);
	delay_ms(1000);
	GPIO_ResetBits(Buzzer_PROT,Buzzer_PIN);
}		

void Buzzer_ON(void)//¿ª·äÃùÆ÷
{
	GPIO_SetBits(Buzzer_PROT,Buzzer_PIN);
}		

void Buzzer_OFF(void)//¹Ø·äÃùÆ÷
{
	GPIO_ResetBits(Buzzer_PROT,Buzzer_PIN);
}	


