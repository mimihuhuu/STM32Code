#ifndef __KEY_H
#define __KEY_H

#include "sys.h"

#define KEY_Long1	11

#define KEY_1	1
#define KEY_2	2
#define KEY_3	3
#define KEY_4	4


#define KEY4    GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)//读取按键1
#define KEY3    GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_7)//读取按键2
#define KEY2    GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)//读取按键3
#define KEY1    GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)//读取按键4

#define KEY1_PRES 	1	//KEY1按下
#define KEY2_PRES	  2	//KEY2按下
#define KEY3_PRES	  3	//KEY3按下
#define KEY4_PRES   4	//KEY4按下

#define KEY_DELAY_TIME				10
#define KEY_LONG_TIME				2000
#define KEY1_LONG_TIME				800

#define KEY_Continue_TIME			500
#define KEY_Continue_Trigger_TIME	15

extern u8 KeyNum;

void KEY_Init(void);    //IO初始化
u8 KEY_Scan(u8 mode);  	//按键扫描函数
void Key_scan(void);

#endif
