

//***************************************BASE ADDRESSES****************************************

#define RCC_BASEADDRESS 0x40023800
#define GPIOA_BASEADDRESS 0x40020000
#define GPIOB_BASEADDRESS 0x40020400 
#define GPIOC_BASEADDRESS 0x40020800 
#define GPIOH_BASEADDRESS 0x40021C00 
#define STK_BASEADDRESS 0xE000E010
#define NVIC_BASEADDRESS 0xE000E100
#define SYSCFG_BASEADDRESS 0x40013800 
#define EXTI_BASEADDRESS 0x40013C00
#define ADC_BASEADDRESS 0x40012000 
#define TIM2_BASEADDRESS 0x40000000 
#define TIM3_BASEADDRESS 0x40000400 
#define USART1_BASEADDRESS 0x40011000
#define USART2_BASEADDRESS 0x40004400
#define USART6_BASEADDRESS 0x40011400
#define DMA2_BASEADDRESS 0x40026400
#define I2C1_BASEADDRESS 0x40005400
#define SPI1_BASEADDRESS 0x40013000 

//***************************************RCC ADDRESSESS******************************************
#define RCC_AHB1ENR *(volatile int *)(RCC_BASEADDRESS + 0x30)
#define RCC_AHB2ENR *(volatile int *)(RCC_BASEADDRESS + 0x34)
#define RCC_APB1ENR *(volatile int *)(RCC_BASEADDRESS + 0x40)
#define RCC_APB2ENR *(volatile int *)(RCC_BASEADDRESS + 0x44)
	
//***************************************GPIO MODER******************************************
#define GPIOA_MODER *(volatile int *)(GPIOA_BASEADDRESS + 0x00)
#define GPIOB_MODER *(volatile int *)(GPIOB_BASEADDRESS + 0x00)
#define GPIOC_MODER *(volatile int *)(GPIOC_BASEADDRESS + 0x00)
	
//***************************************GPIO OTYPER ******************************************
#define GPIOA_OTYPER *(volatile int *)(GPIOA_BASEADDRESS +  0x04)
#define GPIOB_OTYPER *(volatile int *)(GPIOB_BASEADDRESS +  0x04)
#define GPIOC_OTYPER *(volatile int *)(GPIOC_BASEADDRESS +  0x04)
	
//***************************************GPIO PUPDR******************************************
#define GPIOA_PUPDR *(volatile int *)(GPIOA_BASEADDRESS + 0x0C)
#define GPIOB_PUPDR *(volatile int *)(GPIOB_BASEADDRESS + 0x0C)
#define GPIOC_PUPDR *(volatile int *)(GPIOC_BASEADDRESS + 0x0C)

//***************************************GPIO IDR******************************************
#define GPIOA_IDR *(volatile int *)(GPIOA_BASEADDRESS +  0x10)
#define GPIOB_IDR *(volatile int *)(GPIOB_BASEADDRESS +  0x10)
#define GPIOC_IDR *(volatile int *)(GPIOC_BASEADDRESS +  0x10)

//***************************************GPIO ODR******************************************
#define GPIOA_ODR *(volatile int *)(GPIOA_BASEADDRESS +  0x14)
#define GPIOB_ODR *(volatile int *)(GPIOB_BASEADDRESS +  0x14)
#define GPIOC_ODR *(volatile int *)(GPIOC_BASEADDRESS +  0x14)
	
//***************************************GPIO AFRL******************************************
#define GPIOA_AFRL *(volatile int *)(GPIOA_BASEADDRESS +  0x20)
#define GPIOB_AFRL *(volatile int *)(GPIOB_BASEADDRESS +  0x20)
#define GPIOC_AFRL *(volatile int *)(GPIOC_BASEADDRESS +  0x20)
	
//***************************************GPIO AFRH******************************************
#define GPIOA_AFRH *(volatile int *)(GPIOA_BASEADDRESS +  0x24)
#define GPIOB_AFRH *(volatile int *)(GPIOB_BASEADDRESS +  0x24)
#define GPIOC_AFRH *(volatile int *)(GPIOC_BASEADDRESS +  0x24)

