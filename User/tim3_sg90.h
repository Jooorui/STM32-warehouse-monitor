#ifndef _TIM3_SG90_H_
#define _TIM3_SG90_H_
#include "stm32f1xx.h"
#include <stdbool.h>
extern TIM_HandleTypeDef htim3_sg90;
extern void tim3_sg90_init(void);
extern void sg90_start(void);
extern void sg90_stop(void);
extern void sg90_change(bool right,uint32_t speed);
#endif
