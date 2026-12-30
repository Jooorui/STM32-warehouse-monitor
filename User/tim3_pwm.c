#include "tim3_pwm.h"

TIM_HandleTypeDef htim3;
void tim3_ch2_init(void)
{
	//tim3的pwm初始化
	//先初始化tim3定时器
	htim3.Instance = TIM3;
	htim3.Init.Prescaler = 72 - 1;
	htim3.Init.Period = 500 - 1;
	htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
	HAL_TIM_PWM_Init(&htim3);//回调MspInit
	
	//设置pwm通道
	TIM_OC_InitTypeDef sConfig = {0};	//初始化(必须)
	sConfig.OCMode = TIM_OCMODE_PWM1;	//通道模式
	sConfig.Pulse = 0; //初始化占空比为0
	sConfig.OCPolarity = TIM_OCPOLARITY_HIGH;	//设置有效电平
	sConfig.OCFastMode = TIM_OCFAST_DISABLE;
	HAL_TIM_PWM_ConfigChannel(&htim3,&sConfig,TIM_CHANNEL_2);
	
	//启动PWM
	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
}

void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		//时钟初始化
		__HAL_RCC_TIM3_CLK_ENABLE();
		__HAL_RCC_GPIOB_CLK_ENABLE();
		__HAL_RCC_AFIO_CLK_ENABLE();
		__HAL_AFIO_REMAP_TIM3_PARTIAL();	//将TIM3_CH2从PA7部分重映射到PB5
		
		//GPIO配置
		GPIO_InitTypeDef GPIO_Init={0};
		GPIO_Init.Mode = GPIO_MODE_AF_PP;
		GPIO_Init.Pin = GPIO_PIN_5;
		GPIO_Init.Pull = GPIO_NOPULL;
		GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOB,&GPIO_Init);
		
	}
}