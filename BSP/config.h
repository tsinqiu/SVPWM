#ifndef __CONFIG_H
#define __CONFIG_H
/* config.h：存放跨多个s文件的宏定义和变量，以及引脚说明 */

#include "stm32f4xx.h"                 // Device header
#include "arm_math.h"					


#include "tim.h"
#include "stdio.h"
#include "string.h"
#include "arm_math.h"
#include "OLED.h"
#include "usart.h"
#include "sogi.h"
#include "Filter.h"
//main.c
#define SINE_ARRAY_SIZE     400   				// 余弦数组点数 (建议为2的幂，但不是必须)
#define INTERRUPT_FREQ 		10000.0f 			// TIM2 中断频率 (10KHz)

/*显示与串口*/
extern char 	 tx_buffer[100];  				//用于显示和串口发送

/*变频SPWM*/
extern float32_t Cos_wave_A[SINE_ARRAY_SIZE]; 	
extern float32_t Cos_wave_B[SINE_ARRAY_SIZE]; 	
extern float32_t Cos_wave_C[SINE_ARRAY_SIZE]; 	

extern float32_t Phase_acc; 					// 相位累加器
extern float32_t Phase_inc;   					// 相位增量
extern float32_t Freq_out;    	   			    // 目标输出频率，初始为 50Hz
extern float32_t am;							// 调制深度

extern float	 uart_duty_A,uart_duty_B,uart_duty_C;	

/*采样变量*/
extern int16_t adcValues[8];					//ad7606八通道原始值

extern float Voltage,Voltage_A,Voltage_B,Voltage_C;
extern float Current,Current_A,Current_B,Current_C;

extern float target_V;							
extern float alpha;

extern uint8_t PLL_flag;						//PLL完成标志位

extern float V_INA1,V_INA2;
extern float I_INA1;
#endif

/*

中断检测:	PA5

PWM		:	TIM1-CH1_PE9	CH1N-PE8	
				 CH2-PE11	CH2N-PE10	
				 CH3-PEE13	CH3N-PE12
按键	:	KEY1(PD15), KEY2(PA7), KEY3(PC1), KEY4(PD3)
通信协议:	
			串口1						注：用于上位机通信，默认为TX-PA8_RX-PA9
			  OLED-I2C	SCL_PB10	SDA_PB11

						
			AD7606-SPI	RD-PC11			注：AD7606-5V供电，SPI串行通信，加上GND共接10引脚，检测范围双极性10V
						D7-PC9
						CS-PC12
						RST-PC10
						CB-PC13
						RANGE-PC8
						OS0-PC4
						OS1-PC5
						OS2-PC6
采样模块引脚：
			A路IM1281B		TX_PA2	RX_PA3
			B路IM1281B		TX_PD8	RX_PD9
						
			A路INA226		SCL_PB12	SDA_PB13
			B路INA226		SCL_PB8		SDA_PB9
		

*/


