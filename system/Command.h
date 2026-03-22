#ifndef __command_h
#define __command_h
#include "string.h"
#include "stm32f10x.h"                  // Device header



uint8_t Command_Write(uint8_t *data, uint8_t length);
uint8_t Command_GetCommand(uint8_t *command);




#endif




