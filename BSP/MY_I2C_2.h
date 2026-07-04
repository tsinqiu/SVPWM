#ifndef __MY_I2C_2_H 
#define __MY_I2C_2_H

// 包含HAL库的通用头文件
#include "stm32f4xx_hal.h"

/**
 * @brief I2C_2 软件模拟驱动函数声明
 */

// 初始化I2C_2的GPIO引脚
void MyI2C_2_Init(void);

// 发送I2C_2起始信号
void MyI2C_2_Start(void);

// 发送I2C_2停止信号
void MyI2C_2_Stop(void);

// 通过I2C_2发送一个字节
void MyI2C_2_SendByte(uint8_t Byte);

// 从I2C_2接收一个字节
uint8_t MyI2C_2_ReceiveByte(void);

// 通过I2C_2发送应答位 (ACK/NACK)
void MyI2C_2_SendAck(uint8_t AckBit);

// 从I2C_2接收应答位
uint8_t MyI2C_2_ReceiveAck(void);

#endif

