#ifndef _MQ7_H
#define _MQ7_H

#include "stm32f10x.h"

extern uint32_t times_mq7;

void MQ7_PPM_Calibration(float RS);
float MQ7_GetPPM(void);


#endif



