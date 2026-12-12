#include "stm32f10x.h"
#include "Delay.h"

static volatile uint32_t g_ms=0;

void SysTick_Handler(void) { 
	g_ms++;
}

uint32_t GetTick_ms(void){
	return g_ms;
}

void Delay_Init(void){
	SysTick_Config(72000);
}

void Delay_ms(uint32_t ms){
	uint32_t target=GetTick_ms() + ms;
	while(target>GetTick_ms());
}
