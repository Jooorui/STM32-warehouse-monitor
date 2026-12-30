#ifndef _KEY_H_
#define _KEY_H_
#include "stm32f1xx.h"

extern void key0_init(void);
extern void key1_init(void);
extern volatile uint32_t key0_flag;
extern volatile uint32_t key1_flag;
#endif
