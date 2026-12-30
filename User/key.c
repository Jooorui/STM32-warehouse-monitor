#include "key.h"

// 中断里会改、主循环里要读，必须加 volatile
volatile uint32_t key0_flag = 0;
volatile uint32_t key1_flag = 0;

// 消抖用的时间戳
static uint32_t key0_tick = 0;
static uint32_t key1_tick = 0;

void key0_init(void)
{
	//开始时钟
	__HAL_RCC_GPIOE_CLK_ENABLE();
	//初始化GPIO
	GPIO_InitTypeDef GPIO_Init = {0};
	GPIO_Init.Pin = GPIO_PIN_4;
	GPIO_Init.Mode = GPIO_MODE_IT_FALLING;//只检测下降沿（按下那一刻）
	GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
	GPIO_Init.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOE,&GPIO_Init);

	//设置优先级
	HAL_NVIC_SetPriority(EXTI4_IRQn,5u,0u);

	//使能中断
	HAL_NVIC_EnableIRQ(EXTI4_IRQn);
}

void key1_init(void)
{
	//开始时钟
	__HAL_RCC_GPIOE_CLK_ENABLE();
	//初始化GPIO
	GPIO_InitTypeDef GPIO_Init = {0};
	GPIO_Init.Pin = GPIO_PIN_3;
	GPIO_Init.Mode = GPIO_MODE_IT_RISING_FALLING;//只检测下降和上升沿
	GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
	GPIO_Init.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOE,&GPIO_Init);

	//设置优先级
	HAL_NVIC_SetPriority(EXTI3_IRQn,3u,0u);

	//使能中断
	HAL_NVIC_EnableIRQ(EXTI3_IRQn);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	uint32_t now = HAL_GetTick();

	if(GPIO_Pin == GPIO_PIN_4)			//KEY0
	{
		if(now - key0_tick > 20u)		//20ms内重复触发视为抖动
		{
			key0_tick = now;
			key0_flag = !key0_flag;
		}
	}
	else if(GPIO_Pin == GPIO_PIN_3)		//KEY1
	{
		if(now - key1_tick > 20u)
		{
			key1_tick = now;
			key1_flag = !key1_flag;
		}
	}
}
