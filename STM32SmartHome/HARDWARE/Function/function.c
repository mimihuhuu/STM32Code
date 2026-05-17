#include "function.h"
#include "bmp.h"
#include "buzzer.h"
uint8_t wifi_sta=0;  //WiFi状态标志位
extern u8 mode_flag;
	u8 Auto_Motor_Trig = 0;  // 自动模式触发标志

uint8_t w;
uint8_t GUI_Index=0;  //页面索引
uint8_t GUI_Index_Last=4;
uint8_t Option_Index=1; //选项索引

uint8_t set_flag=0;
uint8_t select_flag=0;

uint8_t Humi_KEY=0,FAN_KEY=0,LED_KEY=0,Motor_KEY=0,Buzzer_KEY=0;  //被控模块标志位
u8 LED_flag = 0, Fan_flag = 0, Humi_flag = 0,mode_flag = 0,motor_flag = 1,beep_flag = 0,send_flag = 0;
uint8_t Buzzer_flag=0;

SensorModules sensorData;			//声明传感器模块的结构体变量		
SensorThresholdValue Sensorthreshold;	//声明传感器阈值结构体变量
SystemState	systemState;	//声明系统状态结构体变量
Time_t net_time;  //存储网络时间


/**
  * @brief  传感器数据扫描
  * @param  无
  * @retval 无
  */
void Read_SensorData()
{
	DHT11_Read_Data(&sensorData.temp,&sensorData.humi);  //读取温湿度
	sensorData.smoke=MQ2_GetPPM();  //读取烟雾浓度
	sensorData.co=MQ7_GetPPM();  //读取一氧化碳浓度
	sensorData.lux = BH1750_GetLight();//读取光照强度
}

void OLED_Menu1()
{
	OLED_Clear();//清屏
	OLED_ShowChinese(0,0,0,16,1);//温
	OLED_ShowChinese(16,0,2,16,1);//度
	OLED_ShowChar(32,0,':',16,1);
	OLED_ShowChar(56,0,'C',16,1);
	
	OLED_ShowChinese(64,0,1,16,1);//湿
	OLED_ShowChinese(80,0,2,16,1);//度
	OLED_ShowChar(96,0,':',16,1);
	OLED_ShowChar(120,0,'%',16,1);
	
	OLED_ShowChinese(0,16,5,16,1);//光
	OLED_ShowChinese(16,16,7,16,1);//强
	OLED_ShowChar(32,16,':',16,1);
	OLED_ShowString(80,16,"Lux",16,1);
	
	OLED_ShowChinese(0,32,3,16,1);//烟
	OLED_ShowChinese(16,32,4,16,1);//雾
	OLED_ShowChar(32,32,':',16,1);
	OLED_ShowString(80,32,"ppm",16,1);
	
	OLED_ShowString(0,48,"CO:",16,1);
	OLED_ShowString(80,48,"ppm",16,1);
	OLED_Refresh();
}

void OLED_Menul2()	
{
	OLED_Clear();//清屏
	OLED_ShowChinese(0,0,0,16,1);//温
	OLED_ShowChinese(16,0,2,16,1);//度
	OLED_ShowChar(32,0,':',16,1);
	OLED_ShowChar(56,0,'C',16,1);
	
	OLED_ShowChinese(64,0,1,16,1);//湿
	OLED_ShowChinese(80,0,2,16,1);//度
	OLED_ShowChar(96,0,':',16,1);
	OLED_ShowChar(120,0,'%',16,1);
	
	OLED_ShowChinese(0,16,5,16,1);//光
	OLED_ShowChinese(16,16,7,16,1);//强
	OLED_ShowChar(32,16,':',16,1);
	OLED_ShowString(80,16,"Lux",16,1);
	
	OLED_ShowChinese(0,32,3,16,1);//烟
	OLED_ShowChinese(16,32,4,16,1);//雾
	OLED_ShowChar(32,32,':',16,1);
	OLED_ShowString(80,32,"ppm",16,1);
	
	OLED_ShowString(0,48,"CO:",16,1);
	OLED_ShowString(80,48,"ppm",16,1);
	OLED_Refresh();
}

