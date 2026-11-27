#include "gpio.h"
#include "stm32f401rbtx.h"

void my_gpio_init(int port){
	switch(port)
		{
		case GPIOA : RCC_AHB1ENR |= SET;
			break;
		case GPIOB : RCC_AHB1ENR |= SET<<1;
			break;
			case GPIOC : RCC_AHB1ENR |= SET<<2;
			break;
		}
	}
void my_gpio_pin_mode(int port,int pin,int mode){
	switch(port){
		case GPIOA : 
			switch(mode){
				case OUT : GPIOA_MODER &= ~(0x3<<(2*pin));
				           GPIOA_MODER |= (SET<<(2*pin));
			 	           break;
				case IN : GPIOA_MODER &= ~(0x3<<(2*pin));
				          GPIOA_PUPDR &= ~(0x3<<(2*pin));
									GPIOA_PUPDR |= (SET<<(2*pin));
				          break;
				case ALT :GPIOA_MODER &= ~(0x3<<(2*pin));
				           GPIOA_MODER |= (0x2<<(2*pin));
			 	           break;
				case ANL :GPIOA_MODER |= (0x3<<(2*pin));
			 	           break;
			}
			break;
			case GPIOB : 
			switch(mode){
				case OUT : GPIOB_MODER &= ~(0x3<<(2*pin));
				           GPIOB_MODER |= (SET<<(2*pin));
			 	           break;
				case IN : GPIOB_MODER &= ~(0x3<<(2*pin));
				          GPIOB_PUPDR &= ~(0x3<<(2*pin));
									GPIOB_PUPDR |= (SET<<(2*pin));
				          break;
				case ALT :GPIOB_MODER &= ~(0x3<<(2*pin));
				           GPIOB_MODER |= (0x2<<(2*pin));
			 	           break;
				case ANL :GPIOB_MODER |= (0x3<<(2*pin));
			 	           break;
			}
			break;
			case GPIOC : 
			switch(mode){
				case OUT : GPIOC_MODER &= ~(0x3<<(2*pin));
				           GPIOC_MODER |= (SET<<(2*pin));
			 	           break;
				case IN : GPIOC_MODER &= ~(0x3<<(2*pin));
				          GPIOC_PUPDR &= ~(0x3<<(2*pin));
									GPIOC_PUPDR |= (SET<<(2*pin));
				          break;
				case ALT :GPIOC_MODER &= ~(0x3<<(2*pin));
				           GPIOC_MODER |= (0x2<<(2*pin));
			 	           break;
				case ANL :GPIOC_MODER |= (0x3<<(2*pin));
			 	           break;
			}
			break;
	}
}

void my_gpio_write_pin(int port,int pin,int data){
	switch(port){
		case GPIOA : switch(data){
			           case 0: GPIOA_ODR &= ~(1<<pin);break;
			           case 1: GPIOA_ODR |= (1<<pin);break;
		            }break;
		case GPIOB : switch(data){
			           case 0: GPIOB_ODR &= ~(1<<pin);break;
			           case 1: GPIOB_ODR |= (1<<pin);break;
		            }break;
		case GPIOC :  switch(data){
			           case 0: GPIOA_ODR &= ~(1<<pin);break;
			           case 1: GPIOA_ODR |= (1<<pin);break;
		            }break;	
	}
}
void my_gpio_toggle(int port,int pin){
	switch(port){
		case GPIOA : GPIOA_ODR ^= (1<<pin);
		             break;
		case GPIOB : GPIOB_ODR ^= (1<<pin);
		             break;
		case GPIOC : GPIOC_ODR ^= (1<<pin);
		             break;
	}
}
int my_gpio_read_pin(int port,int pin){
	switch(port){
		case GPIOA : if(GPIOA_IDR & (1<<pin)){
			           return 1;}
		             return 0;
			      
		case GPIOB :  if(GPIOB_IDR & (1<<pin)){
			           return 1;}
		             return 0;
		case GPIOC :  if(GPIOC_IDR & (1<<pin)){
			           return 1;}
		             return 0;
	}
	return 0;
}
