#include "PID.h"
#include "config.h"
#include "stm32f4xx.h"                  // Device header

float PI_CCR_1=500;									
float PI_CCR_2=500;	

extern float filtered_Voltage;
extern float am;

void PID_Process(void)
{
	static uint8_t relay_state = 0;
	static float PI_V =0.0f;	
	static float PI_C =0.0f;		
 
	if(am>1.0f)
		am=1.0f;
	if(am<0.5f)
		am=0.5f;
	if(PI_CCR_2>400)
		PI_CCR_2=400;
	if(PI_CCR_2<352)
		PI_CCR_2=352;

		if(Voltage_B!=target_V)
		{
			PI_V = Inc_PI_V(Voltage_B,target_V);	
			am+=PI_V;

		}
		
	if(V_INA1!=V_INA2)
	{
		if(I_INA1<1.5f)
		{
		PI_C = Inc_PI_C(V_INA1,V_INA2);
		PI_CCR_2-=PI_C;
		
		TIM4->CCR1=(int) PI_CCR_2;
	if(!relay_state && V_INA1 > (V_INA2 * 0.85f)) {
        // 电压达到目标值的90%时，闭合继电器
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        relay_state = 1;
    }
    else if(relay_state && V_INA2 < (target_V * 0.7f)) {
        // 电压低于目标值的70%时，断开继电器（保护）
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        relay_state = 0;
		}	
  	}
	else{
		TIM4->CCR1=(int) 352;
	}
  }
		

		

}

//


float Inc_PI_C (float actual,float target)				//A路电流PID
{ 
	float Kp=0.5,Ki=0.05,Kd=0;								//Kp比例，Ki积分
	static float error,error_prev = 0,error_prev2 = 0;
	static float output;
              
    error=target-actual;										//计算偏差
	output=	Kp*(error-error_prev)+
			Ki*error+
			Kd*(error-2*error_prev+error_prev2);   				//增量式PID控制器
	
	error_prev2 = error_prev;									//更新上上次误差
	error_prev=error;	      									//更新上次误差
	
	return output;                        						//增量输出
}


float Inc_PI_C2 (float actual,float target)				//过流保护PID
{ 
	float Kp=0.05,Ki=0.001,Kd=0;								//Kp比例，Ki积分
	static float error,error_prev = 0,error_prev2 = 0;
	static float output;
              
    error=target-actual;										//计算偏差
	
	output=	Kp*(error-error_prev)+
			Ki*error+
			Kd*(error-2*error_prev+error_prev2);   				//增量式PID控制器
	
	error_prev2 = error_prev;									//更新上上次误差
	error_prev=error;	      									//更新上次误差
	
	return output;                        						//增量输出
}

float Inc_PI_V (float actual,float target)				//负载电压PID
{ 
	float Kp=0.0007,Ki=0.0004,Kd=0;								//Kp比例，Ki积分
	static float error,error_prev = 0,error_prev2 = 0;
	static float output;
              
    error=target-actual;										//计算偏差
	
	output=	Kp*(error-error_prev)+
			Ki*error+
			Kd*(error-2*error_prev+error_prev2);   				//增量式PID控制器
	
	error_prev2 = error_prev;									//更新上上次误差
	error_prev=error;	      									//更新上次误差
	
	return output;                        						//增量输出
}