void SensorDataDisplay()
{
	//显示温度数据
	OLED_ShowNum(40,0,sensorData.temp,2,16,1);
	//显示湿度数据
	OLED_ShowNum(104,0,sensorData.humi,2,16,1);
	//显示光照强度数据
	OLED_ShowNum(40, 16, sensorData.lux,4,16,1);	
	//显示烟雾浓度数据
	OLED_ShowNum(40,32,sensorData.smoke,4,16,1);
	//显示CO浓度数据
	OLED_ShowNum(40,48,sensorData.co,4,16,1);
	OLED_Refresh();
}

void Show_AutoOrHandle()
{
	if(systemState.mode==0)
	{
		OLED_ShowChinese(80,48,15,16,1); //自
		OLED_ShowChinese(96,48,16,16,1);//动
	}
	else if(systemState.mode==1)
	{
		OLED_ShowChinese(80,48,14,16,1); //手
		OLED_ShowChinese(96,48,16,16,1);//动
	}
	OLED_Refresh();
}

void Show_ControlChar()
{
	OLED_Clear();
	OLED_ShowChinese(32,0,14,16,1);//手
	OLED_ShowChinese(48,0,16,16,1);//动
	OLED_ShowChinese(64,0,17,16,1);//控
	OLED_ShowChinese(80,0,18,16,1);//制
	
	OLED_ShowChinese(0,16,21,16,1);//加
	OLED_ShowChinese(16,16,22,16,1);//湿
	
	OLED_ShowChinese(0,32,19,16,1);//风
	OLED_ShowChinese(16,32,20,16,1);//扇
	
	OLED_ShowChinese(64,32,47,16,1);//蜂
	OLED_ShowChinese(80,32,48,16,1);//鸣
	
	OLED_ShowChinese(0,48,23,16,1);//灯
	OLED_ShowChinese(16,48,24,16,1);//光
	
	OLED_ShowChinese(64,48,28,16,1);//窗
	OLED_ShowChinese(80,48,29,16,1);//帘
	OLED_Refresh();
}

//时间显示页面
void Show_NetTime()
{	
	if(wifi_sta==1)
	{
		OLED_ShowPicture(112,0,16,16,BMP3,1);
		OLED_ShowString(0,0,"              ",16,1);
	}
	else
	{
		OLED_ShowString(8,0,"Connecting...",16,1);
		OLED_ShowString(120,0,"  ",16,1);
	}
	RTC_Get();
	OLED_ShowNum(8,16,calendar.w_year,4,16,1); //年时	
	OLED_ShowChinese(40,16,38,16,1);//年
	OLED_ShowNum(56,16,calendar.w_month,2,16,1); //月时
	OLED_ShowChinese(72,16,11,16,1);//月
	OLED_ShowNum(88,16,calendar.w_date,2,16,1); //日时
	OLED_ShowChinese(104,16,10,16,1);//日
	
	OLED_ShowNum(8,32,calendar.hour,2,16,1);  //时
	OLED_ShowChar(24,32,':',16,1);
	OLED_ShowNum(32,32,calendar.min,2,16,1);  //分
	OLED_ShowChar(48,32,':',16,1);
	OLED_ShowNum(56,32,calendar.sec,2,16,1);   //秒
	OLED_ShowChinese(72,32,8,16,1);//星
	OLED_ShowChinese(88,32,9,16,1);//期
	switch(calendar.week)
	{
		case 0: OLED_ShowChinese(104,32,10,16,1); break;//日
		case 1: OLED_ShowChinese(104,32,41,16,1); break;
		case 2: OLED_ShowChinese(104,32,42,16,1); break;
		case 3: OLED_ShowChinese(104,32,43,16,1); break;
		case 4: OLED_ShowChinese(104,32,44,16,1); break;
		case 5: OLED_ShowChinese(104,32,45,16,1); break;
		case 6: OLED_ShowChinese(104,32,46,16,1); break;//六
	}
	OLED_ShowChinese(8,48,36,16,1);//系
	OLED_ShowChinese(24,48,37,16,1);//统
	OLED_ShowChinese(40,48,12,16,1);//模
	OLED_ShowChinese(56,48,13,16,1);//式
	OLED_ShowChar(72,48,':',16,1);
	Show_AutoOrHandle();//控制模式
	OLED_Refresh();
}

