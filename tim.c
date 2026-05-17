#include "tim.h"


void TIMER1_Init_1ms(void)
{
    timer_parameter_struct timer_initpara;

    /*  开启 TIMER1 外设时钟 */
    rcu_periph_clock_enable(RCU_TIMER1);

    /*  复位 TIMER1 */
    timer_deinit(TIMER1);

    /* 配置TIMER1基础参数 */
    timer_struct_para_init(&timer_initpara);
    timer_initpara.prescaler            = 60 - 1;
    timer_initpara.alignedmode          = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection     = TIMER_COUNTER_UP;
    timer_initpara.period               = 1000 - 1;
    timer_initpara.clockdivision        = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter    = 0U;
    timer_init(TIMER1, &timer_initpara);

    /* 更新中断标志 */
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);

    /* 使能更新中断 */
    timer_interrupt_enable(TIMER1, TIMER_INT_UP);

    /* 配置 NVIC, TIMER1 对应的 IRQ 就是 TIMER1_IRQn */
    nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
    nvic_irq_enable(TIMER1_IRQn, 2, 1);

    /* 启动定时器 */
    timer_enable(TIMER1);
}

