#include "key.h"


uint8_t Key_Read(void)
{
  uint8_t temp = 0;
  if(gpio_input_bit_get(KEY1_GPIO_Port, KEY1_Pin) == RESET) temp = 1;
  if(gpio_input_bit_get(KEY2_GPIO_Port, KEY2_Pin) == RESET) temp = 2;
  if(gpio_input_bit_get(KEY3_GPIO_Port, KEY3_Pin) == RESET) temp = 3;
  if(gpio_input_bit_get(KEY4_GPIO_Port, KEY4_Pin) == RESET) temp = 4;
  if(gpio_input_bit_get(KEY5_GPIO_Port, KEY5_Pin) == RESET) temp = 5;
  if(gpio_input_bit_get(KEY6_GPIO_Port, KEY6_Pin) == RESET) temp = 6;
	
  return temp;
}

