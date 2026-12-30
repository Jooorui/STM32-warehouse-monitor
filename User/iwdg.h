#ifndef _IWDG_H_
#define _IWDG_H_
#include "stm32f1xx.h"
extern IWDG_HandleTypeDef hiwdg;
extern void iwdg_init(uint32_t prescaler,uint32_t Reload);

#endif
