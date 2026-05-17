#include "led.h"
#include "function.h"

// LEDluminance ledluminance;	//LED亮度等级结构体变量

//初始化PC13为输出口.并使能IO口的时钟		    
//LED IO初始化
void LED_Init(void)
{
 
 GPIO_InitTypeDef  GPIO_InitStructure;
 	
 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);	 //使能PC端口时钟
	
 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;			   			 //LED0-->PC13 端口配置
 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 			 //推挽输出
 GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;			 //IO口速度为50MHz
 GPIO_Init(GPIOC, &GPIO_InitStructure);					 //根据设定参数初始化GPIOC13

 GPIO_SetBits(GPIOC,GPIO_Pin_13); 						   //PC13 输出高电平 
}

void Light_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure; 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOA,GPIO_Pin_1);
	
}

//void LED_PWM_KEY(void)
//{
//	if (KeyNum == 3)
//	{
//		KeyNum = 0;
//		ledluminance.ledState++;

//		if (ledluminance.ledState > 3)
//		{
//			ledluminance.ledState = lightsOut;
//		}
//		switch (ledluminance.ledState)
//		{
//			case lightsOut:
//				/*关灯*/
//				ledluminance.ledDutyRatio = lightsOut;
//				break;
//			
//			case ledFirst:
//				/*一级亮度30%*/
//				ledluminance.ledDutyRatio = 30;
//				break;
//			
//			case ledsecond:
//				/*二级亮度60%*/
//				ledluminance.ledDutyRatio = 60;	
//				break;
//			
//			case ledThirdOrder:
//				/*三级亮度100%*/
//				ledluminance.ledDutyRatio = 100;		
//				break;
//			
//			default:
//				break;
//		}
//		
////		currentDataPoint.valueLED = ledluminance.ledDutyRatio;	//LED亮度上传云平台
//		TIM_SetCompare2(TIM2, ledluminance.ledDutyRatio);	//显示亮度				
//	}
//}

 
