#include "bsp_can.h"

//////////////////////////////////////////////////////////////////////////////////	 

/*
//在正点原子提供例程基础上修改，主要增加参数传递部分
************************************************************************************** 
*	函 数 名: CAN_Mode_Init
*	功能说明: 
*	形    参: 
*	返 回 值: 无 
*   日期    ：2025-3-3
************************************************************************************** 
*/
 uint8_t canrxbuf[8]={03,01,01,00,00};
 u8 cantxbuf[8];
 union unCAN_Data CAN2b0_Rec = { 0, 0, 0, 0  };	// 
 union unCAN2b2_Data CAN2b2_Rec = { 0, 0, 0, 0  };	// 
unsigned char CAN_Mode_Init(unsigned char tsjw,unsigned char tbs2,unsigned char tbs1,unsigned short brp,unsigned char mode)
{

	  GPIO_InitTypeDef       GPIO_InitStructure; 
	  CAN_InitTypeDef        CAN_InitStructure;
 	  CAN_FilterInitTypeDef  CAN_FilterInitStructure;
    NVIC_InitTypeDef       NVIC_InitStructure;


	  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);//使能PORTA时钟	                   											 

  	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);//使能CAN1时钟	

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽
    GPIO_Init(GPIOA, &GPIO_InitStructure);		//初始化IO
   
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//上拉输入
    GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化IO
	  
 	//CAN单元设置
 	  CAN_InitStructure.CAN_TTCM=DISABLE;						 //非时间触发通信模式  //
 	  CAN_InitStructure.CAN_ABOM=DISABLE;						 //软件自动离线管理	 //
  	CAN_InitStructure.CAN_AWUM=DISABLE;						 //睡眠模式通过软件唤醒(清除CAN->MCR的SLEEP位)//
  	CAN_InitStructure.CAN_NART=ENABLE;						 	//禁止报文自动传送 //
  	CAN_InitStructure.CAN_RFLM=DISABLE;						 //报文不锁定,新的覆盖旧的 // 
  	CAN_InitStructure.CAN_TXFP=DISABLE;						 //优先级由报文标识符决定 //
  	CAN_InitStructure.CAN_Mode= mode;	         //模式设置： mode:0,普通模式;1,回环模式; //
  	//设置波特率
  	CAN_InitStructure.CAN_SJW=tsjw;				//重新同步跳跃宽度(Tsjw)为tsjw+1个时间单位  CAN_SJW_1tq	 CAN_SJW_2tq CAN_SJW_3tq CAN_SJW_4tq
  	CAN_InitStructure.CAN_BS1=tbs1; //Tbs1=tbs1+1个时间单位CAN_BS1_1tq ~CAN_BS1_16tq
  	CAN_InitStructure.CAN_BS2=tbs2;//Tbs2=tbs2+1个时间单位CAN_BS2_1tq ~	CAN_BS2_8tq
  	CAN_InitStructure.CAN_Prescaler=brp;            //分频系数(Fdiv)为brp+1	//
  	CAN_Init(CAN1, &CAN_InitStructure);            // 初始化CAN1 

 	  CAN_FilterInitStructure.CAN_FilterNumber=0;	  //过滤器0
   	CAN_FilterInitStructure.CAN_FilterMode=CAN_FilterMode_IdMask; 
  	CAN_FilterInitStructure.CAN_FilterScale=CAN_FilterScale_32bit; //32位 
  	CAN_FilterInitStructure.CAN_FilterIdHigh=(0x2B0<<5)&0xFFFF;////32位ID
  	CAN_FilterInitStructure.CAN_FilterIdLow=0x0000;
  	CAN_FilterInitStructure.CAN_FilterMaskIdHigh=(0x7FF<<5)&0xFFFF;//32位MASK
  	CAN_FilterInitStructure.CAN_FilterMaskIdLow=0x0000;
  	CAN_FilterInitStructure.CAN_FilterFIFOAssignment=CAN_Filter_FIFO0;//过滤器0关联到FIFO0
 	  CAN_FilterInitStructure.CAN_FilterActivation=ENABLE; //激活过滤器0

  	CAN_FilterInit(&CAN_FilterInitStructure);//滤波器初始化

	
	  CAN_ITConfig(CAN1,CAN_IT_FMP0,ENABLE);//FIFO0消息挂号中断允许.		    
  
  	NVIC_InitStructure.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
  	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;     // 主优先级为1
  	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;            // 次优先级为0
  	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  	NVIC_Init(&NVIC_InitStructure);

	return 0;
}   
 

//#if CAN_RX0_INT_ENABLE	//使能RX0中断
//中断服务函数			    


//#endif

//can发送一组数据(固定格式:ID为0X12,标准帧,数据帧)	
//len:数据长度(最大为8)				     
//msg:数据指针,最大为8个字节.
//返回值:0,成功;
//		 其他,失败;
//unsigned char Can_Send_Msg(unsigned char* msg,unsigned long Can_ID, unsigned char CAN_IDE ,unsigned char CAN_PTR, unsigned char len)
unsigned char Can_Send_Msg(unsigned char* msg,unsigned long Can_ID, unsigned char len)
{	
  unsigned char mbox;
  unsigned short i=0;
  CanTxMsg TxMessage;
  TxMessage.StdId= Can_ID;					 // 标准标识符 
//  TxMessage.ExtId= Can_ID;				   // 设置扩展标示符 
  TxMessage.IDE=CAN_Id_Standard; // 标准帧
  TxMessage.RTR=CAN_RTR_Data;		 // 数据帧
  TxMessage.DLC=len;						// 要发送的数据长度
  for(i=0;i<len;i++)
  TxMessage.Data[i]=msg[i];			          
  mbox= CAN_Transmit(CAN1, &TxMessage);   
  i=0;
  while((CAN_TransmitStatus(CAN1, mbox)==CAN_TxStatus_Failed)&&(i<0XFFF))i++;	//等待发送结束
  if(i>=0XFFF)return 1;
  return 0;		

}

////////////////////////////////////////////////
//得到在FIFO0/FIFO1中接收到的报文个数.
//fifox:0/1.FIFO编号;
//返回值:FIFO0/FIFO1中的报文个数.
unsigned char Can_Msg_Havedata(void)
{

	if( CAN_MessagePending(CAN1,CAN_FIFO0)==0){		//没有接收到数据,直接退出 
		return 0;
	}
	else{
		return 1;
	}
}



//////////////////////////////////////
//can口接收数据查询
//buf:数据缓存区;	 
//返回值:0,无数据被收到;
//		 其他,接收的数据长度;
unsigned char Can_Receive_Msg(unsigned long *CAN_RevID , unsigned char *Rec_RTR, unsigned char *Rec_DLC ,unsigned char *buf)
{		   		   
 	unsigned char i;
	CanRxMsg RxMessage;
    
   CAN_Receive(CAN1, CAN_FIFO0, &RxMessage);//读取数据
	 if( RxMessage.IDE == CAN_Id_Standard ){
			*CAN_RevID =  RxMessage.StdId;
	 }
	 else{
			*CAN_RevID =  RxMessage.ExtId;
	 }
	 *Rec_RTR = RxMessage.RTR ;
	 *Rec_DLC = RxMessage.DLC ;
	 
    for(i=0;i<8;i++)	
    buf[i]=RxMessage.Data[i];  
	return RxMessage.DLC;	
}















