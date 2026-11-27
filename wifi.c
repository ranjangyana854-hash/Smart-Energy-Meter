#include "gpio.h"
#include "stm32f401rbtx.h"
#include "lcd.h"
#include "systick.h"
#include "wifi.h"
#include "usart6.h"

char server[100];
char sedata[200]="AT\r\n";
char redata[100];
int length;
char *check;



void cleardata(){
	int i;
	for(i=0;i<200;i++){
		redata[i]=0;
	}
}
int countstr(char arr[]){
	int i;
	for(i=0;arr[i];i++);
	return i;
}


void wifi_init(){
	  at:out_string(sedata, 4,1000);
	  HAL_UART_Receive(&huart6, redata, 20, 1000);
	  check=strstr(redata,"OK");
	  if(check!='\0'){
		  my_lcd_write_str("AT OK");
	  }
	  else
		  goto at;

	  at1:cleardata();

	  HAL_UART_Transmit(&huart6,"AT+RST\r\n", 8,1000);
	  HAL_UART_Receive(&huart6, redata, 20, 1000);
	  check=strstr(redata,"OK");
	 	  if(check!='\0'){
	 	     my_lcd_write_cmd(0x01);
	 		 my_lcd_write_str("AT RST OK");
	 	  }
	 	  else
	 		  goto at1;


	  at2:cleardata();

	  length=countstr("AT+CWMODE=3\r\n");
	  HAL_UART_Transmit(&huart6,"AT+CWMODE=3\r\n",length,1000);
	  HAL_UART_Receive(&huart6, redata, 20, 1000);
	  check=strstr(redata,"OK");
	 	 	  if(check!='\0'){
	 	 	     my_lcd_write_cmd(0x01);
	 	 		 my_lcd_write_str("AT MODE OK");
	 	 	  }
	 	 	  else
	 	 		  goto at2;

	   l1:cleardata();

	   length=countstr("AT+CWJAP=\"KMLearnX-2.4G\",\"9963111084\"\r\n");
	   HAL_UART_Transmit(&huart6,"AT+CWJAP=\"KMLearnX-2.4G\",\"9963111084\"\r\n",length,3000);
	   HAL_UART_Receive(&huart6, redata, 100, 3000);

	   check=strstr(redata,"OK");
    	 if(check!='\0'){
    	    my_lcd_write_cmd(0x01);
    	 my_lcd_write_str("AT jap OK");
    	 }
    	 else{
    		 goto l1;
    	 }

	   cleardata();
}

void server_send(int temp){
	//s1:cleardata();
	length=countstr("AT+CIPSTART=\"TCP\",\"142.93.218.33\",80\r\n");
	      HAL_UART_Transmit(&huart6,"AT+CIPSTART=\"TCP\",\"142.93.218.33\",80\r\n",length,10);
	      HAL_UART_Receive(&huart6, redata, 100, 700);
	      print_time();
	      /*check=strstr(redata,"OK");
	         	 if(check!='\0'){
	         	    my_lcd_write_cmd(0x80);
	         	 my_lcd_write_str("Cipstart  OK");
	         	 }
	         	 else{
	         		// goto s1;
	         	 }*/
	      cleardata();

	  length=countstr("AT+CIPSEND=70\r\n");
	      HAL_UART_Transmit(&huart6,"AT+CIPSEND=37\r\n",length,10);
	      HAL_UART_Receive(&huart6, redata, 100, 700);
	      print_time();
	     // check=strstr(redata,"OK");
	      	         	/* if(check!='\0'){
	      	         	    my_lcd_write_cmd(0x80);
	      	         	 my_lcd_write_str("Cipsend  OK");
	      	         	 }*/


	      cleardata();
	      sprintf(server,"GET /page.php?temp=%d&hum=7&dev=7\r\n",temp);
	          length=countstr("GET /page.php?temp=30&hum=7&dev=7\r\n");
	                 HAL_UART_Transmit(&huart6,server,length,10);
	                 HAL_UART_Receive(&huart6, redata, 100, 700);
	                 	print_time();

	            /*     check=strstr(redata,"OK");
  	      	         if(check!='\0'){
  	      	            my_lcd_write_cmd(0x80);
  	      	         my_lcd_write_str("String sent ");
  	      	         }*/
  		              cleardata();
}
