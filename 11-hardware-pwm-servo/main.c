#include "stm32f10x.h"                  
#include "Delay.h"
#include "LED.h"
#include "OLED.h"

int16_t ccr=500;
int16_t dir=10;
volatile int16_t speed=30;

void EXTI0_IRQHandler(void){
	if(EXTI_GetITStatus(EXTI_Line0)==SET){
		static uint32_t last_ms_N=0;
		if(GetTick_ms()-last_ms_N >=20){
		last_ms_N=GetTick_ms();
		if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==1){
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==1){
				speed++;
				if(speed>99){speed=99;}
			}
			else{
				speed--;
				if(speed<1){speed=1;}
			}
		}
	}
}
	EXTI_ClearITPendingBit(EXTI_Line0);
}

int main(void) 
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	LED_Init();
	OLED_Init();
	OLED_Clear();
	Delay_Init();
	
	TIM_TimeBaseInitTypeDef t;
	t.TIM_Prescaler=71;
	t.TIM_Period=19999;
	t.TIM_CounterMode=TIM_CounterMode_Up;
	t.TIM_ClockDivision=TIM_CKD_DIV1;
	t.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&t);
	TIM_Cmd(TIM2,ENABLE);
	
	TIM_OCInitTypeDef oc;
	oc.TIM_OCMode=TIM_OCMode_PWM1;
	oc.TIM_OutputState=ENABLE;
	oc.TIM_Pulse=500;
	oc.TIM_OCPolarity=TIM_OCPolarity_High;
	TIM_OC1Init(TIM2,&oc);
	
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
		TIM_SetCompare1(TIM2,ccr);
		ccr+=dir;
		OLED_ShowNum(1,1,ccr,4 );
		OLED_ShowNum(2,1,speed,2);
		if(ccr>=2500){
			ccr=500;
			TIM_SetCompare1(TIM2,ccr);
			Delay_ms(1000);
		}
		Delay_ms(speed);
		
	}
}
