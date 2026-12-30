#include "iwdg.h"

IWDG_HandleTypeDef hiwdg;

void iwdg_init(uint32_t prescaler,uint32_t Reload)
{
	hiwdg.Instance = IWDG;
	hiwdg.Init.Prescaler = prescaler;
	hiwdg.Init.Reload = Reload;
	
	HAL_IWDG_Init(&hiwdg);
	return;
}