//***************************************SYSTICK******************************************
#define STK_CTRL *(volatile int *)(STK_BASEADDRESS +  0x00)
#define STK_LOAD *(volatile int *)(STK_BASEADDRESS +  0x04)
#define STK_VAL *(volatile int *)(STK_BASEADDRESS +  0x08)
#define STK_CALIB *(volatile int *)(STK_BASEADDRESS +  0x0C)
	
//***************************************SYSCONFIG******************************************

#define SYSCFG_EXTICR1 *(volatile int *)(SYSCFG_BASEADDRESS +  0x08)
#define SYSCFG_EXTICR2 *(volatile int *)(SYSCFG_BASEADDRESS +  0x0C)
#define SYSCFG_EXTICR3 *(volatile int *)(SYSCFG_BASEADDRESS +  0x10)

//***************************************  EXTI  ******************************************

#define EXTI_IMR *(volatile int *)(EXTI_BASEADDRESS +  0x00)
#define EXTI_RTSR *(volatile int *)(EXTI_BASEADDRESS +  0x08)
#define EXTI_FTSR *(volatile int *)(EXTI_BASEADDRESS +  0x0C)
#define EXTI_PR *(volatile int *)(EXTI_BASEADDRESS +  0x14)


//***************************************  NVIC  ******************************************
#define NVIC_ISER0 *(volatile int *)(NVIC_BASEADDRESS )
#define NVIC_ISER1 *(volatile int *)(NVIC_BASEADDRESS + 0x04)
#define NVIC_ISER2 *(volatile int *)(NVIC_BASEADDRESS + 0x08)
#define NVIC_ISER3 *(volatile int *)(NVIC_BASEADDRESS + 0x0C)
#define NVIC_ISER4 *(volatile int *)(NVIC_BASEADDRESS + 0x10)
#define NVIC_ISER5 *(volatile int *)(NVIC_BASEADDRESS + 0x14)
#define NVIC_ISER6 *(volatile int *)(NVIC_BASEADDRESS + 0x18)
#define NVIC_ISER7 *(volatile int *)(NVIC_BASEADDRESS + 0x1C)
	
//********************************************   ADC   ***************************************


//********** ADC_SR *************
#define ADC_SR *(volatile int *)(ADC_BASEADDRESS + 0x00)

//********** ADC_CR *************
#define ADC_CR1 *(volatile int *)(ADC_BASEADDRESS + 0x04)
#define ADC_CR2 *(volatile int *)(ADC_BASEADDRESS + 0x08)

//********** ADC_DR *************
#define ADC_DR *(volatile int *)(ADC_BASEADDRESS + 0x4c)

//********** ADC_SQR *************
#define ADC_SQR1 *(volatile int *)(ADC_BASEADDRESS + 0x2C)
#define ADC_SQR2 *(volatile int *)(ADC_BASEADDRESS + 0x30)
#define ADC_SQR3 *(volatile int *)(ADC_BASEADDRESS + 0x34)
	
//********** ADC_SMPR *************
#define ADC_SMPR1 *(volatile int *)(ADC_BASEADDRESS + 0x0C)
#define ADC_SMPR2 *(volatile int *)(ADC_BASEADDRESS + 0x10)
	
//********** ADC_WATCHDOG *************
#define ADC_HTR *(volatile int *)(ADC_BASEADDRESS + 0x24)
#define ADC_LTR *(volatile int *)(ADC_BASEADDRESS + 0x28)

//********************************************   TIMERS   ***************************************
#define TIM2_CR1 *(volatile int *)(TIM2_BASEADDRESS + 0x00)
#define TIM2_CR2 *(volatile int *)(TIM2_BASEADDRESS + 0x04)
#define TIM2_DIER *(volatile int *)(TIM2_BASEADDRESS + 0x0C)
#define TIM2_SR *(volatile int *)(TIM2_BASEADDRESS + 0x10)
#define TIM2_CNT *(volatile int *)(TIM2_BASEADDRESS + 0x24)
#define TIM2_PSC *(volatile int *)(TIM2_BASEADDRESS + 0x28)
#define TIM2_ARR *(volatile int *)(TIM2_BASEADDRESS + 0x2C)

