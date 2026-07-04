#include "control.h"
#include "config.h"
#include "tim.h"
#include "sogi.h"
#include "PID.h"
#include "ad7606.h"
#include "IM1281B.h"
#include "Key.h"
#include "INA226.h"
#include "INA226_2.h"
#include "FOC.h"
#define rad60 PI/3
#define SQRT3 1.73205080756887729353
#define deg2rad(a) (PI * (a) / 180)
#define rad2deg(a) (180 * (a) / PI)
#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))

uint16_t BusVoltage=0;

#define SQRT_3_DIV_2   0.86602540378f  		 // sqrt(3)/2
extern SOGI_PLL_HandleTypeDef hspll;		//锁相环结构体
extern FIFO_T g_tAD;						//引用ad7606结构体

void SVPWM_Calc(float Ualpha, float Ubeta, uint16_t PwmPeriod, SVPWM_OutTypeDef* pSVPWM_Out);
SVPWM_OutTypeDef SVPWM_Out;


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

		if(htim->Instance==TIM2)//10KHZ产生变频SPWM
		{

		//相位按步进累加
        Phase_acc += Phase_inc;
        if (Phase_acc >= SINE_ARRAY_SIZE)
        {
            Phase_acc -= SINE_ARRAY_SIZE;
        }

        //计算当前旋转角度 (弧度)
        float current_angle_rad = (Phase_acc / SINE_ARRAY_SIZE) * 2.0f * PI;

        //生成alpha和beta轴的参考电压分量
        //    am 调制比 (0到1之间)，决定了电压矢量的大小
        float Ualpha = am * arm_cos_f32(current_angle_rad);
        float Ubeta  = am * arm_sin_f32(current_angle_rad);

        //调用SVPWM函数计算CCR值0-1000

        SVPWM_Calc(Ualpha, Ubeta, 1000, &SVPWM_Out);

        //更新PWM比较寄存器
        TIM1->CCR1 = SVPWM_Out.CcrA;
        TIM1->CCR2 = SVPWM_Out.CcrB;
        TIM1->CCR3 = SVPWM_Out.CcrC;
		
		
//			uart_duty_A=0.5f+0.5f*am*Cos_wave_A[current_index]; 	//A路
//			uart_duty_B=0.5f+0.5f*am*Cos_wave_B[current_index]; 	//B路
//			uart_duty_C=0.5f+0.5f*am*Cos_wave_C[current_index]; 	//C路
//			

//			TIM1->CCR1=(uint32_t)(uart_duty_A * 1000);
//			TIM1->CCR2=(uint32_t)(uart_duty_B * 1000);
//			TIM1->CCR3=(uint32_t)(uart_duty_C * 1000);




		}
		
		if(htim->Instance==TIM3)//1KHZ采样
		{
//			V_INA1 = INA226_GetBusVoltage();
//			V_INA1 = (double)V_INA1 /1000.0f;
			
//			V_INA2 = INA226_2_GetBusVoltage();
//			V_INA2 = (double)V_INA2 /1000.0f;
			
//			I_INA1=INA226_GetCurrent();
//			I_INA1=(double)I_INA1 /1000.0f;
//			PID_Process();
//			ad7606_IRQSrc();
//			adcValues[0] = (short)g_tAD.usBuf[0];
//			adcValues[1] = (short)g_tAD.usBuf[1];
//			adcValues[2] = (short)g_tAD.usBuf[2];
//			adcValues[3] = (short)g_tAD.usBuf[3];
//			adcValues[4] = (short)g_tAD.usBuf[4];
//			adcValues[5] = (short)g_tAD.usBuf[5];
			
//			Voltage=55.0f;
//			Voltage=10.0f* adcValues[0]/32768.0f;			//直流母线电压
//			Voltage_B=10.0f* adcValues[1]/32768.0f;			//线电压有效值
//			Voltage_C=10.0f* adcValues[2]/32768.0f;
//			Current_A=10.0f* adcValues[3]/32768.0f;
//			Current_B=10.0f* adcValues[4]/32768.0f;
//			Current_C=10.0f* adcValues[5]/32768.0f;

//			Voltage_A=Comprehensive_Filter(Voltage_A);
//			Voltage_B=Filter_Median(Voltage_B,99);
			
//			Voltage_B=5.5289f*Voltage_B+0.4176f;
//			Voltage_C=Filter_FirstOrder(Voltage_C,0.2);
			
//			Current_A=Filter_FirstOrder(Current_A,0.2);
//			Current_B=Filter_FirstOrder(Current_B,0.2);
//			Current_C=Filter_FirstOrder(Current_C,0.2);
//			
//		snprintf(tx_buffer, sizeof(tx_buffer), "%.2f,%.2f,%.2f\n", (double)TIM1->CCR1, (double)TIM1->CCR2,(double)TIM1->CCR3);
//		HAL_UART_Transmit(&huart1, (uint8_t*)tx_buffer, strlen(tx_buffer), 5);


//			
//		PID_Process();
//
		
	}

}







