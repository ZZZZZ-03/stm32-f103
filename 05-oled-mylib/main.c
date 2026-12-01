#include "stm32f10x.h"                  
#include "MyI2C.h"
#include "Delay.h"
#include "OLED.h"

int main(void)
{
	OLED_Init();
	OLED_Clear();
	OLED_SetCursor(1,1);
	OLED_WriteData(0xFF);
	OLED_WriteData(0x81);
	OLED_WriteData(0x81);
	OLED_WriteData(0x81);
	OLED_WriteData(0x81);
	OLED_WriteData(0x42);
	OLED_WriteData(0x24);
	OLED_WriteData(0x18);
	
	OLED_SetCursor(2,1);
	OLED_WriteData(0xFF);
	OLED_WriteData(0x01);
	OLED_WriteData(0x02);
	OLED_WriteData(0x04);
	OLED_WriteData(0x08);
	OLED_WriteData(0x10);
	OLED_WriteData(0x20);
	OLED_WriteData(0x40);
	
	while(1){
		
	}
}