//********************************************   USART-1  ***************************************
#define USART1_SR *(volatile int *)(USART1_BASEADDRESS + 0x00)
#define USART1_DR *(volatile int *)(USART1_BASEADDRESS + 0x04)
#define USART1_BRR *(volatile int *)(USART1_BASEADDRESS + 0x08)
#define USART1_CR1 *(volatile int *)(USART1_BASEADDRESS + 0x0C)
#define USART1_CR2 *(volatile int *)(USART1_BASEADDRESS + 0x10)
#define USART1_CR3 *(volatile int *)(USART1_BASEADDRESS + 0x14)

//********************************************   USART-2  ***************************************
#define USART2_SR *(volatile int *)(USART2_BASEADDRESS + 0x00)
#define USART2_DR *(volatile int *)(USART2_BASEADDRESS + 0x04)
#define USART2_BRR *(volatile int *)(USART2_BASEADDRESS + 0x08)
#define USART2_CR1 *(volatile int *)(USART2_BASEADDRESS + 0x0C)
#define USART2_CR2 *(volatile int *)(USART2_BASEADDRESS + 0x10)
#define USART2_CR3 *(volatile int *)(USART2_BASEADDRESS + 0x14)
	
//********************************************   USART-6  ***************************************
#define USART6_SR *(volatile int *)(USART6_BASEADDRESS + 0x00)
#define USART6_DR *(volatile int *)(USART6_BASEADDRESS + 0x04)
#define USART6_BRR *(volatile int *)(USART6_BASEADDRESS + 0x08)
#define USART6_CR1 *(volatile int *)(USART6_BASEADDRESS + 0x0C)
#define USART6_CR2 *(volatile int *)(USART6_BASEADDRESS + 0x10)
#define USART6_CR3 *(volatile int *)(USART6_BASEADDRESS + 0x14)
	
//********************************************   DMA2_str0  ***************************************
#define DMA2_STREAM0_CR *(volatile int *)(DMA2_BASEADDRESS + 0x10)
#define DMA2_STREAM0_NDTR *(volatile int *)(DMA2_BASEADDRESS + 0x14)
#define DMA2_STREAM0_PAR *(volatile int *)(DMA2_BASEADDRESS + 0x18)
#define DMA2_STREAM0_MOAR *(volatile int *)(DMA2_BASEADDRESS + 0x1C)
	

//********************************************   I2C1  ***************************************

#define I2C1_CR1 *(volatile int *)(I2C1_BASEADDRESS + 0x00)
#define I2C1_CR2 *(volatile int *)(I2C1_BASEADDRESS + 0x04)
#define I2C1_OAR1 *(volatile int *)(I2C1_BASEADDRESS + 0x08)
#define I2C1_OAR2 *(volatile int *)(I2C1_BASEADDRESS + 0x0C)
#define I2C1_DR *(volatile int *)(I2C1_BASEADDRESS + 0x10)
#define I2C1_SR1 *(volatile int *)(I2C1_BASEADDRESS + 0x14)
#define I2C1_SR2 *(volatile int *)(I2C1_BASEADDRESS + 0x18)
#define I2C1_CCR *(volatile int *)(I2C1_BASEADDRESS + 0x1C)
#define I2C1_TRISE *(volatile int *)(I2C1_BASEADDRESS + 0x20)

//********************************************   SPI  ***************************************

#define SPI1_CR1 *(volatile int *)(SPI1_BASEADDRESS + 0x00)
#define SPI1_CR2 *(volatile int *)(SPI1_BASEADDRESS + 0x04)
#define SPI1_SR *(volatile int *)(SPI1_BASEADDRESS + 0x08) 
#define SPI1_DR *(volatile int *)(SPI1_BASEADDRESS + 0x0C)
#define SPI1_CRCPR *(volatile int *)(SPI1_BASEADDRESS + 0x10)
#define SPI1_RXCRCR *(volatile int *)(SPI1_BASEADDRESS + 0x14)
#define SPI1_TXCRCR *(volatile int *)(SPI1_BASEADDRESS + 0x18)





