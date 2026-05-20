#include "adc.h"



volatile uint16_t g_adc0_dma_buf[ADC0_DMA_BUF_LEN] = {0};
static uint16_t g_adc0_filtered_value = 0;
static uint8_t g_adc0_filter_inited = 0;

static void ADC0_DMA_Init(void)
{
    dma_single_data_parameter_struct dma_data_parameter;

    dma_deinit(ADC0_DMA_PERIPH, ADC0_DMA_CHANNEL);
    dma_single_data_para_struct_init(&dma_data_parameter);

    dma_data_parameter.periph_addr = (uint32_t)(&ADC_RDATA(ADC0));
    dma_data_parameter.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_data_parameter.memory0_addr = (uint32_t)g_adc0_dma_buf;
    dma_data_parameter.memory_inc = (ADC0_DMA_BUF_LEN > 1U) ?
                                    DMA_MEMORY_INCREASE_ENABLE :
                                    DMA_MEMORY_INCREASE_DISABLE;
    dma_data_parameter.periph_memory_width = DMA_PERIPH_WIDTH_16BIT;
    dma_data_parameter.circular_mode = DMA_CIRCULAR_MODE_ENABLE;
    dma_data_parameter.direction = DMA_PERIPH_TO_MEMORY;
    dma_data_parameter.number = ADC0_DMA_BUF_LEN;
    dma_data_parameter.priority = DMA_PRIORITY_HIGH;

    dma_single_data_mode_init(ADC0_DMA_PERIPH, ADC0_DMA_CHANNEL, &dma_data_parameter);
    dma_channel_subperipheral_select(ADC0_DMA_PERIPH, ADC0_DMA_CHANNEL, ADC0_DMA_SUBPERI);
    dma_channel_enable(ADC0_DMA_PERIPH, ADC0_DMA_CHANNEL);
}


void ADC_port_init(void)
{
    rcu_periph_clock_enable(ADC0_GPIO_CLK);
    rcu_periph_clock_enable(ADC0_CLK);
    rcu_periph_clock_enable(ADC0_DMA_CLK);

    gpio_mode_set(ADC0_GPIO_Port, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, ADC0_GPIO_Pin);

    adc_clock_config(ADC0_CLOCK_DIV);

    ADC0_DMA_Init();
    ADC_Init();

    adc_software_trigger_enable(ADC0, ADC_ROUTINE_CHANNEL);
}


/************************************************************
 * Function :       ADC_Init
 * Comment  :       用于初始化ADC（使用DMA）
 * Parameter:       null
 * Return   :       null
 * Author   :       Lingyu Meng
 * Date     :       2025-02-30 V0.1 original
************************************************************/
void ADC_Init(void)
{
    adc_deinit();

    adc_sync_mode_config(ADC_SYNC_MODE_INDEPENDENT);
    adc_special_function_config(ADC0, ADC_SCAN_MODE, DISABLE);
    adc_special_function_config(ADC0, ADC_CONTINUOUS_MODE, ENABLE);

    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);
    adc_resolution_config(ADC0, ADC_RESOLUTION_12B);

    adc_channel_length_config(ADC0, ADC_ROUTINE_CHANNEL, 1U);
    adc_routine_channel_config(ADC0, 0U, ADC0_CHANNEL, ADC0_SAMPLE_TIME);

    adc_external_trigger_config(ADC0, ADC_ROUTINE_CHANNEL, EXTERNAL_TRIGGER_DISABLE);
    adc_end_of_conversion_config(ADC0, ADC_EOC_SET_SEQUENCE);

    adc_dma_mode_enable(ADC0);
    adc_dma_request_after_last_enable(ADC0);

    adc_enable(ADC0);
    delay_1ms(1);
    adc_calibration_enable(ADC0);
}

// 获取DMA缓冲区的平均值
static uint16_t ADC0_GetDmaAverage(void)
{
    uint32_t i;
    uint32_t sum = 0;

    for(i = 0; i < ADC0_DMA_BUF_LEN; i++)
    {
        sum += g_adc0_dma_buf[i];
    }

    return (uint16_t)((sum + (ADC0_DMA_BUF_LEN / 2)) / ADC0_DMA_BUF_LEN);
}

// 先调用获取滤波后的值
void ADC0_FilterUpdate(void)
{
    uint16_t avg_value = ADC0_GetDmaAverage();

    if(g_adc0_filter_inited == 0)
    {
        g_adc0_filtered_value = avg_value;
        g_adc0_filter_inited = 1;
    }
    else
    {
        g_adc0_filtered_value = (uint16_t)(
            (
                (uint32_t)g_adc0_filtered_value * ((1 << ADC0_FILTER_SHIFT) - 1)
                + avg_value
            ) >> ADC0_FILTER_SHIFT
        );
    }
}

// 返回DMA均值，调试用
uint16_t ADC0_GetAverageValue(void)
{
    return ADC0_GetDmaAverage();
}

// 最后返回滤波后的值，使用这个函数获取ADC值 
uint16_t ADC0_GetValue(void)
{
    return g_adc0_filtered_value;
}
