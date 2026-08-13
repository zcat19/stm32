#include "LED.h"

/**
  * @brief  初始化 LED 引脚 (PB2)
  * @note   天空星开发板 PB2 接 LED 阳极，高电平点亮
  *         此函数应在 main() 中 HAL_Init() 和时钟配置之后调用
  */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能 GPIOB 时钟 */
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* 配置 PB2 为推挽输出 */
    GPIO_InitStruct.Pin   = GPIO_PIN_2;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;     // 推挽输出
    GPIO_InitStruct.Pull  = GPIO_PULLDOWN;           // 下拉（默认低电平，灯灭）
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;     // LED 不需要高速
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* 初始状态：熄灭 */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);
}

/**
  * @brief  点亮 LED
  */
void LED_On(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);   // PB2 输出高电平
}

/**
  * @brief  熄灭 LED
  */
void LED_Off(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET); // PB2 输出低电平
}

/**
  * @brief  翻转 LED 状态
  */
void LED_Toggle(void)
{
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_2);
}
