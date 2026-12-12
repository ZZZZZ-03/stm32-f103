#ifndef DELAY_H
#define DELAY_H

#include "stm32f10x.h"

void SysTick_Handler(void);
uint32_t GetTick_ms(void);
void Delay_Init(void);
void Delay_ms(uint32_t ms);

#endif
