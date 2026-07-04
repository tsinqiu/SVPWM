/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *     
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "string.h"
#include "arm_math.h"

#include "Key.h"
#include "OLED.h"
#include "ad7606.h"

#include "MY_I2C.h"			//A路INA226
#include "MY_I2C_2.h"		//B路INA226
#include "Serial.h"			//双路IM1281B
#include "INA226.h"	
#include "INA226_2.h"
#include "IM1281B.h"

#include "sogi.h"
#include "config.h"
#include "control.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
	


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
//这里放函数定义
void Generate_Cos_Wave_CMSIS(void); 		//生成余弦数组
void Set_Output_Frequency(float32_t freq);	//设置SPWM的输出频率
void ShowMessage(void);						
void KeyProcess(void);
void Start_SVPWM(void);
float V_INA1,V_INA2;
float I_INA1;
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
//这里放变量定义
char    tx_buffer[100];  
uint8_t KeyNum=0;						//键值
int16_t adcValues[8];					//存放AD7606的8个通道s数据
extern float BusVoltage;

//采样变量
float Voltage,Voltage_A=0.0,Voltage_B=0.0,Voltage_C=0.0;
float Current,Current_A=0.0,Current_B=0.0,Current_C=0.0;

//目标变量
float 	target_V=32.0;					//目标电压

//SPWM变量
float32_t Phase_acc = 0.0f; 			// 相位累加器
float32_t Phase_inc = 0.0f;   			// 相位增量
float32_t Freq_out = 50.0f;    	   		// 目标输出频率，初始为 50Hz
float32_t am=0.8;						// 调制深度

float32_t Cos_wave_A[SINE_ARRAY_SIZE]; 	// 正弦表
float32_t Cos_wave_B[SINE_ARRAY_SIZE]; 	// 正弦表
float32_t Cos_wave_C[SINE_ARRAY_SIZE]; 	// 正弦表
float	  uart_duty_A,uart_duty_B,uart_duty_C;	//三路标准化占空比

//PLL变量
SOGI_PLL_HandleTypeDef hspll;			//sogi结构体实体化
uint8_t PLL_flag=0;	


extern float filtered_Voltage;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
//这里放函数定义的实现

void Generate_Cos_Wave_CMSIS(void)			//生成余弦数组
{

   // 定义幅值
  float32_t amplitude = 1.0f;

  // 定义相位偏移（以弧度为单位）
  float32_t phase_shift_rad_1 = -2.0f/3.0f*PI;	//B相
  float32_t phase_shift_rad_2 =  2.0f/3.0f*PI;	//C相

  for (int i = 0; i < SINE_ARRAY_SIZE; i++)
  {
    // 1. 计算基础角度
    float32_t base_angle_rad = ((float32_t)i / SINE_ARRAY_SIZE) * 2.0f * PI;

    // 2. 加上相位偏移
    float32_t final_angle_rad = base_angle_rad;
    Cos_wave_A[i] = amplitude * arm_cos_f32(final_angle_rad);	//A相
	final_angle_rad = base_angle_rad+phase_shift_rad_1;
	Cos_wave_B[i] = amplitude * arm_cos_f32(final_angle_rad);	//B相
	final_angle_rad = base_angle_rad+phase_shift_rad_2;
	Cos_wave_C[i] = amplitude * arm_cos_f32(final_angle_rad);	//C相
}

  

 }

void Set_Output_Frequency(float32_t freq)	//按键变频
{
    Freq_out = freq; 											// 更新全局频率变量
    Phase_inc = (SINE_ARRAY_SIZE * Freq_out) / INTERRUPT_FREQ;  // 计算相位增量
	
}

void ShowMessage(void)
{		
	snprintf(tx_buffer, sizeof(tx_buffer), "V:%.2f", (double)V_INA1);		//数据格式化
	  OLED_ShowString(1, 1, tx_buffer);	
	snprintf(tx_buffer, sizeof(tx_buffer), "V2:%.2f", (double)V_INA2);		//数据格式化
	  OLED_ShowString(1, 8, tx_buffer);	
	snprintf(tx_buffer, sizeof(tx_buffer), "AM:%.2f", (double)I_INA1);		//数据格式化
	  OLED_ShowString(2, 1, tx_buffer);	
//	
//	snprintf(tx_buffer, sizeof(tx_buffer), "V:%.2f", (double)Current_A);		//数据格式化
//	  OLED_ShowString(3, 1, tx_buffer);	
//	snprintf(tx_buffer, sizeof(tx_buffer), "TA:%.2f", (double)Current_B);		//数据格式化
//	  OLED_ShowString(3, 8, tx_buffer);	
//	snprintf(tx_buffer, sizeof(tx_buffer), "TA:%.2f", (double)Current_C);		//数据格式化
//	  OLED_ShowString(4, 1, tx_buffer);	


}

void KeyProcess(void)
{
    KeyNum = Key_GetNum();
 
    switch(KeyNum)
    {
        case 0:
            break;
        case 1:
             Freq_out += 1.0f;
            if (Freq_out > 105.0f) 
            {
                Freq_out = 105.0f;
            }
            Set_Output_Frequency(Freq_out);
              break;
        case 2:
           Freq_out -= 1.0f;
            if (Freq_out < 15.0f) 
            {
                Freq_out = 15.0f;
            }
            Set_Output_Frequency(Freq_out);
              break;
        case 3:
             break;
        case 4:
            break;
        case 5:
            break;
    }
}
void Start_SVPWM(void)
{
    // 设置初始占空比为50%
    TIM1->CCR1 = 500;
    TIM1->CCR2 = 500;
    TIM1->CCR3 = 500;
    
    // 启动三相PWM输出（含互补输出）
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);		//10KHZ输出
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
    
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);		//10KHZSVPWM
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
    
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);		//1KHZ采样
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
    
	
    // 使能TIM1主输出
    __HAL_TIM_MOE_ENABLE(&htim1);  

}
void Init_Relay_Pin(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    // PA5作为输出控制继电器
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 初始状态断开继电器
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
//这里放初始化
	OLED_Init();	
	Key_Init();
	AD7606_Init();
	AD_RANGE_10V();
	ad7606_StartRecord();
	

//	MyI2C_Init();					//INA226初始化，引脚SCL_PB12,SDA_PB13
//	INA226_Init();
	
//	 MyI2C_2_Init();				//B路INA226初始化，引脚SCL_PB8,SDA_PB9
//	INA226_2_Init();
	
	//SOGI_PLL_Init(&hspll, 50.0f, 0.001f);
	

	
	
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();
  MX_TIM3_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
//这里放函数实例化
		Start_SVPWM();					 // 启动TIM1产生SVPWM
		HAL_TIM_Base_Start_IT(&htim2);   // 启动TIM2作为SVPWM计算中断源
		HAL_TIM_Base_Start_IT(&htim3);	 // 启动TIM3作为采样中断源
		
//		HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);		//400HZ输出
//		Generate_Cos_Wave_CMSIS();					//生成余弦数组
		Set_Output_Frequency(50.0f);				//初始为50HZ
//		Init_Relay_Pin();
//		TIM4->CCR1 = 400;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

while (1)
  {

// 先设置使能标志
//    read_enable2 = 1;
 //   read_enable3 = 1;
// 发送读取命令
 //       IM1281B_read_data2();
 //       IM1281B_read_data3();


	  ShowMessage();
	  KeyProcess();

//HAL_Delay(100);
	  
	  

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 160;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */


		
			
			
			
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
