#include "stm32f4xx_hal.h"  
#include "MY_I2C_2.h"       

/* IIC 地址定义 ---------------------------------------------------------------------------------------------*/
#define INA226_2_W 0x80 // INA226 #2 写地址 (A0, A1接地)
#define INA226_2_R 0x81 // INA226 #2 读地址 (A0, A1接地)

/* 寄存器地址定义 --------------------------------------------------------------------------------------------*/
#define	INA226_2_Configuration                          0x00 // 配置寄存器
#define INA226_2_Shuntvoltage                           0x01 // 分流电压寄存器
#define INA226_2_Busvoltage                             0x02 // 总线电压寄存器
#define INA226_2_Power                                  0x03 // 功率寄存器
#define INA226_2_Current                                0x04 // 电流寄存器
#define INA226_2_Calibration                            0x05 // 校准寄存器
#define	INA226_2_Mask                                   0x06 // 屏蔽/启用寄存器
#define	INA226_2_AlertLimit                             0x07 // 警报限制寄存器
#define	INA226_2_ManufacturerID                         0xFE // 制造商ID寄存器
#define	INA226_2_DieID                                  0xFF // 芯片ID寄存器

/* 配置寄存器 INA226_2_Configuration (0x00) 的位定义 -----------------------------------------------------------*/
#define RST 			        0 		// 复位位 (Bit15): 设置为1可复位设备
#define Reservation       0x04  // 保留位 (Bit14-12): 固定为100
#define AVG 				0x01  // 平均次数 (Bit11-9): 001表示4次平均
#define VBUSCT  			0x04	// 总线电压转换时间 (Bit8-6): 100表示1.1ms
#define VSHCT		  		0x04	// 分流电压转换时间 (Bit5-3): 100表示1.1ms
#define	MODE	            0x07 	// 运行模式 (Bit2-0): 111表示分流和总线电压连续检测模式

// 将上述位定义组合成16位的配置值，分为高低两个字节
#define Configuration_H (RST << 7)|(Reservation << 4)|(AVG << 1)|(VBUSCT >> 2)
#define Configuration_L ((VBUSCT & 0x03) << 6)|(VSHCT << 3)|(MODE)

/* 校准寄存器 INA226_2_Calibration (0x05) 的值计算 -------------------------------------------------------------*/
// R·SHUNT (采样电阻) = 0.1R
// MAX_Current = Full-scale range / R·SHUNT = 81.92mV / 0.1R = 819.2mA
// Current_LSB (电流最小分辨率) = MAX_Current / 2^15 = 819.2mA / 32768 = 0.025mA/LSB
// 为了便于计算，选择一个比0.025mA稍大的整数倍值，此处选 0.05mA/LSB = 0.00005A/LSB
// (手册原文：While this value yields the highest resolution, it is common to select a value for the Current_LSB to the nearest round number above this value to simplify the conversion of the Current Register (04h) and Power Register (03h) to amperes and watts respectively.)
// (手册中文：虽然理论值能产生最高分辨率，但通常会为Current_LSB选择一个比该值稍大的、便于换算的整数，以简化电流寄存器和功率寄存器的值到安培和瓦的转换。)
//
// CAL = 0.00512 / (Current_LSB * R·SHUNT)
//     = 0.00512 / (0.00005A * 0.1R) = 1024 = 0x0400
//
// Power_LSB (功率最小分辨率) = Current_LSB * 25 = 0.05mA * 25 = 1.25mW/LSB
// (手册原文：The power LSB has a fixed ratio to the Current_LSB of 25)
// (手册中文：功率LSB与电流LSB的固定比率为25)

#define Calibration_H 0x03
#define Calibration_L 0xC5
// 根据手册校准公式进行修正：Corrected_Full_Scale_Cal = (Cal * MeasShuntCurrent) / INA226_Current 
// 假设5V测试条件下：测量的分流电压为 490mV，INA226读出的电流原始值为 520mV 对应的寄存器值
// Corrected_Full_Scale_Cal = (1024 * 490) / 520 = 964.9 ≈ 965 = 0x03C5
// 使用修正后的校准值 0x03C5

/**
  * @brief  向INA226_2指定寄存器写入16位数据
  * @param  Register 目标寄存器地址
  * @param  Data_H 要写入数据的 高8位
  * @param  Data_L 要写入数据的 低8位
  * @retval 无
  */
