//单片机头文件
#include "stm32f10x.h"

//网络设备驱动
#include "esp8266.h"
#include "onenet.h"
#include "MqttKit.h"
//硬件驱动
#include "Delay.h"
#include "usart3.h"
#include "usart.h"	
#include "function.h"
#include "rtc.h" 
//C库
#include <string.h>
#include <stdio.h>


#define ESP8266_WIFI_INFO		"AT+CWJAP=\"xiaomi\",\"zzy12345678\"\r\n"

#define ESP8266_ONENET_INFO		"AT+CIPSTART=\"TCP\",\"mqtts.heclouds.com\",1883\r\n"


unsigned char esp8266_buf[512]; 
unsigned short esp8266_cnt = 0, esp8266_cntPre = 0;
uint32_t ntp_timestamp;
//==========================================================
//	函数名称：	ESP8266_Clear
//
//	函数功能：	清空缓存
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void ESP8266_Clear(void)
{

	memset(esp8266_buf, 0, sizeof(esp8266_buf));
	esp8266_cnt = 0;

}

//==========================================================
//	函数名称：	ESP8266_WaitRecive
//
//	函数功能：	等待接收完成
//
//	入口参数：	无
//
//	返回参数：	REV_OK-接收完成		REV_WAIT-接收超时未完成
//
//	说明：		循环调用检测是否接收完成
//==========================================================
_Bool ESP8266_WaitRecive(void)
{
	delay_ms(2); 
	if(esp8266_cnt == 0) return REV_WAIT;			//如果接收计数为0 则说明没有处于接收数据中，所以直接跳出，结束函数
	
	if(esp8266_cnt == esp8266_cntPre)				//如果上一次的值和这次相同，则说明接收完毕
	{
		esp8266_cnt = 0;							//清0接收计数
		
		return REV_OK;								//返回接收完成标志
	}
		
	esp8266_cntPre = esp8266_cnt;					//置为相同
	
	return REV_WAIT;								//返回接收未完成标志

}

