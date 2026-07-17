#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f10x.h"

/* 定义LED连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */
#define BUZZER_GPIO_PORT    	GPIOC		              /* GPIO端口 */
#define BUZZER_GPIO_CLK 	    RCC_APB2Periph_GPIOC	/* PC13zhuanyong */
#define BUZZER_GPIO_PIN			  GPIO_Pin_14			        
			 


/* 直接操作寄存器的方法控制IO */
#define	digitalHi(p,i)		 {p->BSRR=i;}	 //输出为高电平		
#define digitalLo(p,i)		 {p->BRR=i;}	 //输出低电平
#define digitalToggle(p,i) {p->ODR ^=i;} //输出反转状态

#define BUZZER_TOGGLE		 digitalToggle(BUZZER_GPIO_PORT,BUZZER_GPIO_PIN)
#define BUZZER_OFF		   digitalHi(BUZZER_GPIO_PORT,BUZZER_GPIO_PIN)
#define BUZZER_ON			   digitalLo(BUZZER_GPIO_PORT,BUZZER_GPIO_PIN)



void Buzzer_Init(void);
void Buzzer_Handler(void);

#endif
