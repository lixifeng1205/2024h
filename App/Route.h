#ifndef __ROUTE_H
#define __ROUTE_H

#include "stm32f10x.h"

/* 第一问调试参数：主要修改前3项 */
#define ROUTE_STRAIGHT_SPEED 380  /* 直线PWM，范围0~999 */
#define ROUTE_T_100_MS       3000 /* A到B的运行时间，单位ms */
#define ROUTE_BEEP_MS        100  /* 到达B点后的单次蜂鸣时间 */

/* 后续路线参数，第一问暂时不用 */
#define ROUTE_T_DIAGONAL_MS  3800
#define ROUTE_PIVOT_SPEED    350
#define ROUTE_PIVOT_39_MS    260
#define ROUTE_ARC_MAX_MS     7000

void Route_Run(uint8_t route_no);

#endif
