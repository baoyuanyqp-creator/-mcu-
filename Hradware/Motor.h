#ifndef __MOTOR_H
#define __MOTOR_H	

//////////////////////////////////////////////////////////////////////////
////定义4路步进电机接口，均为输出接口//////////////////
// 电机1操作宏  
#define Motor1_EN_OPEN()          GPIO_SetBits(GPIOB, GPIO_Pin_15)    // 使能有效  
#define Motor1_EN_CLOSE()         GPIO_ResetBits(GPIOB, GPIO_Pin_15)  // 使能无效  

#define Motor1_DIR_Turn()         GPIO_SetBits(GPIOB, GPIO_Pin_14)     // 方向正向  
#define Motor1_DIR_Reverse()      GPIO_ResetBits(GPIOB, GPIO_Pin_14)   // 方向反向  

#define Motor1_Pulse_High()       GPIO_SetBits(GPIOB, GPIO_Pin_3)     // 脉冲电平高  
#define Motor1_Pulse_Low()        GPIO_ResetBits(GPIOB, GPIO_Pin_3)   // 脉冲电平低  

// 电机2操作宏  
#define Motor2_EN_OPEN()          GPIO_SetBits(GPIOB, GPIO_Pin_15)     // 使能有效  
#define Motor2_EN_CLOSE()         GPIO_ResetBits(GPIOB, GPIO_Pin_15)   // 使能无效  

#define Motor2_DIR_Turn()         GPIO_SetBits(GPIOB, GPIO_Pin_5)     // 方向正向  
#define Motor2_DIR_Reverse()      GPIO_ResetBits(GPIOB, GPIO_Pin_5)   // 方向反向  

#define Motor2_Pulse_High()       GPIO_SetBits(GPIOB, GPIO_Pin_4)     // 脉冲电平高  
#define Motor2_Pulse_Low()        GPIO_ResetBits(GPIOB, GPIO_Pin_4)   // 脉冲电平低  

// 电机3操作宏  
#define Motor3_EN_OPEN()          GPIO_SetBits(GPIOB, GPIO_Pin_15)     // 使能有效  
#define Motor3_EN_CLOSE()         GPIO_ResetBits(GPIOB, GPIO_Pin_15)   // 使能无效  

#define Motor3_DIR_Turn()         GPIO_SetBits(GPIOB, GPIO_Pin_13)     // 方向正向  
#define Motor3_DIR_Reverse()      GPIO_ResetBits(GPIOB, GPIO_Pin_13)   // 方向反向  

#define Motor3_Pulse_High()       GPIO_SetBits(GPIOB, GPIO_Pin_12)     // 脉冲电平高  
#define Motor3_Pulse_Low()        GPIO_ResetBits(GPIOB, GPIO_Pin_12)   // 脉冲电平低  

// 电机4操作宏  
#define Motor4_EN_OPEN()          GPIO_SetBits(GPIOB, GPIO_Pin_15)    // 使能有效  
#define Motor4_EN_CLOSE()         GPIO_ResetBits(GPIOB, GPIO_Pin_15)  // 使能无效  

#define Motor4_DIR_Turn()         GPIO_SetBits(GPIOA, GPIO_Pin_4)    // 方向正向  
#define Motor4_DIR_Reverse()      GPIO_ResetBits(GPIOA, GPIO_Pin_4)  // 方向反向  

#define Motor4_Pulse_High()       GPIO_SetBits(GPIOA, GPIO_Pin_6)    // 脉冲电平高  
#define Motor4_Pulse_Low()        GPIO_ResetBits(GPIOA, GPIO_Pin_6)  // 脉冲电平低

void bsp_CtrPortInit(void);


//*******************步进电机的状态机变量**************////////////////////////////////
#define W_STANDBY				      0		// 
#define W_ALL_CTRL            1
unsigned char Work_Status = W_STANDBY;	

//////////////////////////////////////////////////////////////
extern unsigned short  DMT_Speed ;	
/////////////////////////////////////////
////20250708增加针对步进电机调整的变量///////////////////
unsigned char  Flag_AdjustMotor1 = 0 ;         //步进电机需要调整
signed short  AdjustMotor1_Pulse = 0 ;    //步进电机边沿数
unsigned int motor1_all_pulse=0;         //步进电机总边沿数

unsigned char  Flag_AdjustMotor2 = 0 ;         //步进电机需要调整
short  AdjustMotor2_Pulse = 0 ;    //步进电机边沿数
unsigned int motor2_all_pulse=0;         //步进电机总边沿数

unsigned char  Flag_AdjustMotor3 = 0 ;         //步进电机需要调整
short  AdjustMotor3_Pulse = 0 ;    //步进电机边沿数
unsigned int motor3_all_pulse=0;         //步进电机总边沿数

unsigned char  Flag_AdjustMotor4 = 0 ;         //步进电机需要调整
short  AdjustMotor4_Pulse = 0 ;    //步进电机边沿数
unsigned int motor4_all_pulse=0;         //步进电机总边沿数
unsigned short dead_zone=2;


float pitch,roll,yaw; 		//欧拉角
float pitch_targe=3.2f,roll_targe=-1.2f;         //获得的平衡平面数据(假定)
float a=0.3f;
float Pitch_Kp=20.0f,Pitch_KI;     //pitch偏差系数    6
float Roll_Kp =20.0f,Roll_KI;       //roll偏差系数 4
int Motor_num;            //平衡函数得出的需要运行电机名
int Motor_Pulse;          //平衡函数得出的脉冲个数
int dir,lon,turn,Log;         //轮询调制电机的移动方向，脉冲数，轮询次数，轮询次数标志位；
int dis_motor4;               //标准电机移动的距离
int All_Motor4_Pulse;         //标准电机(暂定4号电机)的总移动脉冲数
#define Flag_Motor_Pulse 3200

/*
***************************方案1**************************************
*通过设定一号电机作为标准，记录其移动的总脉冲数（0-8400 21圈）
*2026.01.03 16组数据所得脉冲数与yaw,roll,的关系：400(一圈):0.1*yaw:0.25roll;
*调整平衡方案1：
*让一号电机移动至3200脉冲数(?假设值) 注意单个电机移动的最大脉冲数不应该超过(3200？)，调整完平衡再移动至相应地方；
*关于滑丝问题：加入一个tof200置于标准电机(方案一设为1号电机)处，根据量化总脉冲数（8400?)与总长度的关系来查看电机的移动的距离是否正常；
*若产生滑丝，现方案只能根据关系比例计算运行中的一号电机的总脉冲数，来修改当前的总脉冲数(不过不影响平衡度，影响打磨的深度？)
*
*
*
**********************************************************************
*/
#endif	



