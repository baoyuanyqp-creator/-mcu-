#ifndef __BSP_USART_H
#define __BSP_USART_H


#include "stm32f10x.h"
#include <stdarg.h>// Device header
#include <stdio.h>

    

void bsp_usart_Init(void);
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *Array, uint16_t Length);
void Serial_SendString(char *String);
void Serial_SendNumber(uint32_t Number, uint8_t Length);
void Serial_Printf(char *format, ...);

uint8_t Serial_GetRxFlag(void);
uint8_t Serial_GetRxData(void);
extern u8 R[11];
extern uint8_t Serial_RxFlag;

#endif
