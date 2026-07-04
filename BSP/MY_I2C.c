#include "stm32f4xx_hal.h"      

/*
 * 宏定义，用于简化GPIO引脚操作。
 * 已从标准库函数 GPIO_WriteBit/ReadInputDataBit 更改为 HAL_GPIO_WritePin/ReadPin。
 */
#define MyI2C_W_SCL(x)		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, (GPIO_PinState)(x)) // 写SCL引脚电平
#define MyI2C_W_SDA(x)		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, (GPIO_PinState)(x)) // 写SDA引脚电平
#define MyI2C_R_SDA()		HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13)                      // 读SDA引脚电平

/**
  * @brief  软件延时函数
  * @note   这是一个简单的循环延时，用于控制I2C时钟速度。
  * 精确的速率控制可能需要使用定时器。
  * @param  无
  * @retval 无
  */
void MyI2C_W_SCL_Delay(void)
{
	uint16_t i;
	for (i = 0; i < 20; i++);
}

/**
  * @brief  I2C引脚初始化 (HAL库版本)
  * @param  无
  * @retval 无
  */
void MyI2C_Init(void)
{
    // 1. 开启GPIOB端口的时钟
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 2. 配置SCL和SDA引脚的GPIO模式
	GPIO_InitStructure.Pin = GPIO_PIN_12 | GPIO_PIN_13;   // 同时选择12号和13号引脚
	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;        // 设置为开漏输出模式，这是I2C的必要条件
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_VERY_HIGH; // 设置引脚速度
    // I2C总线通常需要外部上拉电阻，故此处不配置内部上拉
	// GPIO_InitStructure.Pull = GPIO_PULLUP; 
	
	HAL_GPIO_Init(GPIOB, &GPIO_InitStructure);
	
    // 3. 初始化后，将总线置于空闲状态 (SCL和SDA都为高电平)
	MyI2C_W_SCL(1);
	MyI2C_W_SDA(1);
}

/**
  * @brief  产生I2C起始信号
  * @note   时序：SCL为高电平时，SDA由高电平跳变为低电平。
  * @param  无
  * @retval 无
  */
void MyI2C_Start(void)
{
	MyI2C_W_SDA(1);
	MyI2C_W_SCL(1);
	MyI2C_W_SCL_Delay();
	MyI2C_W_SDA(0); // 发出起始标志
	MyI2C_W_SCL_Delay();
	MyI2C_W_SCL(0); // 拉低SCL，准备发送数据
	MyI2C_W_SCL_Delay();
}

/**
  * @brief  产生I2C停止信号
  * @note   时序：SCL为高电平时，SDA由低电平跳变为高电平。
  * @param  无
  * @retval 无
  */
void MyI2C_Stop(void)
{
	MyI2C_W_SDA(0); // 先拉低SDA
	MyI2C_W_SCL(1);
	MyI2C_W_SCL_Delay();
	MyI2C_W_SDA(1); // 发出停止标志
	MyI2C_W_SCL_Delay();
}

/**
  * @brief  I2C发送一个字节
  * @param  Byte 要发送的一个字节数据
  * @retval 无
  */
void MyI2C_SendByte(uint8_t Byte)
{
	uint8_t i;
	// 循环8次，从最高位(MSB)开始发送
	for (i = 0; i < 8; i++)
	{
		// !!(Byte & (0x80 >> i)) 用于取出当前位是1还是0，并设置SDA线
		MyI2C_W_SDA(!!(Byte & (0x80 >> i)));
		MyI2C_W_SCL_Delay();
		MyI2C_W_SCL(1); // 拉高SCL，从机在此期间读取SDA上的数据位
		MyI2C_W_SCL_Delay();
		MyI2C_W_SCL(0); // 拉低SCL，为发送下一位做准备
		MyI2C_W_SCL_Delay();
	}
}

/**
  * @brief  I2C接收一个字节
  * @param  无
  * @retval 接收到的一个字节数据
  */
uint8_t MyI2C_ReceiveByte(void)
{
	uint8_t i, Byte = 0x00;
	MyI2C_W_SDA(1); // 主机释放SDA总线，由从机控制SDA
	
	// 循环8次，从最高位(MSB)开始接收
	for (i = 0; i < 8; i++)
	{
		MyI2C_W_SCL(1); // 拉高SCL，通知从机可以发送数据位
		MyI2C_W_SCL_Delay();
		// 读取SDA线上的电平，并将其存入Byte变量的对应位
		if (MyI2C_R_SDA() == 1)
		{
			Byte |= (0x80 >> i);
		}
		MyI2C_W_SCL(0); // 拉低SCL，准备接收下一位
		MyI2C_W_SCL_Delay();
	}
	return Byte;
}

/**
  * @brief  I2C发送应答信号
  * @param  AckBit 应答位，0为应答(ACK)，1为非应答(NACK)
  * @retval 无
  */
void MyI2C_SendAck(uint8_t AckBit)
{
	MyI2C_W_SDA(AckBit); // 主机在SDA线上产生应答或非应答信号
	MyI2C_W_SCL(1);      // 拉高SCL，让从机读取
	MyI2C_W_SCL_Delay();
	MyI2C_W_SCL(0);      // 拉低SCL
	MyI2C_W_SCL_Delay();
}

/**
  * @brief  I2C接收应答信号
  * @param  无
  * @retval 接收到的应答位，0为应答(ACK)，1为非应答(NACK)
  */
uint8_t MyI2C_ReceiveAck(void)
{
	uint8_t AckBit;
	MyI2C_W_SDA(1);      // 主机释放SDA，准备接收从机的应答信号
	MyI2C_W_SCL(1);      // 拉高SCL，让从机能将SDA拉低
	MyI2C_W_SCL_Delay();
	AckBit = MyI2C_R_SDA(); // 读取应答位
	MyI2C_W_SCL(0);      // 拉低SCL
	MyI2C_W_SCL_Delay();
	return AckBit;
}

