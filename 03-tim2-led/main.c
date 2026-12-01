#include "stm32f10x.h"                  
#include "LED.h"
#include "Delay.h"

void TIM2_IRQHandler(void){
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET){
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
		static uint8_t l=0;
		l=!l;
		GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)l);
	}
}

int main(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	TIM_TimeBaseInitTypeDef t;
	t.TIM_Prescaler=7199;
	t.TIM_Period=9999;
	t.TIM_CounterMode=TIM_CounterMode_Up;
	t.TIM_ClockDivision=TIM_CKD_DIV1;
	t.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&t);
	
	LED_Init();
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	NVIC_InitTypeDef n;
	n.NVIC_IRQChannel=TIM2_IRQn;
	n.NVIC_IRQChannelPreemptionPriority=2;
	n.NVIC_IRQChannelSubPriority=1;
	n.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&n);
	TIM_Cmd(TIM2,ENABLE);
	while(1){
		
	}
}
