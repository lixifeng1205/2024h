#ifndef __KEY_H__
#define __KEY_H__

#include "stm32f10x.h"

#define KEY1_GPIO_CLK    RCC_APB2Periph_GPIOA
#define KEY1_GPIO_PORT   GPIOA
#define KEY1_GPIO_PIN    GPIO_Pin_15

#define KEY2_GPIO_CLK    RCC_APB2Periph_GPIOB
#define KEY2_GPIO_PORT   GPIOB
#define KEY2_GPIO_PIN    GPIO_Pin_3

#define KEY3_GPIO_CLK    RCC_APB2Periph_GPIOB
#define KEY3_GPIO_PORT   GPIOB
#define KEY3_GPIO_PIN    GPIO_Pin_4

#define KEY4_GPIO_CLK    RCC_APB2Periph_GPIOB
#define KEY4_GPIO_PORT   GPIOB
#define KEY4_GPIO_PIN    GPIO_Pin_5

#define KEY_PRESSED      1
#define KEY_RELEASED     0

#define KEY1_VALUE       1
#define KEY2_VALUE       2
#define KEY3_VALUE       3
#define KEY4_VALUE       4
#define KEY_NONE_VALUE   0

void Key1_Init(void);
void Key2_Init(void);
void Key3_Init(void);
void Key4_Init(void);
void Key_Init(void);
void Key_SetDebounce(uint16_t debounce_ms);
uint8_t Key_GetNum(void);
#endif
