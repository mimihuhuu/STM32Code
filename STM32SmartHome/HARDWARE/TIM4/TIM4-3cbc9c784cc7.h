#ifndef __TIM4_H
#define __TIM4_H

#include "sys.h"

extern uint8_t sensor_readflag;
extern u32 detection_time;

void TIM4_Int_Init(u16 arr,u16 psc);


#endif
