#ifndef _ESP8266_H_
#define _ESP8266_H_

#include <stdint.h>

#define REV_OK		0	//接收完成标志
#define REV_WAIT	1	//接收未完成标志

extern unsigned char esp8266_buf[512]; 
extern uint32_t ntp_timestamp;

void ESP8266_Init(void);

void ESP8266_Clear(void);

void ESP8266_SendData(unsigned char *data, unsigned short len);

void ESP8266_CheckRecv(void);

unsigned char *ESP8266_GetIPD(unsigned short timeOut);

void ESP8266_GetNTP_UntilValid(void);

_Bool  ESP8266_ConnectSta(void);

#endif
