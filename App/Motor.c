#include "Motor.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_tim.h"

/* 左轮(A)：AIN1=PA4，AIN2=PA5，PWMA=PB8(TIM4_CH3) */
/* 右轮(B)：BIN1=PB0，BIN2=PB1，PWMB=PB9(TIM4_CH4) */
/* STBY接板载+5V，TB6612上电即使能，不占用STM32引脚 */

static uint16_t Motor_LimitSpeed(uint16_t speed)
{
	if (speed > MOTOR_PWM_MAX)
		return MOTOR_PWM_MAX;
	return speed;
}

void Motor_Init(void)
{
	GPIO_InitTypeDef gpio;
	TIM_TimeBaseInitTypeDef tim;
	TIM_OCInitTypeDef pwm;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
			RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

	/* PA4、PA5：左电机方向 */
	gpio.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	gpio.GPIO_Mode = GPIO_Mode_Out_PP;
	gpio.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &gpio);

	/* PB0、PB1：右电机方向 */
	gpio.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_Init(GPIOB, &gpio);

	/* PB8、PB9：TIM4的两路PWM输出 */
	gpio.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
	gpio.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOB, &gpio);

	GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5);
	GPIO_ResetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1);

	/* 72MHz时得到约1kHz PWM，占空比范围0~999 */
	tim.TIM_Prescaler = 71;
	tim.TIM_Period = MOTOR_PWM_MAX;
	tim.TIM_ClockDivision = TIM_CKD_DIV1;
	tim.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM4, &tim);

	pwm.TIM_OCMode = TIM_OCMode_PWM1;
	pwm.TIM_OutputState = TIM_OutputState_Enable;
	pwm.TIM_OCPolarity = TIM_OCPolarity_High;
	pwm.TIM_Pulse = 0;
	TIM_OC3Init(TIM4, &pwm);
	TIM_OC4Init(TIM4, &pwm);
	TIM_OC3PreloadConfig(TIM4, TIM_OCPreload_Enable);
	TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(TIM4, ENABLE);
	TIM_Cmd(TIM4, ENABLE);
}

void Motor_SetLeftSpeed(uint16_t speed)
{
	TIM_SetCompare3(TIM4, Motor_LimitSpeed(speed));
}

void Motor_SetRightSpeed(uint16_t speed)
{
	TIM_SetCompare4(TIM4, Motor_LimitSpeed(speed));
}

void Motor_Forward(uint16_t left_speed, uint16_t right_speed)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_4);
	GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	GPIO_SetBits(GPIOB, GPIO_Pin_0);
	GPIO_ResetBits(GPIOB, GPIO_Pin_1);
	Motor_SetLeftSpeed(left_speed);
	Motor_SetRightSpeed(right_speed);
}

void Motor_Backward(uint16_t left_speed, uint16_t right_speed)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_4);
	GPIO_SetBits(GPIOA, GPIO_Pin_5);
	GPIO_ResetBits(GPIOB, GPIO_Pin_0);
	GPIO_SetBits(GPIOB, GPIO_Pin_1);
	Motor_SetLeftSpeed(left_speed);
	Motor_SetRightSpeed(right_speed);
}

void Motor_Stop(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5);
	GPIO_ResetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1);
	Motor_SetLeftSpeed(0);
	Motor_SetRightSpeed(0);
}
