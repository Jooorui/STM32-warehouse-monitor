#ifndef _DHT11_H_
#define _DHT11_H_
#include "stm32f1xx.h"
extern uint8_t DHT11_init(void);
extern uint8_t DHT11_read_data(uint16_t *humx10,uint16_t *tempx10);

#endif
