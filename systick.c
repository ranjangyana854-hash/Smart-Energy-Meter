#include "stm32f401rbtx.h"
#include "systick.h"
int zafi=0;
void SysTick_Handler(){
	zafi++;
}  

void KM_Delay_ms(int delay){
	int i;
	for(i=0;i<delay*1000;i++);
}
void my_systick_init(void){
	STK_CTRL |= (0x1<<2);
	STK_CTRL |= (0x1);
}
void my_mdelay(int delay){
	STK_LOAD= (16000*delay)-1;
	STK_VAL=0;
	while((STK_CTRL & (1<<16))==0);
}
void my_udelay(int delay){
	STK_LOAD= (16*delay)-1;
	STK_VAL=0;
	while((STK_CTRL & (1<<16))==0);
}
void my_mdelay_it(int delay){
	int temp;
	STK_CTRL |= (0x1<<1);
	STK_VAL=0;
	STK_LOAD= 16000-1;
	temp=zafi+delay;
	while(zafi<temp);
}
void my_udelay_it(int delay){
	int temp;
	STK_CTRL |= (0x1<<1);
	STK_VAL=0;
	STK_LOAD= 16-1;
	temp=zafi+delay;
	while(zafi<temp);
}
