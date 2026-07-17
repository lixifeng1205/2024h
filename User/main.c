#include "stm32f10x.h"
#include "misc.h"
#include "OLED.h"
#include "Delay.h"
#include "Key.h"
#include "Motor.h"
#include "Encoder.h"

/* 所有调试参数都集中在这里，调试时只改本文件。 */
#define MOTOR_TEST_SPEED       500
#define KEY_DEBOUNCE_MS        20
#define DISPLAY_REFRESH_MS     100

#define OLED_VALUE_X           16
#define OLED_LEFT_Y            0
#define OLED_RIGHT_Y           16
#define OLED_KEY_Y             32
#define OLED_PULSE_DIGITS      8

int main(void)
{
	uint8_t key;

	/* 初始化顺序和系统配置统一放在主函数。 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	OLED_Init();
	Key_SetDebounce(KEY_DEBOUNCE_MS);
	Key_Init();
	Motor_Init();
	Encoder_Init();
	Motor_Stop();

	OLED_Clear();
	OLED_ShowString(0, OLED_LEFT_Y, "L:", OLED_8X16);
	OLED_ShowString(0, OLED_RIGHT_Y, "R:", OLED_8X16);
	OLED_ShowString(0, OLED_KEY_Y, "K:", OLED_8X16);

	while (1)
	{
		/* 按键功能：1 前进，2 后退，3 停止，4 脉冲清零。 */
		key = Key_GetNum();
		if (key == KEY1_VALUE) Motor_Forward(MOTOR_TEST_SPEED, MOTOR_TEST_SPEED);
		if (key == KEY2_VALUE) Motor_Backward(MOTOR_TEST_SPEED, MOTOR_TEST_SPEED);
		if (key == KEY3_VALUE) Motor_Stop();
		if (key == KEY4_VALUE) Encoder_Reset();

		/* OLED 只显示当前左右编码器脉冲和最近一次按键。 */
		OLED_ShowNum(OLED_VALUE_X, OLED_LEFT_Y, Encoder_GetLeftPulse(), OLED_PULSE_DIGITS, OLED_8X16);
		OLED_ShowNum(OLED_VALUE_X, OLED_RIGHT_Y, Encoder_GetRightPulse(), OLED_PULSE_DIGITS, OLED_8X16);
		OLED_ShowNum(OLED_VALUE_X, OLED_KEY_Y, key, 1, OLED_8X16);
		Delay_ms(DISPLAY_REFRESH_MS);
	}
}
