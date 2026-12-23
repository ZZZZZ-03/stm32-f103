#include "stm32f10x.h" 
#include "LD2410C.h"

volatile static uint8_t  step = 0;
static uint8_t  pos  = 0;
static uint8_t  frame[23];
static uint8_t  latest[23];
static volatile uint32_t frames = 0;
static const uint8_t HEAD[4] = {0xF4,0xF3,0xF2,0xF1};
static const uint8_t TAIL[4] = {0xF8,0xF7,0xF6,0xF5};


void USART1_IRQHandler(void){
	if(USART_GetITStatus(USART1,USART_IT_RXNE)!=RESET){
		frame[pos]=USART_ReceiveData(USART1);
		if(pos<4){
			if(frame[pos]!=HEAD[pos]){
				pos=0;
				return;
			}
		}
		pos++;
		if(pos==23){
			while(frames<23){
				latest[frames]=frame[frames];
				frames++;
			}
			for(uint8_t i=0;i<4;i++){
			if(latest[19+i]!=TAIL[i]){
				step=0;
				break;
			}
			if(i==3){step=1;}
		}
			pos=0;
			frames=0;
		}
	}
}

uint8_t LD2410C_Captured(void){
	return step;
}

uint8_t LD2410C_Byte(uint8_t x){
	return latest[x];
} 


void usart_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	
	USART_InitTypeDef u;
	u.USART_BaudRate=256000;
	u.USART_WordLength=USART_WordLength_8b;
	u.USART_StopBits=USART_StopBits_1;
	u.USART_Parity=USART_Parity_No;
	u.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
	u.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	USART_Init(USART1,&u);
	USART_Cmd(USART1,ENABLE);
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef n;
	n.NVIC_IRQChannel=USART1_IRQn;
	n.NVIC_IRQChannelPreemptionPriority=0;
	n.NVIC_IRQChannelSubPriority=0;
	n.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&n);
	
	GPIO_InitTypeDef tx;
	tx.GPIO_Mode=GPIO_Mode_AF_PP;
	tx.GPIO_Pin=GPIO_Pin_9;
	tx.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&tx);
	
	GPIO_InitTypeDef rx;
	rx.GPIO_Mode=GPIO_Mode_IPU;
	rx.GPIO_Pin=GPIO_Pin_10;
	rx.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&rx);
}
