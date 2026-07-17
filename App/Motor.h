#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"

/* TB6612引脚，按12V小车2.0 PCB连接 */
#define MOTOR_PWM_MAX 999

void Motor_Init(void);
void Motor_SetLeftSpeed(uint16_t speed);
void Motor_SetRightSpeed(uint16_t speed);
void Motor_Forward(uint16_t left_speed, uint16_t right_speed);
void Motor_Backward(uint16_t left_speed, uint16_t right_speed);
void Motor_Stop(void);

#endif
