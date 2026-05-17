#include "uart.h"


/************************* 静态变量 *************************/
static ringbuf_t uart0_rx_rb;
static ringbuf_t uart0_tx_rb;

static volatile uint8_t uart0_tx_busy = 0;
static volatile uint32_t uart0_rx_overflow_cnt = 0;
static volatile uint32_t uart0_tx_overflow_cnt = 0;

/************************* RingBuffer函数 *************************/
// 环形缓冲区初始化
static void rb_init(ringbuf_t *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

// 计算下一个索引位置
static uint16_t rb_next(uint16_t index)
{
    return (uint16_t)(index + 1) % RB_SIZE;
}

// // 判断环形缓冲区是否为空
// static uint8_t rb_is_empty(const ringbuf_t *rb)
// {
//     return (rb->head == rb->tail);
// }

// // 判断环形缓冲区是否已满
// static uint8_t rb_is_full(const ringbuf_t *rb)
// {
//     return (rb_next(rb->head) == rb->tail);
// }

// 往环形缓冲区放入一个字节，成功返回1，失败返回0
static uint8_t rb_put(ringbuf_t *rb, uint8_t data)
{
    uint16_t next = rb_next(rb->head);

    if (next == rb->tail)
    {
        return 0;
    }

    rb->buf[rb->head] = data;
    rb->head = next;
    return 1;
}

// 从环形缓冲区取出一个字节，成功返回1，失败返回0
static uint8_t rb_get(ringbuf_t *rb, uint8_t *data)
{
    if (rb->head == rb->tail)
    {
        return 0;
    }

    *data = rb->buf[rb->tail];
    rb->tail = rb_next(rb->tail);
    return 1;
}

// 计算当前环形缓冲区里有多少有效数据字节
static uint16_t rb_count(const ringbuf_t *rb)
{
    if (rb->head >= rb->tail)
    {
        return (uint16_t)(rb->head - rb->tail);
    }
    else
    {
        return (uint16_t)(RB_SIZE - rb->tail + rb->head);
    }
}


void MX_USART0_UART_Init(void)
{
    rb_init(&uart0_rx_rb);
    rb_init(&uart0_tx_rb);
    uart0_tx_busy = 0;
    uart0_rx_overflow_cnt = 0;
    uart0_tx_overflow_cnt = 0;

    /* 使能UART时钟 */
    rcu_periph_clock_enable(UART0_GPIO_CLK);
    rcu_periph_clock_enable(UART0_CLK);

    /* 配置 PA9 / PA10 为复用功能 AF7 */
    gpio_af_set(UART0_TX_GPIO_Port, UART0_GPIO_AF, UART0_TX_Pin);
    gpio_af_set(UART0_RX_GPIO_Port, UART0_GPIO_AF, UART0_RX_Pin);

    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, UART0_TX_Pin | UART0_RX_Pin);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, UART0_TX_Pin | UART0_RX_Pin);

    /* 配置 USART0 */
    usart_deinit(USART0);

    usart_baudrate_set(USART0, 115200);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_oversample_config(USART0, USART_OVSMOD_16);

    /* 使能中断 */
    usart_interrupt_enable(USART0, USART_INT_RBNE);
    nvic_irq_enable(USART0_IRQn, 2, 2);

    /* 使能串口 */
    usart_enable(USART0);
}


/************************* RingBuffer发送/接收接口 *************************/
// 发送单字节
uint8_t UART0_WriteByte(uint8_t data)
{
    uint8_t ok;

    __disable_irq();
    ok = rb_put(&uart0_tx_rb, data);
    if (!ok)
    {
        uart0_tx_overflow_cnt++;
        __enable_irq();
        return 0;
    }

    uart0_tx_busy = 1;
    usart_interrupt_enable(USART0, USART_INT_TBE);   // 打开发送中断，让ISR去搬运
    __enable_irq();

    return 1;
}

// 发送数组
uint16_t UART0_WriteBuffer(const uint8_t *data, uint16_t len)
{
    uint16_t i;
    for (i = 0; i < len; i++)
    {
        if (!UART0_WriteByte(data[i]))
        {
            break;
        }
    }
    return i;
}

// 读取单字节
uint8_t UART0_ReadByte(uint8_t *data)
{
    uint8_t ok;

    __disable_irq();
    ok = rb_get(&uart0_rx_rb, data);
    __enable_irq();

    return ok;
}

// 读取数组
uint16_t UART0_ReadBuffer(uint8_t *data, uint16_t len)
{
    uint16_t i;
    for (i = 0; i < len; i++)
    {
        if (!UART0_ReadByte(&data[i]))
        {
            break;
        }
    }
    return i;
}

// 获取接收缓冲区里有多少字节
uint16_t UART0_RxCount(void)
{
    uint16_t cnt;

    __disable_irq();
    cnt = rb_count(&uart0_rx_rb);
    __enable_irq();

    return cnt;
}

// 获取发送缓冲区里有多少字节
uint16_t UART0_TxCount(void)
{
    uint16_t cnt;

    __disable_irq();
    cnt = rb_count(&uart0_tx_rb);
    __enable_irq();

    return cnt;
}

void USART0_IRQHandler(void)
{
    uint8_t data;

    /* 接收中断：收到1字节 */
    if (RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE))
    {
        data = (uint8_t)usart_data_receive(USART0);

        if (!rb_put(&uart0_rx_rb, data))
        {
            uart0_rx_overflow_cnt++;
        }
    }

    /* 发送中断：发送缓冲区空 */
    if (RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_TBE))
    {
        if (rb_get(&uart0_tx_rb, &data))
        {
            usart_data_transmit(USART0, data);
        }
        else
        {
            usart_interrupt_disable(USART0, USART_INT_TBE);
            uart0_tx_busy = 0;
        }
    }
}

// 加入以下代码,支持printf函数,而不需要选择use MicroLIB
#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
/* 告知连接器不从C库链接使用半主机的函数 */
#if defined(__CC_ARM) && !defined(__ARMCC_VERSION) || (__ARMCC_VERSION < 6000000)
#pragma import(__use_no_semihosting)
#else
__asm(".global __use_no_semihosting\n\t");
#endif

struct __FILE
{
    int handle;
};
FILE __stdout;

void _sys_exit(int x)
{
    x = x;
}

int fputc(int ch, FILE *f)
{
    // while (!UART0_WriteByte((uint8_t)ch))        // 死等不丢数据写法
    // {
    // }
    UART0_WriteByte((uint8_t)ch);       // 轻量级写法,一般数据不大于RB_SIZE都能正常用
    return ch;
}
#endif

int __io_putchar(int ch)
{
    // while (!UART0_WriteByte((uint8_t)ch))        // 死等不丢数据写法
    // {
    // }
    UART0_WriteByte((uint8_t)ch);       // 轻量级写法,一般数据不大于RB_SIZE都能正常用
    return ch;
}

void main()
{
    ...
    // uart test
	printf("Hello GD32!\r\n");
	UART0_WriteBuffer((uint8_t *)"Hello GD32F470!\r\n", strlen("Hello GD32F470!\r\n"));
    while(1)
    {
        uint8_t ch;
        // 简单回显
        if (UART0_ReadByte(&ch))
        {
            UART0_WriteByte(ch);
        }

    }
}
