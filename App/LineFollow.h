#ifndef __LINE_FOLLOW_H
#define __LINE_FOLLOW_H

#include "stm32f10x.h"

/* 循迹调试参数：优先修改这里 */
#define LINE_BLACK_LEVEL        0   /* 黑线输出电平：0=低电平，1=高电平 */
#define LINE_BASE_SPEED         360 /* 基础PWM，范围0~999 */
#define LINE_KP                 8   /* 比例参数：偏差越大，修正越强 */
#define LINE_KD                 12  /* 微分参数：抑制摆动 */
#define LINE_SAMPLE_MS          5   /* 循迹控制周期 */
#define LINE_LOST_CONFIRM_MS    100 /* 连续全白多久判定到达弧线终点 */

void LineFollow_Init(void);
void LineFollow_SetParams(uint16_t base_speed, int16_t kp, int16_t kd);
uint8_t LineFollow_Step(void);
uint8_t LineFollow_RunUntilLost(uint16_t max_time_ms);
void LineFollow_Stop(void);
int16_t LineFollow_GetError(void);

#endif
