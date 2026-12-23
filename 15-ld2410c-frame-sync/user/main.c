#include "stm32f10x.h"                  
#include "Delay.h"
#include "OLED.h"
#include "LD2410C.h"

int main(void) 
{
	
	Delay_Init();
	OLED_Init();
	OLED_Clear();
	usart_Init();
	while(1){

		if(LD2410C_Captured()){
		OLED_ShowNum(1,1,LD2410C_Byte(8),1);
		OLED_ShowNum(2,1,LD2410C_Byte(9) | (LD2410C_Byte(10) << 8),4);
		}
	}
	
}
