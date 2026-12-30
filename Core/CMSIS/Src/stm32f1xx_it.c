/**
  ******************************************************************************
  * @file    Templates/Src/stm32f1xx.c
  * @author  MCD Application Team
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f1xx_it.h"
#include "uart.h"
#include "string.h"
#include "btimer.h"
/** @addtogroup STM32F1xx_HAL_Examples
  * @{
  */

/** @addtogroup Templates
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M3 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief   This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
  HAL_IncTick();
}

/******************************************************************************/
/*                 STM32F1xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f1xx.s).                                               */
/******************************************************************************/

//按键中断入口
void EXTI4_IRQHandler(void)
{
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_4);
}

void EXTI3_IRQHandler(void)
{
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_3);
}


//串口1中断服务函数入口(DMA必须在USART1_IRQHandler完成数据处理)
void USART1_IRQHandler(void)
{
	//判断空闲中断标志位是否触发
	if(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_IDLE) != RESET)
	{
		//清空标志位
		__HAL_UART_CLEAR_IDLEFLAG(&huart1);
		//暂时改变中断dma，防止处理数据时dma搬运数据
		HAL_UART_DMAStop(&huart1);
		//获取DMA搬运的字节数
		uart1_rec_len = RX_BUF_LEN - __HAL_DMA_GET_COUNTER(&hdma_uart1_rx);
		
		if(uart1_rec_len>0)
		{
			//将uart1_dma_buf拷贝到RxBuff1
			memcpy(RxBuff1,uart1_dma_buf,RX_BUF_LEN);
			//通知main串口数据准备好了
			uart1_rec_flag = 1;
			//清理数据
			uart1_rec_len = 0;
			memset(uart1_dma_buf,0,RX_BUF_LEN);	
		}
		//启动DMA接收
		HAL_UART_Receive_DMA(&huart1,uart1_dma_buf,RX_BUF_LEN-1);
		
	}
	
	HAL_UART_IRQHandler(&huart1);
}

//串口2中断服务函数入口
void USART2_IRQHandler(void)
{
	//判断空闲中断标志位是否触发
	if(__HAL_UART_GET_FLAG(&huart2,UART_FLAG_IDLE) != RESET)
	{
		//清空标志位
		__HAL_UART_CLEAR_IDLEFLAG(&huart2);
		//暂时改变中断dma，防止处理数据时dma搬运数据
		HAL_UART_DMAStop(&huart2);
		//清理QRE,否则HAL_UART_IRQHandler会中止接收
		if(__HAL_UART_GET_FLAG(&huart2,UART_FLAG_ORE) != RESET)
		{
			volatile uint32_t tmp;
			tmp = huart2.Instance->SR;
			tmp = huart2.Instance->DR;
			(void)tmp;
		}
		
		//获取DMA搬运的字节数
		uart2_rec_len = (RX_BUF_LEN-1) - __HAL_DMA_GET_COUNTER(&hdma_uart2_rx);
		
		if(uart2_rec_len>0)
		{
			//将uart2_dma_buf拷贝到RxBuff2
			memcpy(RxBuff2,uart2_dma_buf,uart2_rec_len);
			RxBuff2[uart2_rec_len] = '\0';
			//通知main串口数据准备好了
			uart2_rec_flag = 1;
			//清理数据
			uart2_rec_len = 0;
			memset(uart2_dma_buf,0,RX_BUF_LEN);	
		}
		//启动DMA接收
		HAL_UART_Receive_DMA(&huart2,uart2_dma_buf,RX_BUF_LEN-1);
		
	}
	
	HAL_UART_IRQHandler(&huart2);
}

//基本定时器6的中断服务函数
void TIM6_IRQHandler(void)
{
	//HAL_TIM_IRQHandler(&htim6);
}

//定时器7
void TIM7_IRQHandler(void)
{
	if(TIM7->SR & TIM_SR_UIF)
	{
		TIM7->SR = ~TIM_SR_UIF;
		HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_5);
		HAL_GPIO_TogglePin(GPIOE,GPIO_PIN_5);
		HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_8);
	}
	
}

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/


/**
  * @}
  */ 

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
