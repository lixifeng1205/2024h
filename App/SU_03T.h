#ifndef SU03T_H_
#define SU03T_H_

#include "stm32f10x.h"

//int main(void)
//{	
//		Su_03T_Init();
//		while (1)
//		{		
//			Uart2_SendCMD1(0x01,sensor_data.HR);             //通过串口发送获取到的信息如（温湿度）·
//		 	Uart2_SendCMD1(0x02,sensor_data.SpO2);
//			Uart2_SendCMD1(0x03,StepCounter_GetStepNum());
//		  Uart2_SendCMD2(0x04,integer_part,decimal_part);
//		}
//}




#define SU03T_USARTx           USART2
#define SU03T_IRQn             USART2_IRQn
#define SU03T_IRQHandler       USART2_IRQHandler


#define SU03T_GPIO_PORT        GPIOA
#define SU03T_TX_PIN           GPIO_Pin_2
#define SU03T_RX_PIN           GPIO_Pin_3

#define SU03T_GPIO_CLK         RCC_APB2Periph_GPIOA
#define SU03T_USART_CLK        RCC_APB1Periph_USART2


#define SU03T_PREEMPTION_PRIO  1
#define SU03T_SUB_PRIO         0

#define SU03T_BAUDRATE         9600


struct SU03T{
	uint8_t Rxbuf[10];
	uint8_t RxNum;
	uint8_t RxOver;
};

extern struct SU03T su03t;
void Su_03T_Init(void);
void Su03t_Tx(uint8_t ch);
void Suo3t_Tx_Buff(uint8_t buff[],uint16_t len);
void Suo3t_Tx_Str(uint8_t buff[]);
void Su03tDel(void);
void Uart2_SendCmd(int len);
void Uart2_SendCMD1(int dat1, int dat2);
void Uart2_SendCMD2(int dat1, int dat2,int dat3);
#endif

