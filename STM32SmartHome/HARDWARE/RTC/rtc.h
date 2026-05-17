#ifndef __RTC_H
#define __RTC_H	    
//Mini STM32开发板
//RTC实时时钟 驱动代码			 
//正点原子@ALIENTEK
//2010/6/6

#include "sys.h"
#include "stm32f10x.h"
#include <string.h>
#include <stdio.h>
#include <stdint.h>
//时间结构体
typedef struct 
{
	
	
	uint32_t hour;
	uint32_t min;
	uint32_t sec;			
	//公历日月年周
	uint32_t w_year;
	uint32_t  w_month;
	uint32_t  w_date;
	uint32_t  week;		 
} _calendar_obj;

extern _calendar_obj calendar;	//日历结构体

extern u8 const mon_table[12];	//月份日期数据表
void Disp_Time(u8 x,u8 y,u8 size);//在制定位置开始显示时间
void Disp_Week(u8 x,u8 y,u8 size,u8 lang);//在指定位置显示星期
u8 RTC_Init(void);        //初始化RTC,返回0,失败;1,成功;
u8 Is_Leap_Year(u16 year);//平年,闰年判断
u8 RTC_Alarm_Set(u16 syear,uint8_t smon,uint8_t sday,uint8_t hour,uint8_t min,uint8_t sec);
u8 RTC_Get(void);         //更新时间   
u8 RTC_Get_Week(u16 year,uint8_t month,uint8_t day);
u8 RTC_Set(u16 syear,uint8_t smon,uint8_t sday,uint8_t hour,uint8_t min,uint8_t sec);//设置时间		
#endif


