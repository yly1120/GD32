#ifndef __ADC_H
#define __ADC_H


#include <main.h>

extern volatile uint16_t g_adc0_dma_buf[ADC0_DMA_BUF_LEN];

void ADC_port_init(void);
void ADC_Init(void);

void ADC0_FilterUpdate(void);
uint16_t ADC0_GetValue(void);           // 返回滤波后的值
uint16_t ADC0_GetAverageValue(void);    // 返回DMA均值



#endif
