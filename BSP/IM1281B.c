#include "stm32f4xx_hal.h"
#include "IM1281B.h"
#include "Serial.h"
#include "tim.h"
#include "usart.h"

// 发送和接收缓冲区
unsigned char Tx2_Buffer[8];	//对应串口2的IM1281B
unsigned char Rx2_Buffer[40];

unsigned char Tx3_Buffer[8];	//对应串口3的IM1281B
unsigned char Rx3_Buffer[40];

// 控制标志变量
unsigned char 	read_enable2 = 0,
				receive_finished2 = 0,
				reveive_number2 = 0,
				read_enable3 = 0,
				receive_finished3 = 0,
				reveive_number3 = 0;

// 数据存储变量
unsigned long Voltage_data2, Current_data2, Power_data2, Energy_data2, Pf_data2, CO2_data2;
unsigned long Voltage_data3, Current_data3, Power_data3, Energy_data3, Pf_data3, CO2_data3;

// 定时器句柄（如果需要使用独立的定时器）
extern TIM_HandleTypeDef htim4;

/**
  * 函    数：CRC计算函数
  * 参    数：crcbuf - 要计算的字节，crc - 当前CRC值
  * 返 回 值：计算后的CRC值
  */
unsigned int calccrc(unsigned char crcbuf, unsigned int crc)
{
    unsigned char i;
    unsigned char chk;
    crc = crc ^ crcbuf;
    for(i = 0; i < 8; i++)
    {
        chk = (unsigned char)(crc & 1);
        crc = crc >> 1;
        crc = crc & 0x7fff;
        if (chk == 1)
            crc = crc ^ 0xa001;	
        crc = crc & 0xffff;
    }
    return crc;
}

/**
  * 函    数：CRC校验函数
  * 参    数：buf - 数据缓冲区，len - 数据长度
  * 返 回 值：CRC校验值
  */
unsigned int chkcrc(unsigned char *buf, unsigned char len)
{
    unsigned char hi, lo;
    unsigned int i;
    unsigned int crc;
    crc = 0xFFFF;
    for(i = 0; i < len; i++)
    {
        crc = calccrc(*buf, crc);
        buf++;
    }
    hi = (unsigned char)(crc % 256);
    lo = (unsigned char)(crc / 256);
    crc = (((unsigned int)(hi)) << 8) | lo;
    return crc;
}

/**
  * 函    数：IM1281B模块2读取数据
  * 参    数：无
  * 返 回 值：无
  */
void IM1281B_read_data2(void)
{
    union crcdata
    {
        unsigned int word16;
        unsigned char byte[2];
    }crcnow;
    
    if(read_enable2 == 1) // 到时间抄读模块，抄读间隔 0.5 秒钟(或其他)
    {
        read_enable2 = 0;
        Tx2_Buffer[0] = Read_ID2; //模块的 ID 号，默认 ID 为 0x01
        Tx2_Buffer[1] = 0x03;
        Tx2_Buffer[2] = 0x00;
        Tx2_Buffer[3] = 0x48;
        Tx2_Buffer[4] = 0x00;
        Tx2_Buffer[5] = 0x08;
        crcnow.word16 = chkcrc(Tx2_Buffer, 6);
        Tx2_Buffer[6] = crcnow.byte[1]; //CRC 效验低字节在前
        Tx2_Buffer[7] = crcnow.byte[0];
        
        // 发送8个数据
        Serial2_SendByte(Tx2_Buffer[0]);
        Serial2_SendByte(Tx2_Buffer[1]);
        Serial2_SendByte(Tx2_Buffer[2]);
        Serial2_SendByte(Tx2_Buffer[3]);
        Serial2_SendByte(Tx2_Buffer[4]);
        Serial2_SendByte(Tx2_Buffer[5]);
        Serial2_SendByte(Tx2_Buffer[6]);
        Serial2_SendByte(Tx2_Buffer[7]);
    }
}

/**
  * 函    数：IM1281B模块3读取数据
  * 参    数：无
  * 返 回 值：无
  */
void IM1281B_read_data3(void)
{
    union crcdata
    {
        unsigned int word16;
        unsigned char byte[2];
    }crcnow;
    
    if(read_enable3 == 1) // 到时间抄读模块，抄读间隔 0.5 秒钟(或其他)
    {
        read_enable3 = 0;
        Tx3_Buffer[0] = Read_ID3; //模块的 ID 号，默认 ID 为 0x01
        Tx3_Buffer[1] = 0x03;
        Tx3_Buffer[2] = 0x00;
        Tx3_Buffer[3] = 0x48;
        Tx3_Buffer[4] = 0x00;
        Tx3_Buffer[5] = 0x08;
        crcnow.word16 = chkcrc(Tx3_Buffer, 6);
        Tx3_Buffer[6] = crcnow.byte[1]; //CRC 效验低字节在前
        Tx3_Buffer[7] = crcnow.byte[0];
        
        // 发送8个数据
        Serial3_SendByte(Tx3_Buffer[0]);
        Serial3_SendByte(Tx3_Buffer[1]);
        Serial3_SendByte(Tx3_Buffer[2]);
        Serial3_SendByte(Tx3_Buffer[3]);
        Serial3_SendByte(Tx3_Buffer[4]);
        Serial3_SendByte(Tx3_Buffer[5]);
        Serial3_SendByte(Tx3_Buffer[6]);
        Serial3_SendByte(Tx3_Buffer[7]);
    }
}

