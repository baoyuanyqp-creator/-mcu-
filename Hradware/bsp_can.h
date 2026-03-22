#ifndef __CAN_H
#define __CAN_H	 
#include "stm32f10x.h"                  // Device header
#include "stdio.h"
#include "string.h"  
 //////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//CAN驱动 代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/11
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
//////////////////////////////////////////////////////////////////////////////////


unsigned char CAN_Mode_Init(unsigned char tsjw,unsigned char tbs2,unsigned char tbs1,unsigned short brp,unsigned char mode);

unsigned char Can_Send_Msg(unsigned char* msg,unsigned long Can_ID, unsigned char len);

unsigned char Can_Msg_Havedata(void);

unsigned char Can_Receive_Msg(unsigned long *CAN_RevID , unsigned char *Rec_RTR, unsigned char *Rec_DLC ,unsigned char *buf);

extern uint8_t canrxbuf[8];
extern u8 cantxbuf[8];

struct strCANRecData {
	unsigned short Sp;		// ????
	unsigned short Uo;		
	unsigned short Io;
	unsigned short High;
	
};

union unCAN_Data {
	unsigned char str[8];
	struct strCANRecData sCAN;
};


///////////////////////////////////////////////////////
struct strCAN2b2RecData {
	unsigned short Uo;		// ????
	unsigned short Io;		
	unsigned short To;
	unsigned short Fault;	
};

union unCAN2b2_Data {
	unsigned char str[8];
	struct strCAN2b2RecData sCAN;
};

 extern union unCAN_Data CAN2b0_Rec;
 extern union unCAN2b2_Data CAN2b2_Rec;

#endif

