//==========================================================
//	函数名称：	ESP8266_SendCmd
//
//	函数功能：	发送命令
//
//	入口参数：	cmd：命令
//				res：需要检查的返回指令
//
//	返回参数：	0-成功	1-失败
//
//	说明：		
//==========================================================
_Bool ESP8266_SendCmd(char *cmd, char *res)
{
	
	uint8_t timeOut = 200;
	Usart_SendString(USART3, (unsigned char *)cmd, strlen((const char *)cmd));	
	    // 先打印
	UsartPrintf("发送指令 = %s\r\n", cmd);
	while(timeOut--)
	{
		if(ESP8266_WaitRecive() == REV_OK)							//如果收到数据
		{
			if(strstr((const char *)esp8266_buf, res) != NULL)		//如果检索到关键词
			{
				ESP8266_Clear();									//清空缓存
				
				return 0;
			}
		}
		
		delay_ms(10);
	}
	
	return 1;

}
//==========================================================
//	函数名称：	ESP8266_SendData
//
//	函数功能：	发送数据
//
//	入口参数：	data：数据
//				len：长度
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void ESP8266_SendData(unsigned char *data, unsigned short len)
{

	char cmdBuf[32];
	
	ESP8266_Clear();								//清空接收缓存
	sprintf(cmdBuf, "AT+CIPSEND=%d\r\n", len);		//发送命令
	if(!ESP8266_SendCmd(cmdBuf, ">"))				//收到‘>’时可以发送数据
	{
		delay_ms(300);
		Usart_SendString(USART3, data, len);		//发送设备连接请求数据
		delay_ms(300);
	}

}
//==========================================================
//	函数名称：	ESP8266_GetIPD
//
//	函数功能：	获取平台返回的数据
//
//	入口参数：	等待的时间(乘以10ms)
//
//	返回参数：	平台返回的原始数据
//
//	说明：		不同网络设备返回的格式不同，需要去调试
//				如ESP8266的返回格式为	"+IPD,x:yyy"	x代表数据长度，yyy是数据内容
//==========================================================
unsigned char *ESP8266_GetIPD(unsigned short timeOut)
{

	char *ptrIPD = NULL;
	
	do
	{
		if(ESP8266_WaitRecive() == REV_OK)								//如果接收完成
		{
			ptrIPD = strstr((char *)esp8266_buf, "IPD,");				//搜索“IPD”头
			if(ptrIPD == NULL)											//如果没找到，可能是IPD头的延迟，还是需要等待一会，但不会超过设定的时间
			{
//				UsartPrintf( "\"IPD\" not found\r\n");
			}
			else
			{
				ptrIPD = strchr(ptrIPD, ':');							//找到':'
				if(ptrIPD != NULL)
				{
					ptrIPD++;
					return (unsigned char *)(ptrIPD);
				}
				else
					return NULL;
				
			}
		}
		
		delay_ms(5);													//延时等待
		timeOut--;
	} while(timeOut > 0);
	
	return NULL;														//超时还未找到，返回空指针

}
//==========================================================
//	函数名称：	ESP8266_GetNTP
//
//	函数功能：	获取NTP
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void ESP8266_GetNTP(void)
{
	while(1)
	{	
		while(ESP8266_SendCmd("AT+CIPSNTPCFG=1,8,\"ntp.ntsc.ac.cn\"\r\n","OK"))delay_sec(2);
		delay_sec(1);
		Usart_SendString(USART3, (uint8_t *)"AT+CIPSNTPTIME?\r\n", strlen("AT+CIPSNTPTIME?\r\n"));
		delay_sec(1);
		
		char *p = strstr((char*)esp8266_buf, "+CIPSNTPTIME:");
		int year = 1970;

		if(p != NULL)
		{
			p += strlen("+CIPSNTPTIME:");

			// 提取正确的 4 位年份
			year = (p[20] - '0') * 1000 +
				   (p[21] - '0') * 100 +
				   (p[22] - '0') * 10 +
				   (p[23] - '0');
		}

		if(year != 1970)
		{
			uint32_t timestamp = 0;
			char month_str[4];
			char week_str[4];

			//开始解析
			int ret = sscanf(p, "%s %s %d %d:%d:%d %d",
				   week_str,    
				   month_str,  
				   &calendar.w_date,
				   &calendar.hour,
				   &calendar.min,
				   &calendar.sec,
				   &calendar.w_year);

			if(ret == 7)
			{
					// ===================== 月份转换 =====================
					if     (strcmp(month_str,"Jan")==0) calendar.w_month = 1;
					else if(strcmp(month_str,"Feb")==0) calendar.w_month = 2;
					else if(strcmp(month_str,"Mar")==0) calendar.w_month = 3;
					else if(strcmp(month_str,"Apr")==0) calendar.w_month = 4;
					else if(strcmp(month_str,"May")==0) calendar.w_month = 5;
					else if(strcmp(month_str,"Jun")==0) calendar.w_month = 6;
					else if(strcmp(month_str,"Jul")==0) calendar.w_month = 7;
					else if(strcmp(month_str,"Aug")==0) calendar.w_month = 8;
					else if(strcmp(month_str,"Sep")==0) calendar.w_month = 9;
					else if(strcmp(month_str,"Oct")==0) calendar.w_month = 10;
					else if(strcmp(month_str,"Nov")==0) calendar.w_month = 11;
					else if(strcmp(month_str,"Dec")==0) calendar.w_month = 12;

					// ===================== 星期转换 =====================
					if     (strcmp(week_str,"Sun")==0) calendar.week = 0;
					else if(strcmp(week_str,"Mon")==0) calendar.week = 1;
					else if(strcmp(week_str,"Tue")==0) calendar.week = 2;
					else if(strcmp(week_str,"Wed")==0) calendar.week = 3;
					else if(strcmp(week_str,"Thu")==0) calendar.week = 4;
					else if(strcmp(week_str,"Fri")==0) calendar.week = 5;
					else if(strcmp(week_str,"Sat")==0) calendar.week = 6;

					// ===================== 时间戳计算 =====================
					const uint8_t month_table[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
					uint16_t i;

					for(i=1970; i < calendar.w_year; i++)
					{
						if(Is_Leap_Year(i)) timestamp += 31622400;
						else timestamp += 31536000;
					}
					for(i=0; i < calendar.w_month-1; i++)
					{	
						if(i==1 && Is_Leap_Year(calendar.w_year))
							timestamp += 29*86400;
						else
							timestamp += month_table[i]*86400;
					}

					timestamp += (calendar.w_date-1)*86400;
					timestamp += calendar.hour*3600;	
					timestamp += calendar.min*60;
					timestamp += calendar.sec;
					if(timestamp > 300000)
					{
						UsartPrintf("Unix 时间戳 = %lu\r\n", timestamp);
						RTC_SetCounter(timestamp);
						ESP8266_Clear();
						break;
					}
			}			
		}else
		{
			UsartPrintf("? NTP 获取中...\r\n");
			ESP8266_Clear();
			delay_sec(1);
		}
	}
}
//==========================================================
//	函数名称：	ESP8266_Init
//	
//	函数功能：	初始化ESP8266
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void ESP8266_Init()
{	
	ESP8266_Clear();
	
	while(ESP8266_SendCmd("AT\r\n", "OK"))
	delay_ms(200);
	
	ESP8266_SendCmd("AT+RST\r\n", "");
	delay_ms(200);
	
	ESP8266_SendCmd("AT+CIPCLOSE\r\n", "");
	delay_ms(200);
	
	while(ESP8266_SendCmd("AT+CWMODE=1\r\n", "OK"))
	delay_ms(200);
	
	while(ESP8266_SendCmd("AT+CWDHCP=1,1\r\n", "OK"))
	delay_ms(200);
	
	while(ESP8266_SendCmd(ESP8266_WIFI_INFO, "GOT IP"))
	delay_ms(200);
	wifi_sta = 1;	//wifi标志位
	
	while(ESP8266_SendCmd("AT+CIPMUX=0\r\n",   "OK"))
	delay_ms(200);
	
	while(ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT"))
	delay_ms(200);
		
	ESP8266_GetNTP();
	
	UsartPrintf("ESP8266 Init OK\r\n");
}

//==========================================================
//	函数名称：	USART3_IRQHandler
//
//	函数功能：	串口3收发中断
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void USART3_IRQHandler(void)
{
	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET) 		 //接收中断 
	{
		if(esp8266_cnt >= sizeof(esp8266_buf))	esp8266_cnt = 0; //防止串口被刷爆，设置一个 esp8266缓冲区的长度 = esp8266_cnt
		esp8266_buf[esp8266_cnt++] = USART3->DR;				 //USART2->DR 表示串口循环发送缓冲区数据
		USART_ClearFlag(USART3, USART_FLAG_RXNE);				 //清除 USARTx 的待处理标志位，一定要用
	}
}
