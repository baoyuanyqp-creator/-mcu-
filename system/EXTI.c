#include "stm32f10x.h"                  // Device header  

void Exti_Init(void)  
{  
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);  
	  
	GPIO_InitTypeDef GPIO_InitStruct;  
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;  
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5;       // 改为PA5  
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;  
	GPIO_Init(GPIOA, &GPIO_InitStruct);  
	  
	EXTI_InitTypeDef EXTI_InitStruct;  
	  
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource5); // 改为PA5  
	  
	EXTI_InitStruct.EXTI_Line = EXTI_Line5;     // 改为EXTI_Line5  
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;  
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;  
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling; // 下降沿  
	EXTI_Init(&EXTI_InitStruct);  
	  
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  
	  
	NVIC_InitTypeDef NVIC_InitStruct;  
	NVIC_InitStruct.NVIC_IRQChannel = EXTI9_5_IRQn;    // PA5对应EXTI5，仍然属于EXTI9_5_IRQn  
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;  
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;  
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;  
	NVIC_Init(&NVIC_InitStruct);  
}