/**
  * 函    数：IM1281B模块2数据解析
  * 参    数：无
  * 返 回 值：无
  */
void IM1281B_Analysis_data2(void)
{
    if(receive_finished2 == 1) //接收完成
    {
        receive_finished2 = 0;
        if(Rx2_Buffer[0] == Read_ID2) //确认 ID 正确
        {
            // 解析电压数据
            Voltage_data2 = (((unsigned long)(Rx2_Buffer[3])) << 24) | 
                           (((unsigned long)(Rx2_Buffer[4])) << 16) | 
                           (((unsigned long)(Rx2_Buffer[5])) << 8) | 
                           Rx2_Buffer[6];
            
            // 解析电流数据
            Current_data2 = (((unsigned long)(Rx2_Buffer[7])) << 24) | 
                           (((unsigned long)(Rx2_Buffer[8])) << 16) | 
                           (((unsigned long)(Rx2_Buffer[9])) << 8) | 
                           Rx2_Buffer[10];
            
            // 解析功率数据
            Power_data2 = (((unsigned long)(Rx2_Buffer[11])) << 24) | 
                         (((unsigned long)(Rx2_Buffer[12])) << 16) | 
                         (((unsigned long)(Rx2_Buffer[13])) << 8) | 
                         Rx2_Buffer[14];
            
            // 解析电能数据
            Energy_data2 = (((unsigned long)(Rx2_Buffer[15])) << 24) | 
                          (((unsigned long)(Rx2_Buffer[16])) << 16) | 
                          (((unsigned long)(Rx2_Buffer[17])) << 8) | 
                          Rx2_Buffer[18];
            
            // 解析功率因数数据
            Pf_data2 = (((unsigned long)(Rx2_Buffer[19])) << 24) | 
                      (((unsigned long)(Rx2_Buffer[20])) << 16) | 
                      (((unsigned long)(Rx2_Buffer[21])) << 8) | 
                      Rx2_Buffer[22];
            
            // 解析CO2数据
            CO2_data2 = (((unsigned long)(Rx2_Buffer[23])) << 24) | 
                       (((unsigned long)(Rx2_Buffer[24])) << 16) | 
                       (((unsigned long)(Rx2_Buffer[25])) << 8) | 
                       Rx2_Buffer[26];
        }
    }
}

/**
  * 函    数：IM1281B模块3数据解析
  * 参    数：无
  * 返 回 值：无
  */
void IM1281B_Analysis_data3(void)
{
    if(receive_finished3 == 1) //接收完成
    {
        receive_finished3 = 0;
        if(Rx3_Buffer[0] == Read_ID3) //确认 ID 正确
        {
            // 解析电压数据
            Voltage_data3 = (((unsigned long)(Rx3_Buffer[3])) << 24) | 
                           (((unsigned long)(Rx3_Buffer[4])) << 16) | 
                           (((unsigned long)(Rx3_Buffer[5])) << 8) | 
                           Rx3_Buffer[6];
            
            // 解析电流数据
            Current_data3 = (((unsigned long)(Rx3_Buffer[7])) << 24) | 
                           (((unsigned long)(Rx3_Buffer[8])) << 16) | 
                           (((unsigned long)(Rx3_Buffer[9])) << 8) | 
                           Rx3_Buffer[10];
            
            // 解析功率数据
            Power_data3 = (((unsigned long)(Rx3_Buffer[11])) << 24) | 
                         (((unsigned long)(Rx3_Buffer[12])) << 16) | 
                         (((unsigned long)(Rx3_Buffer[13])) << 8) | 
                         Rx3_Buffer[14];
            
            // 解析电能数据
            Energy_data3 = (((unsigned long)(Rx3_Buffer[15])) << 24) | 
                          (((unsigned long)(Rx3_Buffer[16])) << 16) | 
                          (((unsigned long)(Rx3_Buffer[17])) << 8) | 
                          Rx3_Buffer[18];
            
            // 解析功率因数数据
            Pf_data3 = (((unsigned long)(Rx3_Buffer[19])) << 24) | 
                      (((unsigned long)(Rx3_Buffer[20])) << 16) | 
                      (((unsigned long)(Rx3_Buffer[21])) << 8) | 
                      Rx3_Buffer[22];
            
            // 解析CO2数据
            CO2_data3 = (((unsigned long)(Rx3_Buffer[23])) << 24) | 
                       (((unsigned long)(Rx3_Buffer[24])) << 16) | 
                       (((unsigned long)(Rx3_Buffer[25])) << 8) | 
                       Rx3_Buffer[26];
        }
    }
}

/**
  * 函    数：IM1281B初始化（包含启动串口接收）
  * 参    数：无
  * 返 回 值：无
  */
void IM1281B_Init(void)
{
    // 启动串口接收（使用Serial.c中的函数）
    Serial_StartReceive();
    
    // 清空接收缓冲区
    for(int i = 0; i < 40; i++)
    {
        Rx2_Buffer[i] = 0;
        Rx3_Buffer[i] = 0;
    }
    
    // 初始化控制标志
    read_enable2 = 0;
    read_enable3 = 0;
    receive_finished2 = 0;
    receive_finished3 = 0;
}


