#ifndef __TIM4_H
#define __TIM4_H

#include "sys.h"
static uint8_t humidifierSelfHold = RESET;		//加湿器
static uint8_t fanSelfHold = RESET;
static uint8_t ledSelfHold = RESET;	
static uint8_t BuzzerSelfHold = RESET;			//蜂鸣器自锁标志位
static uint8_t stepperMotorSelfHold = RESET;	//步进电机自锁标志位

extern uint8_t sensor_readflag;
extern u32 detection_time;

void TIM4_Int_Init(u16 arr,u16 psc);


#endif
