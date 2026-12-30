#include "mq2.h"

ADC_HandleTypeDef adc1;

void mx_mq2_init(void)
{
	//初始化句柄
	adc1.Instance = ADC1;
	adc1.Init.ScanConvMode = ADC_SCAN_DISABLE;	//禁止扫描模式
	adc1.Init.ContinuousConvMode = DISABLE;	//禁止连续扫描
	adc1.Init.DiscontinuousConvMode = DISABLE;	//禁止非连续扫描
	adc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;	//通过软件开启
	adc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;	//右对齐
	adc1.Init.NbrOfConversion = 1;	//转换数量为1
	HAL_ADC_Init(&adc1);
	
	//配置常规通道
	ADC_ChannelConfTypeDef sConfig = {0};
	sConfig.Channel = ADC_CHANNEL_6;
	sConfig.Rank = ADC_REGULAR_RANK_1;	//设置通道排名为1
	sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5; //设置采样时间
	HAL_ADC_ConfigChannel(&adc1,&sConfig);
}

void HAL_ADC_MspInit(ADC_HandleTypeDef *adc)
{
	if(adc->Instance == ADC1)
	{
		//使能时钟
		__HAL_RCC_ADC1_CLK_ENABLE();
		__HAL_RCC_GPIOA_CLK_ENABLE();
		
		//配置GPIO
		GPIO_InitTypeDef GPIO_Init;
		GPIO_Init.Mode = GPIO_MODE_ANALOG;
		GPIO_Init.Pin = GPIO_PIN_6;
		HAL_GPIO_Init(GPIOA,&GPIO_Init);
	}
	else if(adc->Instance == ADC3)
	{
		//使能时钟
		__HAL_RCC_ADC3_CLK_ENABLE();
		__HAL_RCC_GPIOF_CLK_ENABLE();
		
		//配置引脚GPIO
		GPIO_InitTypeDef GPIO_Init;
		GPIO_Init.Mode = GPIO_MODE_ANALOG;
		GPIO_Init.Pin = GPIO_PIN_6|GPIO_PIN_8;
		HAL_GPIO_Init(GPIOF,&GPIO_Init);
	}
}

uint32_t get_mq2(void)
{

	uint32_t ADC_data = 0;
	HAL_ADC_Start(&adc1);	//开启ADC转换
	//等待ADC转换结果
	/*轮询ADC转换结果，等待最多100ms*/
	if(HAL_ADC_PollForConversion(&adc1,100) == HAL_OK)
	{
		ADC_data = HAL_ADC_GetValue(&adc1);
	}
	
	//停止转换
	HAL_ADC_Stop(&adc1);
	
	return ADC_data;
}