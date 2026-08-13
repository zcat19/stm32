#ifndef _MATRIX_SCAN_H
#define _MATRIX_SCAN_H
#include "stm32f4xx_hal.h"
#define KEY_NONE  0xFF

void MatrixKey_Init(void);
uint8_t Matrix_Scan(void);
uint8_t MatrixKey_GetKey(void);

#endif
