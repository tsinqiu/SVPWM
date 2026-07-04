#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>
#include "main.h"
#include "usart.h"

extern uint8_t Serial_TxPacket[];
extern uint8_t Serial_RxPacket[];

// 由于HAL库的usart.c已经完成初始化，这里只保留发送函数声明
void Serial2_SendByte(uint8_t Byte);
void Serial3_SendByte(uint8_t Byte);
void Serial_StartReceive(void);  // 启动串口接收

uint8_t Serial_GetRxFlag(void);

#endif
