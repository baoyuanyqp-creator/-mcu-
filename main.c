#include  "stm32f10x.h"                  // Device header
#include  "OLED.h"
#include  "bsp_can.h"
#include  "bsp_tim.h"
#include  "bsp_usart.h"
#include  "Rec_Struct.h"
#include  "delay.h"
#include  "sys.h"
#include  "mpu6050.h"
#include  "inv_mpu.h"
#include  "inv_mpu_dmp_motion_driver.h" 
#include  "EXTI.h"
#include "Motor.h"
#include "Command.h"
#include <stdio.h>
#include <stdlib.h>

uint8_t can_rx_buf[8];  // 接收数据缓冲区
uint32_t can_rx_id;     // 接收报文ID
uint8_t can_rx_rtr;     // 帧类型：0=数据帧，1=远程帧
uint8_t can_rx_dlc;     // 实际接收数据长度
u8 command[11],command_length;
/*/////////////////////////////////////////
//////////////采样节拍控制/////////////*/
unsigned short OLED_Timer = 0;	//显示节拍 
#define 	OLED_Time_Max	300
unsigned char PID_Timer = 0;	// pid控制节拍
#define  PID_TIMER_MAX	  1
unsigned short Proc_Timer = 0 ;//步进电机脉冲周期节拍
unsigned short mpu6050_motor_timer = 0 ;//6050节拍
#define   mpu6050_motor_ctrl_max   25
unsigned short usart_timer = 0 ;//tof接收串口节拍
#define usart_timer_max     30
unsigned short can_timer = 0 ;//can接收节拍
#define can_timer_max     30
/* ----------------标志位(1代表启动，2代表停止)------------------------------*/
u8 Flag_all=0;//程序启停
u8 Flag_getbalance=0;//获取标准平衡面
u8 Flag_setbalance=0;//平衡启停
u8 Flag_move=0;//步进电机移动启停
u8 Flag__Motor;              //移动至标准位(暂定3200)标志位
/*
**********************************************************************************************************
*                       步进电机脉冲数与实际圈数的关系-2026.01.02
*每圈脉冲数 (根据microstep设置) 1圈=200个完整脉冲=400脉冲数(AdjustMotorx_Pulse); 
*AdjustMotorx_Pulse范围(若设定最低处为0）：0-1200*8;最好 
*
***********************************************************************************************************
*/
//定时器3中断服务程序
void TIM3_IRQHandler(void)   //TIM3中断
{
		if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET){  //检查TIM3更新中断发生与否

				PID_Timer++ ;
				Proc_Timer++;	
			  mpu6050_motor_timer++;
				OLED_Timer++;		
//		  	usart_timer++;
				TIM_ClearITPendingBit(TIM3, TIM_IT_Update  ); } //清除TIMx更新中断标志 
	
}
/*MPU6050中断服务程序*/
void EXTI9_5_IRQHandler(void) 

{
	if(EXTI_GetITStatus(EXTI_Line5)==SET)
	{
		mpu_dmp_get_data(&pitch,&roll,&yaw);//获取原始数值
		EXTI_ClearITPendingBit(EXTI_Line5);
	}
	
	
}



