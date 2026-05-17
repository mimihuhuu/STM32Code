#include "cJSON.h"
#include "delay.h"	
//网络设备
#include "esp8266.h"

//协议文件
#include "onenet.h"
#include "mqttkit.h"

//硬件驱动
#include "usart3.h"
#include "usart.h"

//C库
#include <string.h>
#include <stdio.h>

#define PROID		"510OsdbT32"

#define AUTH_INFO	"version=2018-10-31&res=products%2F510OsdbT32%2Fdevices%2FSmartHome&et=1900788839&method=md5&sign=zwySjMbIhMJE2lkoQGZEjg%3D%3D"

#define DEVID		"SmartHome"

extern u8 LED_flag, Fan_flag, Humi_flag,mode_flag,motor_flag;
extern unsigned char *dataPtr;
//==========================================================
//	函数名称：	OneNet_DevLink
//
//	函数功能：	与onenet创建连接
//
//	入口参数：	无	
//
//	返回参数：	1-成功	0-失败
//
//	说明：		与onenet平台建立连接
//==========================================================


_Bool OneNet_DevLink(void)
{
	
	MQTT_PACKET_STRUCTURE mqttPacket = {NULL, 0, 0, 0};					//协议包
	
	_Bool status = 1;
	
	if(MQTT_PacketConnect(PROID, AUTH_INFO, DEVID, 256, 1, MQTT_QOS_LEVEL0, NULL, NULL, 0, &mqttPacket) == 0)  //修改clean_session=1
	{
		
		ESP8266_SendData(mqttPacket._data, mqttPacket._len);	//上传平台
		
		dataPtr = ESP8266_GetIPD(250);	//等待平台响应
		if(dataPtr != NULL)
		{
			if(MQTT_UnPacketRecv(dataPtr) == MQTT_PKT_CONNACK)
			{
				switch(MQTT_UnPacketConnectAck(dataPtr))
				{
					case 0:UsartPrintf("Tips:	连接成功\r\n");status = 0;break;
					
					case 1:UsartPrintf("WARN:	连接失败：协议错误\r\n");break;
					case 2:UsartPrintf("WARN:	连接失败：非法的clientid\r\n");break;
					case 3:UsartPrintf("WARN:	连接失败：服务器失败\r\n");break;
					case 4:UsartPrintf("WARN:	连接失败：用户名或密码错误\r\n");break;
					case 5:UsartPrintf("WARN:	连接失败：非法链接(比如token非法)\r\n");break;
					
					default:UsartPrintf("ERR:	连接失败：未知错误\r\n");break;
				}
			}
		}
		
		MQTT_DeleteBuffer(&mqttPacket);		//删包
	}
	else
		UsartPrintf("OneNet_DevLink  Over\r\n");
	return status;
	
}



/**************************************************************
 *  MqttOnenet_Savedata
 *  生成 OneNet 物模型格式 JSON
    访问ONENET需要提交JSON数据，就获取到的温湿度转换为JSON数据形式                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
 *  返回: 实际 JSON 长度（字节），出错返回 0
 **************************************************************/
uint16_t MqttOnenet_Savedata(char *t_payload,SensorModules *data,SensorThresholdValue *th,SystemState *sys)
{
	
    const char json[] = "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{"
                        "\"WD\":{\"value\":%d},"
                        "\"SD\":{\"value\":%d},"
                        "\"GZ\":{\"value\":%d},"
                        "\"YW\":{\"value\":%d},"
                        "\"YY\":{\"value\":%d},"
	
						"\"WSX\":{\"value\":%d},"
                        "\"SSX\":{\"value\":%d},"
                        "\"GSX\":{\"value\":%d},"
                        "\"YWSX\":{\"value\":%d},"
                        "\"YYSX\":{\"value\":%d},"
							
						"\"MODE\":{\"value\":%d},"
						"\"LED\":{\"value\":%d},"
						"\"FAN\":{\"value\":%d},"
						"\"GSQ\":{\"value\":%d},"
						"\"CL\":{\"value\":%d},"
						"\"FM\":{\"value\":%d}"

					"}}";
		
	
	char t_json[512];
    int32_t ret;
    

    ret = snprintf(t_json, sizeof(t_json), json,
                    data->temp,
                    data->humi,
                    data->lux,
                    data->smoke,
                    data->co,
					
					th->tempValue,
					th->humiValue,
					th->luxValue,
					th->smokeValue,
					th->coValue,
	
					sys->mode,
					sys->led,
					sys->fan,
					sys->humidifier,
					sys->motorstate,
					sys->Buzzer
					);
		
    if (ret < 0 || ret >= sizeof(t_json)) {		
        return 0;
    } 
		
    uint16_t json_len = strlen(t_json);
    memcpy(t_payload, t_json, json_len);
    return json_len;	
}




