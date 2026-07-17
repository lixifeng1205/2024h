#include "bluetooth.h"
#include "LED.h"
#include "Motor.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

uint8_t USART3_RxBuf[BLE_BUF_SIZE];
uint16_t USART3_RxLen = 0;

extern uint16_t x1, x2, x, y, z, x_max;

uint8_t temp_max  = 30;
uint8_t humi_max  = 70;
uint8_t light_max = 100;
uint8_t ec_max    = 200;
uint8_t rain_max  = 50;

static void UART3_ConfigRCC(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
}

static void UART3_ConfigGPIO(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(UART3_BT_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin = UART3_BT_TX_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(UART3_BT_TX_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = UART3_BT_RX_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(UART3_BT_RX_PORT, &GPIO_InitStructure);
}

static void UART3_ConfigMODE(void)
{
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    USART_DeInit(USART3);

    USART_InitStructure.USART_BaudRate = UART3_BT_BAUDRATE;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

    USART_Init(USART3, &USART_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
    USART_Cmd(USART3, ENABLE);
}

void Bluetooth_Init(void)
{
    UART3_ConfigRCC();
    UART3_ConfigGPIO();
    UART3_ConfigMODE();
    memset(USART3_RxBuf, 0, BLE_BUF_SIZE);
    USART3_RxLen = 0;
}

void Bluetooth_SendByte(uint8_t data)
{
    USART_SendData(USART3, data);
    while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
}

void Bluetooth_SendString(uint8_t *str)
{
    while (*str != '\0')
    {
        Bluetooth_SendByte(*str);
        str++;
    }
}

void USART3_IRQHandler(void)
{
    uint8_t rx_data;

    if (USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
    {
        rx_data = USART_ReceiveData(USART3);

        if (USART3_RxLen < BLE_BUF_SIZE)
        {
            USART3_RxBuf[USART3_RxLen++] = rx_data;
            USART3_RxBuf[USART3_RxLen] = '\0';
        }
        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
    }
}

uint8_t JSON_ExtractNumValue(char *json, const char *key, uint16_t *result)
{
    char key_buf[32];
    char *key_start, *colon, *num_start, *num_end;
    uint16_t num_len;
    char num_buf[10];

    sprintf(key_buf, "%s:", key);
    key_start = strstr(json, key_buf);
    if (key_start == NULL) return 0;

    colon = strchr(key_start, ':');
    if (colon == NULL) return 0;
    num_start = colon + 1;

    while (*num_start == ' ' || *num_start == '\t') num_start++;

    num_end = num_start;
    while (*num_end != ',' && *num_end != '}' && *num_end != '\0') num_end++;

    num_len = num_end - num_start;
    if (num_len == 0 || num_len >= sizeof(num_buf)) return 0;
    strncpy(num_buf, num_start, num_len);
    num_buf[num_len] = '\0';
    *result = atoi(num_buf);
    return 1;
}

void Threshold_Handler(void)
{
    char *rx = (char*)USART3_RxBuf;
    uint16_t temp = 0;
    uint8_t mark_threshold = 0;
    uint8_t resp_buf[64];

    if (JSON_ExtractNumValue(rx, "Set_temp", &temp))
    {
        temp_max = (uint8_t)temp;
        x_max = (uint8_t)temp;
        mark_threshold = 1;
        sprintf((char*)resp_buf, "Temp threshold set to %d OK\r\n", temp);
        LED1_ON;
        Bluetooth_SendString(resp_buf);
    }

    if (JSON_ExtractNumValue(rx, "Set_humi", &temp))
    {
        humi_max = (uint8_t)temp;
        mark_threshold = 1;
        sprintf((char*)resp_buf, "Humidity threshold set to %d OK\r\n", temp);
        Bluetooth_SendString(resp_buf);
    }

    if (JSON_ExtractNumValue(rx, "Set_light", &temp))
    {
        light_max = (uint8_t)temp;
        mark_threshold = 1;
        sprintf((char*)resp_buf, "Light threshold set to %d OK\r\n", temp);
        Bluetooth_SendString(resp_buf);
    }

    if (JSON_ExtractNumValue(rx, "Set_ec", &temp))
    {
        ec_max = (uint8_t)temp;
        mark_threshold = 1;
        sprintf((char*)resp_buf, "EC threshold set to %d OK\r\n", temp);
        Bluetooth_SendString(resp_buf);
    }

    if (JSON_ExtractNumValue(rx, "Set_rain", &temp))
    {
        rain_max = (uint8_t)temp;
        mark_threshold = 1;
        sprintf((char*)resp_buf, "Rain threshold set to %d OK\r\n", temp);
        Bluetooth_SendString(resp_buf);
    }

    if (mark_threshold == 0)
    {
        if (strstr(rx, "a1"))
        {
            MotorA_Control(1);
            Bluetooth_SendString((uint8_t*)"LA OK\r\n");
        }
        else if (strstr(rx, "a2"))
        {
            MotorA_Control(2);
            Bluetooth_SendString((uint8_t*)"LB OK\r\n");
        }
        else if (strstr(rx, "a0"))
        {
            MotorA_Control(0);
            Bluetooth_SendString((uint8_t*)"LA STP\r\n");
        }
        else if (strstr(rx, "b1"))
        {
            MotorB_Control(1);
            Bluetooth_SendString((uint8_t*)"RA OK\r\n");
        }
        else if (strstr(rx, "b2"))
        {
            MotorB_Control(2);
            Bluetooth_SendString((uint8_t*)"RB OK\r\n");
        }
        else if (strstr(rx, "b0"))
        {
            MotorB_Control(0);
            Bluetooth_SendString((uint8_t*)"RB STP\r\n");
        }
        else if (strstr(rx, "1"))
        {
            LED1_ON;
            Bluetooth_SendString((uint8_t*)"LED ON\r\n");
        }
        else if (strstr(rx, "2"))
        {
            LED1_OFF;
            Bluetooth_SendString((uint8_t*)"LED OFF\r\n");
        }
        else if (strstr(rx, "3"))
        {
            Bluetooth_SendString((uint8_t*)"CMD3 OK\r\n");
        }
    }

    memset(USART3_RxBuf, 0, BLE_BUF_SIZE);
    USART3_RxLen = 0;
}

void Bluetooth_MainHandler(void)
{
    if (USART3_RxLen > 0) Threshold_Handler();
}

void Bluetooth_SendSensorData(void)
{
    uint8_t send_buf[200];

    sprintf((char*)send_buf,
            "temp:%d,humi:%d,light:%d,ec:%d,rain:%d,th_temp:%d,th_humi:%d,th_light:%d,th_ec:%d,th_rain:%d\r\n",
            x1, x2, y, z, x,
            temp_max, humi_max, light_max, ec_max, rain_max);

    Bluetooth_SendString(send_buf);
}
