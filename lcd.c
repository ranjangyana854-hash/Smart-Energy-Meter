#include "gpio.h"
#include "stm32f401rbtx.h"
#include "lcd.h"
#include "systick.h"

void my_lcd_pin_init(void){
	 RCC_AHB1ENR |= 0x1<<1;
	 my_gpio_pin_mode(GPIOB,LCD_D4,OUT);
	 my_gpio_pin_mode(GPIOB,LCD_D5,OUT);
   my_gpio_pin_mode(GPIOB,LCD_D6,OUT);
	 my_gpio_pin_mode(GPIOB,LCD_D7,OUT);
	 my_gpio_pin_mode(GPIOB,LCD_RS,OUT);
	 my_gpio_pin_mode(GPIOB,LCD_RW,OUT);
   my_gpio_pin_mode(GPIOB,LCD_EN,OUT);
}

void my_lcd_init(){
	  my_mdelay(20);
		my_lcd_write_cmd(0x33);
		 my_mdelay(1);
		my_lcd_write_cmd(0x32);
		my_lcd_write_cmd(0x0C);
		my_lcd_write_cmd(0x01);

}
void my_lcd_write_cmd(unsigned char ch){

	  my_gpio_write_pin(GPIOB,LCD_RS,RESET);
	  my_gpio_write_pin(GPIOB,LCD_RW,RESET);
		write_high_nibble(ch);
		write_low_nibble(ch);
	
}
void my_lcd_write_data(unsigned char ch){
	  my_gpio_write_pin(GPIOB,LCD_RS,SET);
	  my_gpio_write_pin(GPIOB,LCD_RW,RESET);
		write_high_nibble(ch);
		write_low_nibble(ch);
}
void my_lcd_write_str(char arr[]){
	int i;
	for(i=0;arr[i];i++){
    my_lcd_write_data(arr[i]);
	}
}
void my_lcd_write_cus(char arr[]){
	int i;
	for(i=0;i<8;i++){
    my_lcd_write_data(arr[i]);
	}
}
static void write_high_nibble(unsigned char ch){
	ch=ch>>4;
	my_gpio_write_pin(GPIOB,LCD_D4,RESET);
	my_gpio_write_pin(GPIOB,LCD_D5,RESET);
	my_gpio_write_pin(GPIOB,LCD_D6,RESET);
	my_gpio_write_pin(GPIOB,LCD_D7,RESET);
	my_gpio_write_pin(GPIOB,LCD_D4,ch&(0x1));
	my_gpio_write_pin(GPIOB,LCD_D5,(ch&(0x2))>>1);
	my_gpio_write_pin(GPIOB,LCD_D6,(ch&(0x4))>>2);
	my_gpio_write_pin(GPIOB,LCD_D7,(ch&(0x8))>>3);
	my_gpio_write_pin(GPIOB,LCD_EN,SET);
  my_mdelay(5);
  my_gpio_write_pin(GPIOB,LCD_EN,RESET);
}
static void write_low_nibble(unsigned char ch){
	my_gpio_write_pin(GPIOB,LCD_D4,RESET);
	my_gpio_write_pin(GPIOB,LCD_D5,RESET);
	my_gpio_write_pin(GPIOB,LCD_D6,RESET);
	my_gpio_write_pin(GPIOB,LCD_D7,RESET);
	my_gpio_write_pin(GPIOB,LCD_D4,ch&(0x1));
	my_gpio_write_pin(GPIOB,LCD_D5,(ch&(0x2))>>1);
	my_gpio_write_pin(GPIOB,LCD_D6,(ch&(0x4))>>2);
	my_gpio_write_pin(GPIOB,LCD_D7,(ch&(0x8))>>3);
	my_gpio_write_pin(GPIOB,LCD_EN,SET);
  my_mdelay(5);
  my_gpio_write_pin(GPIOB,LCD_EN,RESET);
}
