#ifndef __BUTTON_H
#define __BUTTON_H

#include "stm32f4xx_hal.h"   // 用到了 HAL 库的类型定义

void Button_Init(void);
uint8_t Button_IsPressed(void);

#endif
