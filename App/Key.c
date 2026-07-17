#include "Key.h"
#include "Delay.h"

static uint16_t key_debounce_ms = 20;

void Key1_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(KEY1_GPIO_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);
}

void Key2_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(KEY2_GPIO_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);
}

void Key3_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(KEY3_GPIO_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = KEY3_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(KEY3_GPIO_PORT, &GPIO_InitStructure);
}

void Key4_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(KEY4_GPIO_CLK, ENABLE);
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = KEY4_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(KEY4_GPIO_PORT, &GPIO_InitStructure);
}

void Key_Init(void)
{
	Key1_Init();
	Key2_Init();
	Key3_Init();
	Key4_Init();
}

void Key_SetDebounce(uint16_t debounce_ms)
{
	key_debounce_ms = debounce_ms;
}

uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;
	if (GPIO_ReadInputDataBit(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == 0)
	{
		Delay_ms(key_debounce_ms);
		while (GPIO_ReadInputDataBit(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == 0);
		Delay_ms(key_debounce_ms);
		KeyNum = KEY1_VALUE;
	}
	if (GPIO_ReadInputDataBit(KEY2_GPIO_PORT, KEY2_GPIO_PIN) == 0)
	{
		Delay_ms(key_debounce_ms);
		while (GPIO_ReadInputDataBit(KEY2_GPIO_PORT, KEY2_GPIO_PIN) == 0);
		Delay_ms(key_debounce_ms);
		KeyNum = KEY2_VALUE;
	}
	if (GPIO_ReadInputDataBit(KEY3_GPIO_PORT, KEY3_GPIO_PIN) == 0)
	{
		Delay_ms(key_debounce_ms);
		while (GPIO_ReadInputDataBit(KEY3_GPIO_PORT, KEY3_GPIO_PIN) == 0);
		Delay_ms(key_debounce_ms);
		KeyNum = KEY3_VALUE;
	}
	if (GPIO_ReadInputDataBit(KEY4_GPIO_PORT, KEY4_GPIO_PIN) == 0)
	{
		Delay_ms(key_debounce_ms);
		while (GPIO_ReadInputDataBit(KEY4_GPIO_PORT, KEY4_GPIO_PIN) == 0);
		Delay_ms(key_debounce_ms);
		KeyNum = KEY4_VALUE;
	}
	return KeyNum;
}
