#ifndef __LED_H
#define __LED_H

#include "stm32f4xx_hal.h"   // 用到了 HAL 库的类型定义

void LED_Init(void);          // 初始化 LED 对应的 GPIO
void LED_On(void);            // 点亮
void LED_Off(void);           // 熄灭
void LED_Toggle(void);        // 翻转（亮变灭，灭变亮）

#endif
