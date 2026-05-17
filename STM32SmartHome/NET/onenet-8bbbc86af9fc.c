/**
	************************************************************
	************************************************************
	************************************************************
	*	文件名： 	onenet.c
	*
	*	作者： 		张继瑞
	*
	*	日期： 		2017-05-08
	*
	*	版本： 		V1.1
	*
	*	说明： 		与onenet平台的数据交互接口层
	*
	*	修改记录：	V1.0：协议封装、返回判断都在同一个文件，并且不同协议接口不同。
	*				V1.1：提供统一接口供应用层使用，根据不同协议文件来封装协议相关的内容。
	************************************************************
	************************************************************
	************************************************************
**/


//网络设备
#include "esp8266.h"

//协议文件
#include "onenet.h"
#include "mqttkit.h"

//硬件驱动
#include "usart3.h"
#include "usart.h"
#include "delay.h"	
#include "Buzzer.h"


//C库
#include <string.h>
#include <stdio.h>

#define PROID		"185uW809t0"

#define AUTH_INFO	"version=2018-10-31&res=products%2F185uW809t0%2Fdevices%2FWisdomHome&et=1900788839&method=md5&sign=Y9JBosaCsUvqVaOoLslIdg%3D%3D"

#define DEVID		"WisdomHome"

extern unsigned char esp8266_buf1[128];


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

	unsigned char *dataPtr;
	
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
					case 0:status = 0;break;
					
					case 1:break;
					case 2:break;
					case 3:break;
					case 4:break;
					case 5:break;
					
					default:break;
				}
			}
		}
		
		MQTT_DeleteBuffer(&mqttPacket);		//删包
		UsartPrintf("OneNet_DevLink  Over\r\n");
	}
	
	return status;
	
}



/**************************************************************
 *  MqttOnenet_Savedata
 *  生成 OneNet 物模型格式 JSON
    访问ONENET需要提交JSON数据，就获取到的温湿度转换为JSON数据形式                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              
 *  返回: 实际 JSON 长度（字节），出错返回 0
 **************************************************************/
unsigned char MqttOnenet_Savedata(char *t_payload, SensorModules *data)
{
    const char json[] = "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{"
                        "\"valuetemp\":{\"value\":%d},"
                        "\"valuehumi\":{\"value\":%d},"
                        "\"valuelight\":{\"value\":%d},"
                        "\"valuemq2\":{\"value\":%d},"
                        "\"valuemq7\":{\"value\":%d}}}";
		
	char t_json[400];
    int32_t ret;
    

    ret = snprintf(t_json, sizeof(t_json), json,
                    data->temp,
                    data->humi,
                    data->lux,
                    data->smoke,
                    data->co);
    
    if (ret < 0 || ret >= sizeof(t_json)) {		
        return 0;
    } 
		
    unsigned char json_len = strlen(t_json);
		UsartPrintf(t_json);			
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
void OneNet_SendData(char *buf, int body_len)
{
	
	MQTT_PACKET_STRUCTURE mqttPacket = {NULL, 0, 0, 0};		//协议包
	short i = 0;
	
	if(body_len)
	{
		
		if(MQTT_PacketSaveData(DEVID, body_len, NULL, 5, &mqttPacket) == 0)							//封包
		{
			
			for(; i < body_len; i++){
				mqttPacket._data[mqttPacket._len++] = buf[i];
			}
			
		  
			ESP8266_SendData(mqttPacket._data, mqttPacket._len);        //上传数据到平台
			
			MQTT_DeleteBuffer(&mqttPacket);															//删包
		}
	}
	
}
//==========================================================
// 函数功能：解析 MQTT 下发数据（拆MQTT壳）
//==========================================================
void OneNet_ParseData(unsigned char *buf)
{
    int8   *topic      = NULL;
    uint16 topic_len   = 0;
    int8   *payload    = NULL;
    uint16 payload_len = 0;
    uint8  qos         = 0;
    uint16 pkt_id      = 0;

    // 第一步：MQTT解包（拆出主题 + 指令）
    uint8_t res = MQTT_UnPacketPublish(
        buf,
        &topic,     &topic_len,
        &payload,   &payload_len,
        &qos,       &pkt_id
    );

    // 解析成功
    if(res == 0)  
    {
        // 串口打印看结果（你最需要的！）
        UsartPrintf("MQTT解析成功！\r\n");
        UsartPrintf("主题：%s\r\n", topic);
        UsartPrintf("下发内容：%s\r\n", payload);

        // 这里可以加判断：如果是下发命令，就控制灯/电机
        if(strstr((char*)topic, "set") != NULL)
        {
			
			// 判断下发内容里有没有 "led":1 → 开灯
            if(strstr((char*)payload, "\"valueLED\":true") != NULL)
            {
                Led_ON();
                UsartPrintf("→ 开灯成功\r\n");
            }

            // 判断下发内容里有没有 "led":0 → 关灯
            else if(strstr((char*)payload, "\"valueLED\":false") != NULL)
            {
                Led_OFF();
                UsartPrintf("→ 关灯成功\r\n");
            }
			
        }
    }
    else
    {
        UsartPrintf("MQTT解析失败！\r\n");
    }

    // 必须释放内存（超级重要！）
    if(topic != NULL)
        MQTT_FreeBuffer(topic);
    if(payload != NULL)
        MQTT_FreeBuffer(payload);
}




















