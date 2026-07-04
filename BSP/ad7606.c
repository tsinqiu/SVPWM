#include "ad7606.h"

void ad7606_SetOS(uint8_t _ucMode);
void ad7606_Reset(void);
void bsp_TIM4_Configuration(void);
void ad7606_StartConv(void);
void bsp_SET_TIM4_FREQ(uint32_t _ulFreq);
uint16_t ad7606_ReadBytes(void);
uint16_t MySPI_ReceiveData(void);

FIFO_T g_tAD;

void AD7606_Init(void)
{
     GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    
    GPIO_InitStruct.Pin = AD_SPI_SCK_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(AD_SPI_SCK_GPIO_PORT, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = AD_CS_PIN;
    HAL_GPIO_Init(AD_CS_GPIO_PORT, &GPIO_InitStruct);
 
    GPIO_InitStruct.Pin = AD_RESET_PIN;
    HAL_GPIO_Init(AD_RESET_GPIO_PORT, &GPIO_InitStruct);
	 
    GPIO_InitStruct.Pin = AD_CONVST_PIN;
    HAL_GPIO_Init(AD_CONVST_GPIO_PORT, &GPIO_InitStruct);
	 
    GPIO_InitStruct.Pin = AD_RANGE_PIN;
    HAL_GPIO_Init(AD_RANGE_GPIO_PORT, &GPIO_InitStruct);
	
    GPIO_InitStruct.Pin = AD_OS0_PIN;
    HAL_GPIO_Init(AD_OS0_GPIO_PORT, &GPIO_InitStruct);
	
    GPIO_InitStruct.Pin = AD_OS1_PIN;
    HAL_GPIO_Init(AD_OS1_GPIO_PORT, &GPIO_InitStruct);
	
    GPIO_InitStruct.Pin = AD_OS2_PIN;
		HAL_GPIO_Init(AD_OS2_GPIO_PORT, &GPIO_InitStruct);
	 
	GPIO_InitStruct.Pin = AD_SPI_MISO_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(AD_SPI_MISO_GPIO_PORT, &GPIO_InitStruct);
	 

    
	ad7606_SetOS(0);
	ad7606_Reset();
	AD_CONVST_HIGH();			/* CONVST脚设置为高电平 */	
} 

void ad7606_SetOS(uint8_t _ucMode)
{
	if (_ucMode == 1)
	{
		AD_OS2_0();
		AD_OS1_0();
		AD_OS0_1();
	}
	else if (_ucMode == 2)
	{
		AD_OS2_0();
		AD_OS1_1();
		AD_OS0_0();
	}
	else if (_ucMode == 3)
	{
		AD_OS2_0();
		AD_OS1_1();
		AD_OS0_1();
	}
	else if (_ucMode == 4)
	{
		AD_OS2_1();
		AD_OS1_0();
		AD_OS0_0();
	}
	else if (_ucMode == 5)
	{
		AD_OS2_1();
		AD_OS1_0();
		AD_OS0_1();
	}
	else if (_ucMode == 6)
	{
		AD_OS2_1();
		AD_OS1_1();
		AD_OS0_0();
	}
	else	/* 按0处理 */
	{
		AD_OS2_0();
		AD_OS1_0();
		AD_OS0_0();
	}
}
void ad7606_Reset(void)
{
	/* AD7606是高电平复位，要求最小脉宽50ns */
	
	AD_RESET_LOW();
	
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	
	AD_RESET_LOW();
}



void ad7606_StartRecord(void)
{
	//ad7606_Reset();	/* 复位硬件 */

	ad7606_StartConv();				/* 启动采样，避免第1组数据全0的问题 */

	g_tAD.usRead = 0;				/* 必须在开启TIM2之前清0 */
	g_tAD.usWrite = 0;
}

void ad7606_StartConv(void)
{
	/* 上升沿开始转换，低电平持续时间至少25ns  */
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();	/* 连续执行2次，低电平约50ns */
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	
	AD_CONVST_HIGH();
}



void ad7606_IRQSrc(void)
{
	uint8_t i;
	uint16_t usReadValue;


	/* 读取数据 
	示波器监测，CS低电平持续时间 35us 
	*/
	AD_CS_LOW();
	for (i = 0; i < CH_NUM; i++)
	{
		usReadValue = ad7606_ReadBytes();	
		if (g_tAD.usWrite < FIFO_SIZE)
		{
			g_tAD.usBuf[g_tAD.usWrite] = usReadValue;
			++g_tAD.usWrite;
		}
	}
	g_tAD.usWrite = 0;	
	
	AD_CS_HIGH();
	ad7606_StartConv();
}

uint16_t ad7606_ReadBytes(void)
{
	uint16_t usData = 0;
	usData = MySPI_ReceiveData();

  /* Return the shifted data */
  return usData;
}

uint16_t MySPI_ReceiveData(void)	  
{ 	 
	uint8_t count=0; 	  
	uint16_t Num=0; 
	AD_CSK_HIGH();	
	for(count=0;count<16;count++)//读出16位数据
	{
		Num<<=1;
		AD_SCK_LOW();	//下降沿有效
		if(AD_MISO_IN)Num++;
		AD_CSK_HIGH();
	}
	return(Num);
}