void INA226_2_WriteReg(uint8_t Register, uint8_t Data_H, uint8_t Data_L)
{
	MyI2C_2_Start();				// I2C_2起始信号
	MyI2C_2_SendByte(INA226_2_W);	// 发送从机写地址
	MyI2C_2_ReceiveAck();			// 接收应答
	MyI2C_2_SendByte(Register);		// 发送寄存器地址
	MyI2C_2_ReceiveAck();			// 接收应答
	MyI2C_2_SendByte(Data_H);		// 发送数据高位
	MyI2C_2_ReceiveAck();			// 接收应答
	MyI2C_2_SendByte(Data_L);		// 发送数据低位
	MyI2C_2_ReceiveAck();			// 接收应答
	MyI2C_2_Stop();					// I2C_2终止信号
}

/**
  * @brief  从INA226_2指定寄存器读取16位数据
  * @param  RegAddress 目标寄存器地址
  * @retval uint32_t 读取到的16位数据
  */
uint32_t INA226_2_ReadReg(uint8_t RegAddress)
{
	uint32_t Data;
	
	MyI2C_2_Start();
	MyI2C_2_SendByte(INA226_2_W);    // 先以写模式发送从机地址
	MyI2C_2_ReceiveAck();
	MyI2C_2_SendByte(RegAddress);  // 指定要读取的寄存器地址
	MyI2C_2_ReceiveAck();
	
	MyI2C_2_Start();                 // 重新发送起始信号
	MyI2C_2_SendByte(INA226_2_R);    // 以读模式发送从机地址
	MyI2C_2_ReceiveAck();
	Data = MyI2C_2_ReceiveByte();    // 读取高8位数据
	MyI2C_2_SendAck(0);			     // 发送ACK(0)，表示后面还要继续接收数据
	Data = (Data << 8)| MyI2C_2_ReceiveByte(); // 接收低8位数据并与高8位合并
	MyI2C_2_SendAck(1);			     // 发送NACK(1)，表示数据接收结束
	MyI2C_2_Stop();
	
	return Data;
}

/**
  * @brief  初始化INA226_2芯片
  * @retval 无
  */
void INA226_2_Init(void)
{
 	INA226_2_WriteReg(INA226_2_Configuration, Configuration_H, Configuration_L); // 写入配置
	INA226_2_WriteReg(INA226_2_Calibration, Calibration_H, Calibration_L);     // 写入校准值
}

/**
  * @brief  获取分流电压值 (单位: mV)
  * @note   分流电压值 = 寄存器值 * LSB (2.5uV)。这里为方便处理返回 mV。
  * @retval uint32_t 分流电压值，单位为毫伏(mV)
  */
uint32_t INA226_2_GetShuntVoltage(void)
{
	uint32_t ShuntVoltage;
	// LSB = 2.5uV, (value * 2.5) / 1000 得到 mV
	ShuntVoltage = (uint32_t)((INA226_2_ReadReg(INA226_2_Shuntvoltage)) * 2.5 / 1000);
	return ShuntVoltage;
}

/**
  * @brief  获取总线电压值 (单位: mV)
  * @note   总线电压值 = 寄存器值 * LSB (1.25mV)
  * @retval uint32_t 总线电压值，单位为毫伏(mV)
  */
uint32_t INA226_2_GetBusVoltage(void)
{
	uint32_t BusVoltage;
	// LSB = 1.25mV
	BusVoltage = (uint32_t)((INA226_2_ReadReg(INA226_2_Busvoltage)) * 1.25);
	return BusVoltage;
}

/**
  * @brief  获取电流值 (单位: mA)
  * @note   电流值 = 寄存器值 * Current_LSB (0.05mA)
  * @retval uint32_t 电流值，单位为毫安(mA)
  */
uint32_t INA226_2_GetCurrent(void)
{
	int32_t Current_raw; // 电流原始值可能是负数，需使用有符号类型
	uint32_t Current_mA;
	
	// 读取电流寄存器的原始值（16位补码形式）
	Current_raw = (int16_t)INA226_2_ReadReg(INA226_2_Current);
	
	if (Current_raw < 0)
	{
		Current_raw = 0; // 无负载或极小反向电流时，计为0
	}
	
	// 乘以 Current_LSB (0.05mA)
    // 为避免浮点运算，(Current_raw * 0.05) 等效于 (Current_raw * 5 / 100)
	Current_mA = (uint32_t)(Current_raw * 5) / 100;
	
	return Current_mA;
}

/**
  * @brief  获取功率值 (单位: mW)
  * @note   功率值 = 寄存器值 * Power_LSB (1.25mW)
  * @retval uint32_t 功率值，单位为毫瓦(mW)
  */
uint32_t INA226_2_GetPower(void)
{
	uint32_t Power;
	// Power_LSB = 1.25mW
	Power = (uint32_t)((INA226_2_ReadReg(INA226_2_Power)) * 1.25);
	return Power;
}

