#ifndef __INA226_2_H
#define __INA226_2_H


#include "stm32f4xx_hal.h"

/**
 * @brief INA226 #2 电流电压传感器驱动函数声明
 */

// 初始化INA226_2芯片
void INA226_2_Init(void);

// 获取分流电压值 (单位: mV)
// 说明: 分流电压 = 寄存器值 * LSB(2.5uV)
uint32_t INA226_2_GetShuntVoltage(void);

// 获取总线电压值 (单位: mV)
// 说明: 总线电压 = 寄存器值 * LSB(1.25mV)
uint32_t INA226_2_GetBusVoltage(void);

// 获取电流值 (单位: mA)
// 说明: 电流 = 寄存器值 * Current_LSB(0.05mA)
uint32_t INA226_2_GetCurrent(void);

// 获取功率值 (单位: mW)
// 说明: 功率 = 寄存器值 * Power_LSB(1.25mW)
uint32_t INA226_2_GetPower(void);


#endif

