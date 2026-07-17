#ifndef __BLUETOOTH_H
#define __BLUETOOTH_H

#include "stm32f10x.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define UART3_BT_BAUDRATE     9600
#define UART3_BT_TX_PORT       GPIOB
#define UART3_BT_TX_PIN        GPIO_Pin_10
#define UART3_BT_RX_PORT       GPIOB
#define UART3_BT_RX_PIN        GPIO_Pin_11
#define UART3_BT_GPIO_CLK      RCC_APB2Periph_GPIOB

#define BLE_BUF_SIZE   128

extern uint8_t USART3_RxBuf[BLE_BUF_SIZE];
extern uint16_t USART3_RxLen;

void Bluetooth_Init(void);
void Bluetooth_SendByte(uint8_t data);
void Bluetooth_SendString(uint8_t *str);
void Bluetooth_SendSensorData(void);
void Bluetooth_MainHandler(void);

#endif