//首页面 传感器数据显示页面
void Show_SensorData()
{
	if(GUI_Index_Last!=GUI_Index)
	{
			OLED_Menu1();//固定字符显示
		GUI_Index_Last=GUI_Index;
	}
	SensorDataDisplay();//传感器数据
}

//阈值修改页面
void Show_ThresholdValue()
{
	if(GUI_Index_Last!=GUI_Index)
	{
		OLED_Menul2();//固定字符显示
		GUI_Index_Last=GUI_Index;
	}
	if(set_flag ==0)
	{
		OLED_ShowNum(40,0,Sensorthreshold.tempValue,2,16,0);//温度阈值
	}
	else
	{
		OLED_ShowNum(40,0,Sensorthreshold.tempValue,2,16,1);
	}
	if(set_flag ==1)
	{
		OLED_ShowNum(104,0,Sensorthreshold.humiValue,2,16,0);
	}
	else
	{
		OLED_ShowNum(104,0,Sensorthreshold.humiValue,2,16,1);
	}
	if(set_flag ==2)
	{
		OLED_ShowNum(40,16,Sensorthreshold.luxValue,4,16,0);
	}
	else
	{
		OLED_ShowNum(40,16,Sensorthreshold.luxValue,4,16,1);
	}
	if(set_flag ==3)
	{
		OLED_ShowNum(40,32,Sensorthreshold.smokeValue,4,16,0);
	}
	else
	{
		OLED_ShowNum(40,32,Sensorthreshold.smokeValue,4,16,1);
	}
	if(set_flag ==4)
	{
		OLED_ShowNum(40,48,Sensorthreshold.coValue,4,16,0);
	}
	else
	{
		OLED_ShowNum(40,48,Sensorthreshold.coValue,4,16,1);
	}
	OLED_Refresh();
}

//手动控制页面
void Show_HandleControl()
{
	if(GUI_Index_Last!=GUI_Index)
	{
		Show_ControlChar();
		GUI_Index_Last=GUI_Index;
	}
	if(Option_Index==1)
	{
		OLED_ShowString(32,Option_Index*16,"->",16,1);
		
		OLED_ShowString(32,32,"  ",16,1);
		OLED_ShowString(32,48,"  ",16,1);
		OLED_ShowString(96,32,"  ",16,1);
		OLED_ShowString(96,48,"  ",16,1);
	}
	if(Option_Index==2)
	{
		OLED_ShowString(32,Option_Index*16,"->",16,1);
		
		OLED_ShowString(32,16,"  ",16,1);
		OLED_ShowString(32,48,"  ",16,1);
		OLED_ShowString(96,32,"  ",16,1);
		OLED_ShowString(96,48,"  ",16,1);
	}
	if(Option_Index==3)
	{
		OLED_ShowString(32,Option_Index*16,"->",16,1);
		
		OLED_ShowString(32,16,"  ",16,1);
		OLED_ShowString(32,32,"  ",16,1);
		OLED_ShowString(96,32,"  ",16,1);
		OLED_ShowString(96,48,"  ",16,1);		
	}
	if(Option_Index==4)
	{
		OLED_ShowString(96,32,"->",16,1);
		
		OLED_ShowString(32,16,"  ",16,1);
		OLED_ShowString(32,32,"  ",16,1);
		OLED_ShowString(32,48,"  ",16,1);
		OLED_ShowString(96,48,"  ",16,1);
	}
	if(Option_Index==5)
	{
		OLED_ShowString(96,48,"->",16,1);
		
		OLED_ShowString(32,16,"  ",16,1);
		OLED_ShowString(32,32,"  ",16,1);
		OLED_ShowString(32,48,"  ",16,1);
		OLED_ShowString(96,32,"  ",16,1);
	}
	
	if(Humi_KEY)  //加湿器
		OLED_ShowChinese(48,16,25,16,1);//开
	else                 
		OLED_ShowChinese(48,16,26,16,1);//关
	if(FAN_KEY)  //风扇  
		OLED_ShowChinese(48,32,25,16,1);//开
	else                 
		OLED_ShowChinese(48,32,26,16,1);//关
	if(LED_KEY)  //灯
		OLED_ShowChinese(48,48,25,16,1);//开
	else
		OLED_ShowChinese(48,48,26,16,1);//关
	if(Motor_KEY)  //窗帘
		OLED_ShowChinese(112,48,25,16,1);//开
	else
		OLED_ShowChinese(112,48,26,16,1);//关
	if(Buzzer_KEY)  //蜂鸣
		OLED_ShowChinese(112,32,25,16,1);//开
	else
		OLED_ShowChinese(112,32,26,16,1);//关
	OLED_Refresh();
}
/**
  * @brief  对阈值界面的传感器阈值进行修改
  * @param  num 为当前用户需要更改的传感器阈值位置
  * @retval 无
  */
