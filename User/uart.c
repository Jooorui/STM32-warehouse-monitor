#include "uart.h"
#include "stdio.h"
//串口1
UART_HandleTypeDef huart1;
uint8_t RxBuff1[RX_BUF_LEN];
uint8_t uart1_dma_buf[RX_BUF_LEN];//dma使用的buf
uint8_t uart1_rec_flag = 0;
uint8_t uart1_rec_len = 0;//dma搬运的长度
DMA_HandleTypeDef hdma_uart1_rx;//dma句柄

//串口2
UART_HandleTypeDef huart2;
uint8_t RxBuff2[RX_BUF_LEN];
uint8_t uart2_dma_buf[RX_BUF_LEN];//dma使用的buf
uint8_t uart2_rec_flag = 0;
uint8_t uart2_rec_len = 0;//dma搬运的长度
DMA_HandleTypeDef hdma_uart2_rx;//dma句柄

//串口1初始化
void uart1_init(uint32_t BaudRate)
{
	//初始化串口1
	huart1.Instance = USART1;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.BaudRate = BaudRate;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;
	HAL_UART_Init(&huart1);
	
	//开启空闲中断
	__HAL_UART_ENABLE_IT(&huart1,UART_IT_IDLE);
	//启动中断以dma的形式接收串口数据
	HAL_UART_Receive_DMA(&huart1,uart1_dma_buf,RX_BUF_LEN-1);
}

//串口2初始化
void uart2_init(uint32_t BaudRate)
{
	//初始化串口2
	huart2.Instance = USART2;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.BaudRate = BaudRate;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	
	HAL_UART_Init(&huart2);
	
	//开启空闲中断
	__HAL_UART_ENABLE_IT(&huart2,UART_IT_IDLE);
	
	//启动中断以DMA的形式接收串口数据
	HAL_UART_Receive_DMA(&huart2,uart2_dma_buf,RX_BUF_LEN-1);
}

//串口初始化回调函数
void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
	//判断初始化哪个串口
	if(huart->Instance == USART1)//完成串口1的引脚、时钟、中断
	{
		//使能引脚和串口、DMA的时钟
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_USART1_CLK_ENABLE();
		__HAL_RCC_DMA1_CLK_ENABLE();
		
		//配置GPIO:PA9->TX
		GPIO_InitTypeDef GPIO_Init;
		GPIO_Init.Mode = GPIO_MODE_AF_PP;
		GPIO_Init.Pin = GPIO_PIN_9;
		GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
		GPIO_Init.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA,&GPIO_Init);
		
		//配置GPIO:PA10->RX
		GPIO_Init.Mode = GPIO_MODE_AF_INPUT;
		GPIO_Init.Pin = GPIO_PIN_10;
		HAL_GPIO_Init(GPIOA,&GPIO_Init);
		
		//配置DMA
		hdma_uart1_rx.Instance = DMA1_Channel5;
		hdma_uart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
		hdma_uart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
		hdma_uart1_rx.Init.MemInc = DMA_MINC_ENABLE;
		hdma_uart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
		hdma_uart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
		hdma_uart1_rx.Init.Mode = DMA_NORMAL;
		hdma_uart1_rx.Init.Priority = DMA_PRIORITY_MEDIUM;
		HAL_DMA_Init(&hdma_uart1_rx);
		
		//关联串口1和dma通道的句柄
		__HAL_LINKDMA(huart,hdmarx,hdma_uart1_rx);
		
		//设置中断优先级
		HAL_NVIC_SetPriority(USART1_IRQn,5,0);
		//使用串口中断
		HAL_NVIC_EnableIRQ(USART1_IRQn);
	}
	else if(huart->Instance == USART2)
	{
		//使能引脚和串口的时钟
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_USART2_CLK_ENABLE();
		
		//配置GPIO:PA2->TX
		GPIO_InitTypeDef GPIO_Init;
		GPIO_Init.Mode = GPIO_MODE_AF_PP;
		GPIO_Init.Pin = GPIO_PIN_2;
		GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
		GPIO_Init.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA,&GPIO_Init);
		
		//配置GPIO:PA3->RX
		GPIO_Init.Mode = GPIO_MODE_AF_INPUT;
		GPIO_Init.Pin = GPIO_PIN_3;
		HAL_GPIO_Init(GPIOA,&GPIO_Init);
		
		//配置DMA
		hdma_uart2_rx.Instance = DMA1_Channel6;
		hdma_uart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
		hdma_uart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
		hdma_uart2_rx.Init.MemInc = DMA_MINC_ENABLE;
		hdma_uart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
		hdma_uart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
		hdma_uart2_rx.Init.Mode = DMA_NORMAL;
		hdma_uart2_rx.Init.Priority = DMA_PRIORITY_MEDIUM;
		HAL_DMA_Init(&hdma_uart2_rx);
		
		//关联串口1和dma通道的句柄
		__HAL_LINKDMA(huart,hdmarx,hdma_uart2_rx);
		
		//设置中断优先级
		HAL_NVIC_SetPriority(USART2_IRQn,5,0);
		//使用串口中断
		HAL_NVIC_EnableIRQ(USART2_IRQn);
	}
}

int fputc(int ch, FILE *f)
{
    //重定向动作
    HAL_UART_Transmit(&huart1,(uint8_t *)&ch,1,HAL_MAX_DELAY);
    return ch;
}

//中断回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

}	


