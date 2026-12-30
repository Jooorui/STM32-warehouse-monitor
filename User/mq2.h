#ifndef _MQ2_H_
#define _MQ2_H_
#include "stm32f1xx.h"
extern ADC_HandleTypeDef adc1;;
extern uint32_t get_mq2(void);
extern void mx_mq2_init(void);
#endif
