#include "stm32f401rbtx.h"
#include "gpio.h"
#include "usart6.h" 

void usart6_init(){
	 my_gpio_init(GPIOC);
	RCC_APB2ENR |= (1<<5);
	
	my_gpio_pin_mode(GPIOC,6,ALT);
	my_gpio_pin_mode(GPIOC,7,ALT);
	
	GPIOC_AFRL |= (0x8<<24);
	GPIOC_AFRL |= (0x8<<28);
	
}

void usart6_outchar(unsigned char ch){
	while( (USART6_SR & (1<<7))==0);   //checking TXE
	USART6_DR=ch;
}

void out_string(char arr[]){
	int i=0;
	while(arr[i]){
		usart6_outchar(arr[i]);
		i++;	
	}
}
unsigned char usart6_inchar_blocking(){
	while((USART6_SR & (1<<5))==0);   //checking RXNE
	return USART6_DR;
}
unsigned char usart6_inchar_unblock(){
	if((USART6_SR & (1<<5))){   //checking RXNE
	return USART6_DR; 
	}
	return -1;
}

unsigned char usart6_inchar_timeout(int time){
	int i=time;
	while(i){
	if((USART6_SR & (1<<5))){   //checking RXNE
	return USART6_DR;	}
		i--;
}
	return -1;
}