#include "stm32f10x.h"                   
#include "Delay.h"
#include "LED.h"
#include "OLED.h"

volatile uint8_t speed =80;

void EXTI0_IRQHandler(void){
	if(EXTI_GetITStatus(EXTI_Line0)==SET){
		static uint32_t last_ms_N=0;
		if(GetTick_ms()-last_ms_N >=20){
		last_ms_N=GetTick_ms();
		if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==1){
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==1){
				speed+=20;
				if(speed>120){speed=120;}
			}
			else{
				speed-=20;
				if(speed<20){speed=20;}
			}
		}
	}
}
	EXTI_ClearITPendingBit(EXTI_Line0);
}

int main(void) 
{
	SysTick_Config(72000);
	LED_Init();
	int8_t i=1;
	uint8_t t=20;
	int8_t l=1;
	OLED_Init();
	OLED_Clear();
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource0);
	
	GPIO_InitTypeDef a;
	a.GPIO_Mode=GPIO_Mode_IPU;
	a.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;
	a.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&a);
	
	EXTI_InitTypeDef x;
	x.EXTI_Line=EXTI_Line0;
	x.EXTI_Mode=EXTI_Mode_Interrupt;
	x.EXTI_Trigger=EXTI_Trigger_Rising;
	x.EXTI_LineCmd=ENABLE;
	EXTI_Init(&x);
	
	NVIC_InitTypeDef n;
	n.NVIC_IRQChannel=EXTI0_IRQn;
	n.NVIC_IRQChannelPreemptionPriority=0;
	n.NVIC_IRQChannelSubPriority=0;
	n.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&n);
	
	while(1){
		while(i){
			OLED_ShowNum(1,1,speed,3);
			uint32_t x=GetTick_ms()+speed;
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
