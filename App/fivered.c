#include "fivered.h"

/* 五路循迹电平变量
   对应关系：FiveRed1=PA8  FiveRed2=PB12  FiveRed3=PB13  FiveRed4=PB14  FiveRed5=PB15
   数值含义：1 = 引脚高电平    0 = 引脚低电平
*/
uint8_t FiveRed1, FiveRed2, FiveRed3, FiveRed4, FiveRed5;

void FiveRed_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure; 
	
	/* 同时开启两个端口时钟，与原驱动写法一致 */
	RCC_APB2PeriphClockCmd(FIVERED1_GPIO_CLK | FIVERED2_5_GPIO_CLK, ENABLE);
	
	/* 配置第1路 PA8 为上拉输入 */
	GPIO_InitStructure.GPIO_Pin = FIVERED1_GPIO_PIN;			
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   		  
	GPIO_Init(FIVERED1_GPIO_PORT, &GPIO_InitStructure);
	
	/* 批量配置第2-5路 PB12~PB15 为上拉输入 */
	GPIO_InitStructure.GPIO_Pin = FIVERED2_GPIO_PIN | FIVERED3_GPIO_PIN | 
	                              FIVERED4_GPIO_PIN | FIVERED5_GPIO_PIN;			
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   		  
	GPIO_Init(FIVERED2_5_GPIO_PORT, &GPIO_InitStructure);
}

/* 主循环循环调用，刷新五路电平到变量中 */
void FiveRed_Read(void)
{
	FiveRed1 = digitalRead(FIVERED1_GPIO_PORT, FIVERED1_GPIO_PIN);
	FiveRed2 = digitalRead(FIVERED2_5_GPIO_PORT, FIVERED2_GPIO_PIN);
	FiveRed3 = digitalRead(FIVERED2_5_GPIO_PORT, FIVERED3_GPIO_PIN);
	FiveRed4 = digitalRead(FIVERED2_5_GPIO_PORT, FIVERED4_GPIO_PIN);
	FiveRed5 = digitalRead(FIVERED2_5_GPIO_PORT, FIVERED5_GPIO_PIN);
}

