#include "Function.h"



static led_handle_t g_led1;		// LED句柄
//static led_handle_t g_led2, g_led3, g_led4, g_led5, g_led6;
volatile uint32_t g_timer1_ms = 0;	// TIM计时
uint8_t Key_Val,Key_Down,Key_Old;	// KEY
uint8_t Key_Slow_Down;         	// 按键减速处理



void key_task()
{
  if(Key_Slow_Down) return;
  Key_Slow_Down = 10;

  Key_Val = Key_Read();
  Key_Down = Key_Val & (Key_Old ^ Key_Val);
  Key_Old = Key_Val;

  switch(Key_Down)
  {
    case 1: 

	  break;
	case 2: 

	  break;
	case 3: 

	  break;
	case 4: 

	  break;
	case 5: 

	  break;
	case 6: 

	  break;

    default:
      break;
  }
}

void led_task()
{
	
}


void System_Init(void)
{
	systick_config();     // 时钟配置
	
	MX_GPIO_Init();			// GPIO
		
	TIMER1_Init_1ms();		// TIM
	
}

void UsrFunction(void)
{
	
	LED_InitHandle(&g_led1, LED1_GPIO_Port, LED1_Pin, LED_LEVEL_HIGH);


	while(1)
	{
		key_task();
		led_task();
	
	}
}




/**
 * @brief  TIMER1 中断服务函数
 * @note   每进一次中断，代表过去了 1ms。
 */
void TIMER1_IRQHandler(void)
{
    if (SET == timer_interrupt_flag_get(TIMER1, TIMER_INT_FLAG_UP))
    {
        timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);
        g_timer1_ms++;

		if(Key_Slow_Down) Key_Slow_Down--;
    }
}
