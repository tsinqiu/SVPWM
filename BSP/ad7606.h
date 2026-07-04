#include "stm32f4xx.h"                  // Device header

/* 每个样本2字节，采集通道 */
#define CH_NUM			8				/* 采集2通道 */
#define FIFO_SIZE		1*1024*2		/* 大小不要超过48K (CPU内部RAM 只有64K) */

/* 定义AD7606的SPI GPIO */

#define AD_SPI_SCK_PIN                   GPIO_PIN_11
#define AD_SPI_SCK_GPIO_PORT             GPIOC
#define AD_SPI_SCK_GPIO_CLK              RCC_AHB1Periph_GPIOE

#define AD_SPI_MISO_PIN                  GPIO_PIN_9
#define AD_SPI_MISO_GPIO_PORT            GPIOC 
#define AD_SPI_MISO_GPIO_CLK             RCC_AHB1Periph_GPIOE

#define AD_CS_PIN                        GPIO_PIN_12
#define AD_CS_GPIO_PORT                  GPIOC
#define AD_CS_GPIO_CLK                   RCC_AHB1Periph_GPIOE

/*　定义AD7606其它的GPIO */
#define AD_RESET_PIN                     GPIO_PIN_10
#define AD_RESET_GPIO_PORT               GPIOC
#define AD_RESET_GPIO_CLK                RCC_AHB1Periph_GPIOE

#define AD_CONVST_PIN                    GPIO_PIN_13
#define AD_CONVST_GPIO_PORT              GPIOC		
#define AD_CONVST_GPIO_CLK               RCC_AHB1Periph_GPIOE

#define AD_RANGE_PIN                     GPIO_PIN_8
#define AD_RANGE_GPIO_PORT               GPIOC		
#define AD_RANGE_GPIO_CLK                RCC_AHB1Periph_GPIOE
//OS没用到
#define AD_OS0_PIN                     GPIO_PIN_4
#define AD_OS0_GPIO_PORT               GPIOC		
#define AD_OS0_GPIO_CLK                RCC_AHB1Periph_GPIOE

#define AD_OS1_PIN                     GPIO_PIN_5
#define AD_OS1_GPIO_PORT               GPIOC		
#define AD_OS1_GPIO_CLK                RCC_AHB1Periph_GPIOE

#define AD_OS2_PIN                     GPIO_PIN_6
#define AD_OS2_GPIO_PORT               GPIOC		
#define AD_OS2_GPIO_CLK                RCC_AHB1Periph_GPIOE

#define AD_OS2_0()						HAL_GPIO_WritePin(AD_OS2_GPIO_PORT,AD_OS2_PIN,GPIO_PIN_RESET)//AD_OS2_PIN
#define AD_OS2_1()						HAL_GPIO_WritePin(AD_OS2_GPIO_PORT,AD_OS2_PIN,GPIO_PIN_SET)//AD_OS2_PIN

#define AD_OS1_0()						HAL_GPIO_WritePin(AD_OS1_GPIO_PORT,AD_OS1_PIN,GPIO_PIN_RESET)
#define AD_OS1_1()						HAL_GPIO_WritePin(AD_OS1_GPIO_PORT,AD_OS1_PIN,GPIO_PIN_SET)

#define AD_OS0_0()						HAL_GPIO_WritePin(AD_OS0_GPIO_PORT,AD_OS0_PIN,GPIO_PIN_RESET)
#define AD_OS0_1()						HAL_GPIO_WritePin(AD_OS0_GPIO_PORT,AD_OS0_PIN,GPIO_PIN_SET)

#define AD_RESET_LOW()					HAL_GPIO_WritePin(AD_RESET_GPIO_PORT,AD_RESET_PIN,GPIO_PIN_RESET)//AD_RESET_PIN
#define AD_RESET_HIGH()					HAL_GPIO_WritePin(AD_RESET_GPIO_PORT,AD_RESET_PIN,GPIO_PIN_SET) //AD_RESET_PIN

#define AD_CONVST_LOW()					HAL_GPIO_WritePin(AD_CONVST_GPIO_PORT,AD_CONVST_PIN,GPIO_PIN_RESET)
#define AD_CONVST_HIGH()				HAL_GPIO_WritePin(AD_CONVST_GPIO_PORT,AD_CONVST_PIN,GPIO_PIN_SET)

#define AD_RANGE_5V()					HAL_GPIO_WritePin(AD_RESET_GPIO_PORT,AD_RANGE_PIN,GPIO_PIN_RESET)
#define AD_RANGE_10V()					HAL_GPIO_WritePin(AD_RESET_GPIO_PORT,AD_RANGE_PIN,GPIO_PIN_SET)

#define AD_CS_LOW()     				HAL_GPIO_WritePin(AD_CS_GPIO_PORT,AD_CS_PIN,GPIO_PIN_RESET)
#define AD_CS_HIGH()     				HAL_GPIO_WritePin(AD_CS_GPIO_PORT,AD_CS_PIN,GPIO_PIN_SET)

#define AD_SCK_LOW()				HAL_GPIO_WritePin(AD_SPI_SCK_GPIO_PORT,AD_SPI_SCK_PIN,GPIO_PIN_RESET)
#define AD_CSK_HIGH()				HAL_GPIO_WritePin(AD_SPI_SCK_GPIO_PORT,AD_SPI_SCK_PIN,GPIO_PIN_SET)

#define AD_MISO_IN					HAL_GPIO_ReadPin(AD_SPI_MISO_GPIO_PORT,AD_SPI_MISO_PIN)



typedef struct
{
	uint16_t usRead;
	uint16_t usWrite;
	uint16_t usCount;
	uint16_t usBuf[FIFO_SIZE];
}FIFO_T;


void AD7606_Init(void);
void ad7606_StartRecord(void);
void ad7606_IRQSrc(void);













