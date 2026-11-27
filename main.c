#include "stm32f401rbtx.h"
#include "gpio.h"
#include "systick.h"
#include "lcd.h"
#include <stdio.h>
#include "usart6.h"


#include <stdint.h>
#include <math.h>

#define N         1625                  // 10 cycles of 50 Hz per channel
#define V_SCALE   (230.0f / 612.0f)     // voltage calibration
#define I_OFFSET  2240.0f               // zero-current level
#define NOISE     10.0f                 // counts with no load
#define TURNS     1.0f                  // wire passes through the clamp
#define I_PER_COUNT (3.3f / 4095.0f / 22.0f * 2000.0f / TURNS)

volatile uint16_t raw_v, raw_i;
volatile float vrms_volts, amps, va, watts, pf;
double joules = 0;
volatile float kwh = 0;

char lcd[30];
int frames;

uint64_t v_sumsq;  uint32_t v_sum;  int v_n;
float    i_sumsq;  int i_n;
float    v_mean = 2048.0f;          // voltage offset, updated every window
float    v_inst, p_sum;
int ch = 0;                         // 0 = voltage next, 1 = current next



//***** wifi declarations 
void clear_array(char arr[],int size);
int str_str(char arr[],char sub[]);
void wifi_init();
void server_send(float,float,float,float,float);


int main(){
	
	//*************  LCD initialization *************//
	my_systick_init();
	my_lcd_pin_init();
	my_lcd_init();
	
	//**************** WIFI ************//
	usart6_init();
	USART6_BRR = 0X8A;        //USART_DIV value for 115200 baud rate
	USART6_CR1 |= (1<<13);    //Enabled usart
	USART6_CR1 |= (1<<2);     //Receiver Enable
	USART6_CR1 |= (1<<3);     //Transmitter Enable
	USART6_CR1 |= (1<<5);     //Reciever Interrupt Enable
	NVIC_ISER2 |= (1<<7);     //Usart handler Function Enabled

	//**************  ADC ****************//
	
	RCC_APB2ENR |= (1<<8);                 // ADC1 clock
	my_gpio_init(GPIOA);
	my_gpio_pin_mode(GPIOA, 0, ANL);       // PA0 voltage
	my_gpio_pin_mode(GPIOA, 1, ANL);       // PA1 current
	ADC_SQR1  = (1<<20);                   // 2 conversions
	ADC_SQR3  = (0<<0) | (1<<5);           // ch0 then ch1
	ADC_SMPR2 |= (0x7<<0) | (0x7<<3);      // 480 cycles both
	ADC_CR1   |= (1<<8) | (1<<5);          // scan + EOC interrupt
	ADC_CR2   |= (1<<10) | (1<<1);         // EOC each channel + continuous
	ADC_CR2   |= (1<<0);                   // ADC on
	ADC_CR2   |= (1<<30);                  // start
	NVIC_ISER0 |= (1<<18);                 // enable ADC interrupt
	
	wifi_init();
	
	while(1){
		my_lcd_write_cmd(0x01);
		
		for(frames=0;frames<5;frames++){
		my_mdelay(500);
		my_lcd_write_cmd(0x80);
		sprintf(lcd,"Voltage-%0.1fv",vrms_volts);
		my_lcd_write_str(lcd);
		my_lcd_write_cmd(0xC0);
		sprintf(lcd,"Current-%0.1fA",amps);
		my_lcd_write_str(lcd);
		}
		
		my_lcd_write_cmd(0x01);
		
		for(frames=0;frames<5;frames++){
		my_mdelay(500);
		//my_lcd_write_cmd(0x01);
		my_lcd_write_cmd(0x80);
		sprintf(lcd,"Power->%0.1fw   ",watts);
		my_lcd_write_str(lcd);
		my_lcd_write_cmd(0xC0);
		sprintf(lcd,"pf-%0.1f  kwh-%0.1f",pf,kwh);
		my_lcd_write_str(lcd);
		}
		server_send(vrms_volts,amps,watts,pf,kwh);
	}
}

