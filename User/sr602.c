#include "sr602.h"

void sr602_init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	
	GPIO_InitTypeDef GPIO_Init = {0};
	GPIO_Init.Pin = GPIO_PIN_7;
	GPIO_Init.Mode = GPIO_MODE_INPUT;
	GPIO_Init.Pull = GPIO_PULLDOWN;
	GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOA,&GPIO_Init);

}

uint8_t sr602_read(void)
{
	if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7) != GPIO_PIN_SET)
		return 0;
	if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7) != GPIO_PIN_SET)
		return 0;
	if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7) != GPIO_PIN_SET)
		return 0;
	return 1;
}