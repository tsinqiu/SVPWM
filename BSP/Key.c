#include "main.h"
#include "stm32f4xx_hal.h"

/**
  * @brief  初始化按键 KEY1(PD15), KEY2(PA7), KEY3(PC1), KEY4(PD3)
  * @retval None
  */
void Key_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    // 使能GPIOA、GPIOC和GPIOD时钟
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    
    // 配置GPIOA的引脚 (PA2)
    GPIO_InitStruct.Pin = GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;        // 输入模式
    GPIO_InitStruct.Pull = GPIO_PULLUP;            // 上拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  // 高速
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 配置GPIOC的引脚 (PC1)
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    
    // 配置GPIOD的引脚 (PD15, PD3)
    GPIO_InitStruct.Pin = GPIO_PIN_15 | GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
	
	    GPIO_InitStruct.Pin = GPIO_PIN_5;
		GPIO_InitStruct.Pull = GPIO_PULLDOWN;            // 上拉
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
}

/**
  * @brief  读取按键值,带软件消抖
  * @retval 按键编号 1-4,无按键按下返回0
  */
uint8_t Key_GetNum(void)
{
    uint8_t KeyNum = 0;
    
    // 检测KEY1 (PD15)
    if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == GPIO_PIN_RESET) {
        HAL_Delay(20);  // 消抖延时
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == GPIO_PIN_RESET) {
            while(HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == GPIO_PIN_RESET);  // 等待释放
            KeyNum = 1;
        }
    }
    // 检测KEY2 (PA7)
    else if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET) {
        HAL_Delay(20);
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET) {
            while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET);
            KeyNum = 2;
        }
    }
    // 检测KEY3 (PC1)
    else if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_1) == GPIO_PIN_RESET) {
        HAL_Delay(20);
        if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_1) == GPIO_PIN_RESET) {
            while(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_1) == GPIO_PIN_RESET);
            KeyNum = 3;
        }
    }
    // 检测KEY4 (PD3)
    else if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_3) == GPIO_PIN_RESET) {
        HAL_Delay(20);
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_3) == GPIO_PIN_RESET) {
            while(HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_3) == GPIO_PIN_RESET);
            KeyNum = 4;
        }
    }
    
    return KeyNum;
}
