#include "Encoder.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_exti.h"
#include "misc.h"

/* 左编码器：PA0、PA1；右编码器：PA6、PA7 */
/* 简单计数版本只使用主相：左PA1，右PA7 */
static volatile uint32_t left_pulse = 0;
static volatile uint32_t right_pulse = 0;

void Encoder_Init(void)
{
	GPIO_InitTypeDef gpio;
	EXTI_InitTypeDef exti;
	NVIC_InitTypeDef nvic;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
			RCC_APB2Periph_AFIO, ENABLE);

	/* 四根编码器线都作为输入，PA0/PA6预留给以后双相解码 */
	gpio.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_6 | GPIO_Pin_7;
	gpio.GPIO_Mode = GPIO_Mode_IPU;
	gpio.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &gpio);

	/* 左轮主相PA1上升沿中断 */
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);
	exti.EXTI_Line = EXTI_Line1;
	exti.EXTI_Mode = EXTI_Mode_Interrupt;
	exti.EXTI_Trigger = EXTI_Trigger_Rising;
	exti.EXTI_LineCmd = ENABLE;
	EXTI_Init(&exti);

	/* 右轮主相PA7上升沿中断 */
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource7);
	exti.EXTI_Line = EXTI_Line7;
	EXTI_Init(&exti);

	nvic.NVIC_IRQChannel = EXTI1_IRQn;
	nvic.NVIC_IRQChannelPreemptionPriority = 1;
	nvic.NVIC_IRQChannelSubPriority = 0;
	nvic.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&nvic);

	nvic.NVIC_IRQChannel = EXTI9_5_IRQn;
	NVIC_Init(&nvic);
}

uint32_t Encoder_GetLeftPulse(void)
{
	return left_pulse;
}

uint32_t Encoder_GetRightPulse(void)
{
	return right_pulse;
}

void Encoder_Reset(void)
{
	left_pulse = 0;
	right_pulse = 0;
}

void EXTI1_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line1) != RESET)
	{
		left_pulse++;
		EXTI_ClearITPendingBit(EXTI_Line1);
	}
}

void EXTI9_5_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line7) != RESET)
	{
		right_pulse++;
		EXTI_ClearITPendingBit(EXTI_Line7);
	}
}
