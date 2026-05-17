#include "PWM.h"

//PWM初始化
void PWM_Init(void)
{
	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	
	//1. 开启时钟TIM2
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	//设置TIM2为默认值
	TIM_DeInit(TIM2);
	//初始化定时器2
	TIM_TimeBaseInitStruct.TIM_Period = 100 - 1;	  //ARR
	TIM_TimeBaseInitStruct.TIM_Prescaler = 720 - 1;  //预分频  PSC
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
	
	//初始化TIM2 Channel2 PWM模式	 
	TIM_OCInitStruct.TIM_Pulse = 0; //设置ccr初始值
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1; //选择定时器模式:TIM脉冲宽度调制模式1
 	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性:TIM输出比较极性高
	TIM_OCInitStruct.TIM_OCIdleState = TIM_OCIdleState_Reset;	 //输出通道空闲电平极性配置
	TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);  //使能TIM2在CCR2上的预装载寄存器
	TIM_OC2Init(TIM2, &TIM_OCInitStruct);  //初始化外设TIM2 OC2

// 	TIM_ARRPreloadConfig(TIM2, ENABLE);
	TIM_Cmd(TIM2, ENABLE);  //使能TIM2
	
}



