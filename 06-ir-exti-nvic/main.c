#include "stm32f10x.h"                  
#include "LED.h"
#include "Delay.h"
#include "Key.h"

void EXTI1_IRQHandler(void){
	if(EXTI_GetITStatus(EXTI_Line1)==SET){
		//static uint32_t last_ms_N=0;
		//if(GetTick_ms()-last_ms_N >=20){
		//last_ms_N=GetTick_ms();
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)==1){
		static uint8_t i=0;
		i=!i;
		GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)i);
		}
	}
	volatile uint64_t z=0;
	while(++z<15000000);
	//if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)==0){
	EXTI_ClearITPendingBit(EXTI_Line1);
		//}
		//}
}

void EXTI9_5_IRQHandler(void){
	if(EXTI_GetITStatus(EXTI_Line5)==SET){
		//static uint32_t last_ms_A=0;
		//if(GetTick_ms()-last_ms_A >=20){
		//last_ms_A=GetTick_ms();
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)==1){
		static uint8_t j=0;
		j=!j;
		GPIO_WriteBit(GPIOA,GPIO_Pin_3,(BitAction)j);
		}
	}
	volatile uint64_t y=0;
	while(++y<15000000);
	EXTI_ClearITPendingBit(EXTI_Line5);
	}
//}

int main(void)
{
	SysTick_Config(72000);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef sensor;
	sensor.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	sensor.GPIO_Pin=GPIO_Pin_1;
	sensor.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&sensor);
	
	LED_Init();
	Key_Init();
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource1);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource5);
	
	EXTI_InitTypeDef E;
	E.EXTI_Line=EXTI_Line1|EXTI_Line5;
	E.EXTI_Mode=EXTI_Mode_Interrupt;
	E.EXTI_Trigger=EXTI_Trigger_Rising;
	E.EXTI_LineCmd=ENABLE;
	EXTI_Init(&E);
	
	NVIC_InitTypeDef N;
	N.NVIC_IRQChannel=EXTI1_IRQn;
	N.NVIC_IRQChannelPreemptionPriority=2;
	N.NVIC_IRQChannelSubPriority=1;
	N.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&N);
	
	NVIC_InitTypeDef A;
	A.NVIC_IRQChannel=EXTI9_5_IRQn;
	A.NVIC_IRQChannelPreemptionPriority=0;
	A.NVIC_IRQChannelSubPriority=1;
	A.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&A);
	
	volatile uint32_t x=0;
	
	while(1){
		GPIO_SetBits(GPIOA,GPIO_Pin_8);
		while(x<1000000){x++;}
		x=0;
		GPIO_ResetBits(GPIOA,GPIO_Pin_8);
		while(x<1000000){x++;}
		x=0;
	}
}
