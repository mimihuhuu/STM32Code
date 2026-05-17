#ifndef __LED_H
#define __LED_H

#include "sys.h"
#include "key.h" 

#define LED0 PCout(13)// PC13

#define Led_ON()  PAout(1)=1      //灯光
#define Led_OFF() PAout(1)=0


#define LED_PWM_UPPER_LIMIT			100		//LED亮度数值的上限为100%

//typedef enum 
//{
//	lightsOut,	//关灯
//	ledFirst,	//一级亮度
//	ledsecond,	//二级亮度
//	ledThirdOrder	//三极亮度
//} LedState;

//typedef struct
//{
//	LedState ledState;	//LED等级
//	uint8_t ledDutyRatio;	//LED亮度数值
//} LEDluminance;

//extern LEDluminance ledluminance;	//LED亮度等级结构体变量

void LED_Init(void);
void Light_Init(void);
void LED_PWM_KEY(void);

#endif
