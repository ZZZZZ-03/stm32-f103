#include "stm32f10x.h"
#include "LED.h"

void LED_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef led;
	led.GPIO_Mode=GPIO_Mode_Out_PP;
	led.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_3|GPIO_Pin_8;
	led.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&led);
}
