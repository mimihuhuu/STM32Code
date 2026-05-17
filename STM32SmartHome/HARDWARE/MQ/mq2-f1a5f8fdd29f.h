#ifndef __MQ2_H
#define __MQ2_H
#include "stm32f10x.h"


extern uint32_t times_mq2;

void MQ2_PPM_Calibration(float RS);
float MQ2_GetPPM(void);
vu16 Get_ADCValue_MQ2(void);


#endif 


