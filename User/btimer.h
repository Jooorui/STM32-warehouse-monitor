#ifndef _BTIMER_H_
#define _BTIMER_H_
#include "stm32f1xx.h"
extern TIM_HandleTypeDef htim6;
extern void base_tim6_init(uint32_t Prescaler,uint32_t Period);

#endif