void ThresholdModification(uint8_t num)
{
	switch (num)
	{
		case 0:
			if (KeyNum == KEY_2)
			{
				KeyNum = 0;
				Sensorthreshold.tempValue ++;
				if (Sensorthreshold.tempValue > 50)
				{
					Sensorthreshold.tempValue = 0;
				}
			}
			else if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.tempValue --;
				if (Sensorthreshold.tempValue <= 0)
				{
					Sensorthreshold.tempValue = 50;
				}
			}
			break;
			
		case 1:
			if (KeyNum == KEY_2)
			{
				KeyNum = 0;
				Sensorthreshold.humiValue ++;
				if (Sensorthreshold.humiValue > 99)
				{
					Sensorthreshold.humiValue = 0;
				}
			}
			else if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.humiValue --;
				if (Sensorthreshold.humiValue <= 0)
				{
					Sensorthreshold.humiValue = 99;
				}				
			}
			break;
			
		case 2:
			if (KeyNum == KEY_2)
			{
				KeyNum = 0;
				Sensorthreshold.luxValue += 50;
				if (Sensorthreshold.luxValue > 10000)
				{
					Sensorthreshold.luxValue = 0;
				}
			}
			else if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.luxValue -= 50;
				if (Sensorthreshold.luxValue <= 0)
				{
					Sensorthreshold.luxValue = 10000;
				}
			}
			break;
			
		case 3:
			if (KeyNum == KEY_2)
			{
				KeyNum = 0;
				Sensorthreshold.smokeValue += 1;
				if (Sensorthreshold.smokeValue > 500)
				{
					Sensorthreshold.smokeValue = 0;
				}
			}
			else if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.smokeValue -= 1;
				if (Sensorthreshold.smokeValue <= 0)
				{
					Sensorthreshold.smokeValue = 500;
				}
			}
			break;
			
			case 4:
			if (KeyNum == KEY_2)
			{
				KeyNum = 0;
				Sensorthreshold.coValue += 1;
				if (Sensorthreshold.coValue > 300)
				{
					Sensorthreshold.coValue = 0;
				}
			}
			else if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.coValue -= 1;
				if (Sensorthreshold.coValue <= 0)
				{
					Sensorthreshold.coValue = 300;
				}
			}
			break;
			
		default: 
			break;		
	}
}

