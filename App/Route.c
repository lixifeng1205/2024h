#include "Route.h"
#include "Motor.h"
#include "LineFollow.h"
#include "Buzzer.h"
#include "Delay.h"

static void Route_Beep(void)
{
	BUZZER_ON;
	Delay_ms(ROUTE_BEEP_MS);
	BUZZER_OFF;
	Delay_ms(ROUTE_BEEP_MS);
}

static void Route_Straight(uint16_t time_ms)
{
	Car_Forward(ROUTE_STRAIGHT_SPEED, ROUTE_STRAIGHT_SPEED);
	Delay_ms(time_ms);
	Car_Stop();
}

static void Route_Diagonal(uint16_t time_ms)
{
	Car_Forward(ROUTE_STRAIGHT_SPEED, ROUTE_STRAIGHT_SPEED);
	Delay_ms(time_ms);
	Car_Stop();
}

static void Route_PivotRight39(void)
{
	Car_PivotRight(ROUTE_PIVOT_SPEED);
	Delay_ms(ROUTE_PIVOT_39_MS);
	Car_Stop();
}

static void Route_PivotLeft39(void)
{
	Car_PivotLeft(ROUTE_PIVOT_SPEED);
	Delay_ms(ROUTE_PIVOT_39_MS);
	Car_Stop();
}

static void Route_Arc(void)
{
	/* 从端点向弧线内走一点，避免刚进入时立即被全白判定 */
	Car_Forward(260, 260);
	Delay_ms(120);
	LineFollow_RunUntilLost(ROUTE_ARC_MAX_MS);
	Route_Beep();
}

static void Route_Run1(void)
{
	Route_Straight(ROUTE_T_100_MS);
	Route_Beep();
}

static void Route_Run2(void)
{
	/* A -> B -> C -> D -> A */
	Route_Straight(ROUTE_T_100_MS);
	Route_Beep();
	Route_Arc();
	Route_Straight(ROUTE_T_100_MS);
	Route_Beep();
	Route_Arc();
	Car_Stop();
}

static void Route_Run3(void)
{
	/* A -> C -> B -> D -> A；斜线和转向时间需要现场标定 */
	Route_PivotRight39();
	Route_Diagonal(ROUTE_T_DIAGONAL_MS);
	Route_Beep();
	Route_PivotLeft39();
	Route_Arc();
	Route_PivotLeft39();
	Route_Diagonal(ROUTE_T_DIAGONAL_MS);
	Route_Beep();
	Route_PivotRight39();
	Route_Arc();
	Car_Stop();
}

void Route_Run(uint8_t route_no)
{
	LineFollow_Init();
	LineFollow_SetParams(LINE_BASE_SPEED, LINE_KP, LINE_KD);

	switch (route_no)
	{
		case 1: Route_Run1(); break;
		case 2: Route_Run2(); break;
		case 3: Route_Run3(); break;
		default: Car_Stop(); break;
	}

	Car_Stop();
}
