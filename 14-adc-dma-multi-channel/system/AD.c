#include "stm32f10x.h" 
#include "AD.h"

uint16_t adc_data[3];

void AD_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	ADC_InitTypeDef AD;
	AD.ADC_Mode=ADC_Mode_Independent;
	AD.ADC_ScanConvMode=ENABLE;
	AD.ADC_ContinuousConvMode=DISABLE;
	AD.ADC_ExternalTrigConv=ADC_ExternalTrigConv_None;
	AD.ADC_DataAlign=ADC_DataAlign_Right;
	AD.ADC_NbrOfChannel=3;
	ADC_Init(ADC1,&AD);
	
	GPIO_InitTypeDef light;
	light.GPIO_Mode=GPIO_Mode_AIN;
	light.GPIO_Pin=GPIO_Pin_2|GPIO_Pin_1|GPIO_Pin_3;
	light.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&light);
	
	ADC_DMACmd(ADC1,ENABLE);
	ADC_Cmd(ADC1,ENABLE);
	ADC_ResetCalibration(ADC1);
	while(ADC_GetResetCalibrationStatus(ADC1));
	ADC_StartCalibration(ADC1);
	while(ADC_GetCalibrationStatus(ADC1));
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_1,1,ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1,ADC_Channel_2,2,ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1,ADC_Channel_3,3,ADC_SampleTime_239Cycles5);
	
	DMA_InitTypeDef dma;
	dma.DMA_PeripheralBaseAddr=(uint32_t)&ADC1->DR;
	dma.DMA_MemoryBaseAddr=(uint32_t)adc_data;
	dma.DMA_DIR=DMA_DIR_PeripheralSRC;
	dma.DMA_M2M=DMA_M2M_Disable;
	dma.DMA_BufferSize=3;
	dma.DMA_PeripheralDataSize=DMA_PeripheralDataSize_HalfWord;
	dma.DMA_MemoryDataSize=DMA_MemoryDataSize_HalfWord;
	dma.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
	dma.DMA_MemoryInc=DMA_MemoryInc_Enable;
	dma.DMA_Mode=DMA_Mode_Circular;
	dma.DMA_Priority=DMA_Priority_High;
	DMA_Init(DMA1_Channel1,&dma);
	DMA_Cmd(DMA1_Channel1,ENABLE);
	
} 
	
uint16_t* AD_GetValue(void){
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);
	while(DMA_GetFlagStatus(DMA1_FLAG_TC1)==RESET);
	DMA_ClearFlag(DMA1_FLAG_TC1);
	return adc_data;
}
