#include "tim3_sg90.h"
TIM_HandleTypeDef htim3_sg90={0};
void tim3_sg90_init(void)
{
	//初始化定时器
	htim3_sg90.Instance = TIM3;
	htim3_sg90.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim3_sg90.Init.Period = 2000 - 1;
	htim3_sg90.Init.Prescaler = 720 - 1;
	HAL_TIM_PWM_Init(&htim3_sg90);
	
	//初始化PWM通道
	TIM_OC_InitTypeDef sConfig = {0};
	sConfig.OCMode = TIM_OCMODE_PWM1;
	sConfig.OCPolarity = TIM_OCPOLARITY_HIGH;
	sConfig.Pulse = 150;
	HAL_TIM_PWM_ConfigChannel(&htim3_sg90,&sConfig,TIM_CHANNEL_3);
	
	sg90_start();
}

void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		//使能时钟
		__HAL_RCC_GPIOB_CLK_ENABLE();
		__HAL_RCC_TIM3_CLK_ENABLE();
		__HAL_RCC_AFIO_CLK_ENABLE();
		
		//初始化GPIO
		GPIO_InitTypeDef GPIO_Init = {0};
		GPIO_Init.Mode = GPIO_MODE_AF_PP;
		GPIO_Init.Pin = GPIO_PIN_0;
		GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
		GPIO_Init.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOB,&GPIO_Init);
		
	}
}

void sg90_start(void)
{
	__HAL_TIM_SET_COMPARE(&htim3_sg90,TIM_CHANNEL_3,150);
	HAL_TIM_PWM_Start(&htim3_sg90,TIM_CHANNEL_3);
}

void sg90_stop(void)
{
	HAL_TIM_PWM_Stop(&htim3_sg90,TIM_CHANNEL_3);
}

void sg90_change(bool right,uint32_t speed)
{
	if(right)
	{
		uint32_t end_speed = 150 - speed;
		__HAL_TIM_SET_COMPARE(&htim3_sg90,TIM_CHANNEL_3,end_speed);
	}
	else
	{
		uint32_t end_speed = 150 + speed;
		__HAL_TIM_SET_COMPARE(&htim3_sg90,TIM_CHANNEL_3,end_speed);
	}
}