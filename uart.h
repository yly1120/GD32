#ifndef __UART_H
#define __UART_H

#include <main.h>

#define RB_SIZE 256


typedef struct
{
    uint8_t buf[RB_SIZE];       // 数据
    volatile uint16_t head;     // 头指针
    volatile uint16_t tail;     // 尾指针
} ringbuf_t;


void MX_USART0_UART_Init(void);

uint8_t UART0_WriteByte(uint8_t data);
uint16_t UART0_WriteBuffer(const uint8_t *data, uint16_t len);
uint8_t UART0_ReadByte(uint8_t *data);
uint16_t UART0_ReadBuffer(uint8_t *data, uint16_t len);

uint16_t UART0_RxCount(void);
uint16_t UART0_TxCount(void);

void UART0_IRQHandler_Handler(void);

#endif

