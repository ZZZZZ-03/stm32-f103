#include "stm32f10x.h"                  
#include "Delay.h"
#include "LED.h"
#include "OLED.h"


int main(void) 
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	LED_Init();
	OLED_Init();
	OLED_Clear();
	Delay_Init();
	
	TIM_TimeBaseInitTypeDef t2;
	t2.TIM_Prescaler=1-1;
	t2.TIM_Period=65535;
	t2.TIM_CounterMode=TIM_CounterMode_Up;
	t2.TIM_ClockDivision=TIM_CKD_DIV1;
	t2.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM3,&t2);
	
	
	GPIO_InitTypeDef pwmi;
	pwmi.GPIO_Mode=GPIO_Mode_IPD;
	pwmi.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
	pwmi.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&pwmi);
	
	TIM_ICInitTypeDef ic1;
	ic1.TIM_Channel=TIM_Channel_1;
	ic1.TIM_ICPolarity=TIM_ICPolarity_Rising;
	ic1.TIM_ICSelection=TIM_ICSelection_DirectTI;
	ic1.TIM_ICPrescaler=TIM_ICPSC_DIV1;
	ic1.TIM_ICFilter=0xF;
	TIM_ICInit(TIM3,&ic1);
	
	TIM_ICInitTypeDef ic2;
	ic2.TIM_Channel=TIM_Channel_2;
	ic2.TIM_ICPolarity=TIM_ICPolarity_Rising;
	ic2.TIM_ICSelection=TIM_ICSelection_DirectTI;
	ic2.TIM_ICPrescaler=TIM_ICPSC_DIV1;
	ic2.TIM_ICFilter=0xF;
	TIM_ICInit(TIM3,&ic2);
	
	TIM_EncoderInterfaceConfig(TIM3, TIM_EncoderMode_TI12,TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	
	TIM_Cmd(TIM3,ENABLE);
	
	while(1){
		OLED_ShowSignedNum(1, 1, (int16_t)TIM_GetCounter(TIM3), 5);
		OLED_ShowString(2, 1, "A:");
		OLED_ShowNum(2, 3, GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6), 1);
		OLED_ShowString(2, 5, "B:");
		OLED_ShowNum(2, 7, GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_7), 1);

	}
}
