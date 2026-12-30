#ifndef _UART_H_
#define _UART_H_
#include "stm32f1xx.h"
#define RX_BUF_LEN 64
//------------------串口1-------------------
extern void uart1_init(uint32_t BaudRate);
extern UART_HandleTypeDef huart1;
extern uint8_t RxBuff1[RX_BUF_LEN];
extern uint8_t uart1_rec_flag;
extern uint8_t uart1_rec_len;
extern DMA_HandleTypeDef hdma_uart1_rx;
extern uint8_t uart1_dma_buf[RX_BUF_LEN];
//------------------串口2-------------------
extern void uart2_init(uint32_t BaudRate);
extern UART_HandleTypeDef huart2;
extern uint8_t RxBuff2[RX_BUF_LEN];
extern uint8_t uart2_rec_flag;
extern uint8_t uart2_rec_len;
extern DMA_HandleTypeDef hdma_uart2_rx;
extern uint8_t uart2_dma_buf[RX_BUF_LEN];
#endif
