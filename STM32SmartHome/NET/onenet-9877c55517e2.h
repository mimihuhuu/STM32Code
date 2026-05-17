#ifndef _ONENET_H_
#define _ONENET_H_

#include <stdint.h>
#include <stdbool.h> 
#include "function.h" 

_Bool OneNet_DevLink(void);

void OneNet_SendData(char *buf, int body_len);

unsigned char MqttOnenet_Savedata(char *t_payload,SensorModules *data);

void OneNet_ParseData(unsigned char *buf);
#endif	
