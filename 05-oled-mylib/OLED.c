#include "OLED.h"
#include "stm32f10x.h"
#include "Delay.h"
#include "MyI2C.h"


void OLED_Init(void){
	MyI2C_Init();
	Delay_ms(100);
	OLED_WriteCommand(0xA1);
	OLED_WriteCommand(0xC8);
	OLED_WriteCommand(0x8D);
	OLED_WriteCommand(0x14);
	OLED_WriteCommand(0x40);
	OLED_WriteCommand(0xA4);
	OLED_WriteCommand(0xAF);
}

void OLED_WriteCommand(uint8_t Command){	//0x00指令
	MyI2C_Start();
	MyI2C_SendByte(0x78);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(0x00);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(Command);
	MyI2C_ReceiveAck();
	MyI2C_Stop();
}

void OLED_WriteData(uint8_t Data){			//0x40数据
	MyI2C_Start();
	MyI2C_SendByte(0x78);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(0x40);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(Data);
	MyI2C_ReceiveAck();
	MyI2C_Stop();
}

void OLED_SetCursor(uint8_t Page, uint8_t Column){
	OLED_WriteCommand(0xB0|Page);		//页号
	OLED_WriteCommand(0x10|(Column>>4));	//高位
	OLED_WriteCommand(0x00|(Column&0x0F));	//低位
}

void OLED_Clear(void){
	uint8_t i,j;
	for(i=0;i<8;i++){
		OLED_SetCursor(i,0);
		for(j=0;j<128;j++){
			OLED_WriteData(0x00);
		}
	}
}
