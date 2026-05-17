#ifndef __FUNCTION_H
#define __FUNCTION_H

#include "esp8266.h"
#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "oled.h"
#include "key.h"
#include "TIM3.h"
#include "usart3.h"
#include "BH1750.h"
#include "dht11.h"
#include "adc_dma.h"
#include "mq2.h"
#include "mq7.h"
#include "relay.h"
#include "buzzer.h"
#include "28BYJ48.h"
//#include "usart2.h"	
#include "TIM4.h"
#include "stmflash.h"
#include "rtc.h"
#include <string.h>


#define FLASH_SAVE_ADDR  0x0800F000		//设置FLASH 保存地址(必须为偶数，且其值要大于本代码所占用FLASH的大小+0X08000000)

typedef struct
{
	uint8_t humi;  //湿度
	uint8_t temp;  //温度
	uint16_t lux;	 //光照强度
	uint16_t smoke;//烟雾浓度
	uint16_t co;   //MQ7浓度
}SensorModules;

typedef struct
{
	uint32_t MHSFlag;
	
	uint8_t tempValue;
	uint8_t humiValue;
	uint16_t luxValue;	
	uint16_t smokeValue;
	uint16_t coValue;
}SensorThresholdValue;

typedef struct
{
	uint8_t mode;					//系统模式
	uint8_t led;					//灯状态
	uint8_t fan;					//风扇状态
	uint8_t humidifier;				//加湿器状态
//	MotorCommand motorCommand;	//声明步进电机控制的结构体变量
	uint8_t MotorCommand;
	uint8_t motorLocation;
	uint8_t motorAnterogradeFlag;
	uint8_t motorReversalFlag;
} SystemState;

typedef struct
{
	uint16_t year_n;
	uint8_t month_n;
	uint8_t day_n;
	uint8_t hour_n;
	uint8_t minute_n;
	uint8_t second_n;
}Time_t;  

//extern Time_t net_time;

extern SensorModules sensorData;			//声明传感器模块的结构体变量
extern SensorThresholdValue Sensorthreshold;	//声明传感器阈值结构体变量
extern SystemState	systemState;	//声明系统状态结构体变量

extern u8 Humi_KEY,FAN_KEY,LED_KEY,Motor_KEY;
extern u8 Buzzer_flag;

extern u8 wifi_sta;
extern u8 send_flag;

void SensorDataDisplay(void);
void Read_SensorData(void);
void OLED_TimeDisplay(void);
void OLED_Menu1(void);
void OLED_Menul2(void);
void Show_ControlChar(void);
void Show_SensorData(void);
void Show_ThresholdValue(void);
void Show_NetTime(void);

void Key_Handle(void);
//void Asrpro(void);
#endif

