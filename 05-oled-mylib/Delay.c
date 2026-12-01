#include "stm32f10x.h"

void Delay_us(uint32_t us){
	SysTick->LOAD=72*us;
	SysTick->VAL=0;
	SysTick->CTRL=(1<<0)|(1<<2);
	while((SysTick->CTRL&(1<<16))==0){}
	SysTick->CTRL=0;
}

void Delay_ms(uint32_t ms){
	while(ms--)
		Delay_us(1000);
}