//页面面和按键处理
void Key_Handle()
{
	if(KeyNum) //按键按下
	{
		if(GUI_Index==2)//阈值设计页面
		{
			if((KeyNum==1)||(select_flag==1))//选择键
			{
				KeyNum=0;
				set_flag++;//选项标志加一
				if(set_flag ==5)
					set_flag =0;
				select_flag=0;
			}
			ThresholdModification(set_flag);//阈值设置
			if(KeyNum==4)//退出
			{
				KeyNum=0;
				STMFLASH_Write(FLASH_SAVE_ADDR,(u16*)&Sensorthreshold,sizeof(Sensorthreshold)/2);//保存数据到内部FLASH
				OLED_Clear();//清屏
				GUI_Index=0;
				mode_flag=0;
			}
		}
		
		if(GUI_Index==3)//手动控制业面
		{
			if((KeyNum==1)||(select_flag==1))//选择选项
			{
				KeyNum=0;
				Option_Index++;
				if(Option_Index==6)
					Option_Index=1;
				select_flag=0;
			}
			if(KeyNum==2)  //开关键
			{
				KeyNum=0;
				switch(Option_Index)
				{
					case 1:Humi_KEY=~Humi_KEY;break;
					case 2:FAN_KEY=~FAN_KEY;break;
					case 3:LED_KEY=~LED_KEY;break;
					case 4:Buzzer_KEY=~Buzzer_KEY;break;
					case 5:Motor_KEY=~Motor_KEY;break;
					default :break;
				}
			}
			if(KeyNum ==4||mode_flag)//退出键
			{
				KeyNum=0;
				OLED_Clear();//清屏
				GUI_Index=0;
				mode_flag=0;
			}
		}
		if((KeyNum==1||select_flag)&&GUI_Index==1)  //界面更换
		{
			KeyNum=0;

			if(systemState.mode==0)
				GUI_Index=2;		// 跳开关状态页面
			if(systemState.mode==1)
				GUI_Index=3;

			select_flag=0;
		}
		if((KeyNum==1||select_flag)&&GUI_Index==4 && systemState.mode==0)
		{
			KeyNum=0;
			GUI_Index=2;        // 跳阈值设置页面
			select_flag=0;
		}
		if(KeyNum==1)
		{
			KeyNum=0;
			GUI_Index=1;
		}
		if(KeyNum==11) //长按
		{
			KeyNum=0;
			if(systemState.mode==1)
				GUI_Index=2;
		}
		if(KeyNum==4||mode_flag)//控制方式选择
		{
			KeyNum=0;
			Led_OFF();
			Fun_Relay1_OFF();
			Relay2_OFF();
			Buzzer_OFF();
			if(GUI_Index==0)//数据显示页面切换模式（GUI_Index==0||GUI_Index）修改前
			{
				systemState.mode++;
				if(systemState.mode==2)
					systemState.mode=0;
			}
//			Humi_KEY=0,FAN_KEY=0,LED_KEY=0,Motor_KEY=0;
			mode_flag=0;
		}
		KeyNum=0;
	}
	switch(GUI_Index)//界面显示选择
	{
		case 0: Show_NetTime();break;  //时间显示页面
		case 1: Show_SensorData();break; //页面一，传感器数据显示
		case 2: Show_ThresholdValue();break; //页面二，阈值设置页面
		case 3: Show_HandleControl();break; //页面三，手动控制页面
		default :break;
	}
}
void Mode_Control()
{
		/*自动模式下控制*/
		if (systemState.mode==0)
		{
			/*温度大于阈值开启风扇*/
			if ((sensorData.temp > Sensorthreshold.tempValue) && fanSelfHold == RESET)
			{
				fanSelfHold = SET;
				systemState.fan = 1;
				Fun_Relay1_ON();
			}
			else if ((sensorData.temp < Sensorthreshold.tempValue) && fanSelfHold == SET)
			{
				fanSelfHold = RESET;
				systemState.fan = 0;
				Fun_Relay1_OFF();
			}
			/*湿度低于阈值加湿器开启*/
			if ((sensorData.humi < Sensorthreshold.humiValue) && humidifierSelfHold == RESET)
			{
				humidifierSelfHold = SET;
				systemState.humidifier = 1;
				Relay2_ON();
			}
			else if ((sensorData.humi > Sensorthreshold.humiValue) && humidifierSelfHold == SET)
			{
				humidifierSelfHold = RESET;
				systemState.humidifier = 0;
				Relay2_OFF();
			}
			
			// 合并后的报警逻辑：烟雾 或 CO 超标 → 蜂鸣器+风扇启动
			if (((sensorData.smoke > Sensorthreshold.smokeValue) || (sensorData.co > Sensorthreshold.coValue)) && BuzzerSelfHold == RESET)
			{
				BuzzerSelfHold = SET;   // 自锁
				fanSelfHold = SET;
				systemState.Buzzer = 1;
				systemState.fan = 1;
				
				Fun_Relay1_ON();
				Buzzer_ON(); 
			}
			else if ((sensorData.smoke < Sensorthreshold.smokeValue) && (sensorData.co < Sensorthreshold.coValue) && BuzzerSelfHold == SET)
			{
				BuzzerSelfHold = RESET; // 解锁
				fanSelfHold = RESET;
				systemState.Buzzer = 0;
				systemState.fan = 0;
				
				Fun_Relay1_OFF();   
				Buzzer_OFF();    
			}
			
			if (sensorData.lux < Sensorthreshold.luxValue )
			{
				Led_ON();
				
				systemState.led = 1;
				
				if (Auto_Motor_Trig == 0)
				{
					systemState.motorReversalFlag = 1;  // 反转开窗帘
					systemState.motorstate = 1;
					Auto_Motor_Trig = 1;  
				}
			}
			else
			{
				Led_OFF();	
				
				systemState.led = 0;
				
				if (Auto_Motor_Trig == 1)
				{
				systemState.motorAnterogradeFlag = 1;  // 电机正转关窗帘
				systemState.motorstate  = 0;
				Auto_Motor_Trig = 0;
				}
			}
		}	
		
		/*手动模式下控制*/		
		if(systemState.mode==1)
		{
			if(LED_KEY&&LED_flag==0)
			{
				Led_ON();
				LED_flag=1;
				systemState.led = 1;
			}
			else if(LED_KEY==0&&LED_flag==1)
			{
				Led_OFF();
				LED_flag=0;
				systemState.led = 0;
			}
				
			if(FAN_KEY&&Fan_flag==0)
			{	
				Fun_Relay1_ON();
				Fan_flag=1;
				systemState.fan = 1;
			}
			else if(FAN_KEY==0&&Fan_flag==1)
			{
				Fun_Relay1_OFF();
				Fan_flag=0;
				systemState.fan = 0;
			}
			if(Humi_KEY&&Humi_flag==0)
			{
				Relay2_ON();
				Humi_flag=1;
				systemState.humidifier = 1;
			}
			else if(Humi_KEY==0&&Humi_flag==1)
			{
				Relay2_OFF();
				Humi_flag=0;
				systemState.humidifier = 0;
			}
			if(Buzzer_KEY&&beep_flag==0)
			{
				Buzzer_ON();
				beep_flag=1;
			}
			else if(Buzzer_KEY==0&&beep_flag==1)
			{
				Buzzer_OFF();
				beep_flag=0;
			}
			/* 按键控制步进电机的运行 */

			if(Motor_KEY && motor_flag == 0)//按下+关闭标志
			{
				systemState.motorReversalFlag = 1;
				systemState.motorstate = 1;		//打开标志且上传到云端
				motor_flag = 1;
			}
			else if (Motor_KEY==0 && motor_flag == 1)
			{
				systemState.motorAnterogradeFlag = 1;	
				systemState.motorstate = 0;
				motor_flag = 0;
			}
			Asrpro();		//仅在手动模式下运行	
		}
		MotorOperation();	//步进电机控制
}
/**
  * @brief  获取语音模块数据
  * @param  无
  * @retval 无
  */
