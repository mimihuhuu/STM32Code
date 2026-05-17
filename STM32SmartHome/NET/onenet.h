#ifndef _ONENET_H_
#define _ONENET_H_

#include <stdint.h>
#include <stdbool.h> 
#include "function.h" 

_Bool OneNet_DevLink(void);

void OneNet_SendData(char *buf, uint16_t body_len);

uint16_t MqttOnenet_Savedata(char *t_payload,SensorModules *data,SensorThresholdValue *th,SystemState *sys);

void OneNET_Subscribe(void);

void OneNet_RevPro(unsigned char *cmd);
#endif	
