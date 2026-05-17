#include "gpio.h"

void MX_GPIO_Init(void)
{
<<<<<<< HEAD
	/* -----LED----- */						// 开LED时钟
	rcu_periph_clock_enable(LED_CLK);
=======
	/* -----LED----- */						// 根据需求开时钟
	// rcu_periph_clock_enable(RCU_GPIOA);		
	// rcu_periph_clock_enable(RCU_GPIOB);
	// rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);
	// rcu_periph_clock_enable(RCU_GPIOE);
>>>>>>> 3544e174159ed572c07e6253adff3c80d79507f7

	// 初始化LED端口，批量处理	GPIOD根据LED端口进行更换
	gpio_mode_set(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, 
				 LED1_Pin | LED2_Pin | LED3_Pin | LED4_Pin | LED5_Pin | LED6_Pin);
	gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, 
							LED1_Pin | LED2_Pin | LED3_Pin | LED4_Pin | LED5_Pin | LED6_Pin);
	gpio_bit_reset(GPIOD, LED1_Pin | LED2_Pin | LED3_Pin | LED4_Pin | LED5_Pin | LED6_Pin);	// 初始化为低电平，LED灭

<<<<<<< HEAD
	/* -----KEY----- */						// 开KEY时钟
	rcu_periph_clock_enable(KEY_CLK);
	
	// 初始化KEY端口
	gpio_mode_set(GPIOD, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP,
                 KEY1_Pin | KEY2_Pin | KEY3_Pin | KEY4_Pin | KEY5_Pin | KEY6_Pin);		//配置GPIO模式为输入
	
=======
>>>>>>> 3544e174159ed572c07e6253adff3c80d79507f7
}
