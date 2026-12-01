#include "stm32f10x.h"                   
#include "Delay.h"
#include "LED.h"

int main(void) 
{
	SysTick_Config(72000);
	LED_Init();
	int8_t i=1;
	uint8_t t=20;
	int8_t l=1;
	while(1){
		while(i){
			uint32_t x=GetTick_ms()+80;
			uint32_t last=GetTick_ms();
			uint8_t d=i;
			uint8_t s=1;
			while(x>=GetTick_ms()){
				if(last+1<=GetTick_ms()){
					last=GetTick_ms();
					if(s<=t-d){GPIO_ResetBits(GPIOA,GPIO_Pin_0);}
					else {GPIO_SetBits(GPIOA,GPIO_Pin_0);}
					s++;
					if(s>t){s=1;}
				}
			}
			if(i>=20){l=-1;}
			if(i<=1){l=1;}
			i+=l;
		}
	}
}