/*
************************************************************************************** 
*	函 数 名: CAN_ORDER
*	功能说明: 接收can命令控制运动
*	输入变量: can接收的数据
*	输出变量：all_Flag;set_blanceFlag;move_Flag;lon;
*	返 回 值: 无 
*   日期    ：2026.01.03
**************************************************************************************
*/
/*通信格式 数据功能码+开/关						
* 00 01 控制所以函数开始 00 00 强制全部停止;
* 01 01 控制获取标准平衡面 01 00停止获取；
* 02 01 下达命令开始进行平衡； 02 00 停止平衡；
* 03 01 01 16 00/03 01 00 16 00 ；控制电机的升降；16 00这里是当前位置为1600的脉冲所在位置
*
*
*/
void CAN_ORDER(u8 *command){
			u8 dir;
			u8 can_order_head=command[0];
	switch(can_order_head){
		case 0:Flag_all=command[1];break;//程序启停 00 01 /00 00 
		case 1:Flag_getbalance=command[1]; break;//01 01/01 00 控制程序获取标准平衡面
	  case 2:Flag_setbalance=command[1];break;// 02 01 /02 00 控制程序保持平衡启停
		case 3:Flag_move=command[1];/// 03 01 01 16 00 /控制程序移动至1600的脉冲高度
					if(Flag_move){
						if(command[2]==1)dir=1;
						else if(command[2]==0)dir=-1;	
						u8 cmd3=command[3];
						u8 cmd4=command[4];						
						Log=Flag_move ;
						lon = (command[3]* 100 +command[4])*dir;
						Flag_AdjustMotor1 = Log ;         //步进电机几需要手动调整                          
						AdjustMotor1_Pulse = lon ;
						Flag_AdjustMotor2 = Log ;       
						AdjustMotor2_Pulse =lon ;
						Flag_AdjustMotor3 = Log ;    
						AdjustMotor3_Pulse = lon ;
						Flag_AdjustMotor4 = Log ;    
						AdjustMotor4_Pulse =lon ;
						
					}
					break;
	}
}
/*can中断服务程序*/
void USB_LP_CAN1_RX0_IRQHandler(void)
{
	
  	CanRxMsg RxMessage;
	  int i=0;
    CAN_ClearITPendingBit(CAN1, CAN_IT_FMP0);
    CAN_Receive(CAN1, 0, &RxMessage);
    for (i = 0; i < 8; i++) 
    {
       canrxbuf[i] = RxMessage.Data[i];
	  }
		CAN_ORDER(canrxbuf);//？位置
		
}

void USB_LP_CAN1_TX(void){	//发送数据
	
	if(Flag_all==2)           {cantxbuf[0]=0;Flag_all=0;}
	if(Flag_getbalance==2)    {cantxbuf[1]=1;Flag_getbalance=0;}
	if(Flag_setbalance==2) 	  {cantxbuf[2]=2;Flag_setbalance=0;}
	if(Flag_move==2)          {cantxbuf[3]=3;Flag_move=0;}
	Can_Send_Msg(cantxbuf,0x2B0,8);
}
/*
************************************************************************************** 
*	函 数 名: lo
*	功能说明: 取输入值的绝对值
*	输入变量: 数
*	输出变量：输入值的绝对值
*	返 回 值: 无 
*   日期    ：2026.01.03
**************************************************************************************
*/
int lo(int lo){
	if(lo>=0) return lo;
	else return -lo;
}
/*
************************************************************************************** 
*	函 数 名: PID_Pitch
*	功能说明: 根据角度误差计算脉冲数
*	输入变量: 角度误差
*	输出变量：脉冲数
*	返 回 值: 无 
*   日期    ：2026.01.03
**************************************************************************************
*/
int PID_Pitch(float Angle_real,float Angle_targe)
{
	int Pitch_Out;
	static float err,last_err,err_i,err_out;
	err=Angle_targe-Angle_real;
	err_out=a*err+(1-a)*last_err;
	err_i+=err_out;
	if(err_i>2000) err_i=2000;
	if(err_i<-2000) err_i=-2000;
	last_err=err;
	Pitch_KI=Pitch_Kp/200;
	Pitch_Out=Pitch_Kp *err+Pitch_KI *err_i;
	return Pitch_Out ;
}
/*
************************************************************************************** 
*	函 数 名: PID_Roll
*	功能说明: 根据角度误差计算脉冲数
*	输入变量: 角度误差
*	输出变量：脉冲数
*	返 回 值: 无 
*   日期    ：2026.01.03
**************************************************************************************
*/
int PID_Roll(float Angle_real,float Angle_targe)
{	
    static float err,last_err,err_i,err_out;
	int Roll_Out;
	err=Angle_targe-Angle_real;
	err_out=a*err+(1-a)*last_err;
	err_i+=err_out;
	if(err_i>2000) err_i=2000;
	if(err_i<-2000) err_i=-2000;
	last_err=err;
	Roll_KI=Roll_Kp/200;
	Roll_Out =Roll_Kp *err+Roll_KI *err_i;
	return Roll_Out;
}

