#include "stm32f4xx_hal.h"  
#include "MY_I2C_2.h"      
/*
 * 宏定义，用于简化GPIO引脚操作 (GPIOB, Pin8作为SCL, Pin9作为SDA)。
 * 已从标准库函数 GPIO_WriteBit/ReadInputDataBit 更改为 HAL_GPIO_WritePin/ReadPin。
 */
#define MyI2C_2_W_SCL(x)	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, (GPIO_PinState)(x))
#define MyI2C_2_W_SDA(x)	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, (GPIO_PinState)(x))
#define MyI2C_2_R_SDA()		HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9)

/**
  * @brief  软件延时函数
  * @note   用于控制I2C时钟速度。
  * @param  无
  * @retval 无
  */
void MyI2C_2_W_SCL_Delay(void)
{
	uint16_t i;
	for (i = 0; i < 20; i++);
}

/**
  * @brief  I2C_2 引脚初始化 (HAL库版本)
  * @param  无
  * @retval 无
  */
void MyI2C_2_Init(void)
{
    // 1. 开启GPIOB端口的时钟
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 2. 配置SCL(PB8)和SDA(PB9)引脚的GPIO模式
	GPIO_InitStructure.Pin = GPIO_PIN_8 | GPIO_PIN_9;     // 同时选择8号和9号引脚
	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;        // 设置为开漏输出模式
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_VERY_HIGH; // 设置引脚速度
	
	HAL_GPIO_Init(GPIOB, &GPIO_InitStructure);
	
    // 3. 初始化后，将总线置于空闲状态 (SCL和SDA都为高电平)
	MyI2C_2_W_SCL(1);
	MyI2C_2_W_SDA(1);
}

/**
  * @brief  产生I2C_2起始信号
  * @note   时序：SCL为高电平时，SDA由高电平跳变为低电平。
  * @param  无
  * @retval 无
  */
void MyI2C_2_Start(void)
{
	MyI2C_2_W_SDA(1);
	MyI2C_2_W_SCL(1);
	MyI2C_2_W_SCL_Delay();
	MyI2C_2_W_SDA(0);
	MyI2C_2_W_SCL_Delay();
	MyI2C_2_W_SCL(0);
	MyI2C_2_W_SCL_Delay();
}

/**
  * @brief  产生I2C_2停止信号
  * @note   时序：SCL为高电平时，SDA由低电平跳变为高电平。
  * @param  无
  * @retval 无
  */
void MyI2C_2_Stop(void)
{
	MyI2C_2_W_SDA(0);
	MyI2C_2_W_SCL(1);
	MyI2C_2_W_SCL_Delay();
	MyI2C_2_W_SDA(1);
	MyI2C_2_W_SCL_Delay();
}

/**
  * @brief  I2C_2发送一个字节
  * @param  Byte 要发送的一个字节数据
  * @retval 无
  */
void MyI2C_2_SendByte(uint8_t Byte)
{
	uint8_t i;
	for (i = 0; i < 8; i++)
	{
		MyI2C_2_W_SDA(!!(Byte & (0x80 >> i)));
		MyI2C_2_W_SCL_Delay();
		MyI2C_2_W_SCL(1);
		MyI2C_2_W_SCL_Delay();
		MyI2C_2_W_SCL(0);
		MyI2C_2_W_SCL_Delay();
	}
}

/**
  * @brief  I2C_2接收一个字节
  * @param  无
  * @retval 接收到的一个字节数据
  */
uint8_t MyI2C_2_ReceiveByte(void)
{
	uint8_t i, Byte = 0x00;
	MyI2C_2_W_SDA(1);
	for (i = 0; i < 8; i++)
	{
		MyI2C_2_W_SCL(1);
		MyI2C_2_W_SCL_Delay();
		if (MyI2C_2_R_SDA() == 1){Byte |= (0x80 >> i);}
		MyI2C_2_W_SCL(0);
		MyI2C_2_W_SCL_Delay();
	}
	return Byte;
}

/**
  * @brief  I2C_2发送应答信号
  * @param  AckBit 应答位，0为应答(ACK)，1为非应答(NACK)
  * @retval 无
  */
void MyI2C_2_SendAck(uint8_t AckBit)
{
	MyI2C_2_W_SDA(AckBit);
	MyI2C_2_W_SCL(1);
	MyI2C_2_W_SCL_Delay();
	MyI2C_2_W_SCL(0);
	MyI2C_2_W_SCL_Delay();
}

/**
  * @brief  I2C_2接收应答信号
  * @param  无
  * @retval 接收到的应答位，0为应答(ACK)，1为非应答(NACK)
  */
uint8_t MyI2C_2_ReceiveAck(void)
{
	uint8_t AckBit;
	MyI2C_2_W_SDA(1);
	MyI2C_2_W_SCL(1);
	MyI2C_2_W_SCL_Delay();
	AckBit = MyI2C_2_R_SDA();
	MyI2C_2_W_SCL(0);
	MyI2C_2_W_SCL_Delay();
	return AckBit;
}

