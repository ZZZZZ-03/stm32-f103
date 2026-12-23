#ifndef LD2410C_H
#define LD2410C_H

#include "stm32f10x.h" 

void usart_Init(void);
uint8_t LD2410C_Captured(void);
uint8_t LD2410C_Byte(uint8_t x);

#endif
