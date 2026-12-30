#include "stm32f1xx.h"
#include <stdio.h>
#include "led.h"
#include "beep.h"
#include "key.h"
#include <stdlib.h>
#include <string.h>
#include "uart.h"
#include "wwdg.h"
#include "tim3_sg90.h"
#include "dht.h"
#include "delay.h"
#include "oled.h"
#include "i2c.h"
#include "mq2.h"
#include "adc.h"
#include "net.h"
#include "sr602.h"

void SystemClock_Config(void); 
void Error_Handler(void);     

// 错误处理：时钟配置失败时进入此函数，停止后续操作。
void Error_Handler(void) // 定义错误处理函数
{ 
    __disable_irq(); // 关闭可屏蔽中断，使程序停留在错误处理流程中。
    while (1) 
    { 
    } 
} 

void SystemClock_Config(void) // 定义系统时钟配置函数
{ 
    RCC_OscInitTypeDef RCC_OscInitStruct = {0}; 
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0}; 

    // 先配置外部高速晶振HSE和PLL，再切换系统时钟来源。
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE; 
    RCC_OscInitStruct.HSEState = RCC_HSE_ON; 
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1; 
    RCC_OscInitStruct.HSIState = RCC_HSI_ON; 
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON; 。
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE; 
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9; 
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) // 应用振荡器与PLL配置，并检查返回状态。
    { 
        Error_Handler();
    } 

    // 配置系统时钟及AHB、APB总线的分频关系。
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK 
                  |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2; 
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK; 
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1; 
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) // 应用时钟配置，将Flash访问延迟设为2个等待周期，并检查结果。
    {。
        Error_Handler();
    }
}

int main(void)
{
	
    HAL_Init();                  
    SystemClock_Config();        // 先确定时钟
	
	led0_init();
	led1_init();
	beep_init();
	key0_init();
	key1_init();
	tim3_sg90_init();
	sr602_init();
	
	uart1_init(115200);
	uart2_init(115200);
	
	MX_I2C1_Init();
	mx_mq2_init();
	mx_adc3_init();
	delay_init();
	OLED_Init();
	
	OLED_ShowCN(40,1,1);
	OLED_ShowCN(60,1,2);
	OLED_ShowCN(80,1,6);
	
	OLED_ShowCN(0,4,0);
	OLED_ShowCN(20,4,2);
	OLED_ShowCN(80,4,6);
	
	
	uint32_t tick_up = 0;
	
	while(1)
	{
		net_boot_task();
		net_heal_task();
		
		if(!g_net_ready)	//检测是否连接成功
			continue;
		
		net_poll();
				
		if(g_net_ready && g_net_upload && (HAL_GetTick() - tick_up >= NET_REPORT_PERIOD))
		{
			tick_up = HAL_GetTick();
			net_report_up();
		}
		//oled屏幕
		unsigned char buf_temp[64] = {0};
		unsigned char buf_hum[64] = {0};
		sprintf((char *)buf_hum,":%.1f%%",hum/10.0);
		sprintf((char *)buf_temp,":%.1f",temp/10.0);
		OLED_ShowStr(36,4,buf_temp,2);
		OLED_ShowStr(36,6,buf_hum,2);
			
		if(g_net_auto)
		{
			auto_mode_on();
			s_net_auto = 1;
			
		}
		else
		{
			if(s_net_auto == 1)
			{
				auto_mode_off();
				s_net_auto = 0;
			}
		}
		
		
	}
    return 0;
}