//==========================================================
//	函数名称：	OneNet_SendData
//
//	函数功能：	上传数据到平台
//
//	入口参数：	type：发送数据的格式
//
//	返回参数：	无
//
//	说明：		
//==========================================================
	void OneNet_SendData(char *buf, uint16_t body_len)
{
	
	MQTT_PACKET_STRUCTURE mqttPacket = {NULL, 0, 0, 0};		//协议包
	short i = 0;
	
	if(body_len)
	{
		
		if(MQTT_PacketSaveData(DEVID, body_len, "$dp", 5, &mqttPacket) == 0)//封包
		{
			
			for(; i < body_len; i++){
				mqttPacket._data[mqttPacket._len++] = buf[i];
			}			
			
			ESP8266_SendData(mqttPacket._data, mqttPacket._len);        	//上传数据到平台
			
			MQTT_DeleteBuffer(&mqttPacket);									//删包
		}
	}
	
}

//==========================================================
//	函数名称：	OneNET_Subscribe
//
//	函数功能：	订阅
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void OneNET_Subscribe(void)
{
	
	MQTT_PACKET_STRUCTURE mqtt_packet = {NULL, 0, 0, 0};						//协议包
	
	char topic_buf[56];
	const char *topic = topic_buf;
		
	snprintf(topic_buf, sizeof(topic_buf), "$sys/%s/%s/thing/property/set", PROID, DEVID);
	
	UsartPrintf(  "Subscribe Topic: %s\r\n", topic_buf);
	
	if(MQTT_PacketSubscribe(MQTT_SUBSCRIBE_ID, MQTT_QOS_LEVEL0, &topic, 1, &mqtt_packet) == 0)
	{
		ESP8266_SendData(mqtt_packet._data, mqtt_packet._len);					//向平台发送订阅请求
		
		MQTT_DeleteBuffer(&mqtt_packet);										//删包
	}

}