/*
************************************************************************************** 
*	函 数 名: PHM_GetValue()
*	功能说明: 在获取指令后，静止获得平衡面（为后续保持平衡的参考值即pitch_targe,roll_targe)
*	输入变量: 获取参考面指令
*	输出变量：pitch_targe,roll_targe
*	返 回 值: 无 
*   日期    ：20260121
**************************************************************************************
*/
 void PHM_GetValue(u8 phm_getflag){
	if(phm_getflag){
		u8 i;
		if((lo(pitch-pitch_targe)<=0.1f)&&(lo(roll-roll_targe)<=0.1f)){
			float pitch_value,roll_value;
			for(i=0;i<30;i++){
			pitch_value+=pitch;
			roll_value+=roll;
			}
			pitch_targe =pitch_value/30.0f;
			roll_targe=roll_value/30.0f;
			
		}
	}
}


    

/*
************************************************************************************** 
*	函 数 名: Spot_Motor_Get()
*	功能说明: 获取目前标准电机的已运动脉冲数
*	输入变量: 请求获取高度标志位
*	输出变量：标志电机的脉冲数
*	返 回 值: 无 
*   日期    ：2026-01-05
**************************************************************************************
*/ //172  --9200           150--0
void Spot_Motor_Get(u8 spot_motor4_getflag){
    int readData;        // 存储转换后的数字
	
    readData = atoi(R);    // 核心转换：把字符串R转换成int类型    
		u16 all_dis;
		if(spot_motor4_getflag){
		for(u8 i=0;i<30;i++) all_dis+=readData;
		dis_motor4/=	all_dis/30;
			All_Motor4_Pulse =(int)dis_motor4/22*9200;	
		}

}		
/*
************************************************************************************** 
*	函 数 名: MPU6050Conv_Motor()
*	功能说明: MPU6050的pitch,roll转换为对应的步进电机转动圈数
*	输入变量: MPU6050的X，Y，Z值，
*	输出变量：转换后的电机对应号数，旋转脉冲数
*	返 回 值: 无 
*   日期    ：2019-11-25
**************************************************************************************
*/
/*注意事项
*1.需要获取一个参考平衡面
*2.20260121 假设定4号电机为参考电机；通过主控控制其的移动.
*
*4.设定平衡误差区间
*/
void MPU6050Conv_Motor(void){
//	if(Flag_balance_start==1&&Flag_balance_over==0){
  float out_pitch=PID_Pitch (pitch,pitch_targe);    
  float	out_roll =PID_Roll (roll,roll_targe);
	AdjustMotor1_Pulse=-out_pitch-out_roll;
	AdjustMotor2_Pulse=-out_pitch+out_roll;
  AdjustMotor3_Pulse=out_pitch+out_roll;
//	AdjustMotor4_Pulse=out_pitch-out_roll;
	Flag_AdjustMotor1=lo(AdjustMotor1_Pulse)>dead_zone?1:0;
	Flag_AdjustMotor2=lo(AdjustMotor2_Pulse)>dead_zone?1:0;
	Flag_AdjustMotor3=lo(AdjustMotor3_Pulse)>dead_zone?1:0;
//	Flag_AdjustMotor4=lo(AdjustMotor4_Pulse)>dead_zone?1:0;
		
//	if(!Flag_AdjustMotor1&&!Flag_AdjustMotor2&&!Flag_AdjustMotor3&&!Flag_AdjustMotor4)
//		Flag_balance_over=1;
//	  Flag_balance_start=0;
//	}
}
/*
************************************************************************************** 
*	函 数 名: PZD_Motor_Ctrl()
*	功能说明: 平整度电机控制
*	输入变量: MPU6050Conv_Motor()转换后的电机对应号数，旋转脉冲数
*	输出变量：
*	返 回 值: 无 
*   日期    ：2026-01-05
**************************************************************************************
*/
void PZD_Motor_Ctrl(void){		 	
			switch( Work_Status ) {
				case W_STANDBY :	// 空闲状态		
				      Motor1_EN_OPEN() ;
							Motor2_EN_OPEN() ;
							Motor3_EN_OPEN() ;
							Motor4_EN_OPEN() ;				
				      Motor1_Pulse_Low();	
							Motor2_Pulse_Low();	
							Motor3_Pulse_Low();	
							Motor4_Pulse_Low();			
				if(Flag_AdjustMotor1 || Flag_AdjustMotor2 || 
               Flag_AdjustMotor3 || Flag_AdjustMotor4) {            // 设置所有需要调整的电机的方向
                if(Flag_AdjustMotor1) {
                    if(AdjustMotor1_Pulse >= 0) {
                        Motor1_DIR_Turn();
                    } else {
                        Motor1_DIR_Reverse();
                    }
                }
                
								if(Flag_AdjustMotor2) {
                    if(AdjustMotor2_Pulse >= 0) {
                        Motor2_DIR_Turn();
                    } else {
                        Motor2_DIR_Reverse();
                    }
                }
                
                if(Flag_AdjustMotor3) {
                    if(AdjustMotor3_Pulse >= 0) {
                        Motor3_DIR_Turn();
                    } else {
                        Motor3_DIR_Reverse();
                    }
                }
                
                if(Flag_AdjustMotor4) {
                    if(AdjustMotor4_Pulse>= 0) {
                        Motor4_DIR_Turn();
                    } else {
                        Motor4_DIR_Reverse();
                    }
                }
								if(Flag_AdjustMotor1) Motor1_Pulse_High();
                if(Flag_AdjustMotor2) Motor2_Pulse_High();
                if(Flag_AdjustMotor3) Motor3_Pulse_High();
                if(Flag_AdjustMotor4) Motor4_Pulse_High();
                
                Proc_Timer = 0;
                Work_Status = W_ALL_CTRL;  // 进入并行控制状态
            }
      			
			break;
				 case W_ALL_CTRL :
            if(Proc_Timer >= 1) {
                Proc_Timer = 0; 
                // 电机1
                if(Flag_AdjustMotor1&&AdjustMotor1_Pulse>0) {                  //注意：这个为边沿数；脉冲数*2=边沿数
                      AdjustMotor1_Pulse % 2 == 0 ? Motor1_Pulse_Low() : Motor1_Pulse_High();
											AdjustMotor1_Pulse--;
											motor1_all_pulse++;
                    }                   
                else if (Flag_AdjustMotor1&&AdjustMotor1_Pulse<0){
									AdjustMotor1_Pulse % 2 == 0 ? Motor1_Pulse_Low() : Motor1_Pulse_High();
											AdjustMotor1_Pulse++;
											motor1_all_pulse--;
								}
								else if(Flag_AdjustMotor1){
									     Motor1_Pulse_High();
									     AdjustMotor1_Pulse=0;
											 Flag_AdjustMotor1=0;
								}
								//电机2
                 if(Flag_AdjustMotor2 && AdjustMotor2_Pulse > 0) { 
									AdjustMotor2_Pulse % 2 == 0 ? Motor2_Pulse_Low() : Motor2_Pulse_High();
									 AdjustMotor2_Pulse--;
									 motor2_all_pulse++;
									} 
									else if(Flag_AdjustMotor2 && AdjustMotor2_Pulse < 0) {
											AdjustMotor2_Pulse % 2 == 0 ? Motor2_Pulse_Low() : Motor2_Pulse_High();
											AdjustMotor2_Pulse++;
											motor2_all_pulse--;
									}
									else if(Flag_AdjustMotor2) {
											Motor2_Pulse_High();
											AdjustMotor2_Pulse = 0;
											Flag_AdjustMotor2 = 0;
									}
									
									// 电机3
									if(Flag_AdjustMotor3 && AdjustMotor3_Pulse > 0) {
											AdjustMotor3_Pulse % 2 == 0 ? Motor3_Pulse_Low() : Motor3_Pulse_High();
											AdjustMotor3_Pulse--;
											motor3_all_pulse++;
									} 
									else if(Flag_AdjustMotor3 && AdjustMotor3_Pulse < 0) {
											AdjustMotor3_Pulse % 2 == 0 ? Motor3_Pulse_Low() : Motor3_Pulse_High();
											AdjustMotor3_Pulse++;
											motor3_all_pulse--;
									}
									else if(Flag_AdjustMotor3) {
											Motor3_Pulse_High();
											AdjustMotor3_Pulse = 0;
											Flag_AdjustMotor3 = 0;
									}
									
									// 电机4 
									if(Flag_AdjustMotor4 && AdjustMotor4_Pulse > 0) {
											AdjustMotor4_Pulse % 2 == 0 ? Motor4_Pulse_Low() : Motor4_Pulse_High();
											AdjustMotor4_Pulse--;
											motor4_all_pulse++;
									}
									else if(Flag_AdjustMotor4 && AdjustMotor4_Pulse < 0) {
											AdjustMotor4_Pulse % 2 == 0 ? Motor4_Pulse_Low() : Motor4_Pulse_High();
											AdjustMotor4_Pulse++;
											motor4_all_pulse--;
									}
									else if(Flag_AdjustMotor4) {
											Motor4_Pulse_High();
											AdjustMotor4_Pulse = 0;
											Flag_AdjustMotor4 = 0;
									}
                // 检查是否全部完成
                if(!Flag_AdjustMotor1 && !Flag_AdjustMotor2 && !Flag_AdjustMotor3 && !Flag_AdjustMotor4) {
                    Work_Status = W_STANDBY;
										
                }
            
							}
            break;
			
				
		
				}
}