void Asrpro()
{
	if(Usart2_RxFlag == 1)
	{
		Usart2_RxFlag=0;
		switch (Usart2_RxPacket[0])
		{
			case 0x01:
					Fun_Relay1_ON();	//风扇开启
					UsartPrintf("风扇已开启");
					FAN_KEY=1;
				break;
			case 0x02:
					Fun_Relay1_OFF();	//风扇关闭
					UsartPrintf("风扇已关闭");
					FAN_KEY=0;
				break;
			case 0x03:
					Relay2_ON();	//加湿器开启
					UsartPrintf("加湿器已开启");
					Humi_KEY=1;
				break;
			case 0x04:
					Relay2_OFF();	//加湿器关闭
					UsartPrintf("加湿器已关闭");
					Humi_KEY=0;
				break;
			case 0x05:
					Led_ON();
					UsartPrintf("灯已开启");
					LED_KEY=1;				
				break;
			case 0x06:
					Led_OFF();
					UsartPrintf("灯已关闭");
					LED_KEY=0;
				break;
			case 0x07:
				Motor_KEY = 1;
				UsartPrintf("窗帘已开启");
				break;
			case 0x08:
				Motor_KEY = 0;
				UsartPrintf("窗帘已关闭");
				break;
			default: break;
		}
	}
}




