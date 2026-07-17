#include "SU_03T.h"



static int Send_buf[10] = {0} ; 
//串口2
struct SU03T su03t;
void Su_03T_Init(void)
{
	RCC_APB2PeriphClockCmd(SU03T_GPIO_CLK,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure; 
	GPIO_InitStructure.GPIO_Pin= SU03T_TX_PIN;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;//复用推挽,TX,发送数据
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(SU03T_GPIO_PORT, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin=SU03T_RX_PIN;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;//浮空输入,RX，接受数据
	GPIO_Init(SU03T_GPIO_PORT, &GPIO_InitStructure);
	
	RCC_APB1PeriphClockCmd(SU03T_USART_CLK,ENABLE);
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = SU03T_BAUDRATE;  //波特率
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;  //数据长度
  USART_InitStructure.USART_StopBits = USART_StopBits_1;  //停止位
  USART_InitStructure.USART_Parity = USART_Parity_No;  //不使用校验
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//硬件流控制7
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(SU03T_USARTx,&USART_InitStructure);
	USART_ITConfig(SU03T_USARTx,USART_IT_RXNE,ENABLE);
	USART_ITConfig(SU03T_USARTx,USART_IT_IDLE,ENABLE);	//启动串口空闲中断
	USART_Cmd(SU03T_USARTx,ENABLE);	
	
	
	NVIC_InitTypeDef   NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = SU03T_IRQn;//中断通道PX0  在STM32F10X.h文件
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;//响应优先级
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//使能
	NVIC_Init(&NVIC_InitStructure);	
}
//中断函数
void SU03T_IRQHandler(void)
{
 	uint8_t data;
	data=0;
	//1.判断接收中断是否发生
  if (USART_GetITStatus(SU03T_USARTx, USART_IT_RXNE) != RESET)
  {
		//3.清楚中断标记
		if(su03t.RxNum<=10){	
			su03t.Rxbuf[su03t.RxNum++]=USART_ReceiveData(SU03T_USARTx);
		}
    USART_ClearITPendingBit(SU03T_USARTx,USART_IT_RXNE);
  }
	//空闲中断，接受不定长数据，判断数据是否接受完毕
  if (USART_GetITStatus(SU03T_USARTx, USART_IT_IDLE) != RESET){
		//自己代码
		su03t.RxOver=1;
		//清楚中断标记

		data=SU03T_USARTx->SR;
		data=SU03T_USARTx->DR;
		Su03tDel();
		
	}
}

void Su03t_Tx(uint8_t  Data)                               //串口发送一个字节；字节 (byte)    1byte=8bit
{
	while(USART_GetFlagStatus(SU03T_USARTx, USART_FLAG_TXE) == RESET);    //USART_FLAG_TXE发送寄存器空
	
	USART_SendData(SU03T_USARTx, Data);                                   //从串口2发送传入的数据
	
	while(USART_GetFlagStatus(SU03T_USARTx, USART_FLAG_TC) == RESET);	    //USART_FLAG_TC发送完成标志
}

//发送固定长度字节:数组
void Suo3t_Tx_Buff(uint8_t buff[],uint16_t len){
	for(uint16_t i=0;i<len;i++){
		Su03t_Tx(buff[i]);
	}
}
//发送未知长度字节:字符串
void Suo3t_Tx_Str(uint8_t buff[]){
	while(*buff!='\0')
	{
		Su03t_Tx(*buff);
		buff++;
	}
}

void Uart2_SendCmd(int len)
{	
    int i = 0 ;
	
	  Su03t_Tx(0xAA);       //起始
	  Su03t_Tx(0x55); 
	
    for(i=0; i<len; i++)         //数据
      {	  
			   Su03t_Tx(Send_buf[i]);   //len 为8 ；依次将Send_buf[0]、Send_buf[1]　！！！Send_buf[8]  发送出来	
      }
		
    Su03t_Tx(0x55);       
	  Su03t_Tx(0xAA);      //结束
		
}

void Uart2_SendCMD1(int dat1, int dat2)
{

    Send_buf[0] = (int)(dat1);         //datal
    Send_buf[1] = (int)(dat2);         //data2
//    Send_buf[2] = (int)(dat3);         //data3
//	  Send_buf[3] = (int)(dat4);         //data3
//	  Send_buf[4] = (int)(dat5);         //data3
	  Uart2_SendCmd(2);                 //发送此帧数据   注意此处写6  然后注意是大写  USART3_SendCmd(6); 
}

void Uart2_SendCMD2(int dat1, int dat2,int dat3)
{

    Send_buf[0] = (int)(dat1);         //datal
    Send_buf[1] = (int)(dat2);         //data2
    Send_buf[2] = (int)(dat3);         //data3
//	Send_buf[3] = (int)(dat4);         //data3
//	Send_buf[4] = (int)(dat5);         //data3
	  Uart2_SendCmd(3);                 //发送此帧数据   注意此处写6  然后注意是大写  USART3_SendCmd(6); 
}







uint16_t count=0;
void Su03tDel(void){
		//1.判断是否完成接受
	if(su03t.RxOver==1)
	{	
		//2.判断帧头帧尾
		if(su03t.Rxbuf[0]==0xAA &&su03t.Rxbuf[2]==0XFF)
		{
			switch(su03t.Rxbuf[1])
			{
				case 0x01:
				case 0x02:
				case 0x03:
				case 0x04:
				case 0x05:
				case 0x06:
				case 0x07:
				default :break;
			}
		
		//5.清空接受区域
		su03t.RxOver=0;
		su03t.RxNum=0;
		}
	}
}


