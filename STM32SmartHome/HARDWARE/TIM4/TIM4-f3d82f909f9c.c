#include "TIM4.h"
#include "function.h"


static uint8_t smokeBuzzerSelfHold;		//烟雾浓度蜂鸣器自锁标志位
static uint8_t stepperMotorSelfHold;	//步进电机自锁标志位
uint32_t sensor_readtime=0;
uint8_t sensor_readflag=0;
//通用定时器4中断初始化
//这里时钟选择为APB1的2倍，而APB1为36M
//arr：自动重装值。
//psc：时钟预分频数
//这里使用的是定时器4
void TIM4_Int_Init(u16 arr,u16 psc)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE); //时钟使能
	
	TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位

	TIM_ClearFlag(TIM4,TIM_FLAG_Update); 	//清除计数器中断标志位
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE ); //使能指定的TIM3中断,允许更新中断

	//中断优先级NVIC设置
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;  //TIM4中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  //先占优先级1级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器

	TIM_Cmd(TIM4, ENABLE);  //使能TIM4					 
}


u16 ledtime=0;
//定时器4中断服务程序
void TIM4_IRQHandler(void)   //TIM4中断
{
	if (TIM_GetITStatus(TIM4,TIM_IT_Update) != RESET)  //检查TIM4更新中断发生与否
	{
		TIM_ClearITPendingBit(TIM4,TIM_IT_Update);  //清除TIM4更新中断标志
		/*************传感器读取和预热*************/
		{
			ledtime++;
			sensor_readtime++;
			if(sensor_readtime==500)//传感器读取时间
			{
				sensor_readflag=1;
				sensor_readtime=0;
			}
			if(times_mq2<3100)//预热31s
			{
				times_mq2++;
				times_mq7++;
			}
			else
			{
				times_mq7=3100;	//防止自增，赋固定值
				times_mq2=3100;
			}
			if(ledtime==1000)
			{
				ledtime =0;
				LED0=~LED0;	//PC13闪烁
			}
		}
		
		Key_scan();	//按键扫描函数
		
		/*自动模式下自动控制*/
		if (systemState.mode==0)
		{
			/*温度大于阈值开启风扇*/
			if (sensorData.temp > Sensorthreshold.tempValue)
			{
				Fun_Relay1_ON();
				FAN_KEY=1;
			}
			else
			{
				Fun_Relay1_OFF();
				FAN_KEY=0;
			}
			/*湿度低于阈值加湿器开启*/
			if (sensorData.humi < Sensorthreshold.humiValue)
			{
				Relay2_ON();	//加湿器开启
				Humi_KEY=1;
//				currentDataPoint.valuehumi_relay = SET;//给云端发送已开启
			}
			else
			{
				Relay2_OFF();	//加湿器关闭
				Humi_KEY=0;
//				currentDataPoint.valuehumi_relay = RESET;
			}
			/*烟雾浓度超出阈值蜂鸣器报警*/
			if ((sensorData.smoke > Sensorthreshold.smokeValue) && smokeBuzzerSelfHold == RESET)
			{
				smokeBuzzerSelfHold = SET;
//				currentDataPoint.valueBuzzer = SET;
				Buzzer_ON();
			}
			else if ((sensorData.smoke < Sensorthreshold.smokeValue) && smokeBuzzerSelfHold == SET)
			{
				smokeBuzzerSelfHold = RESET;
//				currentDataPoint.valueBuzzer = RESET;
				Buzzer_OFF();
			}
						/*烟雾浓度超出阈值蜂鸣器报警*/
			if ((sensorData.co > Sensorthreshold.coValue) && smokeBuzzerSelfHold == RESET)
			{
				smokeBuzzerSelfHold = SET;
//				currentDataPoint.valueBuzzer = SET;
				Buzzer_ON();
			}
			else if ((sensorData.co > Sensorthreshold.coValue) && smokeBuzzerSelfHold == SET)
			{
				smokeBuzzerSelfHold = RESET;
//				currentDataPoint.valueBuzzer = RESET;
				Buzzer_OFF();
			}
			/*光照强度小于阈值开启窗帘*/
			if ((sensorData.lux < Sensorthreshold.luxValue ) && stepperMotorSelfHold == RESET)
			{
				stepperMotorSelfHold = SET;
				systemState.motorLocation = motorLocation_ON;
				systemState.motorAnterogradeFlag = 1;
				Motor_KEY=1;
//				currentDataPoint.valuemotor = systemState.motorLocation;
				
			}
			else if ((sensorData.lux > Sensorthreshold.luxValue ) && stepperMotorSelfHold == SET)
			{
				stepperMotorSelfHold = RESET;
				systemState.motorLocation = motorLocation_OFF;
				systemState.motorReversalFlag = 1;
				Motor_KEY=0;
//				currentDataPoint.valuemotor = systemState.motorLocation;				

			}
		}	
	}
}












