#include "HCSR04.h"
#include "Delay.h"

// 全局计时变量：记录Echo高电平期间的定时器中断次数（外部请勿直接修改）
static uint16_t HCSR04_Time_Count = 0;

/************************* 定时器初始化（内部调用，无需外部调用） *************************/
static void HCSR04_TIM_Init(void)
{
    // 1. 使能定时器时钟
    RCC_APB1PeriphClockCmd(HCSR04_TIM_CLK, ENABLE);

    // 2. 配置定时器内部时钟模式
    TIM_InternalClockConfig(HCSR04_TIM);

    // 3. 定时器基础参数配置
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;          // 时钟不分频
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;      // 向上计数模式
    TIM_TimeBaseInitStructure.TIM_Period = HCSR04_TIM_ARR;               // 自动重装载值（宏定义）
    TIM_TimeBaseInitStructure.TIM_Prescaler = HCSR04_TIM_PSC;             // 预分频器值（宏定义）
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;                 // 普通定时器置0
    TIM_TimeBaseInit(HCSR04_TIM, &TIM_TimeBaseInitStructure);

    // 4. 清除中断标志，使能更新中断
    TIM_ClearFlag(HCSR04_TIM, TIM_FLAG_Update);
    TIM_ITConfig(HCSR04_TIM, TIM_IT_Update, ENABLE);

    // 5. 配置NVIC中断优先级
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = HCSR04_TIM_IRQn;                // 定时器中断通道（宏定义）
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;                      // 使能中断通道
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;            // 抢占优先级（可根据系统调整）
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;                   // 响应优先级（可根据系统调整）
    NVIC_Init(&NVIC_InitStructure);

    // 6. 启动定时器
    TIM_Cmd(HCSR04_TIM, ENABLE);
}

/************************* 定时器中断服务函数 *************************/
void HCSR04_TIM_IRQHandler(void)
{
    // 判断是否为定时器更新中断
    if (TIM_GetITStatus(HCSR04_TIM, TIM_IT_Update) == SET)
    {
        // Echo引脚为高电平时，累加计时变量（对应100us）
        if (GPIO_ReadInputDataBit(HCSR04_ECHO_GPIO_PORT, HCSR04_ECHO_GPIO_PIN) == 1)
        {
            HCSR04_Time_Count++;
        }
        // 清除中断挂起标志
        TIM_ClearITPendingBit(HCSR04_TIM, TIM_IT_Update);
    }
}

/************************* 公开函数实现 *************************/
void HCSR04_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    // 1. 使能GPIO时钟
    RCC_APB2PeriphClockCmd(HCSR04_TRIG_GPIO_CLK | HCSR04_ECHO_GPIO_CLK, ENABLE);

    // 2. 配置Trig引脚：推挽输出，50MHz
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Pin = HCSR04_TRIG_GPIO_PIN;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(HCSR04_TRIG_GPIO_PORT, &GPIO_InitStruct);

    // 3. 配置Echo引脚：下拉输入，50MHz
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_InitStruct.GPIO_Pin = HCSR04_ECHO_GPIO_PIN;
    GPIO_Init(HCSR04_ECHO_GPIO_PORT, &GPIO_InitStruct);

    // 4. Trig引脚初始置低
    GPIO_ResetBits(HCSR04_TRIG_GPIO_PORT, HCSR04_TRIG_GPIO_PIN);

    // 5. 初始化定时器（无需外部单独调用定时器初始化）
    HCSR04_TIM_Init();
}

void HCSR04_Start(void)
{
    // 1. 发送高电平触发脉冲（时长由宏定义配置）
    GPIO_SetBits(HCSR04_TRIG_GPIO_PORT, HCSR04_TRIG_GPIO_PIN);
    Delay_us(HCSR04_TRIG_DELAY_US);
    GPIO_ResetBits(HCSR04_TRIG_GPIO_PORT, HCSR04_TRIG_GPIO_PIN);

    // 2. 重置计时变量，重启定时器（确保计时准确）
    HCSR04_Time_Count = 0;
    TIM_SetCounter(HCSR04_TIM, 0);
    TIM_Cmd(HCSR04_TIM, ENABLE);
}

uint16_t HCSR04_GetValue(void)
{
    uint16_t distance = 0;

    // 1. 启动测距，等待测距完成
    HCSR04_Start();
    Delay_ms(HCSR04_MEASURE_DELAY_MS);
    TIM_Cmd(HCSR04_TIM, DISABLE);

    // 2. 判断是否超出最大量程，超出则返回0
    if (HCSR04_Time_Count > HCSR04_MAX_TIME)
    {
        return 0;
    }

    // 3. 计算距离（往返路程，需除以2）
    // 公式：(计时总时间 * 声速) / 2 ，声速取34000cm/s
    distance = ((HCSR04_Time_Count * 0.0001f) * 34000) / 2;

    return distance;
}
