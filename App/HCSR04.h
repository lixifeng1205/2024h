#ifndef __HCSR04_H
#define __HCSR04_H

#include "stm32f10x.h"

/*****************************代码示例（main.c）*************************************************
int main(void)
{  
		
		OLED_Init();
		HCSR04_Init();
    while(1)
    {  
				OLED_ShowNum(0, 0, HCSR04_GetValue(),3,OLED_8X16);			//显示距离


		} 
}
************************************************************************************************/
/************************* 可配置宏定义（移植时仅需修改此处） *************************/
// ---------------------- GPIO 配置宏 ----------------------
#define HCSR04_TRIG_GPIO_PORT    GPIOA                  // Trig引脚所属GPIO端口
#define HCSR04_TRIG_GPIO_PIN     GPIO_Pin_0             // Trig引脚编号
#define HCSR04_TRIG_GPIO_CLK     RCC_APB2Periph_GPIOA   // Trig引脚所属GPIO时钟

#define HCSR04_ECHO_GPIO_PORT    GPIOA                  // Echo引脚所属GPIO端口
#define HCSR04_ECHO_GPIO_PIN     GPIO_Pin_1             // Echo引脚编号
#define HCSR04_ECHO_GPIO_CLK     RCC_APB2Periph_GPIOA   // Echo引脚所属GPIO时钟

// ---------------------- 定时器配置宏 ----------------------
#define HCSR04_TIM               TIM2                   // 用于计时的定时器
#define HCSR04_TIM_CLK           RCC_APB1Periph_TIM2    // 定时器时钟
#define HCSR04_TIM_IRQn          TIM2_IRQn              // 定时器中断通道
#define HCSR04_TIM_IRQHandler    TIM2_IRQHandler        // 定时器中断服务函数名

// ---------------------- 定时器参数宏（可选修改） ----------------------
#define HCSR04_TIM_PSC           0                      // 定时器预分频器
#define HCSR04_TIM_ARR           7199                   // 定时器自动重装载值（72MHz下，中断间隔100us）

// ---------------------- 测距参数宏（可选修改） ----------------------
#define HCSR04_TRIG_DELAY_US     45                     // Trig触发脉冲时长（us）
#define HCSR04_MAX_TIME          235                    // 最大计时数（对应400cm量程，100us/次）
#define HCSR04_MEASURE_DELAY_MS  100                    // 单次测距等待时间（ms）

/************************* 函数声明 *************************/
void HCSR04_Init(void);        // 初始化HC-SR04（GPIO+定时器）
void HCSR04_Start(void);       // 发送触发脉冲，启动测距计时
uint16_t HCSR04_GetValue(void); // 获取测距结果（单位：cm）

#endif
