#include "button.h"
#define DEBOUNCE_MS  50U

static uint32_t last_tick;
static uint8_t last_raw;
static uint8_t debounced;
static uint8_t prev_debounced;

void Button_Init(void)
 {
	 last_tick=HAL_GetTick();
	 last_raw=(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_SET)?1:0;
	 debounced=last_raw;
	 prev_debounced=last_raw;
 }

uint8_t Button_IsPressed(void)
 {
	uint32_t now=HAL_GetTick();
	 uint8_t raw=(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_SET)?0:1;
	 
	 if (raw!=last_raw)    //如果电位发生改变，就读取当前时间和点位
	 {
		 last_tick=now;
		 last_raw=raw;
	 }
	 
	 if ((now-last_tick)>=DEBOUNCE_MS)   //DEBOUNCE_MS是定义的50ms，从点位改变后超过50ms没有改变，把当前点位写进debounce
	 {
		 debounced=raw;
	 }
	 
	 uint8_t result=0; 
	 if(debounced==1&&prev_debounced==0)  //如果当前被按下，上一状态没被按下，就给result赋1
	 {
		 result=1;
	 }
	 
	 prev_debounced=debounced;   //同步当前状态给上一状态
	 
	 return result;
	 
 }
 