#ifndef __IM1281B_H
#define __IM1281B_H

#include "stm32f4xx_hal.h"

// IM1281B模块地址定义
#define Read_ID2 0x01  // 对应串口 2 的 IM1281B 模块地址
#define Read_ID3 0x01  // 对应串口 3 的 IM1281B 模块地址

// 函数声明
unsigned int calccrc(unsigned char crcbuf,unsigned int crc);
unsigned int chkcrc(unsigned char *buf,unsigned char len);

void IM1281B_read_data2(void);
void IM1281B_read_data3(void);

void IM1281B_Analysis_data2(void);
void IM1281B_Analysis_data3(void);

void IM1281B_Init(void);  // 初始化函数（包含定时器初始化）

// 外部变量声明
extern unsigned char Tx2_Buffer[8];
extern unsigned char Rx2_Buffer[40];
extern unsigned char Tx3_Buffer[8];
extern unsigned char Rx3_Buffer[40];

extern unsigned char receive_finished2, reveive_number2, read_enable2;
extern unsigned char receive_finished3, reveive_number3, read_enable3;

extern unsigned long Voltage_data2, Current_data2, Power_data2, Energy_data2, Pf_data2, CO2_data2;
extern unsigned long Voltage_data3, Current_data3, Power_data3, Energy_data3, Pf_data3, CO2_data3;

#endif
