#ifndef __28BYJ48_H
#define __28BYJ48_H

#include "sys.h"

#define IN1 PBout(15)      // PB15
#define IN2 PBout(14)      // PB14
#define IN3 PBout(13)      // PB13
#define IN4 PBout(12)      // PB12

#define ULN2003_IN1_PIN  		      	GPIO_Pin_15
#define ULN2003_GPIO_IN1_PORT  		  GPIOB
#define ULN2003_GPIO_IN_CLK    		  RCC_APB2Periph_GPIOB 

#define ULN2003_IN2_PIN  			      GPIO_Pin_14
#define ULN2003_GPIO_IN2_PORT  		  GPIOB
#define ULN2003_GPIO_IN2_CLK    		RCC_APB2Periph_GPIOB 

#define ULN2003_IN3_PIN  			      GPIO_Pin_13
#define ULN2003_GPIO_IN3_PORT  		  GPIOB
#define ULN2003_GPIO_IN3_CLK    		RCC_APB2Periph_GPIOB 

#define ULN2003_IN4_PIN  		      	GPIO_Pin_12
#define ULN2003_GPIO_IN4_PORT  		  GPIOB
#define ULN2003_GPIO_IN4_CLK    		RCC_APB2Periph_GPIOB 


#define	motorLocation_OFF    0
#define	motorLocation_ON     1

void ULN2003_Init(void);
void ULN2003_Motor_F(uint8_t speed);
void ULN2003_Motor_R(uint8_t speed);
void Motor_Angle_Control(uint8_t dir,u32 angle,uint8_t speed);
void Motor_OneCycle(uint8_t dir,uint8_t speed);
void MotorOperation(void);

#endif