int main(void)
{
	SystemInit(); //控制端口初始化
  delay_init();	//延时初始化 
  TIM3_Int_Init(1999,71);  //500hz    1999 72
	while(MPU_Init()!=0);//初始化MPU6050
	while(mpu_dmp_init()!=0);//初始化DMP
	Exti_Init();//IN中断初始化
  OLED_Init();
	bsp_usart_Init();
 	CAN_Mode_Init(0,7,8,4,0);//CAN初始化500Kbps
	bsp_CtrPortInit();
    while(1){ 
				if(usart_timer>=usart_timer_max/*&&Serial_RxFlag==1*/){
					usart_timer=0;
//					command_length=Command_GetCommand (command);
//			if(command_length!=0){						             
							
				//		Spot_Motor_Get(1);
						}
				
				
			
					
				if( OLED_Timer >= OLED_Time_Max ) {	    //显示数据组帧	100ms	
				   	OLED_Timer = 0;										
						OLED_Printf(0,0,OLED_6X8,"pitch:%.1f",pitch);
						OLED_Printf(0,8,OLED_6X8,"roll:%.1f",roll);
						OLED_Printf(0,16,OLED_6X8,"1Pulse:%d",AdjustMotor1_Pulse);
						OLED_Printf(0,24,OLED_6X8,"2_Pulse:%d",AdjustMotor2_Pulse );
						OLED_Printf(0,32,OLED_6X8,"3Pulse:%d",AdjustMotor3_Pulse);
						OLED_Printf(0,40,OLED_6X8,"4Pulse:%d",AdjustMotor4_Pulse);
						OLED_Printf(0,48,OLED_6X8,"All_4Pulse:%6d",All_Motor4_Pulse );
						OLED_Printf(0,56,OLED_6X8,"lon:%d",lon );
						OLED_Update();	  									
				}

				if( PID_Timer >= PID_TIMER_MAX ) {			// pid控制时间周期
						PID_Timer = 0;
						PHM_GetValue(1);//先假定
					CAN_ORDER(canrxbuf);
					if(Flag_setblance){
						PZD_Motor_Ctrl() ;	
				}		  
			}
    if( mpu6050_motor_timer >= mpu6050_motor_ctrl_max ) {			// mpu6050采集数据的时间周期500us
						mpu6050_motor_timer = 0;
			if(Flag_setblance){
				  MPU6050Conv_Motor();	
			}

		}
}

	}











	
	

