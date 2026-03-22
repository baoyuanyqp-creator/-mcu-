#include "stm32f10x.h"                  // Device header

void bsp_CtrPortInit(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB , ENABLE);
 
   //PA15是调试接口 使用IO功能需要重定义
    
   //1组步进电机输出
	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_14 | GPIO_Pin_15 ;                                           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		                       
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		                  
    GPIO_Init(GPIOB, &GPIO_InitStructure);	

	 //2组步进电机输出
   	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_15 ;                                           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		                       
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		                  
    GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	 //3组步进电机输出
	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12| GPIO_Pin_13 | GPIO_Pin_15 ;                                           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		                       
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		                  
    GPIO_Init(GPIOB, &GPIO_InitStructure);	
		
		//4组步进电机输出
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_6;                                           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		                       
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		                  
    GPIO_Init(GPIOA, &GPIO_InitStructure);	
	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15 ; 
	  GPIO_Init(GPIOB, &GPIO_InitStructure);

}
