#include "stm32f10x.h"                  
#include "LED.h"
#include "Delay.h"

int main(void)
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef sensor;
	sensor.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	sensor.GPIO_Pin=GPIO_Pin_1;
	sensor.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&sensor);
	
	LED_Init();
	
	while(1){
		uint8_t x=GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1);
		GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)x);
	}
}
