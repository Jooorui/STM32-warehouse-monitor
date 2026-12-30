#include "wwdg.h"
WWDG_HandleTypeDef hwwdg;

void wwdg_init(void)
{
	//使能WWDG的时钟
	__HAL_RCC_WWDG_CLK_ENABLE();
	//初始化wwdg的句柄
	hwwdg.Instance = WWDG;
	hwwdg.Init.Counter = 0x7fu;
	hwwdg.Init.Window = 0x5fu;
	hwwdg.Init.Prescaler = WWDG_PRESCALER_8;
	hwwdg.Init.EWIMode = WWDG_EWI_DISABLE;
	
	HAL_WWDG_Init(&hwwdg);
	return;
}