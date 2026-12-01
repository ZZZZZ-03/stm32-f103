#include "stm32f10x.h"
#include "Delay.h"

static uint8_t count=0;

void Key_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef button;
	button.GPIO_Pin=GPIO_Pin_5;
	button.GPIO_Mode=GPIO_Mode_IPU;
	button.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&button);
}

uint8_t Key(void){
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)==0&&count==0){
	uint8_t last=GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5);
	Delay_ms(20);
	if(last==GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)){count=1;return 1;}
	else return 0;}
	else if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)==1&&count==1){
		count=0;
		return 0;
	}
	else return 0;
}