/**
  * @brief  根据输入的alpha-beta电压矢量，计算SVPWM的占空比
  * @param  Ualpha: alpha轴的参考电压
  * @param  Ubeta:  beta轴的参考电压
  * @param  PwmPeriod: PWM定时器的周期值 (ARR)
  * @param  pSVPWM_Out: 指向输出结构体的指针，用于存放计算出的CCR值
  */
void SVPWM_Calc(float Ualpha, float Ubeta, uint16_t PwmPeriod, SVPWM_OutTypeDef* pSVPWM_Out)
{
    float U1, U2, U3;
    float T1, T2, T0;
    float Ta, Tb, Tc;
    int8_t sector;

    // 1. 判断扇区
    U1 = Ubeta;
    U2 = (Ualpha * SQRT_3_DIV_2) - (Ubeta / 2.0f);
    U3 = (-Ualpha * SQRT_3_DIV_2) - (Ubeta / 2.0f);

    sector = 0;
    if (U1 > 0) sector |= 1;
    if (U2 > 0) sector |= 2;
    if (U3 > 0) sector |= 4;

    // 2. 根据扇区计算 T1, T2 的作用时间
    // 此处假设 Ualpha 和 Ubeta 的幅值已经被归一化到 PwmPeriod
    float T_pwm_period = (float)PwmPeriod;

	float Vdc_scaling_factor;
	if (Voltage < 10.0f) {
		Vdc_scaling_factor = T_pwm_period * 2.0f / (sqrt(3) * 48.0f);  // 上电时保护，使用初始值
	} else {
		Vdc_scaling_factor = T_pwm_period * 2.0f / (sqrt(3) * Voltage);// 直流母线电压
	}
    switch (sector)
    {
        case 3: T1 = Vdc_scaling_factor * U2; T2 = Vdc_scaling_factor * U1; break; // Sector 1
        case 1: T1 = Vdc_scaling_factor * -U2; T2 = Vdc_scaling_factor * -U3; break; // Sector 2
        case 5: T1 = Vdc_scaling_factor * U1; T2 = Vdc_scaling_factor * -U3; break; // Sector 3
        case 4: T1 = Vdc_scaling_factor * -U1; T2 = Vdc_scaling_factor * U3; break; // Sector 4
        case 6: T1 = Vdc_scaling_factor * U3; T2 = Vdc_scaling_factor * -U2; break; // Sector 5
        case 2: T1 = Vdc_scaling_factor * -U3; T2 = Vdc_scaling_factor * U1; break; // Sector 6
        default: T1 = 0; T2 = 0; break;
    }

    // 3. 计算 T0 并防止过调制
    T0 = T_pwm_period - T1 - T2;
    if (T0 < 0 )
    {
        float T_sum = T1 + T2;
        T1 = T1 * T_pwm_period / T_sum;
        T2 = T2 * T_pwm_period / T_sum;
        T0 = 0;
    }

    // 4. 根据扇区计算三相的比较值 (中心对齐模式)
    float T0_half = T0 / 2.0f;
    switch (sector)
    {
        case 3: Ta = T0_half; Tb = Ta + T1; Tc = Tb + T2; break;
        case 1: Ta = T0_half + T2; Tb = T0_half; Tc = Tb + T1; break;
        case 5: Ta = T0_half + T1 + T2; Tb = T0_half; Tc = Tb + T1; break;
        case 4: Ta = T0_half + T1 + T2; Tb = T0_half + T2; Tc = T0_half; break;
        case 6: Ta = T0_half + T1; Tb = T0_half + T1 + T2; Tc = T0_half; break;
        case 2: Ta = T0_half; Tb = T0_half + T1 + T2; Tc = T0_half + T2; break;
        default: Ta = Tb = Tc = T_pwm_period / 2.0f; break;
    }

    // 5. 赋值给输出
    pSVPWM_Out->CcrA = (uint16_t)Ta;
    pSVPWM_Out->CcrB = (uint16_t)Tb;
    pSVPWM_Out->CcrC = (uint16_t)Tc;
}

