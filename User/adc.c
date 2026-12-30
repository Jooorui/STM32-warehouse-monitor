#include "adc.h"
#include "stdio.h"
ADC_HandleTypeDef hadc3;

void mx_adc3_init(void)
{
	ADC_ChannelConfTypeDef sConfig = {0};
	//初始化句柄
	hadc3.Instance = ADC3;
	hadc3.Init.ContinuousConvMode = DISABLE;
	hadc3.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	hadc3.Init.DiscontinuousConvMode = DISABLE;
	hadc3.Init.ScanConvMode = ADC_SCAN_DISABLE;
	hadc3.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	hadc3.Init.NbrOfConversion = 1;
	HAL_ADC_Init(&hadc3);
	
	//初始化通道
	sConfig.Channel = ADC_CHANNEL_4;
	sConfig.Rank = ADC_REGULAR_RANK_1;
	sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
	HAL_ADC_ConfigChannel(&hadc3,&sConfig);
	
}

//void HAL_ADC_MspInit在mq2里配置


//获取光敏
int get_adc_light(void)
{	
	int light_data_percentage = 0;
	//初始化通道
	ADC_ChannelConfTypeDef sConfig = {0};
	sConfig.Channel = ADC_CHANNEL_6;
	sConfig.Rank = ADC_REGULAR_RANK_1;
	sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
	HAL_ADC_ConfigChannel(&hadc3,&sConfig);
	
	HAL_ADC_Start(&hadc3);
	if(HAL_ADC_PollForConversion(&hadc3,100) == HAL_OK)
	{
		uint32_t light_data = HAL_ADC_GetValue(&hadc3);
		//将adc值转换为0~100范围
		light_data_percentage = (int)((light_data*100)/4095);
		
		
	}
	//停止转换
	HAL_ADC_Stop(&hadc3);
	return light_data_percentage;
}
//获取热敏
int get_adc_temp(void)
{
	int temp_data_percentage = 0;
	//初始化通道
	ADC_ChannelConfTypeDef sConfig = {0};
	sConfig.Channel = ADC_CHANNEL_4;
	sConfig.Rank = ADC_REGULAR_RANK_1;
	sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
	HAL_ADC_ConfigChannel(&hadc3,&sConfig);
	
	HAL_ADC_Start(&hadc3);
	if(HAL_ADC_PollForConversion(&hadc3,100) == HAL_OK)
	{
		uint32_t temp_data = HAL_ADC_GetValue(&hadc3);
		//将adc值转换为0~100范围
		temp_data_percentage = (int)((temp_data*100)/4095);
		
		
	}
	//停止转换
	HAL_ADC_Stop(&hadc3);
	return temp_data_percentage;
}
