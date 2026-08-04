
#include "main.h"
#include "gpio.h"
#include <stdio.h>
#include "string.h"

#define OLED_SCL_PIN    GPIO_PIN_8
#define OLED_SDA_PIN    GPIO_PIN_7
#define OLED_SCL_GPIO   GPIOB
#define OLED_SDA_GPIO   GPIOB

/* ????????(PD1, PD3, PB4, PB5 ??;PB9, PC13, PC14, PC15 ??) */
#define ROW1_PIN    GPIO_PIN_1
#define ROW2_PIN    GPIO_PIN_3
#define ROW3_PIN    GPIO_PIN_4
#define ROW4_PIN    GPIO_PIN_5
#define ROW_GPIO    GPIOD

#define COL1_PIN    GPIO_PIN_9
#define COL2_PIN    GPIO_PIN_13
#define COL3_PIN    GPIO_PIN_14
#define COL4_PIN    GPIO_PIN_15
#define COL_GPIO    GPIOB

/* ????? */
#define KEY_NONE    0
#define KEY_0       '0'
#define KEY_1       '1'
#define KEY_2       '2'
#define KEY_3       '3'
#define KEY_4       '4'
#define KEY_5       '5'
#define KEY_6       '6'
#define KEY_7       '7'
#define KEY_8       '8'
#define KEY_9       '9'
#define KEY_PLUS    '+'
#define KEY_MINUS   '-'
#define KEY_MULTIPLY '*'
#define KEY_DIVIDE  '/'
#define KEY_EQUAL   '='
#define KEY_CLEAR   'C'

/* ??????? */
float num1 = 0, num2 = 0, result = 0;
char op = '\0';
uint8_t is_input_num1 = 1;
uint8_t is_calculated = 0;
char display_buf[16] = {0};

/* ???? */
void SystemClock_Config(void);
void MX_GPIO_Init(void);
void MX_I2C1_Init(void);
uint8_t Key_Scan(void);
void OLED_I2C_Init(void);
void OLED_I2C_Start(void);
void OLED_I2C_Stop(void);
void OLED_I2C_SendByte(uint8_t byte);
uint8_t OLED_I2C_WaitAck(void);
void OLED_Write_Command(uint8_t cmd);
void OLED_Write_Data(uint8_t data);
void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr);
void OLED_ShowString(uint8_t x, uint8_t y, char* str);
float Calculate(float num1, float num2, char op);
void SystemClock_Config(void);

int main(void)
{
  
  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  MX_I2C1_Init(); 
	
  OLED_Init();
  OLED_Clear();
  OLED_ShowString(0, 0, "STM32 Calculator");
  OLED_ShowString(0, 2, "0");
	
  while (1)
  {
    uint8_t key = Key_Scan();
    if (key != KEY_NONE) {
      /* ?????? */
      if (key >= KEY_0 && key <= KEY_9) {  // ???
        if (is_calculated) {  // ???????,????
          num1 = num2 = 0;
          is_input_num1 = 1;
          is_calculated = 0;
        }
        if (is_input_num1) {
          num1 = num1 * 10 + (key - '0');
        } else {
          num2 = num2 * 10 + (key - '0');
        }
        sprintf(display_buf, "%.2f", is_input_num1 ? num1 : num2);
        OLED_ShowString(0, 2, display_buf);
      } 
      else if (key == KEY_PLUS || key == KEY_MINUS || 
               key == KEY_MULTIPLY || key == KEY_DIVIDE) {  // ???
        op = key;
        is_input_num1 = 0;
        sprintf(display_buf, "%.2f %c", num1, op);
        OLED_ShowString(0, 2, display_buf);
      } 
      else if (key == KEY_EQUAL) {  // ????
        if (op != '\0' && !is_calculated) {
          result = Calculate(num1, num2, op);
          sprintf(display_buf, "%.2f %c %.2f = %.2f", num1, op, num2, result);
          OLED_ShowString(0, 2, display_buf);
          is_calculated = 1;
        }
      } 
      else if (key == KEY_CLEAR) {  // ???
        num1 = num2 = result = 0;
        op = '\0';
        is_input_num1 = 1;
        is_calculated = 0;
        OLED_Clear();
        OLED_ShowString(0, 0, "STM32 Calculator");
        OLED_ShowString(0, 2, "0");
      }
    }
    HAL_Delay(50); 
  }
  
}


void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

 
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 8;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}


void Error_Handler(void)
{
  
  __disable_irq();
  while (1)
  {
  }
  
}








#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  
}
#endif /* USE_FULL_ASSERT */
