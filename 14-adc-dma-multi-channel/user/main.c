#include "stm32f10x.h"                  
#include "Delay.h"
#include "AD.h"
#include "OLED.h"
int main(void) 
{
	Delay_Init();
	AD_Init();
	OLED_Init();
	OLED_Clear();
	uint16_t* adc_data;
	while(1){
		uint8_t o=0;
		while(o<3){
		adc_data=AD_GetValue();
		OLED_ShowNum(o+1,1,adc_data[o],4);
		OLED_ShowNum(o+1,6,(adc_data[o]*8)/10000,1);
		OLED_ShowChar(o+1,7,'.');
		OLED_ShowNum(o+1,8,((adc_data[o]*8)%10000)/100,2);
		OLED_ShowChar(o+1,10,'V');
		o++;
		Delay_ms(100);
		}
	}
}
