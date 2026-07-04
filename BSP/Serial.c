#include "stm32f4xx_hal.h"
#include <stdio.h>
#include <stdarg.h>
#include "Serial.h"
#include "IM1281B.h"
#include "usart.h"

uint8_t Serial_TxPacket[4];				//定义发送数据包数组，数据包格式：FF 01 02 03 04 FE
uint8_t Serial_RxPacket[4];				//定义接收数据包数组
uint8_t Serial_RxFlag;					//定义接收数据包标志位

// 串口接收缓冲区索引
static uint8_t uart2_rx_index = 0;
static uint8_t uart3_rx_index = 0;

// 定义接收数据变量
static uint8_t uart2_rx_data;
static uint8_t uart3_rx_data;

/**
  * 函    数：串口发送一个字节
  * 参    数：Byte 要发送的一个字节
  * 返 回 值：无
  */
void Serial2_SendByte(uint8_t Byte)
{
	HAL_UART_Transmit(&huart2, &Byte, 1, 100);  // 使用HAL库函数发送，超时100ms
}

void Serial3_SendByte(uint8_t Byte)
{
	HAL_UART_Transmit(&huart3, &Byte, 1, 100);  // 使用HAL库函数发送，超时100ms
}

/**
  * 函    数：HAL库UART接收完成回调函数
  * 说    明：在接收到一个字节后会调用此函数
  * 参    数：huart UART句柄
  * 返 回 值：无
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART2)
    {
        Rx2_Buffer[uart2_rx_index] = uart2_rx_data;
        uart2_rx_index++;
        
        if(uart2_rx_index == 37)
        {
            if((Rx2_Buffer[0] == 0x01) && (Rx2_Buffer[1] == 0x03))
            {
                receive_finished2 = 1;
                IM1281B_Analysis_data2();
            }
            uart2_rx_index = 0;
        }
        
        // 重新启动接收中断
        HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);
    }
    else if(huart->Instance == USART3)
    {
        Rx3_Buffer[uart3_rx_index] = uart3_rx_data;
        uart3_rx_index++;
        
        if(uart3_rx_index == 37)
        {
            if((Rx3_Buffer[0] == 0x01) && (Rx3_Buffer[1] == 0x03))
            {
                receive_finished3 = 1;
                IM1281B_Analysis_data3();
            }
            uart3_rx_index = 0;
        }
        
        // 重新启动接收中断
        HAL_UART_Receive_IT(&huart3, &uart3_rx_data, 1);
    }
}

/**
  * 函    数：启动串口接收
  * 参    数：无
  * 返 回 值：无
  * 说    明：需要在初始化时调用
  */
void Serial_StartReceive(void)
{
    // 启动UART2接收中断
    HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);
    
    // 启动UART3接收中断
    HAL_UART_Receive_IT(&huart3, &uart3_rx_data, 1);
}

/**
  * 函    数：获取接收标志位
  * 参    数：无
  * 返 回 值：接收标志位
  */
uint8_t Serial_GetRxFlag(void)
{
    if (Serial_RxFlag == 1)
    {
        Serial_RxFlag = 0;
        return 1;
    }
    return 0;
}