//==========================================================
//	函数名称：	OneNet_RevPro
//
//	函数功能：	平台返回数据检测
//
//	入口参数：	dataPtr：平台返回的数据
//
//	返回参数：	无
//
//	说明：		
//==========================================================
#include "led.h"
#include "Buzzer.h"
#include "relay.h"
#include "28BYJ48.h"
#include "function.h"
#include "TIM4.h"
void OneNet_RevPro(unsigned char *cmd)
{
	
	char *req_payload = NULL;
	char *cmdid_topic = NULL;
	
	unsigned short topic_len = 0;
	unsigned short req_len = 0;
	
	unsigned char qos = 0;
	static unsigned short pkt_id = 0;
	
	unsigned char type = 0;
	
	short result = 0;
	
	cJSON *raw_json, *params_json,
		  *led_json, *fan_json, *humi_json ,*motor_json,*mode_json,
		  *humi_th_json, *temp_th_json, *mq7_th_json, *mq2_th_json, *lux_th_json;
	
	type = MQTT_UnPacketRecv(cmd);
	switch(type)
	{
		case MQTT_PKT_PUBLISH:																//接收的Publish消息
		
				result = MQTT_UnPacketPublish(cmd, &cmdid_topic, &topic_len, &req_payload, &req_len, &qos, &pkt_id);
				if(result == 0)
				{
					
				UsartPrintf("topic: %s, topic_len: %d, payload: %s, payload_len: %d\r\n",
							cmdid_topic, topic_len, req_payload, req_len);

				raw_json = cJSON_Parse(req_payload);
					
				params_json = cJSON_GetObjectItem(raw_json,"params");
			
				mode_json = cJSON_GetObjectItem(params_json, "MODE");
				if(mode_json != NULL)
				{
					if(mode_json->type == cJSON_Number)
					{
						systemState.mode = mode_json->valueint;
					}
				}


				led_json = cJSON_GetObjectItem(params_json,"LED");
				if(led_json != NULL)
				{
				    LED_flag =  led_json->type;
					if(led_json->type == cJSON_Number) 
					{ 
						if(led_json->valueint == 1)
						{
							Led_ON();LED_KEY=1; systemState.led = 1;
						} 
						else 
						{
							Led_OFF();LED_KEY=0; systemState.led = 0;
						}													
					}
				}
				
				humi_json = cJSON_GetObjectItem(params_json,"GSQ");
				if(humi_json != NULL)
				{
					if(humi_json->type == cJSON_Number)
					{
						if(humi_json->valueint == 1) {
							Relay2_ON(); Humi_KEY = 1;systemState.humidifier=1;
						} else {
							Relay2_OFF(); Humi_KEY = 0;systemState.humidifier=0;
						}
					}
				}
				
				fan_json = cJSON_GetObjectItem(params_json,"FAN");
				if(fan_json != NULL)
				{
					if(fan_json->type == cJSON_Number)
					{
						if(fan_json->valueint == 1) {
							Fun_Relay1_ON();FAN_KEY=1; systemState.fan=1;
						} else {
							Fun_Relay1_OFF();FAN_KEY=0; systemState.fan=0;
						}
					}
				}
				
				motor_json = cJSON_GetObjectItem(params_json,"CL");
				if(motor_json != NULL)
				{
					if(motor_json->type == cJSON_Number || motor_json->type == cJSON_Number)
					{
						if(motor_json->valueint == 1) {		
							Motor_KEY = 1;
						} else {
							Motor_KEY = 0;
						}
					}
				}
				
				temp_th_json = cJSON_GetObjectItem(params_json,"WSX");
				if(temp_th_json != NULL)
				{
					if(temp_th_json->type == cJSON_Number)
					{
						Sensorthreshold.tempValue = temp_th_json->valueint;
					}
				}
				
				humi_th_json = cJSON_GetObjectItem(params_json,"SSX");
				if(humi_th_json != NULL)
				{
					if(humi_th_json->type == cJSON_Number)
					{
						Sensorthreshold.humiValue = humi_th_json->valueint;
					}
				}				
				
				mq2_th_json = cJSON_GetObjectItem(params_json,"YWSX");
				if(mq2_th_json != NULL)
				{
					if(mq2_th_json->type == cJSON_Number)
					{
						Sensorthreshold.smokeValue = mq2_th_json->valueint;
					}
				}	
										
				
				lux_th_json = cJSON_GetObjectItem(params_json,"GSX");
				if(lux_th_json != NULL)
				{
					if(lux_th_json->type == cJSON_Number)
					{
						Sensorthreshold.luxValue = lux_th_json->valueint;
					}
				}					
				
				mq7_th_json = cJSON_GetObjectItem(params_json,"YYSX");
				if(mq7_th_json != NULL)
				{
					if(mq7_th_json->type == cJSON_Number)
					{
							UsartPrintf("SET OK!!! \r\n");
						Sensorthreshold.coValue = mq7_th_json->valueint;
					}
				}	

				cJSON_Delete(raw_json);
				
			}
			
			break;
			
		case MQTT_PKT_PUBACK:															//发送Publish消息，平台回复的Ack
		
			if(MQTT_UnPacketPublishAck(cmd) == 0)
				UsartPrintf(  "Tips:MQTT Publish Send OK\r\n");
			
		break;
		
		case MQTT_PKT_SUBACK:																//发送Subscribe消息的Ack
		
			if(MQTT_UnPacketSubscribe(cmd) == 0)
				UsartPrintf("Tips:MQTT Subscribe OK\r\n");
			else
				UsartPrintf("Tips:MQTT Subscribe Err\r\n");
		
		break;
		
		default:
			result = -1;
		break;
	}
	
	ESP8266_Clear();									//清空缓存
	
	if(result == -1)
		return;
	
	if(type == MQTT_PKT_CMD || type == MQTT_PKT_PUBLISH)
	{
		MQTT_FreeBuffer(cmdid_topic);
		MQTT_FreeBuffer(req_payload);
	}

}
















