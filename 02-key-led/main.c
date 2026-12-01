#include "stm32f10x.h"                  
#include "Key.h"

int main(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef LED;
	LED.GPIO_Pin=GPIO_Pin_1;
	LED.GPIO_Mode=GPIO_Mode_Out_PP;
	LED.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&LED);
	
	uint8_t sum=1;
	Key_Init();
	while(1){
		if(Key()){
			sum++;
			if(sum%2==0){GPIO_SetBits(GPIOA,GPIO_Pin_1);}
			else{GPIO_ResetBits(GPIOA,GPIO_Pin_1);}
		}
	}
}
