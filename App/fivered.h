#ifndef __FIVERED_H
#define __FIVERED_H

#include "stm32f10x.h"

/* 五路循迹引脚定义
   路1: PA8    路2: PB12    路3: PB13    路4: PB14    路5: PB15
*/
#define FIVERED1_GPIO_PORT     GPIOA		              
#define FIVERED1_GPIO_CLK 	 RCC_APB2Periph_GPIOA
#define FIVERED1_GPIO_PIN	 GPIO_Pin_8

#define FIVERED2_5_GPIO_PORT   GPIOB		              
#define FIVERED2_5_GPIO_CLK 	 RCC_APB2Periph_GPIOB
#define FIVERED2_GPIO_PIN	 GPIO_Pin_12
#define FIVERED3_GPIO_PIN	 GPIO_Pin_13
#define FIVERED4_GPIO_PIN	 GPIO_Pin_14
#define FIVERED5_GPIO_PIN	 GPIO_Pin_15

/* 寄存器直接读取IO电平，1=高电平 0=低电平，与原有蜂鸣器驱动风格统一 */
#define digitalRead(p,i)    ((p->IDR & i) ? 1 : 0)

/* 五路电平存储变量，外部可直接调用 */
extern uint8_t FiveRed1, FiveRed2, FiveRed3, FiveRed4, FiveRed5;

void FiveRed_Init(void);
void FiveRed_Read(void);

#endif