void ADC_IRQHandler(){
	if(ch == 0){                           // voltage sample
		raw_v = ADC_DR;
		v_inst = raw_v - v_mean;           // instantaneous voltage (counts)
		v_sum   += raw_v;
		v_sumsq += (uint32_t)raw_v * raw_v;
		if(++v_n >= N){
			float mean = (float)v_sum / N;
			float var  = (float)v_sumsq / N - mean * mean;
			if(var < 0) var = 0;
			vrms_volts = sqrtf(var) * V_SCALE;
			v_mean = mean;
			v_sum = 0; v_sumsq = 0; v_n = 0;
		}
		ch = 1;
	}
	else{                                  // current sample
		float x;
		raw_i = ADC_DR;
		x = raw_i - I_OFFSET;              // instantaneous current (counts)
		i_sumsq += x * x;
		p_sum   += v_inst * x;             // power accumulator
		if(++i_n >= N){
			float irms  = sqrtf(i_sumsq / N);
			float clean = (irms > NOISE) ? sqrtf(irms*irms - NOISE*NOISE) : 0.0f;
			amps  = clean * 3.3f / 4095.0f / 22.0f * 2000.0f / TURNS;
			va    = vrms_volts * amps;                       // apparent power (VA)
			watts = (p_sum / N) * V_SCALE * I_PER_COUNT;     // real power (W)
			pf    = (va > 1.0f) ? watts / va : 0.0f;         // power factor
			if(watts > 0) joules += watts * 0.2;   // watts x seconds
			kwh = joules / 3600000.0;              // 1 kWh = 3,600,000 J
			i_sumsq = 0; p_sum = 0; i_n = 0;
		}
		ch = 0;
	}
}


char RD[500]="";   //Response string
int inx;          //Index of receiving string
int check;       //To check the string found or not
char server[200];   //string for temperature command
int AD;          //contains the temperature
int one;    //To print Connection only one time


//*************************** WIFI FUNCTIONS ********************

void wifi_init(){
	//************  1st Command AT ***********************//	
	
out_string("AT\r\n");
my_mdelay(3000);
check=str_str(RD,"OK");
clear_array(RD,500);
inx=0;
if(check==1){
	my_lcd_write_str("OK Found");
	my_lcd_write_cmd(0xc0);
	my_lcd_write_str("AT worked");
	check=0;
}

//************  2nd Command AT+RST  ***********************//	

out_string("AT+RST\r\n");
my_mdelay(3000);
inx=0;
check=str_str(RD,"OK");
clear_array(RD,500);
if(check==1){
	my_lcd_write_cmd(0x01);
	my_lcd_write_str("OK Found");
	my_lcd_write_cmd(0xc0);
	my_lcd_write_str("AT RST Done");
	check=0;
}

//************  3rd Command AT+CWMODE=3  ***********************//	

out_string("AT+CWMODE=3\r\n");
my_mdelay(3000);
inx=0;
check=str_str(RD,"OK");
clear_array(RD,500);
if(check==1){
	my_lcd_write_cmd(0x01);
	my_lcd_write_str("OK Found");
	my_lcd_write_cmd(0xc0);
	my_lcd_write_str("AT CW MODE Done");
	check=0;
}

//************  4th Command AT+CWJAP (to connect wifi with Access Point)  ***********************//	

out_string("AT+CWJAP=\"KKMENS-5FLOOR-2.4G\",\"kkhostel@500\"\r\n");
my_mdelay(3000);
inx=0;
check=str_str(RD,"CONNECTED");
clear_array(RD,500);
if(check==1){
	my_lcd_write_cmd(0x01);
	my_lcd_write_str("WIFI Connected");
	my_lcd_write_cmd(0xc0);
	my_lcd_write_str("ZEN ON FIRE");
	check=0;
}
my_mdelay(3000);
}


void server_send(float volts,float amps,float watts,float pf,float kwh){
	
out_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
KM_Delay_ms(1000);

	inx=0;


//************  7th Command AT+CIPSEND (To Tell length of string)  ***********************//	


out_string("AT+CIPSEND=150\r\n");
KM_Delay_ms(1000);
	inx=0;

	
//************  FINAL STRING Command PUSH(GET)[sending string to server with temperature]  ***********************//	

sprintf(server, "GET /update?api_key=OQMPR8C6MGHXM5L1&field1=%.1f&field2=%.2f&field3=%.1f&field4=%.2f&field5=%.4f\r\n", volts, amps, watts, pf, kwh);out_string(server);
	clear_array(RD,500);
	inx=0;

  }




//******************************* STR_STR ************************//


int str_str(char arr[],char sub[]){
	int i,j,check=0,length=0;
	for(i=0;sub[i];i++){
	length++;}
	for(i=0;i<500;i++){
		for(j=0;sub[j];j++){
			if(arr[i+j]!=sub[j])
				break;
			check++;
		}
		if(check==length){
			return 1;
		}
		check=0;
	}
	return -1;
}

//******************************* CLEAN_BUFFER ************************//

void clear_array(char arr[],int size){
	int i;
	for(i=0;i<size;i++){
		arr[i]='\0';
	}
}

//*************** USART 6 Handler *******************//

void USART6_IRQHandler(){
	RD[inx]=USART6_DR;
	inx++;
}
