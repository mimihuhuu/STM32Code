#include "sys.h"
#include "function.h"
#include "rtc.h" 
#include "TIM2.h"
#include "esp8266.h"
#include "onenet.h"

char buf[512];  //存放JSON格式传感器数据的缓冲区

u8 keynum = 0;
float light = 0.0;
unsigned char *dataPtr;

void Starting_Logo(void);
void SysPartInit(void);

int main(void)
{
	
	delay_init();	    //延时函数初始化	  
	USART_init();		//调试串口初始化为115200
	OLED_Init();        //OLED初始化
	LED_Init();		  	//LED初始化
	Light_Init();       //LED模块初始化
	KEY_Init();         //按键初始化
	BH1750_Init();      //光强模块初始化
	DHT11_Init();       //温湿度模块初始化
	ADCx_Init();        //ADC初始化
	Buzzer_Init();      //蜂鸣器初始化
	ULN2003_Init();     //步进电机初始化
	Relay_Init();       //继电器初始化
	Uart2_Init();		//语音模块初始化
	usart3_init();		//WIFI模块初始化
 	RTC_Init();
	TIM4_Int_Init(1000-1,72-1);
	TIM3_Int_Init(20000-1,7200-1);
	
	UsartPrintf("Hardware init OK!!! \r\n");

	ESP8266_Init();
	while(OneNet_DevLink())delay_ms(500);//接入OneNET
	
	OLED_Clear();
	Starting_Logo();
	SysPartInit();				//阈值初始化
	
	OneNET_Subscribe();			//订阅
	
	systemState.mode = 1;
	while(1)
	{

		if(sensor_readflag==1)
		{
			sensor_readflag=0;
			Read_SensorData();//读取传感器数据
		}
			
		if(send_flag == 1)	
		{	
			send_flag = 0;
			memset(buf, 0, sizeof(buf));
			uint16_t body_len = MqttOnenet_Savedata(buf, &sensorData,&Sensorthreshold,&systemState);
			OneNet_SendData(buf, body_len);
		}
		

		dataPtr = ESP8266_GetIPD(50);
		if(dataPtr != NULL)OneNet_RevPro(dataPtr);//下发数据		
		
		Key_Handle(); //按键控制处理
		
		Mode_Control();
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
		Sensorthreshold.tempValue=35;
		Sensorthreshold.humiValue=50;
		Sensorthreshold.luxValue=5000;
		Sensorthreshold.smokeValue=350;
		Sensorthreshold.coValue=150;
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
