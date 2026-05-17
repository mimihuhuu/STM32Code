#include "sys.h"
#include "function.h"
#include "rtc.h" 

#include "esp8266.h"
#include "onenet.h"
/************************************************
STM32F103C8T6开发板
************************************************/

char buf[400];  //存放JSON格式传感器数据的缓冲区

u8 keynum=0;
float light=0.0;

u8 LED_flag=0;
u8 Fun_flag=0;
u8 Humi_flag=0;
	
u8 wifi_timeflag=0;
unsigned char body_len = 0;

void Starting_Logo(void);
void SysPartInit(void);

int main(void)
{
	
	delay_init();	      //延时函数初始化	  
	USART_init();	//串口初始化为115200
	OLED_Init();        //OLED初始化
	LED_Init();		  	  //LED初始化
	Light_Init();       //LED模块初始化
	KEY_Init();         //按键初始化
	BH1750_Init();      //光强模块初始化
	DHT11_Init();       //温湿度模块初始化
	ADCx_Init();        //ADC初始化
	Buzzer_Init();      //蜂鸣器初始化
	ULN2003_Init();     //步进电机初始化
	Relay_Init();       //继电器初始化
//	Uart2_Init();		//语音模块初始化
	usart3_init();		//WIFI模块初始化
 	RTC_Init();
	TIM4_Int_Init(1000-1,72-1);
	TIM3_Int_Init(65536-1,65536-1);//arr,psc
	
	OLED_Clear();
	Starting_Logo();//系统Logo
	SysPartInit();
	
	UsartPrintf("Hardware init OK!!! \r\n");

	ESP8266_Init();
	while(OneNet_DevLink())			//接入OneNET		
	delay_ms(500);
	
	systemState.mode=0;  //系统控制模式：0自动  1手动
	systemState.motorLocation=motorLocation_OFF;
	systemState.motorAnterogradeFlag=0;
	
	while(1)
	{

		if(sensor_readflag==1)
		{
			sensor_readflag=0;
			Read_SensorData();//读取传感器数据
		}
			
		memset(buf, 0, 400);
		// 每 2 秒进来一次
		if(send_flag == 1)
		{	
			send_flag = 0; // 清除标志

			body_len = MqttOnenet_Savedata(buf, &sensorData);
			OneNet_SendData(buf, body_len);
		}
		
        ESP8266_CheckRecv();//监测下发指令				
		Key_Handle(); //按键控制处理
		if(systemState.mode==1)//手动模式
		{
			if(LED_KEY&&LED_flag==0)
			{
				Led_ON();
				LED_flag=1;
			}
			else if(LED_KEY==0&&LED_flag==1)
			{
				Led_OFF();
				LED_flag=0;
			}
				
			if(FAN_KEY&&Fun_flag==0)
			{	
				Fun_Relay1_ON();
				Fun_flag=1;
			}
			else if(FAN_KEY==0&&Fun_flag==1)
			{
				Fun_Relay1_OFF();
				Fun_flag=0;
			}
			if(Humi_KEY&&Humi_flag==0)
			{
				Relay2_ON();
				Humi_flag=1;
			}
			else if(Humi_KEY==0&&Humi_flag==1)
			{
				Relay2_OFF();
				Humi_flag=0;
			}
			/* 按键控制步进电机的运行 */
			if(Motor_KEY && systemState.motorLocation == motorLocation_OFF)
			{
				systemState.motorAnterogradeFlag = 1;
			}
			else if ((Motor_KEY==0 && systemState.motorLocation == motorLocation_ON))
			{
				systemState.motorReversalFlag = 1;
			}
//			Asrpro();  //语音控制
		}
		MotorOperation();	//步进电机控制

		delay_ms(50);	 //延时50ms
		
		
	}
}


//系统参数初始化 
void SysPartInit()
{
	STMFLASH_Read(FLASH_SAVE_ADDR,(u16*)&Sensorthreshold,sizeof(Sensorthreshold)/2); //读取内部flash存储的阈值数据
	if(Sensorthreshold.MHSFlag != 1)//系统标志位不为1则flash写入下面的数据（即系统重置）
	{
		memset(&Sensorthreshold,0,sizeof(Sensorthreshold));//sensorValue全部改为0
		Sensorthreshold.MHSFlag = 1;
		Sensorthreshold.tempValue=30;
		Sensorthreshold.humiValue=50;
		Sensorthreshold.luxValue=300;
		Sensorthreshold.smokeValue=500;
		Sensorthreshold.coValue=500;
		STMFLASH_Write(FLASH_SAVE_ADDR,(u16*)&Sensorthreshold,sizeof(Sensorthreshold)/2);//保存到内部FLASH
	}
}

//开机信息
void Starting_Logo(void)
{
	OLED_ShowChinese(0,24,30,16,1);    //智
	OLED_ShowChinese(16,24,31,16,1);   //能
	OLED_ShowChinese(32,24,32,16,1);   //家
	OLED_ShowChinese(48,24,33,16,1);   //居
	OLED_ShowChinese(64,24,34,16,1);   //语
	OLED_ShowChinese(80,24,35,16,1);   //音
	OLED_ShowChinese(96,24,36,16,1);   //系
	OLED_ShowChinese(112,24,37,16,1);  //统
	OLED_Refresh();//更新显示
	delay_ms(1000);
	OLED_Clear();//清屏
}
