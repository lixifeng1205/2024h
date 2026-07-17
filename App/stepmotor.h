#ifndef __STEPMOTOR_H
#define	__STEPMOTOR_H
#include "stm32f10x.h"


//int main(void)
//{	
//	   MOTOR_Init();
//		 while (1)
//		{		
//	   
//		MOTOR_Direction_Angle(1,0,90,1);   //第一个设置旋转方向 二设置步进模式 三设置旋转角度 四设置步进延时ms
//    MOTOR_STOP();
//		}
//}

 
#define	MOTOR_A_CLK				RCC_APB2Periph_GPIOB
#define	MOTOR_B_CLK				RCC_APB2Periph_GPIOB
#define	MOTOR_C_CLK				RCC_APB2Periph_GPIOB
#define	MOTOR_D_CLK				RCC_APB2Periph_GPIOB

#define MOTOR_A_PROT 			GPIOB
#define MOTOR_B_PROT 			GPIOB
#define MOTOR_C_PROT 			GPIOB
#define MOTOR_D_PROT 			GPIOB

#define MOTOR_A 				GPIO_Pin_12
#define MOTOR_B 				GPIO_Pin_13
#define MOTOR_C 				GPIO_Pin_14
#define MOTOR_D 				GPIO_Pin_15

 
#define MOTOR_A_HIGH GPIO_SetBits(MOTOR_A_PROT,MOTOR_A)
#define MOTOR_A_LOW GPIO_ResetBits(MOTOR_A_PROT,MOTOR_A)
 
#define MOTOR_B_HIGH GPIO_SetBits(MOTOR_B_PROT,MOTOR_B)
#define MOTOR_B_LOW GPIO_ResetBits(MOTOR_B_PROT,MOTOR_B)
 
#define MOTOR_C_HIGH GPIO_SetBits(MOTOR_C_PROT,MOTOR_C)
#define MOTOR_C_LOW GPIO_ResetBits(MOTOR_C_PROT,MOTOR_C)
 
#define MOTOR_D_HIGH GPIO_SetBits(MOTOR_D_PROT,MOTOR_D)
#define MOTOR_D_LOW GPIO_ResetBits(MOTOR_D_PROT,MOTOR_D)
 
/*********************END**********************/
 
void MOTOR_Init(void);
void MOTOR_Rhythm_4_1_4(u8 step,u8 dly);
void MOTOR_Direction(u8 dir,u8 num,u8 dly);
void MOTOR_Direction_Angle(u8 dir,u8 num,u16 angle,u8 dly);
void MOTOR_STOP(void);
#endif
