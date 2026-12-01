#ifndef MyI2C_H
#define MyI2C_H

#include "stm32f10x.h"

void MyI2C_Init(void);
void MyI2C_Start(void);
void MyI2C_SendByte(uint8_t Byte);
void MyI2C_Stop(void);
void MyI2C_ReceiveAck(void);
void MyI2C_clear(void);

#endif
