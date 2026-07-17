#include "LED.h"

static void delay_ms(u16 time)
{    
   u16 i=0;  
   while(time--)
   {
      i=12000;  //自己定义
      while(i--) ;    
   }
}

void Led_Init(void)
{

		GPIO_InitTypeDef GPIO_InitStructure;
		RCC_APB2PeriphClockCmd( LED_GPIO_CLK , ENABLE);
		
	
		GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN  ;			
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   		  
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		
		GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);	
		
		LED_OFF;
//		LED1_ON;
}

void Led1_Init(void)
{

		GPIO_InitTypeDef GPIO_InitStructure;
		RCC_APB2PeriphClockCmd( LED1_GPIO_CLK , ENABLE);
		GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
//		GPIO_InitStructure.GPIO_Pin = LED1_GPIO_PIN |LED2_GPIO_PIN ;	
		GPIO_InitStructure.GPIO_Pin = LED1_GPIO_PIN ;	
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   		  
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		
		GPIO_Init(LED1_GPIO_PORT, &GPIO_InitStructure);	
		LED1_OFF;
//		LED2_OFF;
		
}

void Led_Flicker(void)
{
	
		LED_ON;
		delay_ms(1000);
		LED_OFF;
		delay_ms(1000);
}
