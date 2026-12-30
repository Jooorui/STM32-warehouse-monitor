#ifndef _ADC_H_
#define _ADC_H_
#include "stm32f1xx.h"
extern ADC_HandleTypeDef hadc3;
extern void mx_adc3_init(void);
extern int get_adc_temp(void);
extern int get_adc_light(void);
#endif
