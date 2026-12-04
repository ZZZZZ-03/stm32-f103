#include "stm32f10x.h"
#include "Motor.h"

void Motor_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef m;
	m.GPIO_Mode=GPIO_Mode_Out_PP;
	m.GPIO_Pin=GPIO_Pin_8|GPIO_Pin_9;
	m.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&m);
}

void Motor_SetSpeed(int8_t speed){
	if(speed<0){
		GPIO_SetBits(GPIOA,GPIO_Pin_8);
		GPIO_ResetBits(GPIOA,GPIO_Pin_9);
		speed=-speed;
	}
	else if(speed>0){
		GPIO_SetBits(GPIOA,GPIO_Pin_9);
		GPIO_ResetBits(GPIOA,GPIO_Pin_8);
	}
	TIM_SetCompare1(TIM2,speed*36);
}
