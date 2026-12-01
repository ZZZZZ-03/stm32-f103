#include "stm32f10x.h"
#include "Delay.h"
#include "MyI2C.h"

void MyI2C_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef OLEDINIT;
	OLEDINIT.GPIO_Mode=GPIO_Mode_Out_OD;
	OLEDINIT.GPIO_Pin=GPIO_Pin_9|GPIO_Pin_8;
	OLEDINIT.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&OLEDINIT);
	GPIO_SetBits(GPIOB,GPIO_Pin_9);
	GPIO_SetBits(GPIOB,GPIO_Pin_8);
}

void MyI2C_Start(void){
	GPIO_SetBits(GPIOB,GPIO_Pin_9);
	GPIO_SetBits(GPIOB,GPIO_Pin_8);
	Delay_us(10);
	GPIO_ResetBits(GPIOB,GPIO_Pin_9);
	Delay_us(10);
	GPIO_ResetBits(GPIOB,GPIO_Pin_8);
}

void MyI2C_SendByte(uint8_t Byte){
	uint8_t i;
	for(i=0;i<8;i++){
		if(Byte&(0x80>>i)){GPIO_SetBits(GPIOB,GPIO_Pin_9);}
		else{GPIO_ResetBits(GPIOB,GPIO_Pin_9);}
		Delay_us(10);
		GPIO_SetBits(GPIOB,GPIO_Pin_8);
		Delay_us(10);
		GPIO_ResetBits(GPIOB,GPIO_Pin_8);
	}
}

void MyI2C_Stop(void){
	GPIO_ResetBits(GPIOB,GPIO_Pin_9);
	Delay_us(10);
	GPIO_SetBits(GPIOB,GPIO_Pin_8);
	Delay_us(10);
	GPIO_SetBits(GPIOB,GPIO_Pin_9);
}

void MyI2C_ReceiveAck(void){
	GPIO_SetBits(GPIOB,GPIO_Pin_9);
	Delay_us(10);
	GPIO_SetBits(GPIOB,GPIO_Pin_8);
	Delay_us(10);
	GPIO_ResetBits(GPIOB,GPIO_Pin_8);
}

void MyI2C_clear(void){
	uint8_t i,j;
	for(i=0;i<8;i++){
		MyI2C_Start();
		MyI2C_SendByte(0x78);
		MyI2C_ReceiveAck();
		MyI2C_SendByte(0x00);
		MyI2C_ReceiveAck();
		MyI2C_SendByte(0xB0|i);
		MyI2C_ReceiveAck();
		MyI2C_Stop();
		
		MyI2C_Start();
		MyI2C_SendByte(0x78);
		MyI2C_ReceiveAck();
		MyI2C_SendByte(0x00);
		MyI2C_ReceiveAck();
		MyI2C_SendByte(0x00);
		MyI2C_ReceiveAck();
		MyI2C_Stop();
		
		MyI2C_Start();
		MyI2C_SendByte(0x78);
		MyI2C_ReceiveAck();
		MyI2C_SendByte(0x00);
		MyI2C_ReceiveAck();
		MyI2C_SendByte(0x10);
		MyI2C_ReceiveAck();
		MyI2C_Stop();
		
		MyI2C_Start();
			MyI2C_SendByte(0x78);
			MyI2C_ReceiveAck();
			MyI2C_SendByte(0x40);
			MyI2C_ReceiveAck();
		for(j=0;j<128;j++){
			MyI2C_SendByte(0x00);
			MyI2C_ReceiveAck();
		}
		MyI2C_Stop();
	}
	
}
