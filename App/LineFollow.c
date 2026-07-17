#include "LineFollow.h"
#include "fivered.h"
#include "Motor.h"
#include "Delay.h"

static uint16_t line_base_speed = LINE_BASE_SPEED;
static int16_t line_kp = LINE_KP;
static int16_t line_kd = LINE_KD;
static int16_t line_last_error = 0;

static int16_t LineFollow_LimitCorrection(int16_t correction)
{
	if (correction > 500) return 500;
	if (correction < -500) return -500;
	return correction;
}

static uint16_t LineFollow_LimitSpeed(int16_t speed)
{
	if (speed < 0) return 0;
	if (speed > MOTOR_PWM_MAX) return MOTOR_PWM_MAX;
	return (uint16_t)speed;
}

void LineFollow_Init(void)
{
	line_last_error = 0;
}

void LineFollow_SetParams(uint16_t base_speed, int16_t kp, int16_t kd)
{
	line_base_speed = base_speed > MOTOR_PWM_MAX ? MOTOR_PWM_MAX : base_speed;
	line_kp = kp;
	line_kd = kd;
}

int16_t LineFollow_GetError(void)
{
	return line_last_error;
}

uint8_t LineFollow_Step(void)
{
	int16_t sum = 0;
	uint8_t count = 0;
	int16_t error;
	int16_t correction;
	int16_t left_speed;
	int16_t right_speed;

	FiveRed_Read();

	/* 传感器左右安装反了：物理5/4对应逻辑左1/左2 */
	if (FiveRed5 == LINE_BLACK_LEVEL) { sum -= 20; count++; }
	if (FiveRed4 == LINE_BLACK_LEVEL) { sum -= 10; count++; }
	if (FiveRed3 == LINE_BLACK_LEVEL) { count++; }
	if (FiveRed2 == LINE_BLACK_LEVEL) { sum += 10; count++; }
	if (FiveRed1 == LINE_BLACK_LEVEL) { sum += 20; count++; }

	/* 丢线时沿上一次偏差方向寻找线路 */
	if (count == 0)
	{
		if (line_last_error < 0)
			Car_Forward(0, line_base_speed);
		else
			Car_Forward(line_base_speed, 0);
		return 1;
	}

	error = sum / count;
	correction = line_kp * error + line_kd * (error - line_last_error);
	correction = LineFollow_LimitCorrection(correction);

	left_speed = (int16_t)line_base_speed + correction;
	right_speed = (int16_t)line_base_speed - correction;
	Car_Forward(LineFollow_LimitSpeed(left_speed),
				LineFollow_LimitSpeed(right_speed));

	line_last_error = error;
	return 0;
}

uint8_t LineFollow_RunUntilLost(uint16_t max_time_ms)
{
	uint16_t elapsed = 0;
	uint8_t lost_count = 0;
	uint8_t lost_limit = LINE_LOST_CONFIRM_MS / LINE_SAMPLE_MS;

	while (elapsed < max_time_ms)
	{
		if (LineFollow_Step())
		{
			if (lost_count < 50) lost_count++;
		}
		else
		{
			lost_count = 0;
		}

		if (lost_count >= lost_limit)
		{
			LineFollow_Stop();
			return 1;
		}

		Delay_ms(LINE_SAMPLE_MS);
		elapsed += LINE_SAMPLE_MS;
	}

	LineFollow_Stop();
	return 0;
}

void LineFollow_Stop(void)
{
	Car_Stop();
}
