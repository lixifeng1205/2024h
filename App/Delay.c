#include "stm32f10x.h"
#include "Delay.h"

/**
  * @brief  微秒级延时（修复版）
  * @param  xus 延时时长，范围：0~233015（72MHz主频下）
  * @retval 无
  */
void Delay_us(uint32_t xus)
{
    // 边界检查：xus为0时直接返回，避免无效操作
    if(xus == 0) return;
    
    // 1. 设置SysTick重装值（72MHz主频，1us对应72个时钟周期）
    SysTick->LOAD = 72 * xus - 1;  // 减1：因为计数器从0开始计数，确保准确延时
    // 2. 清空当前计数值
    SysTick->VAL = 0x00;
    // 3. 启用SysTick，时钟源为HCLK（72MHz）
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
    // 4. 等待计数完成（COUNTFLAG置1）
    while(!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));
    // 5. 关闭SysTick定时器
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    // 6. 清空计数值（可选，确保下次延时初始状态干净）
    SysTick->VAL = 0x00;
}

/**
  * @brief  毫秒级延时
  * @param  xms 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_ms(uint32_t xms)
{
    while(xms--)
    {
        Delay_us(1000);  // 1ms = 1000us
    }
}
 
/**
  * @brief  秒级延时
  * @param  xs 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_s(uint32_t xs)
{
    while(xs--)
    {
        Delay_ms(1000);  // 1s = 1000ms
    }
}
