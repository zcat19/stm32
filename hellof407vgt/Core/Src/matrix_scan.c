#include "matrix_scan.h"

static const uint16_t row_pins[4]=  //行数组变量定义
 {
	 GPIO_PIN_9,
	 GPIO_PIN_11,
	 GPIO_PIN_13,
	 GPIO_PIN_15
 };

 static const uint16_t col_pins[4]=  //列数组变量定义
 {
	 GPIO_PIN_8,
	 GPIO_PIN_10,
	 GPIO_PIN_12,
	 GPIO_PIN_14
 };
 
 void MatrixKey_Init(void)
  {
		for (uint8_t i=0;i<4;i++)
		{
			HAL_GPIO_WritePin(GPIOE,row_pins[i],GPIO_PIN_SET);
		}
	}
	
uint8_t Matrix_Scan(void)
{
	 uint8_t row, col;
	
	  for (row=0;row<4;row++)
	 {
			HAL_GPIO_WritePin(GPIOE,row_pins[row],GPIO_PIN_RESET);
		  
		  for(col=0;col<4;col++)
		 {
			 if(HAL_GPIO_ReadPin(GPIOE,col_pins[col])==GPIO_PIN_RESET)
			 {
				 HAL_GPIO_WritePin(GPIOE,row_pins[row],GPIO_PIN_SET);
				 return (row*4+col);
			 }
		 }
		  HAL_GPIO_WritePin(GPIOE, row_pins[row], GPIO_PIN_SET);
	 }
	 return KEY_NONE;
 }

 uint8_t MatrixKey_GetKey(void)
 {
	 static uint32_t scan_tick=0;
   static uint8_t last_key=KEY_NONE;
	 static uint8_t confirmed=KEY_NONE;
  uint8_t key;
	 
	 if(HAL_GetTick()-scan_tick<10)
	    return KEY_NONE;
	 scan_tick = HAL_GetTick();
	 key=Matrix_Scan();
	 if(key==last_key&&key!=KEY_NONE&&confirmed==KEY_NONE)
	 {
		 confirmed=key;
		 return key;
	 }
	 if(key==KEY_NONE)
		 confirmed=KEY_NONE;
	 
	 last_key = key;
	 return KEY_NONE;
 }
	 
 
		 
		 
 
	
	
	
	
	