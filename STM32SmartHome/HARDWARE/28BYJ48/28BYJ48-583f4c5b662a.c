#include "28BYJ48.h"
#include "delay.h"
#include "function.h"
//////////////////////////////////////////////////////////////////////////////////	 
//   说明:(以C8T6为例)
//   步进电机驱动代码
//	 IO口:PA0,1,2,3
//
////////////////////////////////////////////////////////////////////////////////// 	   

void ULN2003_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(ULN2003_GPIO_IN_CLK, ENABLE);

	GPIO_InitStructure.GPIO_Pin = ULN2003_IN1_PIN|ULN2003_IN2_PIN|ULN2003_IN3_PIN|ULN2003_IN4_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(ULN2003_GPIO_IN1_PORT, &GPIO_InitStructure);

	GPIO_ResetBits(ULN2003_GPIO_IN1_PORT,ULN2003_IN1_PIN|ULN2003_IN2_PIN|ULN2003_IN3_PIN|ULN2003_IN4_PIN);
}

void ULN2003_Motor_F(uint8_t speed)
{
	IN1 = 1; IN2 = 0; IN3 = 0; IN4 = 0;
	delay_ms(speed);

	IN1 = 1; IN2 = 1; IN3 = 0; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 1; IN3 = 0; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 1; IN3 = 1; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 0; IN3 = 1; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 0; IN3 = 1; IN4 = 1;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 0; IN3 = 0; IN4 = 1;
	delay_ms(speed);
	
	IN1 = 1; IN2 = 0; IN3 = 0; IN4 = 1;
	delay_ms(speed);
}

void ULN2003_Motor_R(uint8_t speed)
{
	IN1 = 1; IN2 = 0; IN3 = 0; IN4 = 1;
	delay_ms(speed);

	IN1 = 0; IN2 = 0; IN3 = 0; IN4 = 1;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 0; IN3 = 1; IN4 = 1;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 0; IN3 = 1; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 1; IN3 = 1; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 0; IN2 = 1; IN3 = 0; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 1; IN2 = 1; IN3 = 0; IN4 = 0;
	delay_ms(speed);
	
	IN1 = 1; IN2 = 0; IN3 = 0; IN4 = 0;
	delay_ms(speed);
}

void Motor_Angle_Control(uint8_t dir,u32 angle,uint8_t speed)
{
	uint16_t i=0,Beats;
	Beats=(angle*510)/360;
	for(i=0;i<Beats;i++)
	{
		if(dir==0)
			ULN2003_Motor_F(speed);
		else
			ULN2003_Motor_R(speed);
	}
}

void Motor_OneCycle(uint8_t dir,uint8_t speed)
{
	uint8_t i,j;
	for(i=0;i<64;i++)
	{
		for(j=0;j<8;j++)
		{
			if(dir==0)
				ULN2003_Motor_F(speed);
			else
				ULN2003_Motor_R(speed);
		}
	}
}

void Motor_Rhythm(uint8_t step,uint8_t speed)
{
	switch(step)
	{
		case 1:IN1 = 1; IN2 = 0; IN3 = 0; IN4 = 0;break;
		case 2:IN1 = 1; IN2 = 1; IN3 = 0; IN4 = 0;break;
		case 3:IN1 = 0; IN2 = 1; IN3 = 0; IN4 = 0;break;
		case 4:IN1 = 0; IN2 = 1; IN3 = 1; IN4 = 0;break;
		case 5:IN1 = 0; IN2 = 0; IN3 = 1; IN4 = 0;break;
		case 6:IN1 = 0; IN2 = 0; IN3 = 1; IN4 = 1;break;
		case 7:IN1 = 0; IN2 = 0; IN3 = 0; IN4 = 1;break;
		case 8:IN1 = 1; IN2 = 0; IN3 = 0; IN4 = 1;break;
		default :break;
	}
	delay_ms(speed);
}

void Motor_F(void) //正转
{
	uint8_t i=1;
	for(i=1;i<9;i++)
	{
		Motor_Rhythm(i,2);
	}
}

void Motor_R(void) //反转
{
	uint8_t i=8;
	for(i=8;i>0;i--)
	{
		Motor_Rhythm(i,2);
	}
}

void Motor_Stop(void)//停止
{
	IN1 = 0; IN2 = 0; IN3 = 0; IN4 = 0;
}

void MotorOperation(void)
{
	if (systemState.motorAnterogradeFlag) //正转
	{
		systemState.motorLocation = motorLocation_ON;
		Motor_Angle_Control(0, 180, 2);
		systemState.motorAnterogradeFlag = 0;
		Motor_Stop();
	}
	if (systemState.motorReversalFlag)  //反转
	{
		systemState.motorLocation = motorLocation_OFF;
		Motor_Angle_Control(1, 180, 2);
		systemState.motorReversalFlag = 0;	
		Motor_Stop();
	}
}



