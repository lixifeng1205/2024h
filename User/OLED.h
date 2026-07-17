#ifndef __OLED_H
#define __OLED_H

#include "stm32f10x.h"
#include <stdint.h>
#include "OLED_Data.h"		//字摸库

//*************************************使用前必做的修改***********************************
//点击魔法棒 —> 点击C/C++ —> 找到倒数第二个选项框Misc Controls，输入--no-multibyte-chars
//默认使用UTF-8编码格式，如果使用中文，则将使用中文的文件在设置里面，将编码格式改为UTF-8，重新输入中文
//然后再将编码格式该回简体中文即可

/*********************************代码使用示例（mian.c）*****************************
			int main(void)
			{	
				int i = 0;
				
				OLED_Init();																		//初始化

				while (1)
				{
					OLED_ShowChinese(0, 48, "你好，世界。");
					for(i = 0; i < 100;i++)
					{
					// 显示十进制无符号整数：X/Y为坐标，Number为数值，Length为显示长度，FontSize为字体大小
					OLED_ShowNum(0, 28, i, sizeof(i), OLED_6X8);	
					}
				}
			}
************************************************************************************/

/*
选择OLED驱动方式，默认为软件iic，如果要用硬件iic就将软件iic那行的宏定义注释掉，将硬件iic那行的注释取消。
不能同时两个都同时取消注释！
*/

//#define OLED_USE_HW_I2C		// 硬件I2C
#define OLED_USE_SW_I2C		// 软件I2C
/*****************************************************************************
 * OLED 软件I2C 引脚定义
 * 说明：普通GPIO引脚即可，无复用冲突，更改以下引脚、时钟即可
 *****************************************************************************/
#define OLED_SCL_GPIO_PORT  	GPIOB										// OLED SCL时钟线 - 引脚端口定义
#define OLED_SCL_GPIO_CLK			RCC_APB2Periph_GPIOB		// OLED SCL时钟线 - 引脚时钟使能定义
#define OLED_SCL_GPIO_PIN			GPIO_Pin_6							// OLED SCL时钟线 - 引脚编号定义

#define OLED_SDA_GPIO_PORT  	GPIOB										// OLED SDA数据线 - 引脚端口定义
#define OLED_SDA_GPIO_CLK			RCC_APB2Periph_GPIOB		// OLED SDA数据线 - 引脚时钟使能定义
#define OLED_SDA_GPIO_PIN			GPIO_Pin_7							// OLED SDA数据线 - 引脚编号定义

/*STM32F103芯片的硬件I2C1: PB6 -- SCL; PB7 -- SDA */
/*硬件I2C接口，定义OLED屏使用哪个I2C接口*/
#define OLED_I2C     		I2C1
#define OLED_I2C_RCC 		RCC_APB1Periph_I2C1

/*OLED从机地址*/
#define OLED_ADDRESS 0x3C << 1	// 0x3C是OLED的7位地址，左移1位最后位做读写位变成0x78

/*I2C超时时间*/
#define OLED_I2C_TIMEOUT 1000

/*FontSize参数取值*/
/*此参数值不仅用于判断，而且用于计算横向字符偏移，默认值为字体像素宽度*/
#define OLED_8X16				8
#define OLED_6X8				6

/*IsFilled参数数值*/
#define OLED_UNFILLED			0
#define OLED_FILLED				1


void OLED_Init(void);																	// OLED初始化，配置硬件与显示基础参数

// 将全部显存数据更新到OLED屏幕
void OLED_Update(void);
// 将指定区域（X/Y为左上角，Width/Height为宽高）显存更新到屏幕
void OLED_UpdateArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);

void OLED_Clear(void);																// 清空OLED全部显存数据
// 清空OLED指定区域（X/Y为左上角，Width/Height为宽高）显存
void OLED_ClearArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);
// 将OLED全部显存数据按位取反
void OLED_Reverse(void);
// 将OLED指定区域（X/Y为左上角，Width/Height为宽高）显存取反
void OLED_ReverseArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);

/*显示函数*/
// 显示单个ASCII字符：X/Y为坐标，Char为字符，FontSize为字体大小
void OLED_ShowChar(uint8_t X, uint8_t Y, char Char, uint8_t FontSize);
// 显示ASCII字符串：X/Y为坐标，String为字符串，FontSize为字体大小
void OLED_ShowString(uint8_t X, uint8_t Y, char *String, uint8_t FontSize);
// 显示十进制无符号整数：X/Y为坐标，Number为数值，Length为显示长度，FontSize为字体
void OLED_ShowNum(uint8_t X, uint8_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
// 显示十进制有符号整数：X/Y为坐标，Number为数值，Length为显示长度，FontSize为字体
void OLED_ShowSignedNum(uint8_t X, uint8_t Y, int32_t Number, uint8_t Length, uint8_t FontSize);
// 显示十六进制无符号整数：X/Y为坐标，Number为数值，Length为显示长度，FontSize为字体
void OLED_ShowHexNum(uint8_t X, uint8_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
// 显示二进制无符号整数：X/Y为坐标，Number为数值，Length为显示长度，FontSize为字体
void OLED_ShowBinNum(uint8_t X, uint8_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
// 显示浮点数：X/Y为坐标，Number为数值，Int/FraLength为整/小数长度，FontSize为字体
void OLED_ShowFloatNum(uint8_t X, uint8_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t FontSize);
// 显示汉字串：X/Y为坐标，Chinese为汉字串（需字模库定义）
void OLED_ShowChinese(uint8_t X, uint8_t Y, char *Chinese);
// 显示图像：X/Y为坐标，Width/Height为图像尺寸，Image为图像数据
void OLED_ShowImage(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image);
// 格式化打印：X/Y为坐标，FontSize为字体，format为格式化字符串及可变参数
void OLED_Printf(uint8_t X, uint8_t Y, uint8_t FontSize, char *format, ...);

/*绘图函数*/
// 画单个像素点：X/Y为点的坐标
void OLED_DrawPoint(uint8_t X, uint8_t Y);
// 获取像素点状态：X/Y为坐标，返回1点亮/0熄灭
uint8_t OLED_GetPoint(uint8_t X, uint8_t Y);
// 画直线：(X0/Y0)、(X1/Y1)为直线的两个端点
void OLED_DrawLine(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1);
// 画矩形：X/Y为左上角，Width/Height为尺寸，IsFilled为是否填充
void OLED_DrawRectangle(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled);
// 画三角形：(X0/Y0)/(X1/Y1)/(X2/Y2)为顶点，IsFilled为是否填充
void OLED_DrawTriangle(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2, uint8_t IsFilled);
// 画圆形：X/Y为圆心，Radius为半径，IsFilled为是否填充
void OLED_DrawCircle(uint8_t X, uint8_t Y, uint8_t Radius, uint8_t IsFilled);
// 画椭圆形：X/Y为圆心，A/B为横/纵半轴，IsFilled为是否填充
void OLED_DrawEllipse(uint8_t X, uint8_t Y, uint8_t A, uint8_t B, uint8_t IsFilled);
// 画圆弧/扇形：X/Y为圆心，Radius为半径，Start/EndAngle为起止角度，IsFilled为是否填充
void OLED_DrawArc(uint8_t X, uint8_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled);

#endif
