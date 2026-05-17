#ifndef __LED_H
#define __LED_H


#include <main.h>


typedef enum
{
    LED_LEVEL_LOW  = 0U,
    LED_LEVEL_HIGH = 1U
} led_level_t;

typedef struct
{
    uint32_t port;              // GPIO 端口地址
    uint32_t pin;               // GPIO 引脚号
    led_level_t active_level;   // LED 点亮时的有效电平
    uint32_t last_toggle_tick;  // 上次翻转时的系统节拍计数，用于非阻塞翻转
} led_handle_t;

void LED_InitHandle(led_handle_t *hled,
                    uint32_t port,
                    uint32_t pin,
                    led_level_t active_level);

void LED_On(led_handle_t *hled);
void LED_Off(led_handle_t *hled);
void LED_Toggle(led_handle_t *hled, uint32_t interval_ms);

uint32_t BSP_GetTickMs(void);    /* 获取毫秒级系统节拍 */

#endif  /* __LED_H*/
