#ifndef __INA226_H
#define __INA226_H

void INA226_Init(void);

uint32_t INA226_GetShuntVoltage(void);	//分流电压值 =  寄存器值 * LSB(2.5uA)

uint32_t INA226_GetBusVoltage(void);	//总线电压值 =  寄存器值 * LSB(1.25mV)

uint32_t INA226_GetCurrent(void);		//电流值 = 寄存器值 * Current_LSB(0.05mA)

uint32_t INA226_GetPower(void);			//功率 = 寄存器值 * Power_LSB(1.25mW)

#endif 

